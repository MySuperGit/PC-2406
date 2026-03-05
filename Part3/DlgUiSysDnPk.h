#pragma once

#include "IoCheckButton.h"

// DlgUiSysDnPk 对话框

class DlgUiSysDnPk : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysDnPk)

	CMyColorSmartEdit m_EditPkZReadyPos;
	CMyColorSmartEdit m_EditSjTabPkYPos;
	CMyColorSmartEdit m_EditPkZOffPos;
	CMyColorSmartEdit m_EditSjtabPutYPos;
	CMyColorSmartEdit m_EditPkPrepPutZPos;
	CMyColorSmartEdit m_EditPkPutZPos;
	CMyColorSmartEdit m_EditBdtabPutYPos;
	CMyColorSmartEdit m_EditBdPrepPutZPos;
	CMyColorSmartEdit m_EditBdPutZPos;

	CMyColorSmartEdit m_EditSjReadyZPos;
	CMyColorSmartEdit m_EditSjSjZPos;
	CMyColorSmartEdit m_EditSjStartXPos;
	CMyColorSmartEdit m_EditSjEndXPos;
	CMyColorSmartEdit m_EditSjTimes;

	CMyColorSmartEdit m_EditSjtabInXPos;
	CMyColorSmartEdit m_EditSjtabInYPos;
	CMyColorSmartEdit m_EditSjtabSjXPos;
	CMyColorSmartEdit m_EditSjtabSjYPos;

	CMyColorSmartEdit m_EditSjTabGetZPos;

	CMyColorSmartEdit m_EditSJ_MAX_TIMES;
	CMyColorSmartEdit m_EditSJ_CUR_TIMES;

	CMyColorSmartEdit m_EditWbATimes;
	CMyColorSmartEdit m_EditWbBTimes;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;

	CButtonEx m_Btn123;

	CIoCheckButton m_IoChkDnPkVac;
	CIoCheckButton m_IoChkSendVac;
	CIoCheckButton m_IoChkDnPkSyn;
	CIoCheckButton m_IoChkSendSyn;

	CComboBox m_ComboSj;

	CMyColorSmartEdit m_EditPrepInsPkYPos;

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
	afx_msg void OnBnClickedChkSendVac();
	afx_msg void OnBnClickedChkSendUdSyn();
};
