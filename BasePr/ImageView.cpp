// ImageView.cpp : implementation file
//

#include "stdafx.h"
#include "ImageView.h"
#include "..\\ins.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CImageView

const CString g_sCCDNames[] = { "A固晶台", "A晶圆台", "B固晶台", "B晶圆台", "点胶1", "点胶2", "点胶3", "点胶4" };

CImageView::CImageView( )
{
	m_bcolor = FALSE;
	m_WinSizeX = 0;
	m_WinSizeX = 0;

	ccdid = eCCD_WH1;
	prid  = ePR_PT;

	m_bCalMode = FALSE;
	m_iNum = 1;
	m_dRatio = 1.0;

	m_bIsRuning = FALSE;
	pMtrX = NULL;
	pMtrY = NULL;

	m_CenR = 0;
	m_CenX = 0;
	m_CenY = 0;

	m_Rect.SetRectEmpty();

	m_bInkDotMode = FALSE;
	m_bContShow = TRUE;

	m_pImageBufMain = new BYTE[CCD_W * CCD_H * 4];

	m_iMachineNum = 1;
}

CImageView::~CImageView()
{
	if (m_pImageBufMain)
	{
		delete[] m_pImageBufMain;
		m_pImageBufMain = NULL;
	}		
}


BEGIN_MESSAGE_MAP(CImageView, CStatic)
	//{{AFX_MSG_MAP(CImageView)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_RBUTTONUP()
	//}}AFX_MSG_MAP
	ON_WM_PAINT()
	ON_MESSAGE(WM_USER_DRAW_IMGVIEW, OnDrawImgView)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImageView message handlers
int CImageView::Create(CWnd* pwnd,int wx,int wy)
{
	CStatic::DestroyWindow();
	m_WinSizeX = wx;
	m_WinSizeY = wy;

	m_dRatio = wx/CCD_W*1.0;

	CRect rc;
	int x=0;
	int y=0;
	rc.SetRect(x,y,x+m_WinSizeX,y+m_WinSizeY);
	int i;
	for(i=0;i<256;i++)
	{
		BmpInfo.quad[i].rgbRed = BYTE(i);
		BmpInfo.quad[i].rgbBlue = BYTE(i);
		BmpInfo.quad[i].rgbGreen = BYTE(i);
		BmpInfo.quad[i].rgbReserved = BYTE(0);
	}

	BmpInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	BmpInfo.bmiHeader.biWidth = CCD_W;
	BmpInfo.bmiHeader.biHeight = -CCD_H;;//图像反向
	BmpInfo.bmiHeader.biPlanes = 1;
	BmpInfo.bmiHeader.biBitCount = 8;
	BmpInfo.bmiHeader.biCompression  = 0;
	BmpInfo.bmiHeader.biSizeImage= 0;
	BmpInfo.bmiHeader.biXPelsPerMeter= 0;
	BmpInfo.bmiHeader.biYPelsPerMeter= 0;
	BmpInfo.bmiHeader.biClrUsed= 0;
	BmpInfo.bmiHeader.biClrImportant = 0;

	CStatic::Create(_T(""),WS_CHILD|WS_VISIBLE|SS_NOTIFY,rc,pwnd,0);

	SetTimer(1001,50,0);

	return(1);
}


