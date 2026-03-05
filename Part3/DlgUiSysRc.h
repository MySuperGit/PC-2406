#pragma once
#include "IoCheckButton.h"

// DlgUiSysRc 对话框

class DlgUiSysRc : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgUiSysRc)

	CMyColorSmartEdit m_EditRcReadyZPos;// 准备高度
	CMyColorSmartEdit m_EditRcReadyYPos;// 准备位置
	CMyColorSmartEdit m_EditRcPkYPos;// 吸跳线位置1
	CMyColorSmartEdit m_EditRcPkZPos;// 吸跳线高度1
	CMyColorSmartEdit m_EditRcBdXPos;// 贴跳线位置X
	CMyColorSmartEdit m_EditRcBdYPos;// 贴跳线位置Y
	CMyColorSmartEdit m_EditRcBdZPos;// 贴跳线高度
	CMyColorSmartEdit m_EditClearYPos;// 吸嘴清洗位置

	CMyColorSmartEdit m_EditRcTabPrepInPos; // 跳线台预备上料位X
	CMyColorSmartEdit m_EditRcTabPrepInPos_Y; // 跳线台预备上料位Y
	CMyColorSmartEdit m_EditRcTabInPos; // 跳线台上料位X
	CMyColorSmartEdit m_EditRcTabInPos_Y; // 跳线台上料位Y
	CMyColorSmartEdit m_EditRcTabPrepOutPos;// 跳线台预备下料位X
	CMyColorSmartEdit m_EditRcTabPrepOutPos_Y;// 跳线台预备下料位Y
	CMyColorSmartEdit m_EditRcTabOutPos;// 跳线台下料位X
	CMyColorSmartEdit m_EditRcTabOutPos_Y;// 跳线台下料位Y

	CMyColorSmartEdit m_EditCutRcReadyZPos; // 切跳线准备高度
	CMyColorSmartEdit m_EditCutRcPrepCutZPos; // 切跳线预切高度
	CMyColorSmartEdit m_EditCutRcCutZPos; // 切跳线冲切高度1
	CMyColorSmartEdit m_EditCutSpd; // 切跳线冲切速度
	CMyColorSmartEdit m_EditCutLimit; // 裁切使用上限

	CMyColorSmartEdit m_EditRcPkYPos2;// 吸跳线位置2
	CMyColorSmartEdit m_EditRcPkZPos2;// 吸跳线高度2

	CMyColorSmartEdit m_EditCutRcCutZPos2;// 切跳线冲切高度2

	CMyColorSmartEdit m_EditSendRcXPos;// 送跳线距离
	CMyColorSmartEdit m_EditSendRcStartXPos;// 送跳线开始位置
	CMyColorSmartEdit m_EditSendRcEndXPos;// 送跳线结束位置1
	CMyColorSmartEdit m_EditSendRcEndXPos2;// 送跳线结束位置2
	CMyColorSmartEdit m_EditSendRcNums;// 跳线个数
	CMyColorSmartEdit m_EditSendRcDist;// 跳线间距

	CMyColorSmartEdit m_EditRcBdPrepZPos; // 跳线慢速升起高度
	CMyColorSmartEdit m_EditRcSlowSpd;// 跳线慢速升起速度

	CMyColorSmartEdit m_EditSendClaw2PkPos; // 2送料爪取料位置
	CMyColorSmartEdit m_EditSendClaw2OutPos;// 2送料爪放料位置

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx* m_pAllBtn;

	/*CIoCheckButton m_ChkUpHppkClawSyn;
	
	CIoCheckButton m_ChkUpHppkClawVac;*/
	

	CIoCheckButton m_ChkDnHppkClawSyn;//2送料爪气缸
	CIoCheckButton m_ChkDnHppkClawVac; //2送料爪真空

	CIoCheckButton m_ChkRcSendXSyn;// 跳线送料气缸
	CIoCheckButton m_ChkPkRcVac;// 吸跳线真空1
	CIoCheckButton m_ChkPkRcBlow;// 吸跳线真空2
	//CIoCheckButton m_ChkBdRcLocSyn;// 贴跳线定位气缸
