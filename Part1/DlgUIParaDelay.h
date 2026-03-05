#pragma once


// DlgUIParaDelay 对话框

class DlgUIParaDelay : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUIParaDelay)

	CMyColorSmartEdit	m_Edit[MACH_BD_DELAY_END-MACH_BD_DELAY_START-1];
	CMyColorSmartEdit	m_Edit_B[MACH_BD_DELAY_END - MACH_BD_DELAY_START - 1];

	CMyColorSmartEdit m_EditMissBondCtsA;// A#漏固检测次数
	CMyColorSmartEdit m_EditMissBondCtsB; // B#漏固检测次数

public:
	DlgUIParaDelay(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUIParaDelay();
	void Update_UI();

// 对话框数据
	enum { IDD = IDD_UIDLG_PRA_DELAY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheckAlgMode();
	afx_msg void OnBnClickedCheckPtAdj();
	afx_msg void OnBnClickedCheckMissdieOpen();
	afx_msg void OnBnClickedCheckDieBondDemo();
	CComboBox m_Combo;
	CComboBox m_Combo_B;
};