int CImageView::DrawView()
{		
	pdc=GetDC();	
	memdc.CreateCompatibleDC(pdc);
	membmp.CreateCompatibleBitmap(pdc,m_WinSizeX,m_WinSizeY);
	CBitmap * oldbmp = memdc.SelectObject(&membmp);

	::SetStretchBltMode(memdc.m_hDC,COLORONCOLOR);
	::SetBkMode(memdc.m_hDC,TRANSPARENT);
	memdc.SelectStockObject(NULL_BRUSH);

	CPen redPen,greenPen,bluePen,cyanPen;
	redPen.CreatePen(PS_SOLID,1,RGB(255,0,0));
	greenPen.CreatePen(PS_SOLID,1,RGB(0,255,0));
	bluePen.CreatePen(PS_SOLID,1,RGB(0,0,255));
	cyanPen.CreatePen(PS_SOLID,1,RGB(0,255,255));
	CPen* pOldPen;

	g_Ins.GetImageBufDirect(ccdid,ImageBuf);
	BmpInfo.bmiHeader.biWidth  = CCD_W;
	BmpInfo.bmiHeader.biHeight = -CCD_H;

	if (m_bInkDotMode)
	{
		for (int i=0;i<CCD_W;i++)
		{
			for (int j = 0; j < CCD_H; j++)
			{
				if (ImageBuf[j*CCD_W+i] > g_Ins.GetPara(ccdid,prid, eBLOB_THRESHOLD))
				{
					ImageBuf[j * CCD_W + i] = 255;
				}
				else
				{
					ImageBuf[j * CCD_W + i] = 0;
				}
			}
		}
	}
	::StretchDIBits(memdc.m_hDC,			
		0,0,m_WinSizeX,m_WinSizeY,
		0,0,CCD_W,CCD_H,
		ImageBuf,(PBITMAPINFO)&BmpInfo,DIB_RGB_COLORS,SRCCOPY);	

	if (m_dRatio == 1)
	{
		//红色大十字架
		{
			pOldPen = memdc.SelectObject(&redPen);
			memdc.MoveTo(0,CCD_H/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY));
			memdc.LineTo(CCD_W,CCD_H/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY));
			memdc.MoveTo(CCD_W/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX),0);
			memdc.LineTo(CCD_W/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX),CCD_H);
			memdc.SelectObject(pOldPen);
		}

		if (m_bCalMode) //标定
		{
			if (m_iNum == 1)
			{
				pOldPen = memdc.SelectObject(&greenPen);
				memdc.MoveTo(CCD_W/2-100-20,CCD_H/2-100);
				memdc.LineTo(CCD_W/2-100+20,CCD_H/2-100);
				memdc.MoveTo(CCD_W/2-100,CCD_H/2-100-20);
				memdc.LineTo(CCD_W/2-100,CCD_H/2-100+20);
				memdc.SelectObject(pOldPen);
			}
			else if (m_iNum == 2)
			{
				pOldPen = memdc.SelectObject(&greenPen);
				memdc.MoveTo(CCD_W/2+100-20,CCD_H/2+100);
				memdc.LineTo(CCD_W/2+100+20,CCD_H/2+100);
				memdc.MoveTo(CCD_W/2+100,CCD_H/2+100-20);
				memdc.LineTo(CCD_W/2+100,CCD_H/2+100+20);
				memdc.SelectObject(pOldPen);
			}
			else 
			{
				pOldPen = memdc.SelectObject(&greenPen);
				memdc.MoveTo(CCD_W/2-100-20,CCD_H/2-100);
				memdc.LineTo(CCD_W/2-100+20,CCD_H/2-100);
				memdc.MoveTo(CCD_W/2-100,CCD_H/2-100-20);
				memdc.LineTo(CCD_W/2-100,CCD_H/2-100+20);
				memdc.MoveTo(CCD_W/2+100-20,CCD_H/2+100);
				memdc.LineTo(CCD_W/2+100+20,CCD_H/2+100);
				memdc.MoveTo(CCD_W/2+100,CCD_H/2+100-20);
				memdc.LineTo(CCD_W/2+100,CCD_H/2+100+20);
				memdc.SelectObject(pOldPen);
			}
		}
		else
		{
			//小图
			{
				BmpInfo.bmiHeader.biWidth=  100;
				BmpInfo.bmiHeader.biHeight= -100;

				pOldPen = memdc.SelectObject(&cyanPen);
				memdc.Rectangle(0,0,102,102);
				memdc.Rectangle(m_Rect);
				memdc.SelectObject(pOldPen);

				g_Ins.GetTpBuf(ccdid,prid,TpBuf);
				::StretchDIBits(memdc.m_hDC,
					1,1,100,100, 
					0,0,100,100, 
					TpBuf, (PBITMAPINFO)&BmpInfo, DIB_RGB_COLORS, SRCCOPY);
			}
			//模板
			{
				ModWidth = g_Ins.GetPara(ccdid,prid,eMODWIDTH);
				ModHeight = g_Ins.GetPara(ccdid,prid,eMODHEIGHT);
				pOldPen = memdc.SelectObject(&greenPen);
				memdc.Rectangle((CCD_W-ModWidth)/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX),(CCD_H-ModHeight)/2+ g_Ins.GetPara(ccdid, prid, eCENTOFFY)
					,(CCD_W+ModWidth)/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX),(CCD_H+ModHeight)/2+ g_Ins.GetPara(ccdid, prid, eCENTOFFY));
				memdc.SelectObject(pOldPen);
			}
			//ROI
			{
			
				RoiWidth = g_Ins.GetPara(ccdid,prid,eROIWIDTH);
				RoiHeight = g_Ins.GetPara(ccdid,prid,eROIHEIGHT);
				pOldPen = memdc.SelectObject(&bluePen);
				memdc.Rectangle((CCD_W-RoiWidth)/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX)
					,(CCD_H-RoiHeight)/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY)
					,(CCD_W+RoiWidth)/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX)
					,(CCD_H+RoiHeight)/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY));
				memdc.SelectObject(pOldPen);
			}
			//模型位置
			if (m_bContShow)
			{
				pOldPen = memdc.SelectObject(&greenPen);
				
				g_Ins.GetResult(ccdid,prid,&tpnum,score,tpx,tpy,angle,&time);
				if (tpnum >= 1)
				{
					for (int i= 0;i<tpnum;i++)
					{
						//memdc.MoveTo(CCD_W/2+nTpx-10,CCD_H/2+tpy[i]);
						//memdc.LineTo(CCD_W/2+nTpx+10,CCD_H/2+tpy[i]);
						//memdc.MoveTo(CCD_W/2+nTpx,CCD_H/2+tpy[i]-10);
						//memdc.LineTo(CCD_W/2+nTpx,CCD_H/2+tpy[i]+10);
						int nTpx = int(tpx[i]);
						int nTpy = int(tpy[i]);
						memdc.MoveTo(nTpx -10, nTpy);
						memdc.LineTo(nTpx+10, nTpy);
						memdc.MoveTo(nTpx, nTpy -10);
						memdc.LineTo(nTpx, nTpy +10);
						
					}
				}
				memdc.SelectObject(pOldPen);
			}
		}
	}

	if (1)
	{
		double size = 0.32;
		short cxInch = memdc.GetDeviceCaps(LOGPIXELSX);
		short cyInch = memdc.GetDeviceCaps(LOGPIXELSY);
		CFont font;
		font.CreateStockObject(ANSI_VAR_FONT);
		LOGFONT lf;
		font.GetLogFont(&lf);
		font.DeleteObject();
		lf.lfWidth = (LONG)((float)lf.lfWidth * size * ((float)cxInch) / 20);
		lf.lfHeight = (LONG)((float)lf.lfHeight * size * ((float)cyInch) / 12);
		strcpy(lf.lfFaceName, "Times New Roman");

		int textcolor = RGB(0, 255, 255);
		int bkcolor = RGB(0, 0, 0);


		memdc.SetTextColor(textcolor);
		memdc.SetBkColor(bkcolor);
		memdc.SetBkMode(TRANSPARENT);
		font.CreateFontIndirect(&lf);

		CFont* oldFont = (CFont*)memdc.SelectObject(&font);
		//CSize dsize = memdc.GetTextExtent(str); 


		memdc.TextOut(CCD_W - 140, CCD_H - 30, g_sCCDNames[ccdid]);
		memdc.SelectObject(oldFont);
		font.DeleteObject();
	}


	pdc->BitBlt(0,0,m_WinSizeX,m_WinSizeY,&memdc,0,0,SRCCOPY);
	
	CWnd* hwnd = FindWindow(NULL, "SMC");
	if (hwnd != NULL)
	{
		membmp.GetBitmapBits(640 * 480 * 4, m_pImageBufMain);
		if (m_iMachineNum == 1)
		{
			DataSwapCCD(ccdid + 1, 1, m_pImageBufMain);
		}
		else
		{
			DataSwapCCD(ccdid + 3, 1, m_pImageBufMain);
		}				
	}

	membmp.DeleteObject();
	memdc.DeleteDC();
	ReleaseDC(pdc);

	return 1;
}


