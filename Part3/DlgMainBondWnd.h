#if !defined(AFX_DLGMAINBONDWND_H__5FD15092_79A2_463F_AAC9_21E8B7BA8DD6__INCLUDED_)
#define AFX_DLGMAINBONDWND_H__5FD15092_79A2_463F_AAC9_21E8B7BA8DD6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainBondWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgMainBondWnd dialog

#include "DlgMainUiBond.h"
#include "DlgMainUiSys.h"
#include "DlgMainUiPrg.h"
#include "DlgMainUIPara.h"
#include "DlgMainUiDiag.h"
#include "DlgMainUiLog.h"
#include "DlgMsgBox.h"
#include "MyColorBtn.h"
#include "DlgUiJogMvTo.h"
#include "DlgSysTime.h"
#include "UPngButton.h"
#include "DlgMainUiSys.h"
#include "ImageView.h"
#include "DlgMainUiOven.h"
#include "DlgMainUiDebug.h"


#define MAX_JOG 9

class DlgMainBondWnd : public CDialogBaseEx
{
// Construction
public:
	DlgMainBondWnd(CWnd* pParent = NULL);   // standard constructor
	~DlgMainBondWnd();

	void AllMtrHome();

// Dialog Data
	//{{AFX_DATA(DlgMainBondWnd)
	enum { IDD = IDD_MAIN_UI_DLG };
	CButtonEx	
		m_BtnSysSet			// 系统
		, m_BtnPrgSet		// 编程
		, m_BtnParaSet		// 延时
		, m_BtnDiag			// 诊断
		, m_BtnAutobond		// 主界面
		, m_BtnDebug;

	CButtonEx	
		m_BtnAllHome
		, m_BtnCamera
		, m_BtnJogMvPrep
		, m_BtnJogMvNext
		, m_Btn_USR_MANAGE
		, m_BtnOpenApp2
		, m_BtnOpenApp3;

	CButtonEx m_btnMinimize, m_btnClose;
	CStatic m_StaSysTime;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainBondWnd)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(DlgMainBondWnd)
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnBtnSysset();
	afx_msg void OnBtnPrgSet();
	afx_msg void OnBtnParaSet();
	afx_msg void OnBtnDiag();
	afx_msg void OnBtnAutoBond();
	afx_msg void OnBtnCamera();
	afx_msg void OnBnDebug();
	//}}AFX_MSG
	LRESULT OnUserSendX2Move(WPARAM wParam,LPARAM lParam);
	LRESULT OnUserSwitchProg(WPARAM wParam,LPARAM lParam);
	LRESULT OnMainPageUpDown(WPARAM wParam,LPARAM lParam);
	LRESULT OnMainSwitchCam(WPARAM wParam,LPARAM);
	
	LRESULT OnCCDDispWhCam(WPARAM wParam,LPARAM);
	LRESULT OnCCDDispWfCam(WPARAM wParam,LPARAM);
	
	DECLARE_MESSAGE_MAP()
public:

	void UpdateCCdImage(int ch);
	HICON m_hIcon;
	CImageView* m_pImageView;
	CRect rt1,rt2,rt3,rt4,rt5,rt6;
	void OnFullShow();
	BOOL            m_bFullScreen;     // 全屏标志  
	CRect           m_FullScreenRect;  // 整个屏幕尺寸  
	WINDOWPLACEMENT m_OldWndPlacement; // 全屏时对话框的位置属性  
	WINDOWPLACEMENT m_NewWndPlacement; // 全屏后对话框的位置属性 

public:
	DlgMainUiBond	*d_DlgMainUiBond;
	DlgMainUiSys	*d_DlgMainUiSys;
	DlgMainUiPrg	*d_DlgMainUiPrg;	
	DlgMainUIPara	*d_DlgMainUIPara;
	DlgMainUiDiag	*d_DlgMainUiDiag;
	//DlgMainUiLog  *d_DlgMainUiLog;
	//DlgSysTime	*d_DlgSysTime;
	DlgMainUiOven	*d_DlgMainUiOven;
	DlgMainUiDebug	*d_DlgMainUiDebug;
	DlgUiJogMvTo *d_DlgUiJogMvTo[9];
	BOOL bDlgUiJoMvToCreated;
	int m_CurTab;
	int m_CurPage;
	int SwitchMtrTab(int mtrTab);
	int SwitchWnd(int id);
	afx_msg void OnBnClickedBtnMinimize();
	afx_msg void OnBnClickedBtnClose();
	afx_msg void OnBnClickedBtnAllHome();

	CBaseMotor *m_pMtr;
	int	m_nSpeedLevel;
	CProgData *m_pProgData;
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);


 private:  
	 CFont m_Font, m_FontPC, m_FontTime;
	 int m_nImgGroup;
	 int m_iMainPageID;
	 void UpdateSystemTime();
	 void UpdateVersionInfo();
	 CString GetCompileDateTime();
	 void SetPcControlFontAndPosition();
	 void PCTXT();
public:
	void ChangeImageView(int nImgGroup);// nImgGroup,0表示固晶组图像
	void EnableALlBtn(BOOL bEnable);
	afx_msg void OnBnClickedJogMvPrep();
	afx_msg void OnBnClickedJogMvNext();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);


public:
	afx_msg void OnBnClickedBtnUsrManage();

public:
	int SendClawToPro2();
	afx_msg void OnBnClickedBtnOpenApp2();
	afx_msg void OnBnClickedBtnOpenApp3();
	afx_msg void OnBnClickedChkAutoBond();
	afx_msg void OnBnClickedChkSysset();
	afx_msg void OnBnClickedChkPrgSet();
	afx_msg void OnBnClickedChkParaSet();
	afx_msg void OnBnClickedChkDiag();
};


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINBONDWND_H__5FD15092_79A2_463F_AAC9_21E8B7BA8DD6__INCLUDED_)
