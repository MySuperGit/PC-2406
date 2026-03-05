#include "stdafx.h"
#include "resource.h"
#include "ButtonEx.h"


// 31
#define MY_BS_TYPEMASK 0x0000001FL 

IMPLEMENT_DYNAMIC(CButtonEx, CButton)
CButtonEx::CButtonEx()
{
    m_fsize = 1.1;          // 默认字体大小
    m_useBitmap = FALSE;    // 默认不使用位图
    m_bTracking = FALSE;
    m_bSelected = FALSE;
    m_clrBK = RGB(35, 180, 250);

    m_normalBgColor         = RGB(240, 240, 240);   // 米色，白灰
    m_hoverBgColor          = RGB(255, 200, 160);   // 淡橙黄: 255, 200, 130；淡红色:255, 120, 150
    m_pressedBgColor        = RGB(255, 175, 30);    // 橙黄
    m_disabledBgColor       = RGB(240, 240, 240);   // 米色，白灰
    m_cornerRadiusPercent   = 0.2;                  // 0.0 - 1.0

}

CButtonEx::~CButtonEx(){}

BEGIN_MESSAGE_MAP(CButtonEx, CButton)
    ON_WM_ERASEBKGND()
    ON_WM_MOUSEMOVE()
    ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
END_MESSAGE_MAP()

void CButtonEx::SetFtSize(double size)
{
    CFont* ft1 = GetFont();
    ft1->GetLogFont(&logft);
    logft.lfHeight = static_cast<long>(logft.lfHeight * size);
    logft.lfWidth = static_cast<long>(logft.lfWidth * size);

    Ft.CreateFontIndirect(&logft);
    CButton::SetFont(&Ft);
}

// 设置按钮的字体大小
void CButtonEx::SetFontSize(double size)
{
    m_fsize = size;
    SetFtSize(m_fsize);
}

void CButtonEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
    CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
    CRect rtBtn(lpDrawItemStruct->rcItem);
    int cornerRadius = static_cast<int>(min(rtBtn.Width(), rtBtn.Height()) * m_cornerRadiusPercent);
    CString strText; // 字体在背景之后绘制

    CRgn rgn; // 按钮圆角区域
    rgn.CreateRoundRectRgn(rtBtn.left, rtBtn.top, rtBtn.right, rtBtn.bottom, cornerRadius * 2, cornerRadius * 2);
    pDC->SelectClipRgn(&rgn); // 剪辑区域设为圆角区域

    if (m_useBitmap)
    {
        //pDC->FillSolidRect(&rtBtn, m_clrBK);
        CBitmap* pBitmap = nullptr;
        if (m_bSelected || (lpDrawItemStruct->itemState & ODS_SELECTED))
        {
            pBitmap = &m_bitmapDown;
        }
        else if (m_bTracking)
        {
            pBitmap = &m_bitmapOver;
        }
        else if (lpDrawItemStruct->itemState & ODS_DISABLED)
        {
            pBitmap = &m_bitmapActive;
        }
        else
        {
            pBitmap = &m_bitmapNor;
        }

        if (pBitmap && pBitmap->GetSafeHandle())
        {
            CDC memDC;
            memDC.CreateCompatibleDC(pDC);
            CBitmap* pOldBitmap = memDC.SelectObject(pBitmap);

            BITMAP bmp;
            pBitmap->GetBitmap(&bmp);

            // 计算位图的显示区域，保持原始比例
            int bmpWidth = bmp.bmWidth;
            int bmpHeight = bmp.bmHeight;
            float bmpAspect = static_cast<float>(bmpWidth) / bmpHeight;
            float btnAspect = static_cast<float>(rtBtn.Width()) / rtBtn.Height();
            CRect bmpRect;

            if (bmpAspect > btnAspect)
            {
                int newHeight = static_cast<int>(rtBtn.Width() / bmpAspect);
                bmpRect = CRect(rtBtn.left, rtBtn.top + (rtBtn.Height() - newHeight) / 2, rtBtn.right, rtBtn.top + (rtBtn.Height() + newHeight) / 2);
            }
            else
            {
                int newWidth = static_cast<int>(rtBtn.Height() * bmpAspect);
                bmpRect = CRect(rtBtn.left + (rtBtn.Width() - newWidth) / 2, rtBtn.top, rtBtn.left + (rtBtn.Width() + newWidth) / 2, rtBtn.bottom);
            }

            //// 绘制透明背景的位图
            //COLORREF transparentColor = RGB(255, 255, 255); // 白色应该是透明色
            //pDC->TransparentBlt(bmpRect.left, bmpRect.top, bmpRect.Width(), bmpRect.Height(),
            //    &memDC, 0, 0, bmp.bmWidth, bmp.bmHeight, transparentColor);

            // 绘制位图
            pDC->BitBlt(bmpRect.left, bmpRect.top, bmpRect.Width(), bmpRect.Height(),
                &memDC, 0, 0, SRCCOPY);

            memDC.SelectObject(pOldBitmap);
        }
    }
    else // 不使用位图时绘制背景色
    {   
        if (m_bSelected || (lpDrawItemStruct->itemState & ODS_SELECTED))
        {
            // 选中状态或按下状态
            pDC->FillSolidRect(&rtBtn, m_pressedBgColor);
        }
        else if (m_bTracking)
        {
            // 悬停
            pDC->FillSolidRect(&rtBtn, m_hoverBgColor); 
        }
        else if (lpDrawItemStruct->itemState & ODS_DISABLED)
        {
            // 禁用
            pDC->FillSolidRect(&rtBtn, m_disabledBgColor);
            pDC->SetTextColor(RGB(180, 180, 180)); // 字体灰
        }
        else
        {
            // 正常
            pDC->FillSolidRect(&rtBtn, m_normalBgColor);
            pDC->SetTextColor(RGB(0, 0, 0)); // 字体黑
        }
        GetWindowText(strText);
        pDC->SetBkMode(TRANSPARENT); // 背景透明
        pDC->DrawText(strText, &rtBtn, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    }

    // 恢复剪辑区域
    pDC->SelectClipRgn(NULL);
}

