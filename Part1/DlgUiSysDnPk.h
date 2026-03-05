#pragma once

#include "IoCheckButton.h"

// DlgUiSysDnPk 对话框

class DlgUiSysDnPk : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysDnPk)

	CMyColorSmartEdit m_EditPkZReadyPos
		, m_EditSjTabPkYPos
		, m_EditPkZOffPos
		, m_EditSjtabPutYPos
		, m_EditPkPrepPutZPos
		, m_EditPkPutZPos
		, m_EditBdtabPutYPos
		, m_EditBdPrepPutZPos
		, m_EditBdPutZPos
		, m_EditSjReadyZPos
		, m_EditSjSjZPos
		, m_EditSjStartXPos
		, m_EditSjEndXPos
		, m_EditSjTimes
		, m_EditSjtabInXPos
		, m_EditSjtabInYPos
		, m_EditSjtabSjXPos
		, m_EditSjtabSjYPos
		, m_EditSjTabGetZPos
		, m_EditSJ_MAX_TIMES
		, m_EditSJ_CUR_TIMES
		, m_EditWbATimes
		, m_EditWbBTimes
		, m_EditPrepInsPkYPos
		, m_EsitSJRollbackPos		// 刷胶的回退位置
		, m_EsitSJRollbackTime
		, m_EsitSJRollbackNum;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;

	CButtonEx m_Btn123;

	CIoCheckButton m_IoChkDnPkVac;		// 取料爪真空
	CIoCheckButton m_IoChkDnPkSyn;		// 取料爪气缸
	CIoCheckButton m_IoChkSendVac;		// 1#送料爪真空
	CIoCheckButton m_IoChkSendSyn;		// 1#送料爪气缸
	CIoCheckButton m_IoChkSjSyn1;		// 刷胶气缸1
	CIoCheckButton m_IoChkSjSyn2;		// 刷胶气缸2

	CComboBox m_ComboSj, m_comRollbackSpeed;

public:
	DlgUiSysDnPk(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgUiSysDnPk();

// 对话框数据
	enum { IDD = IDD_UIDLG_SYS_DNPK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()


public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedGetPkZReadyPos();
	afx_msg void OnBnClickedMvPkZReadyPos();
	afx_msg void OnBnClickedGetSjtabPkYPos();
	afx_msg void OnBnClickedMvSjtabPkYPos();
	afx_msg void OnBnClickedGetSjtabPutYPos();
	afx_msg void OnBnClickedMvSjtabPutYPos();
	afx_msg void OnBnClickedGetPkPrepPutZPos();
	afx_msg void OnBnClickedMvPkPrepPutZPos();
	afx_msg void OnBnClickedGetPkPutZPos();
	afx_msg void OnBnClickedMvPkPutZPos();
	afx_msg void OnBnClickedGetBdtabPutYPos();
	afx_msg void OnBnClickedMvBdtabPutYPos();
	afx_msg void OnBnClickedGetBdPrepPutZPos();
	afx_msg void OnBnClickedMvBdPrepPutZPos();
	afx_msg void OnBnClickedGetBdPutZPos();
	afx_msg void OnBnClickedMvBdPutZPos();
	afx_msg void OnBnClickedGetSjReadyZPos();
	afx_msg void OnBnClickedMvSjReadyZPos();
	afx_msg void OnBnClickedGetSjSjZPos();
	afx_msg void OnBnClickedMvSjSjZPos();
	afx_msg void OnBnClickedMvSjStartXPos();
	afx_msg void OnBnClickedGetSjEndXPos();
	afx_msg void OnBnClickedMvSjEndXPos();
	afx_msg void OnBnClickedGetSjtabInYPos();
	afx_msg void OnBnClickedMvSjtabInYPos();
	afx_msg void OnBnClickedGetSjtabSjYPos();
	afx_msg void OnBnClickedMvSjtabSjYPos();
	afx_msg void OnBnClickedGetSjStartXPos();

public:
	void Update_UI();
	afx_msg void OnBnClickedGetSjtabGetZPos();
	afx_msg void OnBnClickedMvSjtabGetZPos();
	afx_msg void OnBnClickedBtnSjZeroSet();
	afx_msg void OnBnClickedGetSjtabInXPos();
	afx_msg void OnBnClickedMvSjtabInXPos();
	afx_msg void OnBnClickedGetSjtabSjXPos();
	afx_msg void OnBnClickedMvSjtabSjXPos();
	afx_msg void OnBnClickedGetPrpeInsPkYPos();
	afx_msg void OnBnClickedMvPrpeInsPkYPos();
	afx_msg void OnBnClickedMvSjRollbackZTest();
};
