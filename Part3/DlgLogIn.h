#pragma once


// DlgLogIn 对话框

class DlgLogIn : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgLogIn)

public:
	DlgLogIn(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgLogIn();

	// 对话框数据
	enum { IDD = IDD_DLG_LOGIN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBnClickedBtnLogin();
	afx_msg void OnBnClickedBtnLogout();

public:
	CMyColorBtn m_BtnLogIn;
	CMyColorBtn m_BtnLogOut;
	CMyColorBtn m_BtnChange;
	CComboBox m_ComBoxType;
	CMyColorSmartEdit m_EditPassWord;
	CMyColorSmartEdit m_EditPassWord2;
	afx_msg void OnCbnSelchangeComboType();
	afx_msg void OnBnClickedBtnChange();
};
