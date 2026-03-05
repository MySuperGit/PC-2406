#pragma once

// DlgManualAlg 对话框
#include "BUTTONST\BtnST.h"

class DlgManualAlg : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgManualAlg)

public:
	DlgManualAlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgManualAlg();

public:
	CAutoRepeatButton m_Movexadd;
	CAutoRepeatButton m_Movexdec;
	CAutoRepeatButton m_Moveyadd;
	CAutoRepeatButton m_Moveydec;
	CAutoRepeatButton m_Changespd;
	//CButtonEx m_BtnOk;
	//CButtonEx m_BtnStop;

	CButtonST m_BtnOk;
	CButtonST m_BtnStop;
	CButtonST m_BtnJump;

	int	m_nSpeedLevel;
	bool ButtonDownMv;


	
	CBaseMotor *m_pmtrX;
	CBaseMotor *m_pmtrY;

	void SetMtr(CBaseMotor* pX,CBaseMotor* pY)
	{
		m_pmtrX = pX;
		m_pmtrY = pY;
	}
	void SetCCDID(eCCDName ccdid)
	{
		m_ccdid = ccdid;
	}
	eCCDName m_ccdid;
	void SetTpID(int id)
	{
		m_tpid = id;
	}
	int m_tpid;
//	int m_id;
public:
	int m_nJogMode;

public:
	int m_rlt;



// 对话框数据
	enum { IDD = IDD_DLG_MANUAL_ALG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	void PreExit();
	DlgUiJogMvTo d_DlgUiJogMvTo[2];
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedBtnChangeSpd();
	afx_msg void OnBnClickedBtnOk();
	afx_msg void OnBnClickedBtnStop();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	void OnOK()
	{

	}

	void OnCancel()
	{

	}
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnJump();
};
