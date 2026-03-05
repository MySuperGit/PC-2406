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
#include "DlgMsgBox.h"
#include "MyColorBtn.h"
#include "DlgUiJogMvTo.h"
#include "UPngButton.h"
#include "DlgMainUiSys.h"
#include "ImageView.h"
#include "DlgMainUiDebug.h"
//#include "DlgMainUiStatusBar.h"


#define MAX_JOG 9

class DlgMainBondWnd : public CDialogBaseEx
{
public:
	DlgMainBondWnd(CWnd* pParent = NULL);
	~DlgMainBondWnd();
	enum { IDD = IDD_MAIN_UI_DLG };

	CImageView* m_pImageView;
	void AllMtrHome();
	int SwitchWnd(int id);
	int SwitchMtrTab(int mtrTab);
	void EnableALlBtn(BOOL bEnable);
	afx_msg void OnBnClickedBtnAllHome();


public:
	CBaseMotor* m_pMtr;
	int	m_nSpeedLevel;
	CProgData* m_pProgData;
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

private:
	CString GetCompileDateTime();
	void SetPcControlFontAndPosition();
	void UpdateSystemTime();
	void PCTXT();
	CFont m_Font, m_FontTime, m_FontPC;
	int m_nImgGroup, m_iMainPageID;
	DlgUiJogMvTo* d_DlgUiJogMvTo[9];
	BOOL bDlgUiJoMvToCreated;
	int m_CurTab, m_CurPage;
	HICON m_hIcon;
	BOOL            m_bFullScreen;		// 全屏标志  
	CRect           m_FullScreenRect;	// 整个屏幕尺寸  
	DlgMainUiBond*	d_DlgMainUiBond;	// 主界面
	DlgMainUiDebug* d_DlgMainUiDebug;	// 调试
	DlgMainUiSys*	d_DlgMainUiSys;		// 参数
	DlgMainUiPrg*	d_DlgMainUiPrg;		// 编程
	DlgMainUIPara*	d_DlgMainUIPara;	// 延时
	DlgMainUiDiag*	d_DlgMainUiDiag;	// 诊断
	//DlgMainUiStatusBar* d_DlgMainUiStatusBar;// 状态栏

	CButtonEx	m_btnMinimize, m_btnClose;
	CButtonEx	m_BtnSysSet, m_BtnPrgSet,
		m_BtnParaSet, m_BtnDiag,
		m_BtnAutobond, m_BtnCamera,
		m_BtnAllHome, m_BtnJogMvPrep,
		m_BtnJogMvNext, m_Btn_USR_MANAGE,
		m_BtnOpenApp2, m_BtnOpenApp3,
		m_BtnDebug;

protected:
	void OnFullShow();
	//void CreateBottomInfoArea();
	void UpdateCCdImage(int ch);
	afx_msg void OnBnClickedBtnMinimize();
	afx_msg void OnBnClickedBtnClose();
	void ChangeImageView(int nImgGroup);// nImgGroup,0表示固晶组图像
	afx_msg void OnBnClickedJogMvPrep();
	afx_msg void OnBnClickedJogMvNext();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedBtnUsrManage();
	int SendClawToPro2();
	afx_msg void OnBnClickedBtnOpenApp2();
	afx_msg void OnBnClickedBtnOpenApp3();
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio3();
	afx_msg void OnBnClickedRadio4();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnBtnSysset();
	afx_msg void OnBtnPrgSet();
	afx_msg void OnBtnParaSet();
	afx_msg void OnBtnDiag();
	afx_msg void OnBtnAutoBond();
	afx_msg void OnBtnCamera();
	afx_msg void OnBnDebug();
	LRESULT OnUserSendX2Move(WPARAM wParam, LPARAM lParam);
	LRESULT OnUserSwitchProg(WPARAM wParam, LPARAM lParam);
	LRESULT OnMainPageUpDown(WPARAM wParam, LPARAM lParam);
	LRESULT OnMainSwitchCam(WPARAM wParam, LPARAM);
	LRESULT OnCCDDispWhCam(WPARAM wParam, LPARAM);
	LRESULT OnCCDDispWfCam(WPARAM wParam, LPARAM);
    //afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor); // PC logo 
	DECLARE_MESSAGE_MAP()
};


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINBONDWND_H__5FD15092_79A2_463F_AAC9_21E8B7BA8DD6__INCLUDED_)