// 修改按钮的风格
void ErrorInfo()
{
	TCHAR szBuf[128];
	LPVOID lpMsgBuf;
	DWORD dw = GetLastError();
	FormatMessage (
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,
		dw,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR) &lpMsgBuf,
		0, NULL );
	wsprintf(szBuf,
		_T("%s 出错信息 (出错码=%d): %s"),
		_T("DeleteObject"), dw, lpMsgBuf);
	LocalFree(lpMsgBuf);
	//输出提示。
	//OutputDebugString(szBuf);
}

// 初始化按钮的四种状态的位图
void CButtonEx::PreSubclassWindow()
{
    //ModifyStyle(0, BS_OWNERDRAW);
    ModifyStyle(m_hWnd, MY_BS_TYPEMASK, BS_OWNERDRAW, SWP_FRAMECHANGED);
    CButton::PreSubclassWindow();

    //if (!m_bitmapNor.DeleteObject())	ErrorInfo();
    //if (!m_bitmapOver.DeleteObject())	ErrorInfo();
    //if (!m_bitmapDown.DeleteObject())	ErrorInfo();
    //if (!m_bitmapActive.DeleteObject()) ErrorInfo();
    if (!m_bitmapNor.Detach())	ErrorInfo();
    if (!m_bitmapOver.Detach())	ErrorInfo();
    if (!m_bitmapDown.Detach())	ErrorInfo();
    if (!m_bitmapActive.Detach()) ErrorInfo();
    if (!m_bitmapDisabled.Detach()) ErrorInfo();

    //m_objTransparent.Install( GetSafeHwnd());
    //m_bitmapNor.LoadBitmap(IDB_BITMAP_NORM);
    //m_bitmapOver.LoadBitmap(IDB_BITMAP_HOT);
    //m_bitmapDown.LoadBitmap(IDB_BITMAP_DOWN);
    //m_bitmapActive.LoadBitmap(IDB_BITMAP_ACTIVE);
	m_szImg[0] = _T("res/btnNor.png");
	m_szImg[1] = _T("res/btnTrack.png");
	m_szImg[2] = _T("res/btnHot.png");
	m_szImg[3] = _T("res/btnNor.png");
}

// 防止擦除背景
BOOL CButtonEx::OnEraseBkgnd(CDC* pDC)
{
    return TRUE;
}

