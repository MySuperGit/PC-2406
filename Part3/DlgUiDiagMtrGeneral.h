#pragma once


// DlgUiDiagMtrGeneral 对话框
#include "DlgDiagMtrBse.h"


class DlgUiDiagMtrGeneral : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiDiagMtrGeneral)

public:
	DlgUiDiagMtrGeneral(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUiDiagMtrGeneral();

// 对话框数据
	enum { IDD = IDD_UIDLG_MTR_GENERAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

private:
	DlgDiagMtrBse m_Dlg[PAGE_MAX_MTR];
public:
	int m_MtrNum;

public:
	//在OnInitDialog之前调用
	void SetMtr(CBaseMotor* pMotor[PAGE_MAX_MTR],BOOL bUserMM[PAGE_MAX_MTR],int iMode[PAGE_MAX_MTR]);

public:
	void Update_UI();
	
};
