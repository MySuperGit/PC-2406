#pragma once


#ifdef _USRDLL
#define DLLFont_PORT __declspec(dllexport)
#else
#ifdef USRDLLSRC  // 使用源文件
#define DLLFont_PORT 
#else
#define DLLFont_PORT __declspec(dllimport)
#endif
#endif

class DLLFont_PORT CMyFont
{
public:
	CMyFont(int nSize);
	~CMyFont(void);

	static void FillRectColor(HDC hDC, CRect rt,  COLORREF clr);
	
	void ShowText(HDC hDC, LPCTSTR lpText, CRect Rect, COLORREF color, UINT nType);

	HANDLE GetFont();
	BOOL IsValid( int nSize );

	void CreatFont( int nSize );

private:
	void Destroy();

public:
	int m_FontSize;
	HANDLE m_hFont;
};
