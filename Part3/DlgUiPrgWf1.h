#if !defined(AFX_DLGUIPRGWF1_H__93101A1A_96AA_481F_AC8C_C4D64E1B361F__INCLUDED_)
#define AFX_DLGUIPRGWF1_H__93101A1A_96AA_481F_AC8C_C4D64E1B361F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiPrgWf1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiPrgWf1 dialog

#include "Algthms.h"
#include "PointF.h"


class DlgUiPrgWf1 : public CDialogBasEx
{
// Construction
public:
	DlgUiPrgWf1(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiPrgWf1)
	enum { IDD = IDD_UIDLG_PRG_WF1 };

	CButtonEx	m_BtnCalPt;
	CButtonEx	m_BtnSetLeftTop;
	CButtonEx	m_BtnSetRightTop;
	CButtonEx	m_BtnSetLeftBottom;
	CButtonEx	m_BtnMvLeftTop;
	CButtonEx	m_BtnMvRightTop;
	CButtonEx	m_BtnMvLeftBottom;
	CButtonEx	m_BtnDelPos;
	CButtonEx	m_BtnAddGrp;
	CButtonEx	m_BtnDelGrp;
	CButtonEx	m_BtnChangeGrp;
	CButtonEx	m_BtnPrepPt;
	CButtonEx	m_BtnNextPt;
	CButtonEx	m_BtnPrepGrp;
	CButtonEx	m_BtnNextGrp;

	CButton	m_BtnChk_DirY;
	CButton	m_BtnChk_DirX;
	CButtonEx	m_BtnSetDie3;
	CButtonEx	m_BtnSetDie2;
	CButtonEx	m_BtnSetDie1;
	CButtonEx	m_BtnModelSrch;
	CButtonEx	m_BtnModelAdj;
	CButtonEx	m_BtnModelSet;
	CMyColorSmartEdit   m_Edit_WfSrchMode;
	CMyColorSmartEdit   m_Edit_WF_GRAB_DELAY;
	CMyColorSmartEdit m_EditMissDieNum;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiPrgWf1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiPrgWf1)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBtnModelSet();
	afx_msg void OnBtnModelSrch();
	afx_msg void OnBtnModelAdj();
	afx_msg void OnBtnSetDie1();
	afx_msg void OnBtnSetDie2();
	afx_msg void OnBtnSetDie3();
	afx_msg void OnBtnResetRange();
	afx_msg void OnBtnMvDie1();
	afx_msg void OnBtnMvDie2();
	afx_msg void OnBtnMvDie3();
	afx_msg void OnBtnSetPt1();
	afx_msg void OnBtnSetPt2();
	afx_msg void OnBtnSetPt3();
	afx_msg void OnBtnMvPt1();
	afx_msg void OnBtnMvPt2();
	afx_msg void OnBtnMvPt3();
	afx_msg void OnBtnRangeCal();
	afx_msg void OnBtnCalDist();
	afx_msg void OnBtnToCenter();
	afx_msg void OnBtnRestStart();
	afx_msg void OnBtnWfTest();
	afx_msg void OnChkXDir();
	afx_msg void OnChkYDir();
	afx_msg void OnBtnWfStop();
	afx_msg void OnBtnExpInc();
	afx_msg void OnBtnExpDec();
	afx_msg void OnBtnGainInc();
	afx_msg void OnBtnGainDec();
	afx_msg void OnBtnMvPta();
	afx_msg void OnBtnMvPtb();
	afx_msg void OnBtnMvPtc();
	afx_msg void OnBtnWfCamCal();
	afx_msg void OnBtnPkTRot();
	afx_msg void OnBtnPkTReset();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()



public:
	void SetPageID(int nPage);
	int m_nPageID; // 晶圆编程id
	CBaseMotor *m_pMtrX;
	CBaseMotor *m_pMtrY;
	CBaseMotor *m_pMtrZ;
	CProgData* m_pProgData;
	eCCDName m_eCCdid;

