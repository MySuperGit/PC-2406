#if !defined(AFX_DLGFILEPRG_H__F19EFAD1_73DE_4074_B1EC_B13B889CDCEA__INCLUDED_)
#define AFX_DLGFILEPRG_H__F19EFAD1_73DE_4074_B1EC_B13B889CDCEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFileprg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgFileprg dialog

class DlgFileprg : public CDialogBasEx
{
// Construction
public:
	DlgFileprg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgFileprg)
	enum { IDD = IDD_UIDLG_PRG_LOAD };
	CCXListCtrl	m_ctrlProductList;
	CButtonEx	m_btnDeleteProduct;
	CButtonEx	m_btnOK;
	CButtonEx	m_btnCancel;

	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgFileprg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgFileprg)
	afx_msg void OnPaint();
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDelete();
	afx_msg void OnClickList1(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CString GetProductName();
public:
	CString m_strProductName;
	int m_nIndex;
	afx_msg void OnBnClickedOk();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFILEPRG_H__F19EFAD1_73DE_4074_B1EC_B13B889CDCEA__INCLUDED_)
