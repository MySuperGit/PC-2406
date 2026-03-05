#pragma once

// DlgUpPrgWfR 对话框
#include "JogButton.h"

class DlgUiPrgWfR : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiPrgWfR)

	CMyColorSmartEdit m_EditCentX;
	CMyColorSmartEdit m_EditCentY;
	CMyColorSmartEdit m_EditPulsePerDeg;

	CMyColorSmartEdit m_EditWfJlRPos;

	CMyColorSmartEdit m_EditAngleStep;

	CMyColorSmartEdit m_EditPulsePerCircle;

	CMyColorSmartEdit m_EditWfAngleAlarm;
	CMyColorSmartEdit m_EditWfAngleMin;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx* m_pAllBtn;

	CJogButton pMtrContRotateP;
	CJogButton pMtrContRotateN;

	int m_PtAX;
	int m_PtAY;
	int m_PtBX;
	int m_PtBY;
	int m_PtCX;
	int m_PtCY;

	int m_iRStartPos;
	int m_iREndPos;


	int m_Num;
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;

	double GetCenterPos(double &xpos,double &ypos,double &angle);

	int CheckLimit(int x, int y);
public:
	void SetPageID(int nPage);
	int GetPara(enum MachID id);
	void SetPara(enum MachID id, int val);
	int m_nPageID; // 晶圆旋转id
	CBaseMotor* m_pMtrX;
	CBaseMotor* m_pMtrY;
	CBaseMotor* m_pMtrR;
	eCCDName m_eCCdid;

public:
	DlgUiPrgWfR(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgUiPrgWfR();

// 对话框数据
	enum { IDD = IDD_UIDLG_PRG_WF_R };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnSetPt1();
	afx_msg void OnBnClickedBtnMvPta();
	afx_msg void OnBnClickedBtnSetPt2();
	afx_msg void OnBnClickedBtnMvPtb();
	afx_msg void OnBnClickedBtnSetPt3();
	afx_msg void OnBnClickedBtnMvPtc();
	afx_msg void OnBnClickedBtnRangeCal();
	afx_msg void OnBnClickedBtnToCenter();
	afx_msg void OnBnClickedBtnSetCalStart();
	afx_msg void OnBnClickedBtnSetCalEnd();
	afx_msg void OnBnClickedBtnAngleCal();
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	void Update_UI();
	afx_msg void OnBnClickedGetWfJlRPos();
	afx_msg void OnBnClickedMvWfJlRPos();

	afx_msg void OnBnClickedBtnSetRotateCent();

	afx_msg void OnBnClickedBtnAngleRotateP();
	afx_msg void OnBnClickedBtnAngleRotateN();
	afx_msg void OnBnClickedBtnContRotateP();
	afx_msg void OnBnClickedBtnContRotateN();
	afx_msg void OnBnClickedBtnCalAngleRotate();
	afx_msg void OnBnClickedMvSetCalStart();
	afx_msg void OnBnClickedMvSetCalEnd();
	afx_msg void OnBnClickedBtnModSet();
	afx_msg void OnBnClickedBtnModFind();
};