public:
	int m_nScore;
	int m_nAngle;
	int nWfSrch_Mode;
public:
	CpointF m_fDiePos1;
	CpointF m_fDiePos2;
	CpointF m_fDiePos3;
	int	m_nDieValid1;
	int	m_nDieValid2;
	int	m_nDieValid3;

	double m_fStreetX;
	double m_fStreetY;
	double x,y;

public:
	CpointF m_fWFPos1;
	CpointF m_fWFPos2;
	CpointF m_fWFPos3;
	int	m_nWfPosValid1;
	int	m_nWfPosValid2;
	int	m_nWfPosValid3;

	double m_fRadius;
	CpointF m_fWfCenXY;

public:
	int GetMtrPos(double &x,double &y);
	int MoveToPos(double x,double y);

public:
	CButtonEx m_Btn_REST_START,
	m_Btn_SET_DIE1,
	m_Btn_SET_DIE2,
	m_Btn_CAL_DIST,
	m_Btn_SET_DIE3,
	m_Btn_RESET_RANGE,
	m_Btn_SET_PT1,
	m_Btn_SET_PT2,
	m_Btn_SET_PT3,
	m_Btn_RANGE_CAL,
	m_Btn_TO_CENTER,
	m_Btn_WF_STOP,
	m_Btn_WF_TEST,
	m_BtnWF_CAM_CAL;

	CButtonEx m_BtnMV_PTA;
	CButtonEx m_BtnMV_PTB;
	CButtonEx m_BtnMV_PTC;
	CButtonEx m_BtnMV_DIE3;
	CButtonEx m_BtnMV_DIE2;
	CButtonEx m_BtnMV_DIE1;

	int m_Num;
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;

	double GetCenterPos(double& posx,double& posy);

public:
	CMyColorSmartEdit m_EditRow;
	CMyColorSmartEdit m_EditCol;
	CMyColorSmartEdit m_EditTTGrp;
	CMyColorSmartEdit m_EditTTPt;
	CMyColorSmartEdit m_EditCurGrp;
	CMyColorSmartEdit m_EditCurPt;
	int d_x1;
	int d_y1;
	int d_flag1;//参数设置的是否有效
	int d_x2;
	int d_y2;
	int d_flag2;
	int d_x3;
	int d_y3;
	int d_flag3;
	int m_iCurGrp;
	int m_iCurPt;
	int GetPos_X();
	int GetPos_Y();

	void MoveToPos();
public:
	int m_curCh;
	char m_chtmpStr[MAX_PATH];
public:
	//DlgUIJogMv d_DlgUIJogMv;
	afx_msg void OnBnClickedBtnCalDist2();

public:
	void Update_UI();
	CComboBox m_CbMode;
	afx_msg void OnCbnSelchangeCbMode();
	afx_msg void OnBnClickedBtnSetLeftTop();
	afx_msg void OnBnClickedMvSetLeftTop();
	afx_msg void OnBnClickedBtnSetRightTop();
	afx_msg void OnBnClickedMvSetRightTop();
	afx_msg void OnBnClickedBtnSetLeftBottom();
	afx_msg void OnBnClickedMvSetLeftBottom();
	afx_msg void OnBnClickedBtnCalPt();
	afx_msg void OnBnClickedBtnDelPos();
	afx_msg void OnBnClickedBtnPrepPt();
	afx_msg void OnBnClickedBtnNextPt();
	afx_msg void OnBnClickedBtnPrepGrp();
	afx_msg void OnBnClickedBtnNextGrp();
	afx_msg void OnBnClickedBtnAddGrp();
	afx_msg void OnBnClickedBtnDelGrp();
	afx_msg void OnBnClickedBtnChangeGrp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIPRGWF1_H__93101A1A_96AA_481F_AC8C_C4D64E1B361F__INCLUDED_)
