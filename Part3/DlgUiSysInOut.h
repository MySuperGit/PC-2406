#pragma once


// DlgUiSysInOut 对话框

class DlgUiSysInOut : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysInOut)

public:
	DlgUiSysInOut(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUiSysInOut();

// 对话框数据
	enum { IDD = IDD_UIDLG_SYS_SEND };
	CMyColorSmartEdit	m_EditZToTop;
	CMyColorSmartEdit	m_EditTopLayer;
	CMyColorSmartEdit	m_EditBottomLayer;
	CMyColorSmartEdit	m_EditLayerNum;
	CMyColorSmartEdit	m_EditLayerDist;
	CMyColorSmartEdit	m_EditCurLayer;
	CMyColorSmartEdit	m_EditSendInInX;
	CMyColorSmartEdit	m_EditSendInOutX;

	CMyColorSmartEdit	m_EditSendInX1;
	CMyColorSmartEdit	m_EditSendInX1Out;
	CMyColorSmartEdit	m_EditSendInX2;
	CMyColorSmartEdit	m_EditSendInX2Out;
	CMyColorSmartEdit	m_EditSendInX3;
	CMyColorSmartEdit	m_EditSendInX3Out;
	CMyColorSmartEdit	m_EditSendInX4;
	CMyColorSmartEdit	m_EditSendInX4Out;

	CMyColorSmartEdit	m_EditSendOutXPick;
	CMyColorSmartEdit	m_EditSendOutX;
	CMyColorSmartEdit	m_EditSendOutY;
	CMyColorSmartEdit	m_EditSendOutZ;

	CButtonEx   m_BtnMvZToTop;
	CButtonEx	m_BtnMvTopLayer;
	CButtonEx	m_BtnMvBottomLayer;
	CButtonEx	m_BtnLayerNum;
	CButtonEx	m_BtnPrepLayer;
	CButtonEx	m_BtnNextLayer;
	CButtonEx	m_BtnMvSendInInX;
	CButtonEx	m_BtnMvSendInOutX;

	CButtonEx	m_BtnMvSendInX1;
	CButtonEx	m_BtnMvSendInX1Out;
	CButtonEx	m_BtnMvSendInX2;
	CButtonEx	m_BtnMvSendInX2Out;
	CButtonEx	m_BtnMvSendInX3;
	CButtonEx	m_BtnMvSendInX3Out;
	CButtonEx	m_BtnMvSendInX4;
	CButtonEx	m_BtnMvSendInX4Out;

	CButtonEx	m_BtnSendOutXPickmv;
	CButtonEx	m_BtnSendOutXmv;
	CButtonEx	m_BtnSenOutYMv;
	CButtonEx	m_BtnSendOutZMv;


	CButtonEx	m_BtnX1ToZero;
	CButtonEx	m_BtnX2ToZero;
	CButtonEx	m_BtnX3ToZero;
	CButtonEx	m_BtnX4ToZero;
	CButtonEx	m_BtnZToZero;
	CButtonEx	m_BtnXToZero;
	CButtonEx	m_BtnOutXToZero;
	CButtonEx	m_BtnOutYToZero;
	CButtonEx	m_BtnOutZToZero;
	

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

	afx_msg void OnBtnClickedMvTopLayer();
	afx_msg void OnBtnClickedmvBottomLayer();
	afx_msg void OnBtnClickedLayerNum();
	afx_msg void OnBtnClickedPrepLayer();
	afx_msg void OnBtnClickedNextLayer();

	afx_msg void OnBtnClickedMvSendinX1();
	afx_msg void OnBtnClickedMvSendinX1Out();
	afx_msg void OnBtnClickedMvSendinX2();
	afx_msg void OnBtnClickedMvSendinX2Out();
	afx_msg void OnBtnClickedMvSendinX3();
	afx_msg void OnBtnClickedMvSendinX3Out();
	afx_msg void OnBtnClickedMvSendinX4();
	afx_msg void OnBtnClickedMvSendinX4Out();

	afx_msg void OnBtnClickedSendOutXPickMv();
	afx_msg void OnBtnClickedSendOutXMv();
	afx_msg void OnBtnClickedSendOutYMv();
	afx_msg void OnBtnClickedSendOUtZMv();

	afx_msg void OnBtnClickedX1ToZero();
	afx_msg void OnBtnClickedX2ToZero();
	afx_msg void OnBtnClickedX3ToZero();
	afx_msg void OnBtnClickedX4ToZero();
	afx_msg void OnBtnClickedZToZero();
	afx_msg void OnBtnClickedOutXToZero();
	afx_msg void OnBtnClickedOutYToZero();
	afx_msg void OnBtnClickedOutZToZero();

public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();

public:
	dllCMotorBase* m_pMtrX1;
	dllCMotorBase* m_pMtrX2;
	dllCMotorBase* m_pMtrX3;
	dllCMotorBase* m_pMtrX4;
	dllCMotorBase* m_pMtrZ;
	dllCMotorBase* m_pMtrX;
	dllCMotorBase* m_pMtrOutX;
	dllCMotorBase* m_pMtrOutY;
	dllCMotorBase* m_pMtrOutZ;

public:
	int m_nVal_ToTopZ,
		m_nVal_TOP_LAYER,
		m_nVal_BOTTOM_LAYER,
		m_nVal_LAYER_NUM, 
		m_nVal_LAYER_DIST, 
		m_nVal_CUR_LAYER,
		m_nVal_SendInInX,
		m_nVal_SendInOutX,

		m_nVal_SendInX1,
		m_nVal_SendInX1Out,
		m_nVal_SendInX2,
		m_nVal_SendInX2Out,
		m_nVal_SendInX3,
		m_nVal_SendInX3Out,
		m_nVal_SendInX4,
		m_nVal_SendInX4Out,

		m_nVal_SendOutXPick,
		m_nVal_SendOutX,
		m_nVal_SendOutY,
		m_nVal_SendOutZ;
	afx_msg void OnBnClickedBtnSendinInx();
	afx_msg void OnBnClickedBtnSendinOutx();
	afx_msg void OnBnClickedBtnInxTozero();
	afx_msg void OnBnClickedBtnMvZToTop();
};
