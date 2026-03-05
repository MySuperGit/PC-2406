#pragma once

#include "IoCheckButton.h"

// DlgSysOven 对话框

class DlgSysOven : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgSysOven)

	vector<int>		m_VecBtnID;
	int					m_iMaxBtn;
	CButtonEx* m_pAllBtn;

	CMyColorSmartEdit m_EditMagzLayersR;// 右料盒层数
	CMyColorSmartEdit m_EditMagzCurSoltR;//--- 右料盒当前层数
	CMyColorSmartEdit m_EditMagzStepR;//--- 右料盒层间距
	CMyColorSmartEdit m_EditMagzFirstPosR;//--- 右料盒首层 pos
	CMyColorSmartEdit m_EditMagzLastPosR;//--- 右料盒尾层 pos
	CMyColorSmartEdit m_EditMagzLoadPosR;//--- 右料盒加载高度
	CMyColorSmartEdit m_EditMagzLoadBackPosR;//--- 右料盒加载回退高度
	CMyColorSmartEdit m_EditMagzOutPosR;//--- 右料盒排出高度
	CMyColorSmartEdit m_EditMagzOutBackPosR;//--- 右料盒排出回退高度
	CMyColorSmartEdit m_EditMagYUnLoadPkPosR;//--- 右料盒排出取料Y位置
	CMyColorSmartEdit m_EditMagYUnLoadOutPosR;//--- 右料盒排出Y位置
	CMyColorSmartEdit m_EditMagzUnLockPosR;//--- 右料盒排出解锁高度
	CMyColorSmartEdit m_EditMagPushXStartPosR;//--- 右料盒推料X开始位置
	CMyColorSmartEdit m_EditMagPushXEndPosR;//--- 右料盒推料X结束位置

	// 分离爪Y位置
	CMyColorSmartEdit m_EditSmOutPkPos;// 取石墨位置
	CMyColorSmartEdit m_EditSmOutPutPos;// 放石墨位置
	CMyColorSmartEdit m_EditStripOutPkPos;// 取料片位置
	CMyColorSmartEdit m_EditStripOutPutPos;// 放料片位置

	// 进炉X轴位置
	CMyColorSmartEdit m_EditOvenInReadyPos;// 准备位置
	CMyColorSmartEdit m_EditOvenInPressPos;// 压料位置
	CMyColorSmartEdit m_EditOvenInStartPos;// 开始位置
	CMyColorSmartEdit m_EditOvenInEndPos;// 结束位置

	// 出炉X轴位置
	CMyColorSmartEdit m_EditOvenOutStartPos;// 开始位置
	CMyColorSmartEdit m_EditOvenOutEndPos;// 结束位置

	// 烤炉设置
	CMyColorSmartEdit m_EditOvenXStartPos;// 烤炉X开始位置
	CMyColorSmartEdit m_EditOvenXEndPos;// 烤炉X结束位置
	CMyColorSmartEdit m_EditOvenZUpPos;// 烤炉Z上位
	CMyColorSmartEdit m_EditOvenZDownPos;// 烤炉Z下位
	CMyColorSmartEdit m_EditOvenLoopTime;// 循环时间


	// 输出
	CIoCheckButton m_ChkOvenInSyn;// 进炉气缸
	CIoCheckButton m_ChkOvenOutSyn; // 出炉气缸

	CIoCheckButton m_ChkSmClawLRSyn; // 石墨爪左右气缸
	CIoCheckButton m_ChkSmClawSyn;// 石墨爪上下气缸
	CIoCheckButton m_ChkSmClawVac; // 石墨爪真空

	CIoCheckButton m_ChkSeparateClawTripSyn; // 分离爪取料气缸
	CIoCheckButton m_ChkSeparateClawTripVac; // 分离爪取料真空
	CIoCheckButton m_ChkSeparateClawSmSyn; // 分离爪取盘气缸
	CIoCheckButton m_ChkSeparateClawSmVac; // 分离爪取盘真空

	CIoCheckButton m_ChkRMagLockSyn; // 料盒固定气缸
	