// 鼠标移动
void CButtonEx::OnMouseMove(UINT nFlags, CPoint point)
{
    CButton::OnMouseMove(nFlags, point);

    if (!m_bTracking)
    {
        TRACKMOUSEEVENT tme;
        tme.cbSize = sizeof(tme);
        tme.hwndTrack = m_hWnd;
        tme.dwFlags = TME_LEAVE;
        tme.dwHoverTime = 1;
        m_bTracking = _TrackMouseEvent(&tme);
        Invalidate(FALSE);
    }
}

// 鼠标离开
LRESULT CButtonEx::OnMouseLeave(WPARAM wParam, LPARAM lParam)
{
    m_bTracking = FALSE;
    Invalidate(FALSE);
    return TRUE;
}


// 宏BMP ：正常，悬，按下，选中，禁用
void CButtonEx::SetBitmap(UINT Nor,UINT Over,UINT Down,UINT Active ,UINT Disabled)
{
	if (!m_bitmapNor.Detach())	ErrorInfo();
	if (!m_bitmapOver.Detach())	ErrorInfo();
	if (!m_bitmapDown.Detach())	ErrorInfo();
	if (!m_bitmapActive.Detach()) ErrorInfo();
    if (!m_bitmapActive.Detach()) ErrorInfo();

    if (m_bitmapNor.GetSafeHandle())
        m_bitmapNor.DeleteObject();
    if (m_bitmapOver.GetSafeHandle())
        m_bitmapOver.DeleteObject();
    if (m_bitmapDown.GetSafeHandle())
        m_bitmapDown.DeleteObject();
    if (m_bitmapActive.GetSafeHandle())
        m_bitmapActive.DeleteObject();
    if (m_bitmapDisabled.GetSafeHandle())
        m_bitmapDisabled.DeleteObject();

    m_bitmapNor.LoadBitmap(Nor);
    m_bitmapOver.LoadBitmap(Over);
    m_bitmapDown.LoadBitmap(Down);
    m_bitmapActive.LoadBitmap(Active);
    m_bitmapDisabled.LoadBitmap(Active);
    Invalidate();
}

BOOL CButtonEx::IsImgBtn()
{
    for (size_t i = 0; i < 4; i++)
    {
        CResImage* pImg = CSkinManager::Load(m_szImg[i]);
        if (pImg && pImg->IsValid())
        {
            return TRUE;
        }
    }
    return FALSE;
}

void CButtonEx::SetBkCrl(COLORREF clr)// 设置背景色
{
    m_clrBK = clr;
}

// 正常，悬停，按下，禁用
void CButtonEx::SetImgPath(LPCTSTR pNor, LPCTSTR pOver, LPCTSTR pDown, LPCTSTR pDis)
{
	m_szImg[0] = pNor;
	m_szImg[1] = pOver;
	m_szImg[2] = pDown;
	m_szImg[3] = pDis;

    //m_bitmapNor.Detach();
    //m_bitmapOver.Detach();
    //m_bitmapDown.Detach();
    //m_bitmapActive.Detach();

    //m_bitmapNor.Attach(::LoadImage(NULL, pNor, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION));
    //m_bitmapOver.Attach(::LoadImage(NULL, pOver, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION));
    //m_bitmapDown.Attach(::LoadImage(NULL, pDown, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION));
    //m_bitmapActive.Attach(::LoadImage(NULL, pDis, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION));

    //if (!m_bitmapNor.GetSafeHandle() || !m_bitmapOver.GetSafeHandle() || !m_bitmapDown.GetSafeHandle() || !m_bitmapActive.GetSafeHandle())
    //{
    //    TRACE(_T("加载一个或多个位图失败。\n"));
    //    if (!m_bitmapNor.GetSafeHandle()) TRACE(_T("加载 Nor 位图失败: %s\n"), pNor);
    //    if (!m_bitmapOver.GetSafeHandle()) TRACE(_T("加载 Over 位图失败: %s\n"), pOver);
    //    if (!m_bitmapDown.GetSafeHandle()) TRACE(_T("日志含义下载位图失败: %s\n"), pDown);
    //    if (!m_bitmapActive.GetSafeHandle()) TRACE(_T("加载活动位图失败: %s\n"), pDis);
    //}
    //m_bitmapNor.Attach(m_bitmapNor.GetSafeHandle());
    //m_bitmapOver.Attach(m_bitmapOver.GetSafeHandle());
    //m_bitmapDown.Attach(m_bitmapDown.GetSafeHandle());
    //m_bitmapActive.Attach(m_bitmapActive.GetSafeHandle());
    //Invalidate();
}