void CImageView::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if (nIDEvent = 1001)
	{
		//DrawView();			
	}
	CStatic::OnTimer(nIDEvent);
}

void CImageView::OnDestroy()
{
	CStatic::OnDestroy();
	KillTimer(1001);
	// TODO: Add your message handler code here
}

int CImageView::SetID( eCCDName ccd,ePRName pr )
{
	ccdid = ccd;
	prid  = pr;
	return 0;
}

void CImageView::SetCalMode( BOOL bCalMode )
{
	m_bCalMode = bCalMode;
}

void CImageView::SetCalNum( int iNum )
{
	m_iNum = iNum;
}

void CImageView::GetID( eCCDName &ccd,ePRName &pr )
{
	ccd = ccdid;
	pr  = prid;
}

void CImageView::SetCircle( double cenR,double cenX,double cenY )
{
	m_CenR = cenR;
	m_CenX = cenX;
	m_CenY = cenY;
}

void CImageView::SetRect(CRect rt)
{
	m_Rect = rt;
}

int CImageView::CheckLimit(int x,int y)
{
	double cx = m_CenX;
	double cy = m_CenY;
	double  r = m_CenR;

	double dx = x-cx;
	double dy = y-cy;
	double dr = sqrt(dx*dx+dy*dy);
	if (dr < r)
	{
		return 1;
	}
	return 0;
}


