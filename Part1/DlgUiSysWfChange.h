#pragma once

#include "IoCheckButton.h"
// DlgUiSysWfChange 对话框

class DlgUiSysWfChange : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysWfChange)

	CMyColorSmartEdit m_EditWfChangeX;
	CMyColorSmartEdit m_EditWfChangeY;
	CMyColorSmartEdit m_EditWfChangeX_B;
	CMyColorSmartEdit m_EditWfChangeY_B;

	CMyColorSmartEdit m_EditWfChangeRReadyPos;
	CMyColorSmartEdit m_EditWfChangeRPkPos;
	CMyColorSmartEdit m_EditWfChangeRPut1Pos;
	CMyColorSmartEdit m_EditWfChangeRPut2Pos;
	CMyColorSmartEdit m_EditWfChangeRRecyclePos;

	CMyColorSmartEdit m_EditWfChangeZReadyPos;
	CMyColorSmartEdit m_EditWfChangeZDectOffPos;
	CMyColorSmartEdit m_EditWfChangeZPkPos;
	CMyColorSmartEdit m_EditWfChangeZPutPos;

	CMyColorSmartEdit m_editTotalPos_A;
	CMyColorSmartEdit m_editCurPos_A;
	CMyColorSmartEdit m_editTotalPos_B;
	CMyColorSmartEdit m_editCurPos_B;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx* m_pAllBtn;

	CIoCheckButton m_ChkWfChangeSyn;
	CIoCheckButton m_ChkWfChangeVac;
	CIoCheckButton m_ChkWfTabSyn;
	CIoCheckButton m_ChkWfTabSyn_B;

	int m_iCurPos_A;
	int m_iTotalPos_A;
	int m_iCurPos_B;
	int m_iTotalPos_B;
	void RefreshEdit();
public:
	int m_nPageId;

public:
	DlgUiSysWfChange(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgUiSysWfChange();

// 对话框数据

	enum { IDD = IDD_UIDLG_PRG_WF_R_CHANGE };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:

	virtual BOOL OnInitDialog();
	void Update_UI();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	void PrepMove();

	int GetPos_X();
	int GetPos_Y();

	void WaitStop_X();
	void WaitStop_Y();

	void MoveAbs_X(int x);
	void MoveAbs_Y(int y);

	void TabMove();


	int GetPos_X_B();
	int GetPos_Y_B();

	void WaitStop_X_B();
	void WaitStop_Y_B();

	void MoveAbs_X_B(int x);
	void MoveAbs_Y_B(int y);

	void TabMove_B();


	afx_msg void OnBnClickedGetWfChangeX();
	afx_msg void OnBnClickedMvWfChangeX();
	afx_msg void OnBnClickedGetWfChangeY();
	afx_msg void OnBnClickedMvWfChangeY();
	afx_msg void OnBnClickedGetWfChangeRReadyPos();
	afx_msg void OnBnClickedMvWfChangeRReadyPos();
	afx_msg void OnBnClickedGetWfChangeRPkPos();
	afx_msg void OnBnClickedMvWfChangeRPkPos();
	afx_msg void OnBnClickedGetWfChangeRPut1Pos();
	afx_msg void OnBnClickedMvWfChangeRPut1Pos();
	afx_msg void OnBnClickedGetWfChangeRPut2Pos();
	afx_msg void OnBnClickedMvWfChangeRPut2Pos();
	afx_msg void OnBnClickedGetWfChangeRRecyclePos();
	afx_msg void OnBnClickedMvWfChangeRRecyclePos();
	afx_msg void OnBnClickedGetWfChangeZReadyPos();
	afx_msg void OnBnClickedMvWfChangeZReadyPos();
	afx_msg void OnBnClickedGetWfChangeZPutPos();
	afx_msg void OnBnClickedGetWfChangeZPkPos();
	afx_msg void OnBnClickedMvWfChangeZPkPos();
	afx_msg void OnBnClickedMvWfChangeZPutPos();
	afx_msg void OnBnClickedBtnAddPos();
	afx_msg void OnBnClickedBtnChangePos();
	afx_msg void OnBnClickedBtnDelPos();
	afx_msg void OnBnClickedBtnPrepPos();
	afx_msg void OnBnClickedBtnNextPos();
	afx_msg void OnBnClickedBtnAddPosB();
	afx_msg void OnBnClickedBtnChangePosB();
	afx_msg void OnBnClickedBtnDelPosB();
	afx_msg void OnBnClickedBtnNextPosB();
	afx_msg void OnBnClickedBtnPrepPosB();
	afx_msg void OnBnClickedGetWfChangeXB();
	afx_msg void OnBnClickedMvWfChangeXB();
	afx_msg void OnBnClickedGetWfChangeYB();
	afx_msg void OnBnClickedMvWfChangeYB();
};
