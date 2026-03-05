#pragma once


// DlgUiSysSpTx 对话框

class DlgUiSysSpTx : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysSpTx)

public:
	DlgUiSysSpTx(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUiSysSpTx();

// 对话框数据
	enum { IDD = IDD_UIDLG_SYS_SPTX };
	CMyColorSmartEdit	m_EditTopLayer;
	CMyColorSmartEdit	m_EditBottomLayer;
	CMyColorSmartEdit	m_EditLayerNum;
	CMyColorSmartEdit	m_EditLayerDist;
	CMyColorSmartEdit	m_EditCurLayer;

	CMyColorSmartEdit	m_EditPickX;
	CMyColorSmartEdit	m_EditPickY;
	CMyColorSmartEdit	m_EditSendY1;
	CMyColorSmartEdit	m_EditSendY2;

	CMyColorSmartEdit	m_EditBdPickY;
	CMyColorSmartEdit	m_EditBdPickZ;
	CMyColorSmartEdit	m_EditBdY;
	CMyColorSmartEdit	m_EditBdZ;

	CMyColorSmartEdit	m_EditBadY;
	CMyColorSmartEdit	m_EditBadZ;

	CButtonEx	m_BtnMvTopLayer;
	CButtonEx	m_BtnMvBottomLayer;
	CButtonEx	m_BtnLayerNum;
	CButtonEx	m_BtnPrepLayer;
	CButtonEx	m_BtnNextLayer;

	CButtonEx	m_BtnPickXMv;
	CButtonEx	m_BtnPickYMv;
	CButtonEx	m_BtnSendY1Mv;
	CButtonEx	m_BtnSendY2Mv;

	CButtonEx	m_BtnBdPickYMv;
	CButtonEx	m_BtnBdPickZMv;
	CButtonEx	m_BtnBdYMv;
	CButtonEx	m_BtnBdZMv;

	CButtonEx	m_BtnBadYMv;
	CButtonEx	m_BtnBadZMv;

	CButtonEx	m_BtnSpXTozero;
	CButtonEx	m_BtnSpYTozeor;
	CButtonEx	m_BtnSpZTozero;
	CButtonEx	m_BtnBdYTozero;
	CButtonEx	m_BtnBdZTozero;
	CButtonEx	m_BtnBadYTozero;
	CButtonEx	m_BtnBadZTozero;



protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBtnClickedMvTopLayer();
	afx_msg void OnBtnClickedmvBottomLayer();
	afx_msg void OnBtnClickedLayerNum();
	afx_msg void OnBtnClickedPrepLayer();
	afx_msg void OnBtnClickedNextLayer();

	afx_msg void OnBtnClickedPickXMv();
	afx_msg void OnBtnClickedPickYMv();
	afx_msg void OnBtnClickedSendY1Mv();
	afx_msg void OnBtnClickedSendY2Mv();

	afx_msg void OnBtnClickedBdPickYMv();
	afx_msg void OnBtnClickedBdPickZMv();
	afx_msg void OnBtnClickedBdYMv();
	afx_msg void OnBtnClickedBdZMv();


	afx_msg void OnBtnClickedBadYMv();
	afx_msg void OnBtnClickedBadZMv();

	afx_msg void OnBtnClickedSpXTozero();
	afx_msg void OnBtnClickedSpYTozero();
	afx_msg void OnBtnClickedSpZTozero();
	afx_msg void OnBtnClickedBdYTozero();
	afx_msg void OnBtnClickedBdZTozero();
	afx_msg void OnBtnClickedBadYTozero();
	afx_msg void OnBtnClickedBadZTozero();

public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();

public:
	int m_nVal_TOP_LAYER,
		m_nVal_BOTTOM_LAYER,
		m_nVal_LAYER_NUM, 
		m_nVal_LAYER_DIST, 
		m_nVal_CUR_LAYER,

		m_nVal_PICK_X,
		m_nVal_PICK_Y,
		m_nVal_SNED_Y1,
		m_nVal_SNED_Y2,

		m_nVal_BD_PICK_Y,
		m_nVal_BD_PICK_Z,
		m_nVal_BD_Y ,
		m_nVal_BD_Z,


		//取料位置 点胶
		m_nVal_BAD_Y,
		m_nVal_BAD_Z;

public:
	dllCMotorBase *pmtrSpX;
	dllCMotorBase *pmtrSpY;
	dllCMotorBase *pmtrSpZ;

	dllCMotorBase *pmtrBdPKY;
	dllCMotorBase *pmtrBdPKZ;

	dllCMotorBase *pmtrBadY;
	dllCMotorBase *pmtrBadZ;

};
