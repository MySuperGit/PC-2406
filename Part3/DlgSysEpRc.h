#pragma once

#include "IoCheckButton.h"
// DlgSysRcOut 对话框

class DlgSysEpRc : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgSysEpRc)

	CMyColorSmartEdit m_EditEp2ZReadyPos;
	CMyColorSmartEdit m_EditEp2XReadyPos;
	CMyColorSmartEdit m_EditEp2YReadyPos;
	CMyColorSmartEdit m_EditEp2ZPrepEpPos;

	CMyColorSmartEdit m_EditEpZReadyPos;
	CMyColorSmartEdit m_EditEpXReadyPos;
	CMyColorSmartEdit m_EditEpYReadyPos;
	CMyColorSmartEdit m_EditEpZPrepEpPos;
	CMyColorSmartEdit m_EditEpZEpPos;
	CMyColorSmartEdit m_EditEpZ2EpPos;

	CMyColorSmartEdit m_EditEp1OffsetX;
	CMyColorSmartEdit m_EditEp1OffsetY;
	CMyColorSmartEdit m_EditEp2OffsetX;
	CMyColorSmartEdit m_EditEp2OffsetY;

	CMyColorSmartEdit m_EditPkRcZReadyPos;
	CMyColorSmartEdit m_EditPkRcXPkPos;
	CMyColorSmartEdit m_EditPkRcYPkPos;
	CMyColorSmartEdit m_EditPKRcZPrepPkPos;
	CMyColorSmartEdit m_EditPkRcZPkPos;
	CMyColorSmartEdit m_EditPkRcBadPos;

	CMyColorSmartEdit m_EditRcSpInPos;
	CMyColorSmartEdit m_EditRcSpOutPos;

	CMyColorSmartEdit m_EditBdRcXPos;
	CMyColorSmartEdit m_EditBdRcYPos;
	CMyColorSmartEdit m_EditPkRcBdYPos;
	CMyColorSmartEdit m_EditBdRcZPrepPos;
	CMyColorSmartEdit m_EditBdRcZPos;

	CMyColorSmartEdit m_EditSpZReadyPos;
	CMyColorSmartEdit m_EditSpZDlPos;
	CMyColorSmartEdit m_EditSPZZlPos;

	CMyColorSmartEdit m_EditSpTTLayer;

	CMyColorSmartEdit m_EditPrepWorkTabPkPos;
	CMyColorSmartEdit m_EditPrepWorkTabPkPosY;

	CMyColorSmartEdit m_EditWorkTabPkPos;
	CMyColorSmartEdit m_EditWorkTabPkPosY;
	CMyColorSmartEdit m_EditWorkTabOutPos;
	CMyColorSmartEdit m_EditWorkTabOutPosY;
	CMyColorSmartEdit m_EditEPTabTripPosX;// 排胶位
	CMyColorSmartEdit m_EditEPTabTripPosY;
	CMyColorSmartEdit m_EditEPTabCleanPosX;// 清洗位
	CMyColorSmartEdit m_EditEPTabCleanPosY;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;
	CButton	 m_BtnChk_JUMP4_RC2_FLAG;
	CButton m_BtnChk_RC_PK_PURG_FLAG;

	

	CMyColorSmartEdit m_EditPrepEpTabOutPosX;
	CMyColorSmartEdit m_EditPrepEpTabOutPosY;

	CMyColorSmartEdit m_EditPrepRcTabInPosX;
	CMyColorSmartEdit m_EditPrepRcTabInPosY;
	CMyColorSmartEdit m_EditRcTabInPosX;
	CMyColorSmartEdit m_EditRcTabInPosY;
	CMyColorSmartEdit m_EditRcTabOutPosX;
	CMyColorSmartEdit m_EditRcTabOutPosY;

	CMyColorSmartEdit m_EditPkClawPkPos;
	CMyColorSmartEdit m_EditPkClawPutPos;

	CButton m_ChkSend2VacOff;
	CIoCheckButton m_BtnChkRcVac;
	CIoCheckButton m_ChkPkClawUDSyn;// 取料爪气缸
	CIoCheckButton m_ChkPkClawVac;// 取料爪真空
	CIoCheckButton m_ChkSend2UDSyn;// 1送料爪气缸
	CIoCheckButton m_ChkSend2JlSyn;// 1送料爪真空
	CIoCheckButton m_ChkSend3Jl1Syn;
	CIoCheckButton m_ChkSend3Jl2Syn;
	CIoCheckButton m_ChkSend3Jl3Syn;
	CIoCheckButton m_ChkSend3Jl4Syn;

	CIoCheckButton m_ChkSp1Syn;
	CIoCheckButton m_ChkSp2Syn;

	CMyColorSmartEdit m_EditAfterCloseEp2;
	CMyColorSmartEdit m_EditPreptPcs;


