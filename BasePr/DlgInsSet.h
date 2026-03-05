#pragma once
#include "afxdialogex.h"
// DlgInsSet 对话框
#include "resource.h"
#include "DlgUiJogMvTo.h"
#include "hmi//ImageView.h"
#include "ButtonEx.h"
#include "MyColorSmartEdit.h"
#include "AutoRepeatButton.h"

class DlgInsSet : public CDialogBaseEx
{
	DECLARE_DYNAMIC(DlgInsSet)

	CMyColorSmartEdit m_EditLight;
	CMyColorSmartEdit m_EditExp;
	CMyColorSmartEdit m_EditGain;
	CMyColorSmartEdit m_EditScore;

	CMyColorSmartEdit m_EditModWidth;
	CMyColorSmartEdit m_EditModeHeight;
	CMyColorSmartEdit m_EditRoiWidth;
	CMyColorSmartEdit m_EditRoiHeight;

	CAutoRepeatButton m_BtnLightDec;
	CAutoRepeatButton m_BtnLightInc;
	CAutoRepeatButton m_BtnExpDec;
	CAutoRepeatButton m_BtnExpInc;
	CAutoRepeatButton m_BtnGainDec;
	CAutoRepeatButton m_BtnGainInc;
	CAutoRepeatButton m_BtnScoreDec;
	CAutoRepeatButton m_BtnScoreInc;
	CAutoRepeatButton m_BtnModWidthDec;
	CAutoRepeatButton m_BtnModWidthInc;
	CAutoRepeatButton m_BtnModHeightDec;
	CAutoRepeatButton m_BtnModHeightInc;
	CAutoRepeatButton m_BtnRoiWidthDec;
	CAutoRepeatButton m_BtnRoiWidthInc;
	CAutoRepeatButton m_BtnRoiHeightDec;
	CAutoRepeatButton m_BtnRoiHeightInc;

	CButtonEx m_BtnCreateMod;
	CButtonEx m_BtnInsMod;
	CButtonEx m_BtnCalMod;
	CButtonEx m_BtnMvToMod;

	CButtonEx m_BtnStartCal;
	CButtonEx m_BtnCalFirst;
	CButtonEx m_BtnCalSecond;
	CButtonEx m_BtnCal;
	CButtonEx m_BtnEndCal;

	CMyColorSmartEdit m_EditCal1X;
	CMyColorSmartEdit m_EditCal1Y;
	CMyColorSmartEdit m_EditCal2X;
	CMyColorSmartEdit m_EditCal2Y;
	CMyColorSmartEdit m_EditRx;
	CMyColorSmartEdit m_EditRy;
	CMyColorSmartEdit m_EditCurRx;
	CMyColorSmartEdit m_EditCurRy;
	CMyColorSmartEdit m_EditDirRx;
	CMyColorSmartEdit m_EditDirRy;

	CMyColorSmartEdit m_EditNzX;
	CMyColorSmartEdit m_EditNzY;
	CMyColorSmartEdit m_EditCamX;
	CMyColorSmartEdit m_EditCamY;
	CMyColorSmartEdit m_EditOffX;
	CMyColorSmartEdit m_EditOffY;

	CMyColorSmartEdit m_EditNzX2;
	CMyColorSmartEdit m_EditNzY2;
	CMyColorSmartEdit m_EditCamX2;
	CMyColorSmartEdit m_EditCamY2;
	CMyColorSmartEdit m_EditOffX2;
	CMyColorSmartEdit m_EditOffY2;

	CButtonEx m_BtnNzGet;
	CButtonEx m_BtnNzMv;
	CButtonEx m_BtnCamGet;
	CButtonEx m_BtnCamMv;
	CButtonEx m_BtnOffsetGet;

	CButtonEx m_BtnNzGet2;
	CButtonEx m_BtnNzMv2;
	CButtonEx m_BtnCamGet2;
	CButtonEx m_BtnCamMv2;
	CButtonEx m_BtnOffsetGet2;

	CButtonEx m_BtnEditMod;
	CButtonEx m_BtnSaveImg;

	CButtonEx m_BtnOk;

	CButtonEx m_BtnSetInkDot;
	CMyColorSmartEdit m_EditInkDotOffX;
	CMyColorSmartEdit m_EditInkDotOffY;
	CMyColorSmartEdit m_EditInkDotMinArea;
	CMyColorSmartEdit m_EditInkDotThreshold;