public:
	DlgSysOven(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgSysOven();

// 对话框数据
	enum { IDD = IDD_SYS_OVEN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void Update_UI();

public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedGetSmOutPkPos();
	afx_msg void OnBnClickedMvSmOutPkPos();
	afx_msg void OnBnClickedGetSmOutPutPos();
	afx_msg void OnBnClickedMvSmOutPutPos();
	afx_msg void OnBnClickedGetStripOutPkPos();
	afx_msg void OnBnClickedMvStripOutPkPos();
	afx_msg void OnBnClickedGetStripOutPutPos();
	afx_msg void OnBnClickedMvStripOutPutPos();
	afx_msg void OnBnClickedGetOvenInReadyPos();
	afx_msg void OnBnClickedMvOvenInReadyPos();
	afx_msg void OnBnClickedGetOvenInPressPos();
	afx_msg void OnBnClickedMvOvenInPressPos();
	afx_msg void OnBnClickedGetOvenInStartPos();
	afx_msg void OnBnClickedMvOvenInStartPos();
	afx_msg void OnBnClickedGetOvenInEndPos();
	afx_msg void OnBnClickedMvOvenInEndPos();
	afx_msg void OnBnClickedGetOvenOutStartPos();
	afx_msg void OnBnClickedMvOvenOutStartPos();
	afx_msg void OnBnClickedGetOvenOutEndPos();
	afx_msg void OnBnClickedMvOvenOutEndPos();
	afx_msg void OnBnClickedGetOvenXStartPos();
	afx_msg void OnBnClickedMvOvenXStartPos();
	afx_msg void OnBnClickedGetOvenXEndPos();
	afx_msg void OnBnClickedMvOvenXEndPos();
	afx_msg void OnBnClickedGetOvenZUpPos();
	afx_msg void OnBnClickedMvOvenZUpPos();
	afx_msg void OnBnClickedGetOvenZDnPos();
	afx_msg void OnBnClickedMvOvenZDnPos();

	afx_msg void OnBnClickedGetStepR();// 计算间距
	afx_msg void OnBnClickedBtnSlotPreR();// 上一层
	afx_msg void OnBnClickedBtnSlotNextR();// 下一层
	afx_msg void OnBnClickedGetRmagZFirstpos();// 右料盒首层
	afx_msg void OnBnClickedMvRmagZFirstpos();
	afx_msg void OnBnClickedGetRmagZLastpos();// 右料盒尾层位置
	afx_msg void OnBnClickedMvRmagZLastpos();
	afx_msg void OnBnClickedGetRmagZLoadpos();// 右料盒加载高度
	afx_msg void OnBnClickedMvRmagZLoadpos();
	afx_msg void OnBnClickedGetRmagZLoadBackpos();// 右料盒加载回退高度
	afx_msg void OnBnClickedMvRmagZLoadBackpos();
	afx_msg void OnBnClickedGetRmagZUnloadpos();//右料盒排出高度
	afx_msg void OnBnClickedMvRmagZUnloadpos();
	afx_msg void OnBnClickedGetRmagZUnloadBackpos();//右料盒排出回退高度
	afx_msg void OnBnClickedMvRmagZUnloadBackpos();
	afx_msg void OnBnClickedGetRmagYUnloadPk();//右料盒排出取料Y位置
	afx_msg void OnBnClickedMvRmagYUnloadPk();
	afx_msg void OnBnClickedGetRmagYUnloadOut();//右料盒排出Y位置
	afx_msg void OnBnClickedMvRmagYUnloadOut();
	afx_msg void OnBnClickedGetRmagZUnlockPos();//--- 右料盒排出解锁高度
	afx_msg void OnBnClickedMvRmagZUnlockPos();
	afx_msg void OnBnClickedGetRmagPushXStartPos();
	afx_msg void OnBnClickedMvRmagPushXStartPos();
	afx_msg void OnBnClickedGetRmagPushXEndPos();
	afx_msg void OnBnClickedMvRmagPushXEndPos();
};
