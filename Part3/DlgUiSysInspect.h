#pragma once

#include "kernel/CInspectData.h"
// DlgUiSysInspect 对话框
class DlgUiSysInspect : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysInspect)

public:
	DlgUiSysInspect(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUiSysInspect();

	// 对话框数据
	enum { IDD = IDD_SYS_INSPECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	LRESULT OnEndEdit( WPARAM wp,LPARAM lp );
public:
	void SetCurNum(int num);
	CBaseMotor* pMtrX;
	CBaseMotor* pMtrY;

	COutPWM *pwm_InspectLight;

	CInspectData* pData;
	
public:
	int GetPos_X();
	int GetPos_Y();

	int WaitStop_X();
	int WaitStop_Y();

	int MoveAbs_X(int x);
	int MoveAbs_Y(int y);

	int PWM_Light_Out(int val);
	int PWM_Light_Get();

	int Get_CcdDelayFromUI();



public:
	CButtonEx m_btnAddPos;
	CButtonEx m_btnPrepPos;
	CButtonEx m_btnNextPos;
	CButtonEx m_btnChangepos;
	CButtonEx m_btnDelPos;
	CMyColorSmartEdit m_editTotalPos;
	CMyColorSmartEdit m_editCurPos;

	CMyColorSmartEdit mEdit_LIGHT;
	CMyColorSmartEdit mEdit_CCD_DELAY;


	CAutoRepeatButton m_Btn_LightInc;
	CAutoRepeatButton m_Btn_LightDec;

	CButtonEx m_BtnINSPECT_SINGLE;

private:
	int m_iTestNum; //检测序号1,2,34
	int m_iCurPos;
	int m_iTotalPos;
	void EnableALlBtn(BOOL bEnable);
	void RefreshEdit();

	void TabMove();
	void LocInspect();
	void NetInspect();

public:
	afx_msg void OnBnClickedBtnAddPos();
	afx_msg void OnBnClickedBtnDelPos();
	afx_msg void OnBnClickedBtnPrepPos();
	afx_msg void OnBnClickedBtnNextPos();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnChangePos();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBnClickedBtnInspectTest();
	afx_msg void OnBnClickedBtnInspectSingle();
	afx_msg void OnBnClickedCheckEnable();
	afx_msg void OnBnClickedCheckSampling();
	afx_msg void OnBnClickedBtnLightInc();
	afx_msg void OnBnClickedBtnLightDec();

public:
	void Update_UI();
};
