#pragma once

// 绘制窗口模式
typedef enum
{
	PW_DEFAULT,
	PW_UP,
	PW_UP_S,
	PW_DOWN,
	PW_DOWN_S,
	PW_LEFT,
	PW_LEFT_S,
	PW_RIGHT,
	PW_RIGHT_S,
	PW_IN,
	PW_IN_S,
	PW_OUT,
	PW_OUT_S,
	PW_OPEN_DOOR,
	PW_CLOSE_DOOR,
	PW_END
}PAINT_WND_MODE;

typedef struct tagMYBITMAPINFO
{ 
	BITMAPINFOHEADER bmiHeader; 
	DWORD dwMaskArray[3];
} BITMAP_INFO; 

//MoveToEx(m_hMemDC, 100, 100, NULL);
//LineTo(m_hMemDC, 200, 100);     //画线
//FillRect(m_hMemDC, &rect, GetSysColorBrush(DKGRAY_BRUSH));

#ifdef _USRDLL
#define DLLMem_PORT __declspec(dllexport)
#else
#ifdef USRDLLSRC  // 使用源文件
#define DLLMem_PORT 
#else
#define DLLMem_PORT __declspec(dllimport)
#endif
#endif


class DLLMem_PORT CMyMemDC
{
public:
	CMyMemDC(HWND hWnd, int nWidth, int nHeight);
	CMyMemDC(void);
	~CMyMemDC(void);
	operator HDC() const;

	void Create(HWND hWnd,UINT uiWidth,UINT uiHeight);
	void DrawWnd(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc=NULL, PAINT_WND_MODE ePaint=PW_DEFAULT);
	void DrawWndDC(HDC hDC, CRect *pRtDest, CRect *pRtSrc=NULL, PAINT_WND_MODE ePaint=PW_DEFAULT);
	void DrawDC(HDC hDestDC, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc=NULL);
	void Destroy();
	BOOL IsVaild();

	UINT Height() {return m_uiHeight;}
	UINT Width() {return m_uiWidth;}

private:
	void PWDefault(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWCloseDoor(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWOpenDoor(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWLeft(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWLeftS(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWRight(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWRightS(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWUp(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWDown(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWOut(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWOutS(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWIn(HDC hDC, CRect *pRtDest, CRect *pRtSrc);
	void PWInS(HDC hDC, CRect *pRtDest, CRect *pRtSrc);

	void PWDefault(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWCloseDoor(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWOpenDoor(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWLeft(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWLeftS(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWRight(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWRightS(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWUp(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWDown(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWOut(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWOutS(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWIn(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	void PWInS(HWND hWnd, HDC hMemDC, CRect *pRtDest, CRect *pRtSrc);
	HBITMAP CreateDIB565(int nWidth, int nHeight, void** ppDib);
	BOOL SelectObjectRgn(HDC hDC, const RECT& rcRgn);

	

private:
	HDC m_hDC;
	UINT m_uiWidth;
	UINT m_uiHeight;
	HBITMAP m_hBmp;
	HGDIOBJ m_hOldBmp;
public:
	BYTE*   m_pDib;	
};
