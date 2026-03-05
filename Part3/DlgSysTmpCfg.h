#pragma once


// DlgSysTmpCfg 对话框

class DlgSysTmpCfg : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgSysTmpCfg)

public:
	DlgSysTmpCfg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgSysTmpCfg();
	void UpdateUI();
	void AutoRefreshData();
	void RefreshAT();

// 对话框数据
	enum { IDD = IDD_SYS_TMP_CFG };

private:
	CMyColorSmartEdit m_sEditCurrT[HOT_AREA_MAX];// 当前温度
	CMyColorSmartEdit m_sEditSetT[HOT_AREA_MAX];// 设置温度
	CMyColorSmartEdit m_sEditOffSetT[HOT_AREA_MAX];// 补偿温度
	CMyColorSmartEdit m_sEditMaxT[HOT_AREA_MAX];// 上限
	CMyColorSmartEdit m_sEditMinT[HOT_AREA_MAX];//下限
	CButton m_sRadioAT[HOT_AREA_MAX];
	CButton m_sRadioOP[HOT_AREA_MAX];

	CComboBox m_CbComPort;
	BOOL m_bSetting;
	CButtonEx	m_BtnOpenPort;
	CButtonEx	m_BtnStartSet;
	CButtonEx	m_BtnStopSet;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	
	LRESULT OnEndEdit(WPARAM wp, LPARAM lp);
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonOpenPort();
	afx_msg void OnCbnSelchangeCbPort();
	afx_msg void OnBnClickedButtonOpenSet();
	afx_msg void OnBnClickedButtonOverSet();
	
	void DoClickedRadioAt(int nIndex);
	afx_msg void OnBnClickedRadioAt1();
	afx_msg void OnBnClickedRadioAt2();
	afx_msg void OnBnClickedRadioAt3();
	afx_msg void OnBnClickedRadioAt4();
	afx_msg void OnBnClickedRadioAt5();
	afx_msg void OnBnClickedRadioAt6();
	afx_msg void OnBnClickedRadioAt7();
	afx_msg void OnBnClickedRadioAt8();
	afx_msg void OnBnClickedRadioAt9();
	afx_msg void OnBnClickedRadioAt10();

	void DoClickedRadioOp(int nIndex);
	afx_msg void OnBnClickedRadioOp11();
	afx_msg void OnBnClickedRadioOp12();
	afx_msg void OnBnClickedRadioOp13();
	afx_msg void OnBnClickedRadioOp14();
	afx_msg void OnBnClickedRadioOp15();
	afx_msg void OnBnClickedRadioOp16();
	afx_msg void OnBnClickedRadioOp17();
	afx_msg void OnBnClickedRadioOp18();
	afx_msg void OnBnClickedRadioOp19();
	afx_msg void OnBnClickedRadioOp20();
};
