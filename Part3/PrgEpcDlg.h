#pragma once


// CPrgEpcDlg 对话框

class CPrgEpcDlg : public CDialogBasEx
{
	DECLARE_DYNAMIC(CPrgEpcDlg)

public:
	CPrgEpcDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CPrgEpcDlg();

// 对话框数据
	enum { IDD = IDD_UIDLG_PRG_EPC };
	CMyColorSmartEdit	m_EditCurPt;
	CMyColorSmartEdit	m_EditTotalPt;
	CMyColorSmartEdit	m_EditCols;
	CMyColorSmartEdit	m_EditRows;
	CMyColorSmartEdit	m_EditEpcNum;// 排胶数量
	CMyColorSmartEdit	m_EditEpcZBack;// 排胶高度差
	CMyColorSmartEdit	m_EditEpcZ1;// 排胶高度1
	CMyColorSmartEdit	m_EditEpcZ2;// 排胶高度2

	CMyColorSmartEdit	 m_EditAfTimer;// 排胶时间间隔

	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;

public:
	int d_curPt_no;

	int d_x1;
	int d_y1;

	int d_x2;
	int d_y2;

	int d_x3;
	int d_y3;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void Update_UI();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnSet1();
	afx_msg void OnBnClickedBtnSet2();
	afx_msg void OnBnClickedBtnSet3();
	afx_msg void OnBnClickedBtnMove1();
	afx_msg void OnBnClickedBtnMove2();
	afx_msg void OnBnClickedBtnMove3();
	afx_msg void OnBnClickedBtnCal();
	afx_msg void OnBnClickedBtnPrep();
	afx_msg void OnBnClickedBtnNext();
	afx_msg void OnBnClickedMoveTo();
	afx_msg void OnBnClickedBtnTest();
	afx_msg void OnBnClickedBtnZReset();
	afx_msg void OnBnClickedGetEpcZ1();
	afx_msg void OnBnClickedMvEpcZ1();
	afx_msg void OnBnClickedGetEpcZ2();
	afx_msg void OnBnClickedMvEpcZ2();
};
