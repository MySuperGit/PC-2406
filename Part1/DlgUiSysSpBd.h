#pragma once


// DlgUiSysSpBd 对话框

class DlgUiSysSpBd : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysSpBd)

public:
	DlgUiSysSpBd(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUiSysSpBd();

// 对话框数据
	enum { IDD = IDD_UIDLG_SYS_SPBD };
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
	CMyColorSmartEdit	m_EditBdReadyZ;

	CMyColorSmartEdit	m_EditGjStartX;
	CMyColorSmartEdit	m_EditGjEndX;
	CMyColorSmartEdit	m_EditGjReadyX;
	CMyColorSmartEdit	m_EditGjY;
	CMyColorSmartEdit	m_EditGjStartZ;
	CMyColorSmartEdit	m_EditGjZ;

	CMyColorSmartEdit	m_EditEpY;
	CMyColorSmartEdit	m_EditEpZ;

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
	CButtonEx	m_BtnBdReadyZMv;

	CButtonEx	m_BtnGjStartXMv;
	CButtonEx	m_BtnGjEndXMv;
	CButtonEx	m_BtnGjReadyXMv;
	CButtonEx	m_BtnGjYMv;
	CButtonEx	m_BtnGjStartZMv;
	CButtonEx	m_BtnGjZMv;

	CButtonEx	m_BtnEpYMv;
	CButtonEx	m_BtnEpZMv;

	CButtonEx	m_BtnSpXTozero;
	CButtonEx	m_BtnSpYTozeor;
	CButtonEx	m_BtnSpZTozero;
	CButtonEx	m_BtnBdYTozero;
	CButtonEx	m_BtnBdZTozero;
	CButtonEx	m_BtnGjXTozero;
	CButtonEx	m_BtnGjYTozero;
	CButtonEx	m_BtnGjZTozero;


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
	afx_msg void OnBtnClickedBdReadyZMv();

	afx_msg void OnBtnClickedGjStartXMv();
	afx_msg void OnBtnClickedGjEndXMv();
	afx_msg void OnBtnClickedGjReadyXMv();
	afx_msg void OnBtnClickedGjYMv();
	afx_msg void OnBtnClickedGjStartZMv();
	afx_msg void OnBtnClickedGjZMv();

	afx_msg void OnBtnClickedEpYMv();
	afx_msg void OnBtnClickedEpZMv();

	afx_msg void OnBtnClickedSpXTozero();
	afx_msg void OnBtnClickedSpYTozero();
	afx_msg void OnBtnClickedSpZTozero();
	afx_msg void OnBtnClickedBdYTozero();
	afx_msg void OnBtnClickedBdZTozero();
	afx_msg void OnBtnClickedGjXTozero();
	afx_msg void OnBtnClickedGjYTozero();
	afx_msg void OnBtnClickedGjZTozero();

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
		m_nVal_BD_READY_Z,

		m_nVal_GJ_START_X,
		m_nVal_GJ_END_X ,
		m_nVal_GJ_READY_X,
		m_nVal_GJ_Y ,
		m_nVal_GJ_START_Z,
		m_nVal_GJ_Z ,


		//取料位置 点胶
		m_nVal_EP_Y,
		m_nVal_EP_Z;



public:
	int SetData(int nVal_TOP_LAYER,
		int nVal_BOTTOM_LAYER,
		int nVal_LAYER_NUM, 
		int nVal_LAYER_DIST, 
		int nVal_CUR_LAYER,
		int nVal_BD_PICK_Y,
		int nVal_BD_PICK_Z,
		int nVal_BD_Y ,
		int nVal_BD_Z,
		int nVal_EP_Y,
		int nVal_EP_Z ,
		int nVal_GJ_START_X,
		int nVal_GJ_END_X ,
		int nVal_GJ_Y ,
		int nVal_GJ_START_Z,
		int nVal_GJ_Z ,
		int nVal_PICK_X,
		int nVal_PICK_Y,
		int nVal_SNED_Y1,
		int nVal_SNED_Y2);
		

		

public:
	dllCMotorBase *pmtrBdPKY;
	dllCMotorBase *pmtrBdPKZ;

	dllCMotorBase *pmtrGjX;
	dllCMotorBase *pmtrGjY;
	dllCMotorBase *pmtrGjZ;

	dllCMotorBase *pmtrSpX;
	dllCMotorBase *pmtrSpY;
	dllCMotorBase *pmtrSpZ;

public:
	int m_curPage;//0,1.2
	void SetPage(int page)
	{
		m_curPage = page;
	}
};
