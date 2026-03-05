// MyTabCtrl.cpp : 实现文件
//

#include "stdafx.h"
#include "Ic_Bond.h"
#include "MyTabCtrl.h"


//////////////////////////////////////////////////////////////////////////
CMyTabCtrl::CMyTabCtrl()
{
	m_colorBK=RGB(214,229,249);//顔色是蓝色
}

// 子类化之前的自定义设置
void CMyTabCtrl::PreSubclassWindow()   
{  
	ModifyStyle(0, TCS_OWNERDRAWFIXED);  
	CTabCtrl::PreSubclassWindow();  
}  

CMyTabCtrl::~CMyTabCtrl()
{
}
BEGIN_MESSAGE_MAP(CMyTabCtrl, CTabCtrl)
	//{{AFX_MSG_MAP(CMyTabCtrl)
	ON_WM_DRAWITEM()
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CTabCtrlST message handlers
void CMyTabCtrl::SetTabBk(COLORREF crColor)
{
	m_colorBK = crColor;

	this->Invalidate();

}

// 自定义绘制
void CMyTabCtrl::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	TRACE("nIDCtl:%d/n",nIDCtl);

	CTabCtrl::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
void CMyTabCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{ 
	CBrush brushBK(m_colorBK);// 使用自定义背景色
	char     szTabText[100];     
	UINT     bkColor;     
	CBrush   *cbr;     
	TC_ITEM  tci;     
	LOGBRUSH m_LogBrush;     

	cbr   =   &brushBK;     
	cbr->GetLogBrush(&m_LogBrush);     
	bkColor   =   m_LogBrush.lbColor;  
	//  TRACE("item:%d/n",lpDrawItemStruct->itemID); 
	
	// // 初始化 szTabText 数组    
	memset(szTabText,'/0',   sizeof(szTabText));     
	tci.mask                 =   TCIF_TEXT;     
	tci.pszText         =   szTabText;     
	tci.cchTextMax     =   sizeof(szTabText)-1;     

	// 获取当前选项卡的文本
	GetItem(lpDrawItemStruct->itemID,   &tci);
	// 填充选项卡背景
	FillRect(lpDrawItemStruct->hDC,&lpDrawItemStruct->rcItem,*cbr); 
//	::SetBkColor(lpDrawItemStruct->hDC,bkColor);
	
	// 自定义选项卡绘制
	{
		CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
		if(lpDrawItemStruct->CtlType == ODT_TAB)  
		{   
			CRect rect = lpDrawItemStruct->rcItem;  
			INT nTabIndex = lpDrawItemStruct->itemID;  
			if (nTabIndex < 0) return;  

			TCHAR label[64];  
			TC_ITEM tci;  
			tci.mask = TCIF_TEXT|TCIF_IMAGE;  
			tci.pszText = label;       
			tci.cchTextMax = 63;          
			GetItem(nTabIndex, &tci );  

			CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);  
			if (!pDC) return;  
			int nSavedDC = pDC->SaveDC();  

			// 设置选项卡背景色
			COLORREF rcBack;
			if (lpDrawItemStruct->itemState & CDIS_SELECTED)
			{
				rcBack = RGB(255, 100, 100); // 选中时的背景色
			}
			else if (lpDrawItemStruct->itemState & (CDIS_DISABLED | CDIS_GRAYED))
			{
				rcBack = RGB(0, 255, 100); // 禁用时的背景色
			}
			else
			{
				rcBack = RGB(214, 229, 249); // 默认背景色
			}

			// 填充选项卡背景
			pDC->FillSolidRect(rect, rcBack);  

			rect.top += ::GetSystemMetrics(SM_CYEDGE);  
			pDC->SetBkMode(TRANSPARENT);  

			// 绘制选项卡图片
			CImageList* pImageList = GetImageList();  
			if (pImageList && tci.iImage >= 0)   
			{  
				rect.left += pDC->GetTextExtent(_T(" ")).cx;       // Margin  

				// Get height of image so we   
				IMAGEINFO info;  
				pImageList->GetImageInfo(tci.iImage, &info);  
				CRect ImageRect(info.rcImage);  
				INT nYpos = rect.top;  

				pImageList->Draw(pDC, tci.iImage, CPoint(rect.left, nYpos), ILD_TRANSPARENT);  
				rect.left += ImageRect.Width();  
			}  

			// 设置字体颜色
			COLORREF txtColor;  
			if (lpDrawItemStruct->itemState & CDIS_SELECTED  )   
			{  
				rect.top -= ::GetSystemMetrics(SM_CYEDGE);  

				txtColor = RGB(0,0,0);  
			}  
			else if(lpDrawItemStruct->itemState & (CDIS_DISABLED | CDIS_GRAYED) )   
			{  
				txtColor = RGB(128, 128, 128);        
			}  
			else  
			{  
				txtColor = GetSysColor(COLOR_WINDOWTEXT);  
			}      
			// 绘制选项卡文本
			pDC->SetTextColor(txtColor);  
			pDC->DrawText(label, rect, DT_SINGLELINE|DT_VCENTER|DT_CENTER);  
		}
	}


}

// 处理背景擦除消息，主要用于自定义背景色
BOOL CMyTabCtrl::OnEraseBkgnd(CDC* pDC)
{
	CBrush brushBK(m_colorBK); // 使用自定义背景色
	CRect rect;
	this->GetClientRect(rect);
	pDC->FillRect(rect,&brushBK);
	TRACE("%d,%d,%d,%d/n",rect.left,rect.top,rect.right,rect.bottom);
	return TRUE;
}