public:
	DlgUiSysRc(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgUiSysRc();

// 对话框数据

	enum { IDD = IDD_UIDLG_SYS_RC };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	void Update_UI();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBnClickedGetRcReadyZPos();
	afx_msg void OnBnClickedMvRcReadyZPos();
	afx_msg void OnBnClickedGetRcReadyYPos();
	afx_msg void OnBnClickedMvRcReadyYPos();
	afx_msg void OnBnClickedGetRcPkYPos();
	afx_msg void OnBnClickedMvRcPkYPos();
	afx_msg void OnBnClickedMvRcPkZPos();
	afx_msg void OnBnClickedGetRcPkZPos();
	afx_msg void OnBnClickedGetRcBdXPos();
	afx_msg void OnBnClickedMvRcBdXPos();
	afx_msg void OnBnClickedGetRcBdYPos();
	afx_msg void OnBnClickedMvRcBdYPos();
	afx_msg void OnBnClickedGetRcBdZPos();
	afx_msg void OnBnClickedMvRcBdZPos();
	afx_msg void OnBnClickedGetRcClearYPos();
	afx_msg void OnBnClickedMvRcClearYPos();
	afx_msg void OnBnClickedMvRctabInPos();
	afx_msg void OnBnClickedGetRctabPrepOutPos();
	afx_msg void OnBnClickedMvRctabPrepOutPos();
	afx_msg void OnBnClickedGetRctabOutPos();
	afx_msg void OnBnClickedMvRctabOutPos();
	afx_msg void OnBnClickedGetSendRcXPos();
	afx_msg void OnBnClickedMvSendRcXPos();
	afx_msg void OnBnClickedGetCutRcReadyZPos();
	afx_msg void OnBnClickedMvCutRcReadyZPos();
	afx_msg void OnBnClickedGetCutRcPrepCutZPos();
	afx_msg void OnBnClickedMvCutRcPrepCutZPos();
	afx_msg void OnBnClickedGetCutRcCutZPos();
	afx_msg void OnBnClickedMvCutRcCutZPos();
	afx_msg void OnBnClickedGetRctabInPos();
	afx_msg void OnBnClickedGetRcPkYPos2();
	afx_msg void OnBnClickedMvRcPkYPos2();
	afx_msg void OnBnClickedGetRcPkZPos2();
	afx_msg void OnBnClickedMvRcPkZPos2();
	afx_msg void OnBnClickedGetCutRcCutZPos2();
	afx_msg void OnBnClickedMvCutRcCutZPos2();
	afx_msg void OnBnClickedGetSendRcStartXPos();
	afx_msg void OnBnClickedMvSendRcStartXPos();
	afx_msg void OnBnClickedGetSendRcEndXPos();
	afx_msg void OnBnClickedMvSendRcEndXPos();
	afx_msg void OnBnClickedBtnCalSendRcDist();
	afx_msg void OnBnClickedGetRcBdPrepZPos();
	afx_msg void OnBnClickedMvRcBdPrepZPos();
	afx_msg void OnBnClickedGetRctabYInPos();
	afx_msg void OnBnClickedMvRctabYInPos();
	afx_msg void OnBnClickedGetRctabYPrepOutPos();
	afx_msg void OnBnClickedMvRctabYPrepOutPos();
	afx_msg void OnBnClickedGetRctabYOutPos();
	afx_msg void OnBnClickedMvRctabYOutPos();
	afx_msg void OnBnClickedGetRctabXPrepInPos();
	afx_msg void OnBnClickedMvRctabXPrepInPos();
	afx_msg void OnBnClickedGetRctabYPrepInPos();
	afx_msg void OnBnClickedMvRctabYPrepInPos();
	afx_msg void OnBnClickedGetSendRcEndXPos2();
	afx_msg void OnBnClickedMvSendRcEndXPos2();
	afx_msg void OnBnClickedGetSnedClaw2PkPos();
	afx_msg void OnBnClickedMvSnedClaw2PkPos();
	afx_msg void OnBnClickedGetSendClaw2OutPos();
	afx_msg void OnBnClickedMvSendClaw2OutPos();
};
