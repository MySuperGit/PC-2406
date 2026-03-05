// Takescreen.h : main header file for the TAPINGSOFTWARE application
//

#if !defined(AFX_TAKESCREEN_H__3368B0C9_F9FD_4E12_AF82_79CE343CA784__INCLUDED_)
#define AFX_TAKESCREEN_H__3368B0C9_F9FD_4E12_AF82_79CE343CA784__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

HBITMAP GetScreenBmp(CRect &rc);//截屏函数，rc为截屏区域，用屏幕坐标
bool    SaveBitmapToFile(HBITMAP hBitmap, CString  lpFileName);//保存位图函数
bool    GetScreenAndSave(HWND h,CRect rc,CString lpFileName);//相当于前两个函数的综合


#endif //AFX_TAKESCREEN_H__3368B0C9_F9FD_4E12_AF82_79CE343CA784__INCLUDED_