public:
	DlgSysEpRc(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgSysEpRc();

// 对话框数据
	enum { IDD = IDD_SYS_EP_RC };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	afx_msg void OnBnClickedGetEpZReadyPos();
	afx_msg void OnBnClickedMvEpZReadyPos();
	afx_msg void OnBnClickedGetEpXReadyPos();
	afx_msg void OnBnClickedMvEpXReadyPos();
	afx_msg void OnBnClickedGetEpYReadyPos();
	afx_msg void OnBnClickedMvEpYReadyPos();
	afx_msg void OnBnClickedGetEpZPrepEpPos();
	afx_msg void OnBnClickedMvEpZPrepEpPos();
	afx_msg void OnBnClickedGetEpZEpPos();
	afx_msg void OnBnClickedMvEpZEpPos();
	afx_msg void OnBnClickedGetEpZ2EpPos();
	afx_msg void OnBnClickedMvEpZ2EpPos();
	afx_msg void OnBnClickedGetPkRcZReadyPos();
	afx_msg void OnBnClickedBtnPkRcZReadyPos();
	afx_msg void OnBnClickedGetPkRcXPkPos();
	afx_msg void OnBnClickedBtnPkRcXPkPos();
	afx_msg void OnBnClickedGetPkRcYPkPos();
	afx_msg void OnBnClickedBtnPkRcYPkPos();
	afx_msg void OnBnClickedGetPkRcZPrepPkPos();
	afx_msg void OnBnClickedBtnPkRcZPrepPkPos();
	afx_msg void OnBnClickedGetPkRcZPkPos();
	afx_msg void OnBnClickedBtnPkRcZPkPos();
	afx_msg void OnBnClickedGetPkRcBadPos();
	afx_msg void OnBnClickedBtnPkRcBadPos();
	afx_msg void OnBnClickedGetRcSpInPos();
	afx_msg void OnBnClickedMvRcSpInPos();
	afx_msg void OnBnClickedGetRcSpOutPos();
	afx_msg void OnBnClickedMvRcSpOutPos();
	afx_msg void OnBnClickedGetBdRcXPos();
	afx_msg void OnBnClickedBtnBdRcXPos();
	afx_msg void OnBnClickedGetBdRcYPos();
	afx_msg void OnBnClickedBtnBdRcYPos();
	afx_msg void OnBnClickedGetPkrcBdYPos();
	afx_msg void OnBnClickedBtnPkrcBdYPos();
	afx_msg void OnBnClickedGetBdRcZPrepPos();
	afx_msg void OnBnClickedBtnBdRcZPrepPos();
	afx_msg void OnBnClickedGetBdRcZPos();
	afx_msg void OnBnClickedBtnBdRcZPos();
	afx_msg void OnBnClickedGetSpZReadyPos();
	afx_msg void OnBnClickedMvSpZReadyPos();
	afx_msg void OnBnClickedGetSpZDlPos();
	afx_msg void OnBnClickedMvSpZDlPos();
	afx_msg void OnBnClickedGetSpZJlPos();
	afx_msg void OnBnClickedMvSpZJlPos();

	afx_msg void OnBnClickedGetPrepWorktabPkPos();
	afx_msg void OnBnClickedMvPrepWorktabPkPos();
	afx_msg void OnBnClickedGetPrepWorktabPkPosY();
	afx_msg void OnBnClickedMvPrepWorktabPkPosY();

	afx_msg void OnBnClickedGetWorktabPkPos();
	afx_msg void OnBnClickedMvWorktabPkPos();
	afx_msg void OnBnClickedGetWorktabPkPosY();
	afx_msg void OnBnClickedMvWorktabPkPosY();
	afx_msg void OnBnClickedGetWorktabOutPos();
	afx_msg void OnBnClickedMvWorktabOutPos();
	afx_msg void OnBnClickedGetWorktabOutPosY();
	afx_msg void OnBnClickedMvWorktabOutPosY();
	afx_msg void OnBnClickedCheckJump4Rc2Flag();
	afx_msg void OnBnClickedCheckRcPkPurgFlag();
public:
	void Update_UI();
	afx_msg void OnBnClickedChkRcFailMode();
	afx_msg void OnBnClickedGetPrepWorktabOutPos();
	afx_msg void OnBnClickedMvPrepWorktabOutPos();
	afx_msg void OnBnClickedGetPrepWorktabOutPosY();
	afx_msg void OnBnClickedMvPrepWorktabOutPosY();
	afx_msg void OnBnClickedGetPrepRctabInPosX();
	afx_msg void OnBnClickedMvPrepRctabInPosX();
	afx_msg void OnBnClickedGetPrepRctabInPosY();
	afx_msg void OnBnClickedMvPrepRctabInPosY();
	afx_msg void OnBnClickedGetRctabInPosX();
	afx_msg void OnBnClickedMvRctabInPosX();
	afx_msg void OnBnClickedGetRctabInPosY();
	afx_msg void OnBnClickedMvRctabInPosY();
	afx_msg void OnBnClickedGetRctabOutPosX();
	afx_msg void OnBnClickedMvRctabOutPosX();
	afx_msg void OnBnClickedGetRctabOutPosY();
	afx_msg void OnBnClickedMvRctabOutPosY();

	afx_msg void OnBnClickedGetEp2ZReadyPos();
	afx_msg void OnBnClickedMvEp2ZReadyPos();
	afx_msg void OnBnClickedGetEp2XReadyPos();
	afx_msg void OnBnClickedMvEp2XReadyPos();
	afx_msg void OnBnClickedGetEp2YReadyPos();
	afx_msg void OnBnClickedMvEp2YReadyPos();
	afx_msg void OnBnClickedGetEp2ZPrepEpPos();
	afx_msg void OnBnClickedMvEp2ZPrepEpPos();
	afx_msg void OnBnClickedGetEp2ZEpPos();
	afx_msg void OnBnClickedMvEp2ZEpPos();
	afx_msg void OnBnClickedGetEp1Offsetx();
	afx_msg void OnBnClickedMvEp1Offsetx();
	afx_msg void OnBnClickedGetEp1Offsety();
	afx_msg void OnBnClickedMvEp1Offsety();
	afx_msg void OnBnClickedGetEp2Offsetx();
	afx_msg void OnBnClickedMvEp2Offsetx();
	afx_msg void OnBnClickedGetEp2Offsety();
	afx_msg void OnBnClickedMvEp2Offsety();
	afx_msg void OnBnClickedGetEptabTripPosx();
	afx_msg void OnBnClickedGetEptabTripPosy();
	afx_msg void OnBnClickedMvEptabTripPosx();
	afx_msg void OnBnClickedMvEptabTripPosy();

public:
	afx_msg void OnBnClickedChkSend2VacOff();
	afx_msg void OnBnClickedGetEptabCleanPosx();
	afx_msg void OnBnClickedMvEptabCleanPosx();
	afx_msg void OnBnClickedGetEptabCleanPosy();
	afx_msg void OnBnClickedMvEptabCleanPosy();
	afx_msg void OnBnClickedGetPkClawPkPos();
	afx_msg void OnBnClickedMvPkClawPkPos();
	afx_msg void OnBnClickedGetPkClawOutPos();
	afx_msg void OnBnClickedMvPkClawOutPos();
	afx_msg void OnBnClickedChkSend2JlSyn();
	afx_msg void OnBnClickedChkSend2UnSyn();
};