	CMyColorSmartEdit m_EditCentXOffset;
	CMyColorSmartEdit m_EditCentYOffset;
	CAutoRepeatButton m_BtnCentXOffsetDec;
	CAutoRepeatButton m_BtnCentXOffsetInc;
	CAutoRepeatButton m_BtnCentYOffsetDec;
	CAutoRepeatButton m_BtnCentYOffsetInc;


public:
	DlgInsSet(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgInsSet();

	CImageView m_ImageView;

// 对话框数据
	enum { IDD = IDD_DLG_INS_SET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnOk();
public:
	void SetID(eCCDName ccd,ePRName pr,CBaseMotor* x,CBaseMotor* y, CBaseMotor* z,COutPWM* pLight,double cenR=0,double cenX=0,double cenY=0);
	void SetEpMtr(CBaseMotor* x1,CBaseMotor* y1, CBaseMotor* x2, CBaseMotor* y2);
	double GetCenterPos(double& posx,double& posy);

private:
	void UpDateLan();
	void SettingsToUi();
	void UiToSettings();
	BOOL IsEpxyCal();// 是否点胶头校准 [2022-11-28 Pizhufan]
	DlgUiJogMvTo d_UiJogMvTo[8];

	CBaseMotor* pMtrX;
	CBaseMotor* pMtrY;
	CBaseMotor* pMtrZ;
	CBaseMotor* pMtrEpX1;
	CBaseMotor* pMtrEpY1;
	CBaseMotor* pMtrEpX2;
	CBaseMotor* pMtrEpY2;

	COutPWM* pPwm;


	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	int m_Num;
	double m_Time;

	double m_DirX,m_DirY;

private:
	eCCDName ccdid;
	ePRName prid;

	BOOL m_bFirstCaled;
	BOOL m_bSecondCaled;

	double m_dPosX,m_dPosY;
	double m_dRateX,m_dRateY;

	BOOL m_bFirstGet;
	BOOL m_bSecondGet;

	BOOL m_bFirstGet2;
	BOOL m_bSecondGet2;
public:
	LRESULT OnEndEdit(WPARAM wp,LPARAM lp);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBnClickedBtnLightDec();
	afx_msg void OnBnClickedBtnLightInc();
	afx_msg void OnBnClickedBtnExpDec();
	afx_msg void OnBnClickedBtnExpInc();
	afx_msg void OnBnClickedBtnGainDec();
	afx_msg void OnBnClickedBtnGainInc();
	afx_msg void OnBnClickedBtnScoreDec();
	afx_msg void OnBnClickedBtnScoreInc();
	afx_msg void OnBnClickedBtnModWidthDec();
	afx_msg void OnBnClickedBtnModWidthInc();
	afx_msg void OnBnClickedBtnModHeightDec();
	afx_msg void OnBnClickedBtnModHeightInc();
	afx_msg void OnBnClickedBtnRoiWidthDec();
	afx_msg void OnBnClickedBtnRoiWidthInc();
	afx_msg void OnBnClickedBtnRoiHeightDec();
	afx_msg void OnBnClickedBtnRoiHeightInc();
	afx_msg void OnBnClickedBtnCreateMod();
	afx_msg void OnBnClickedBrnInsMod();
	afx_msg void OnBnClickedBtnCalMod();
	afx_msg void OnBnClickedBtnStartCal();
	afx_msg void OnBnClickedBtnCalFirst();
	afx_msg void OnBnClickedBtnCalSecond();
	afx_msg void OnBnClickedBtnCal();
	afx_msg void OnBnClickedBtnEndCal();
	afx_msg void OnBnClickedBtnNozzleGet();
	afx_msg void OnBnClickedBtnNozzleMv();
	afx_msg void OnBnClickedBtnCamGet();
	afx_msg void OnBnClickedBtnCamMv();
	afx_msg void OnBnClickedBntOffsetGet();
	virtual BOOL DestroyWindow();
	afx_msg void OnBnClickedBtnNozzleGet2();
	afx_msg void OnBnClickedBtnNozzleMv2();
	afx_msg void OnBnClickedBtnCamGet2();
	afx_msg void OnBnClickedBtnCamMv2();
	afx_msg void OnBnClickedBntOffsetGet2();


	void ShowOffset(BOOL bShow);
	void ShowOffset2(BOOL bShow);
	afx_msg void OnBnClickedBtnCalMod2();
	afx_msg void OnBnClickedChkFindMode();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnEditMod();
public:
	afx_msg void OnBnClickedBtnSaveImg();
	afx_msg void OnBnClickedBtnPrepImg();
	afx_msg void OnBnClickedBtnNextImg();
	afx_msg void OnBnClickedChkEnableInkdot();
	afx_msg void OnBnClickedBtnSetInkdot();
	afx_msg void OnBnClickedChkInkdotView();

	void ShowInkDot(BOOL bShow);
	afx_msg void OnBnClickedBtnCentXOffsetDec();
	afx_msg void OnBnClickedBtnCentXOffsetInc();
	afx_msg void OnBnClickedBtnCentYOffsetDec();
	afx_msg void OnBnClickedBtnCentYOffsetInc();
	int m_iRadioCalEpSel;
	CButton *m_pRadioEph;
	CButton *m_pRadioEpxy;
	afx_msg void OnBnClickedRadioEph();
	afx_msg void OnBnClickedRadioEpxy();
};