void CImageView::OnRButtonUp(UINT nFlags, CPoint point)
{
	if (m_bIsRuning)
	{
		return;
	}
	if (pMtrX && pMtrY && pMtrX->IsHomeOk() && pMtrY->IsHomeOk())
	{
		int dx = point.x - (CCD_W/2 + g_Ins.GetPara(ccdid,prid,eCENTOFFX));
		int dy = point.y - (CCD_H/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY));

		double ratex = g_Ins.GetParaF(ccdid, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(ccdid, eCAL_RESULT_RY);

		double rateXDir = g_Ins.GetParaF(ccdid, eCAL_RX_DIR) > 0 ? 1.0:-1.0;
		double rateYDir = g_Ins.GetParaF(ccdid, eCAL_RY_DIR) > 0 ? 1.0:-1.0;

		if (ratex < 0.000001 || ratey < 0.000001)
		{
			return;
		}

		double xx = dx*ratex*rateXDir;
		double yy = dy*ratey*rateYDir;	

		int offx = pMtrX->MmToPulse(xx);
		int offy = pMtrY->MmToPulse(yy);

		int posx = pMtrX->GetPos() + offx;
		int posy = pMtrY->GetPos() + offy;

		if (ccdid == eCCD_WF1 || ccdid == eCCD_WF2)
		{
			if (CheckLimit(posx,posy) == 0)
				return ;
		}
		pMtrX->MoveAbs(int(posx+xx));
		pMtrY->MoveAbs(int(posy+yy));
		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
}

void CImageView::SetContShow(BOOL bShow)
{ 
	m_bContShow = bShow; 
	if (m_bContShow)
	{
		SetTimer(1001, 50, 0);
	}
	else
	{
		KillTimer(1001);
	}
}

void CImageView::SetMachineNum(int num)
{
	if (num != 1 && num != 2)
	{
		return;
	}
	m_iMachineNum = num;
}


void CImageView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 在此处添加消息处理程序代码
					   // 不为绘图消息调用 CStatic::OnPaint()

	DrawView();
}

LRESULT CImageView::OnDrawImgView(WPARAM wParam,LPARAM lParam)
{
	DrawView();
	return TRUE;
}
