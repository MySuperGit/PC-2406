#pragma once
#include "afxwin.h"

#include "IoCheckButton.h"
#include "DlgUiJogMvTo.h"
// DlgSysBdEp2 对话框

class DlgSysBdTab : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgSysBdTab)

	CMyColorSmartEdit m_EditBdTabInputX;
	CMyColorSmartEdit m_EditBdTabInputY;
	CMyColorSmartEdit m_EditBdTabPrepInputX;
	CMyColorSmartEdit m_EditBdTabPrepInputY;

	CMyColorSmartEdit m_EditBdTabOutputX;
	CMyColorSmartEdit m_EditBdTabOutputY;

	CMyColorSmartEdit m_EditSendClaw2PkPos;
	CMyColorSmartEdit m_EditSendClaw2OutPos;
	CMyColorSmartEdit m_EditSendClaw2SafePos;
	CMyColorSmartEdit m_EditDelLastDbNum;

	CMyColorSmartEdit m_EditBaPickPos;
	CMyColorSmartEdit m_EditBaPickPre;
	CMyColorSmartEdit m_EditBaBondPos;
	CMyColorSmartEdit m_EditBaBondPre;
	CMyColorSmartEdit m_EditBaClearPre;

	CMyColorSmartEdit m_EditBzPickPos;
	CMyColorSmartEdit m_EditBzPickReset;
	CMyColorSmartEdit m_EditBzPickDivStep;
	CMyColorSmartEdit m_EditBzBondPos;
	CMyColorSmartEdit m_EditBzBondReset;
	CMyColorSmartEdit m_EditBzBondDivStep;

	CMyColorSmartEdit m_EditEjpPickPos;
	CMyColorSmartEdit m_EditEjpRest;
	
	CMyColorSmartEdit m_EditNZNumMax;
	CMyColorSmartEdit m_EditEjpNumMax;

	CMyColorSmartEdit m_EditBdTabPrepOutputX;
	CMyColorSmartEdit m_EditBdTabPrepOutputY;

	CMyColorSmartEdit m_EditBdTabInOutVelX;
	CMyColorSmartEdit m_EditBdTabInOutVelY;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;

	CMyColorSmartEdit m_EditWfXChangePos;
	CMyColorSmartEdit m_EditWfYChangePos;
	CMyColorSmartEdit m_EditWfXChangePos2;
	CMyColorSmartEdit m_EditWfYChangePos2;

	CIoCheckButton m_ChkSendSyn;
	CIoCheckButton m_ChkSendLRSyn;
	CIoCheckButton m_ChkSendVac;
	CIoCheckButton m_ChkSend2Syn;
	CIoCheckButton m_ChkSend2LRSyn;
	CIoCheckButton m_ChkSend2Vac;

	CMyColorSmartEdit m_EditWfJlRPos;

public:
	void SetPageID(int id);// 指定页面Id
	int GetWhPara(MachID id);
	void SetWhPara(MachID id, int val);
	int m_nPageID; //指定固晶页面---0：A固晶，1：B固晶
	CBaseMotor* pMtrSendX;		//送料爪X轴
	CBaseMotor* pMtrWFX;		//晶圆台X轴
	CBaseMotor* pMtrWFY;		//晶圆台Y轴
	CBaseMotor* pMtrEjpZ;	  	//顶针Z轴
	CBaseMotor* pMtrWHX;		//固晶台X轴
	CBaseMotor* pMtrWHY;		//固晶台Y轴
	CBaseMotor* pMtrBdX;		//大摆臂X轴
	CBaseMotor* pMtrBdZ;		 //大摆臂Z轴
	CBaseMotor* pMtrWFR;		//晶圆台R轴
	CAxisInBit* m_pInMissDie;	// 漏晶检测
	COutBit* pOutColletVac;		//吸嘴真空
	COutBit* pOutEjpVac;		//顶针真空

public:
	DlgSysBdTab(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DlgSysBdTab();

// 对话框数据
	enum { IDD = IDD_SYS_BDTAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	void DoBdZReset();

	afx_msg void OnBnClickedGetBdtabInputX();
	afx_msg void OnBnClickedMvBdtabInputX();
	afx_msg void OnBnClickedGetBdtabInputY();
	afx_msg void OnBnClickedMvBdtabInputY();
	afx_msg void OnBnClickedGetBdtabOutputX();
	afx_msg void OnBnClickedMvBdtabOutputX();
	afx_msg void OnBnClickedGetBdtabOutputY();
	afx_msg void OnBnClickedMvBdtabOutputY();
	afx_msg void OnBnClickedGetSnedClaw2PkPos();
	afx_msg void OnBnClickedMvSnedClaw2PkPos();
	afx_msg void OnBnClickedGetSendClaw2OutPos();
	afx_msg void OnBnClickedMvSendClaw2OutPos();
	afx_msg void OnBnClickedGetBaPickPos();
	afx_msg void OnBnClickedMvBaPickPos();
	afx_msg void OnBnClickedGetBaPickPre();
	afx_msg void OnBnClickedMvBaPickPre();
	afx_msg void OnBnClickedGetBaBondPos();
	afx_msg void OnBnClickedMvBaBondPos();
	afx_msg void OnBnClickedGetBaBondPre();
	afx_msg void OnBnClickedMvBaBondPre();
	afx_msg void OnBnClickedGetBaClearPre();
	afx_msg void OnBnClickedMvBaClearPre();
	afx_msg void OnBnClickedGetBzPickPos();
	afx_msg void OnBnClickedMvBzPickPos();
	afx_msg void OnBnClickedGetBzPickReset();
	afx_msg void OnBnClickedMvBzPickReset();
	afx_msg void OnBnClickedGetBzPickDivStep();
	afx_msg void OnBnClickedMvBzPickDivStep();
	afx_msg void OnBnClickedGetBzBondPos();
	afx_msg void OnBnClickedMvBzBondPos();
	afx_msg void OnBnClickedGetBzBondReset();
	afx_msg void OnBnClickedMvBzBondReset();
	afx_msg void OnBnClickedGetBzBondDivStep();
	afx_msg void OnBnClickedMvBzBondDivStep();
	afx_msg void OnBnClickedGetEjpPickPos();
	afx_msg void OnBnClickedMvEjpPickPos();
	afx_msg void OnBnClickedGetEjpReset();
	afx_msg void OnBnClickedMvEjpReset();
	CButton m_Chk_Db_Collect;
	CButton mChk_DbLog;
	//DlgUiJogMvTo d_DlgUiJogMvTo;
	afx_msg void OnBnClickedChkDbLog();
	afx_msg void OnBnClickedChkDbColloect();
public:
	void Update_UI();
	afx_msg void OnBnClickedGetBdtabPrepOutputX();
	afx_msg void OnBnClickedMvBdtabPrepOutputX();
	afx_msg void OnBnClickedGetBdtabPrepOutputY();
	afx_msg void OnBnClickedMvBdtabPrepOutputY();
	afx_msg void OnBnClickedGetWfChangeX();
	afx_msg void OnBnClickedMvWfChangeX();
	afx_msg void OnBnClickedGetWfChangeY();
	afx_msg void OnBnClickedMvWfChangeY();
	afx_msg void OnBnClickedGetWfJlRPos();
	afx_msg void OnBnClickedMvWfJlRPos();
	afx_msg void OnBnClickedBtnBdSpPk2Pos();
	afx_msg void OnBnClickedBtnBdSpPk1Pos();
	afx_msg void OnBnClickedGetBdtabPrepInputX();
	afx_msg void OnBnClickedMvBdtabPrepInputX();
	afx_msg void OnBnClickedGetBdtabPrepInputY();
	afx_msg void OnBnClickedMvBdtabPrepInputY();

	afx_msg void OnBnClickedGetSendClaw2SafePos();
	afx_msg void OnBnClickedMvSendClaw2SafePos();
	afx_msg void OnBnClickedGetWfChangeX2();
	afx_msg void OnBnClickedMvWfChangeX2();
	afx_msg void OnBnClickedGetWfChangeY2();
	afx_msg void OnBnClickedMvWfChangeY2();
	afx_msg void OnBnClickedBtnTestExp();
	BOOL m_bSetTmpExp;// 临时曝光
};
