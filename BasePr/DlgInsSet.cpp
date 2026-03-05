// DlgInsSet.cpp : 实现文件
//

#include "stdafx.h"
#include "BasePr.h"
#include "DlgInsSet.h"
#include "afxdialogex.h"
#include "ins.h"
#include "PRPara.h"
#include <math.h>
#include "Algthms.h"
// DlgInsSet 对话框

IMPLEMENT_DYNAMIC(DlgInsSet, CDialogBaseEx)

DlgInsSet::DlgInsSet(CWnd* pParent /*=NULL*/)
	: CDialogBaseEx(DlgInsSet::IDD, pParent)
	, m_iRadioCalEpSel(0)
{
	m_pRadioEph = NULL;
	m_pRadioEpxy = NULL;
	m_bFirstCaled  = FALSE;
	m_bSecondCaled = FALSE;

	m_bFirstGet = FALSE;
	m_bSecondGet = FALSE;

	pMtrX = NULL;
	pMtrY = NULL;
	pMtrZ = NULL;

	pMtrEpX1 = NULL;
	pMtrEpX2 = NULL;
	pMtrEpY1 = NULL;
	pMtrEpY2 = NULL;

	m_DirX = -1;
	m_DirY = -1;
}

DlgInsSet::~DlgInsSet()
{
}

void DlgInsSet::DoDataExchange(CDataExchange* pDX)
{
	CDialogBaseEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgInsSet, CDialogBaseEx)
	ON_BN_CLICKED(IDC_BTN_OK, &DlgInsSet::OnBnClickedBtnOk)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_LIGHT_DEC, &DlgInsSet::OnBnClickedBtnLightDec)
	ON_BN_CLICKED(IDC_BTN_LIGHT_INC, &DlgInsSet::OnBnClickedBtnLightInc)
	ON_BN_CLICKED(IDC_BTN_EXP_DEC, &DlgInsSet::OnBnClickedBtnExpDec)
	ON_BN_CLICKED(IDC_BTN_EXP_INC, &DlgInsSet::OnBnClickedBtnExpInc)
	ON_BN_CLICKED(IDC_BTN_GAIN_DEC, &DlgInsSet::OnBnClickedBtnGainDec)
	ON_BN_CLICKED(IDC_BTN_GAIN_INC, &DlgInsSet::OnBnClickedBtnGainInc)
	ON_BN_CLICKED(IDC_BTN_SCORE_DEC, &DlgInsSet::OnBnClickedBtnScoreDec)
	ON_BN_CLICKED(IDC_BTN_SCORE_INC, &DlgInsSet::OnBnClickedBtnScoreInc)
	ON_BN_CLICKED(IDC_BTN_MOD_WIDTH_DEC, &DlgInsSet::OnBnClickedBtnModWidthDec)
	ON_BN_CLICKED(IDC_BTN_MOD_WIDTH_INC, &DlgInsSet::OnBnClickedBtnModWidthInc)
	ON_BN_CLICKED(IDC_BTN_MOD_HEIGHT_DEC, &DlgInsSet::OnBnClickedBtnModHeightDec)
	ON_BN_CLICKED(IDC_BTN_MOD_HEIGHT_INC, &DlgInsSet::OnBnClickedBtnModHeightInc)
	ON_BN_CLICKED(IDC_BTN_ROI_WIDTH_DEC, &DlgInsSet::OnBnClickedBtnRoiWidthDec)
	ON_BN_CLICKED(IDC_BTN_ROI_WIDTH_INC, &DlgInsSet::OnBnClickedBtnRoiWidthInc)
	ON_BN_CLICKED(IDC_BTN_ROI_HEIGHT_DEC, &DlgInsSet::OnBnClickedBtnRoiHeightDec)
	ON_BN_CLICKED(IDC_BTN_ROI_HEIGHT_INC, &DlgInsSet::OnBnClickedBtnRoiHeightInc)
	ON_BN_CLICKED(IDC_BTN_CREATE_MOD, &DlgInsSet::OnBnClickedBtnCreateMod)
	ON_BN_CLICKED(IDC_BRN_INS_MOD, &DlgInsSet::OnBnClickedBrnInsMod)
	ON_BN_CLICKED(IDC_BTN_CAL_MOD, &DlgInsSet::OnBnClickedBtnCalMod)
	ON_BN_CLICKED(IDC_BTN_START_CAL, &DlgInsSet::OnBnClickedBtnStartCal)
	ON_BN_CLICKED(IDC_BTN_CAL_FIRST, &DlgInsSet::OnBnClickedBtnCalFirst)
	ON_BN_CLICKED(IDC_BTN_CAL_SECOND, &DlgInsSet::OnBnClickedBtnCalSecond)
	ON_BN_CLICKED(IDC_BTN_CAL, &DlgInsSet::OnBnClickedBtnCal)
	ON_BN_CLICKED(IDC_BTN_END_CAL, &DlgInsSet::OnBnClickedBtnEndCal)
	ON_BN_CLICKED(IDC_BTN_NOZZLE_GET, &DlgInsSet::OnBnClickedBtnNozzleGet)
	ON_BN_CLICKED(IDC_BTN_NOZZLE_MV, &DlgInsSet::OnBnClickedBtnNozzleMv)
	ON_BN_CLICKED(IDC_BTN_CAM_GET, &DlgInsSet::OnBnClickedBtnCamGet)
	ON_BN_CLICKED(IDC_BTN_CAM_MV, &DlgInsSet::OnBnClickedBtnCamMv)
	ON_BN_CLICKED(IDC_BNT_OFFSET_GET, &DlgInsSet::OnBnClickedBntOffsetGet)
	ON_MESSAGE(WM_USER_END_EDIT,&DlgInsSet::OnEndEdit)
	ON_BN_CLICKED(IDC_BTN_NOZZLE_GET2, &DlgInsSet::OnBnClickedBtnNozzleGet2)
	ON_BN_CLICKED(IDC_BTN_NOZZLE_MV2, &DlgInsSet::OnBnClickedBtnNozzleMv2)
	ON_BN_CLICKED(IDC_BTN_CAM_GET2, &DlgInsSet::OnBnClickedBtnCamGet2)
	ON_BN_CLICKED(IDC_BTN_CAM_MV2, &DlgInsSet::OnBnClickedBtnCamMv2)
	ON_BN_CLICKED(IDC_BNT_OFFSET_GET2, &DlgInsSet::OnBnClickedBntOffsetGet2)
	ON_BN_CLICKED(IDC_BTN_CAL_MOD2, &DlgInsSet::OnBnClickedBtnCalMod2)
	ON_BN_CLICKED(IDC_CHK_FIND_MODE, &DlgInsSet::OnBnClickedChkFindMode)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_EDIT_MOD, &DlgInsSet::OnBnClickedBtnEditMod)
	ON_BN_CLICKED(IDC_BTN_SAVE_IMG, &DlgInsSet::OnBnClickedBtnSaveImg)
	ON_BN_CLICKED(IDC_BTN_PREP_IMG, &DlgInsSet::OnBnClickedBtnPrepImg)
	ON_BN_CLICKED(IDC_BTN_NEXT_IMG, &DlgInsSet::OnBnClickedBtnNextImg)
	ON_BN_CLICKED(IDC_CHK_ENABLE_INKDOT, &DlgInsSet::OnBnClickedChkEnableInkdot)
	ON_BN_CLICKED(IDC_BTN_SET_INKDOT, &DlgInsSet::OnBnClickedBtnSetInkdot)
	ON_BN_CLICKED(IDC_CHK_INKDOT_VIEW, &DlgInsSet::OnBnClickedChkInkdotView)
	ON_BN_CLICKED(IDC_BTN_CENT_X_OFFSET_DEC, &DlgInsSet::OnBnClickedBtnCentXOffsetDec)
	ON_BN_CLICKED(IDC_BTN_CENT_X_OFFSET_INC, &DlgInsSet::OnBnClickedBtnCentXOffsetInc)
	ON_BN_CLICKED(IDC_BTN_CENT_Y_OFFSET_DEC, &DlgInsSet::OnBnClickedBtnCentYOffsetDec)
	ON_BN_CLICKED(IDC_BTN_CENT_Y_OFFSET_INC, &DlgInsSet::OnBnClickedBtnCentYOffsetInc)
	ON_BN_CLICKED(IDC_RADIO_EPH, &DlgInsSet::OnBnClickedRadioEph)
	ON_BN_CLICKED(IDC_RADIO_EPXY, &DlgInsSet::OnBnClickedRadioEpxy)
	
END_MESSAGE_MAP()


// DlgInsSet 消息处理程序
void DlgInsSet::UpDateLan()
{
	int nLan = DataSwapSys(2,SWAPDATA_LAN_ID,0);
	if (LANG_ENG == nLan)
	{
		SetWindowText("PR Settings");

		// 芯片亮度检测
		GetDlgItem(IDC_STATIC_INKDOT)->SetWindowText("Brightness Check");
		GetDlgItem(IDC_CHK_ENABLE_INKDOT)->SetWindowText("Open Brightness Chk");
		GetDlgItem(IDC_STATIC_INKDOT_OFF_X)->SetWindowText("X Offset");
		GetDlgItem(IDC_STATIC_INKDOT_OFF_Y)->SetWindowText("Y Offset");
		GetDlgItem(IDC_STATIC_INKDOT_MIN_AREA)->SetWindowText("Min Area");
		GetDlgItem(IDC_STATIC_INKDOT_THRESHOLD)->SetWindowText("Brightness");

		GetDlgItem(IDC_BTN_SET_INKDOT)->SetWindowText("Save");
		GetDlgItem(IDC_CHK_INKDOT_VIEW)->SetWindowText("Look Brightness");

		
		GetDlgItem(IDC_STATIC_LIGHT)->SetWindowText("LIGHT");// 光源
		GetDlgItem(IDC_STATIC_EXP)->SetWindowText("EXP");// 曝光
		GetDlgItem(IDC_STATIC_GAIN)->SetWindowText("GAIN");// 增益
		GetDlgItem(IDC_STATIC_SCORE)->SetWindowText("SCORE");// 分数

		
		// 相机参数设置
		GetDlgItem(IDC_STATIC_GRP_PARA)->SetWindowText("Camera Param");//相机参数
		
		GetDlgItem(IDC_STATIC_LIGHT)->SetWindowText("LIGHT");// 光源
		GetDlgItem(IDC_STATIC_EXP)->SetWindowText("EXP");// 曝光
		GetDlgItem(IDC_STATIC_GAIN)->SetWindowText("GAIN");// 增益
		GetDlgItem(IDC_STATIC_SCORE)->SetWindowText("SCORE");// 分数

		// 样本大小
		GetDlgItem(IDC_STATIC_GRP_TP)->SetWindowText("PR Area");// 样本大小
		GetDlgItem(IDC_STATIC_TP_H)->SetWindowText("WIDTH");// 宽度
		GetDlgItem(IDC_STATIC_TPW)->SetWindowText("HEIGHT");// 高度

		// 识别区域
		GetDlgItem(IDC_STATIC_GRP_ROI)->SetWindowText("Search Area");// 识别区域
		GetDlgItem(IDC_STATIC_ROI_H)->SetWindowText("WIDTH");// 宽度
		GetDlgItem(IDC_STATIC_ROI_W)->SetWindowText("HEIGHT");// 高度

		// 几何识别模式
		GetDlgItem(IDC_CHK_FIND_MODE)->SetWindowText("Geometry Model");// 几何识别模式
		GetDlgItem(IDC_BTN_CREATE_MOD)->SetWindowText("CREATE");// 创建模型
		GetDlgItem(IDC_BTN_EDIT_MOD)->SetWindowText("MODIFY");// 编辑模型
		GetDlgItem(IDC_BRN_INS_MOD)->SetWindowText("SREACH");// 识别模型
		GetDlgItem(IDC_BTN_CAL_MOD)->SetWindowText("CAL");// 定位模型
		GetDlgItem(IDC_BTN_CAL_MOD2)->SetWindowText("MVTO");// 至模型位
		GetDlgItem(IDC_BTN_SAVE_IMG)->SetWindowText("SAVE");// 保存图片

		// 相机标定
		GetDlgItem(IDC_STATIC_GRP_CAL)->SetWindowText("Camera calibration");// 相机标定
		GetDlgItem(IDC_BTN_START_CAL)->SetWindowText("START");// 开始标定
		GetDlgItem(IDC_BTN_CAL_FIRST)->SetWindowText("FIRST");// 第一点
		GetDlgItem(IDC_BTN_CAL_SECOND)->SetWindowText("SECOND");// 第二点
		GetDlgItem(IDC_BTN_CAL)->SetWindowText("CAL");// 计算
		GetDlgItem(IDC_BTN_END_CAL)->SetWindowText("FINISH");// 结束
		GetDlgItem(IDC_RADIO_EPH)->SetWindowText("EP TABLE");// 点胶台
		GetDlgItem(IDC_RADIO_EPXY)->SetWindowText("EP HEADER");// 点胶头

		GetDlgItem(IDC_STATIC_PT1)->SetWindowText("PT1");// 第一点坐标
		GetDlgItem(IDC_STATIC_PT2)->SetWindowText("PT2");// 第二点坐标

		GetDlgItem(IDC_STATIC_CAL_RLT)->SetWindowText("RESULTS");// 标定结果
		GetDlgItem(IDC_STATIC_CUR)->SetWindowText("Curr Value");// 当前值

		// 中心偏移
		GetDlgItem(IDC_STATIC_GRP_ROI2)->SetWindowText("Center Offset");//中心偏移
		GetDlgItem(IDC_STATIC_ROI_H2)->SetWindowText("X Offset");// X偏移
		GetDlgItem(IDC_STATIC_ROI_W2)->SetWindowText("Y Offset");// Y偏移

		// 相机吸嘴偏移设置
		GetDlgItem(IDC_STATIC_CAM)->SetWindowText("Camera&&Nozzle Offset");//相机吸嘴偏移设置
		if (eCCD_EP1 == ccdid || eCCD_EP2 == ccdid )
		{
			GetDlgItem(IDC_STATIC_CAM_C)->SetWindowText("EP Center");// 点胶中心
		}
		else
		{
			GetDlgItem(IDC_STATIC_CAM_C)->SetWindowText("NZ Center");// 吸嘴中心
		}

		GetDlgItem(IDC_STATIC_NZ_C)->SetWindowText("CAM Center");// 相机中心
		GetDlgItem(IDC_STATIC_OFFSET)->SetWindowText("Offset");// 偏移

		GetDlgItem(IDC_BTN_NOZZLE_GET)->SetWindowText("Get");// 获取
		GetDlgItem(IDC_BTN_NOZZLE_MV)->SetWindowText("MV");// 移动
		GetDlgItem(IDC_BTN_CAM_GET)->SetWindowText("Get");// 获取
		GetDlgItem(IDC_BTN_CAM_MV)->SetWindowText("MV");// 移动
		GetDlgItem(IDC_BNT_OFFSET_GET)->SetWindowText("CAL");// 计算

		GetDlgItem(IDC_BTN_OK)->SetWindowText("OK");// 确定
	}
	else
	{
		SetWindowText("模型参数设置");

		GetDlgItem(IDC_STATIC_INKDOT)->SetWindowText("亮度检测");
		GetDlgItem(IDC_CHK_ENABLE_INKDOT)->SetWindowText("开启亮度检测");
		GetDlgItem(IDC_STATIC_INKDOT_OFF_X)->SetWindowText("偏移X");
		GetDlgItem(IDC_STATIC_INKDOT_OFF_Y)->SetWindowText("偏移Y");
		GetDlgItem(IDC_STATIC_INKDOT_MIN_AREA)->SetWindowText("最小面积");
		GetDlgItem(IDC_STATIC_INKDOT_THRESHOLD)->SetWindowText("亮度阈值");

		GetDlgItem(IDC_BTN_SET_INKDOT)->SetWindowText("参数设置");
		GetDlgItem(IDC_CHK_INKDOT_VIEW)->SetWindowText("查看亮度");

		// 相机参数设置
		GetDlgItem(IDC_STATIC_GRP_PARA)->SetWindowText("相机参数");//相机参数

		GetDlgItem(IDC_STATIC_LIGHT)->SetWindowText("光源");// 光源
		GetDlgItem(IDC_STATIC_EXP)->SetWindowText("曝光");// 曝光
		GetDlgItem(IDC_STATIC_GAIN)->SetWindowText("增益");// 增益
		GetDlgItem(IDC_STATIC_SCORE)->SetWindowText("分数");// 分数

		// 样本大小
		GetDlgItem(IDC_STATIC_GRP_TP)->SetWindowText("样本大小");// 样本大小
		GetDlgItem(IDC_STATIC_TP_H)->SetWindowText("宽度");// 宽度
		GetDlgItem(IDC_STATIC_TPW)->SetWindowText("高度");// 高度

		// 识别区域
		GetDlgItem(IDC_STATIC_GRP_ROI)->SetWindowText("识别区域");// 识别区域
		GetDlgItem(IDC_STATIC_ROI_H)->SetWindowText("宽度");// 宽度
		GetDlgItem(IDC_STATIC_ROI_W)->SetWindowText("高度");// 高度

		// 几何识别模式
		GetDlgItem(IDC_CHK_FIND_MODE)->SetWindowText("几何识别模式");// 几何识别模式
		GetDlgItem(IDC_BTN_CREATE_MOD)->SetWindowText("创建模型");// 创建模型
		GetDlgItem(IDC_BTN_EDIT_MOD)->SetWindowText("编辑模型");// 编辑模型
		GetDlgItem(IDC_BRN_INS_MOD)->SetWindowText("识别模型");// 识别模型
		GetDlgItem(IDC_BTN_CAL_MOD)->SetWindowText("定位模型");// 定位模型
		GetDlgItem(IDC_BTN_CAL_MOD2)->SetWindowText("至模型位");// 至模型位
		GetDlgItem(IDC_BTN_SAVE_IMG)->SetWindowText("保存图片");// 保存图片

		// 相机标定
		GetDlgItem(IDC_STATIC_GRP_CAL)->SetWindowText("相机标定");// 相机标定
		GetDlgItem(IDC_BTN_START_CAL)->SetWindowText("开始标定");// 开始标定
		GetDlgItem(IDC_BTN_CAL_FIRST)->SetWindowText("第一点");// 第一点
		GetDlgItem(IDC_BTN_CAL_SECOND)->SetWindowText("第二点");// 第二点
		GetDlgItem(IDC_BTN_CAL)->SetWindowText("计算");// 计算
		GetDlgItem(IDC_BTN_END_CAL)->SetWindowText("结束");// 结束
		GetDlgItem(IDC_RADIO_EPH)->SetWindowText("点胶台");// 点胶台
		GetDlgItem(IDC_RADIO_EPXY)->SetWindowText("点胶头");// 点胶头

		GetDlgItem(IDC_STATIC_PT1)->SetWindowText("第一点坐标");// 第一点坐标
		GetDlgItem(IDC_STATIC_PT2)->SetWindowText("第二点坐标");// 第二点坐标

		GetDlgItem(IDC_STATIC_CAL_RLT)->SetWindowText("标定结果");// 标定结果
		GetDlgItem(IDC_STATIC_CUR)->SetWindowText("当前值");// 当前值

		// 中心偏移
		GetDlgItem(IDC_STATIC_GRP_ROI2)->SetWindowText("中心偏移");//中心偏移
		GetDlgItem(IDC_STATIC_ROI_H2)->SetWindowText("X偏移");// X偏移
		GetDlgItem(IDC_STATIC_ROI_W2)->SetWindowText("Y偏移");// Y偏移

		// 相机吸嘴偏移设置
		GetDlgItem(IDC_STATIC_CAM)->SetWindowText("相机吸嘴偏移设置");//相机吸嘴偏移设置
		if (eCCD_EP1 == ccdid || eCCD_EP2 == ccdid )
		{
			GetDlgItem(IDC_STATIC_CAM_C)->SetWindowText("点胶中心");// 点胶中心
		}
		else
		{
			GetDlgItem(IDC_STATIC_CAM_C)->SetWindowText("吸嘴中心");// 吸嘴中心
		}

		GetDlgItem(IDC_STATIC_NZ_C)->SetWindowText("相机中心");// 相机中心
		GetDlgItem(IDC_STATIC_OFFSET)->SetWindowText("偏移");// 偏移

		GetDlgItem(IDC_BTN_NOZZLE_GET)->SetWindowText("获取");// 获取
		GetDlgItem(IDC_BTN_NOZZLE_MV)->SetWindowText("移动");// 移动
		GetDlgItem(IDC_BTN_CAM_GET)->SetWindowText("获取");// 获取
		GetDlgItem(IDC_BTN_CAM_MV)->SetWindowText("移动");// 移动
		GetDlgItem(IDC_BNT_OFFSET_GET)->SetWindowText("计算");// 计算

		GetDlgItem(IDC_BTN_OK)->SetWindowText("确定");// 确定
	}
}

BOOL DlgInsSet::OnInitDialog()
{
	CDialogBaseEx::OnInitDialog();
	UpDateLan();
	// TODO:  在此添加额外的初始化
	//MoveWindow(0,0,1920,1080);
	CenterWindow(NULL);
	GetDlgItem(IDC_STATIC_PIC)->MoveWindow(0,0,640,480);
	m_ImageView.Create(GetDlgItem(IDC_STATIC_PIC),640,480);
	m_ImageView.SetID(ccdid,prid);

	GetDlgItem(IDC_STATIC_STS)->MoveWindow(10,490,630,30);

	
	
	m_pRadioEph = (CButton *)GetDlgItem(IDC_RADIO_EPH);
	m_pRadioEpxy = (CButton *)GetDlgItem(IDC_RADIO_EPXY);
	if (m_pRadioEph && m_pRadioEpxy)// 点胶校准 [2022-11-28 Pizhufan]
	{
		m_pRadioEph->SetCheck(1);
		if (!pMtrEpX1 && !pMtrEpY1 && !pMtrEpX2 && !pMtrEpY2)
		{
			m_pRadioEph->ShowWindow(SW_HIDE);
			m_pRadioEpxy->ShowWindow(SW_HIDE);
		}
		else
		{
			m_pRadioEph->ShowWindow(SW_SHOW);
			m_pRadioEpxy->ShowWindow(SW_SHOW);
		}
		/*else
		{
			if (!pMtrEpX1 && !pMtrEpY1 && !pMtrEpX2 && !pMtrEpY2)
			{
				m_pRadioEph->ShowWindow(SW_HIDE);
				m_pRadioEpxy->ShowWindow(SW_HIDE);
			}
		}*/
	}

	//TAB-X、TAB-Y、EPX1、EPY1、EPX2、EPY2、EPz1
	int h = 100;
	for (int i=0; i<7; i++)
	{
		d_UiJogMvTo[i].Create(DlgUiJogMvTo::IDD,this);
		d_UiJogMvTo[i].MoveWindow(1320,10+h*i,300,h);
	}
	
	if (!pMtrEpX1)
	{
		d_UiJogMvTo[2].ShowWindow(SW_HIDE);
	}

	if (!pMtrEpY1)
	{
		d_UiJogMvTo[3].ShowWindow(SW_HIDE);
	}

	if (!pMtrEpX2)
	{
		d_UiJogMvTo[4].ShowWindow(SW_HIDE);
	}

	if (!pMtrEpY2)
	{
		d_UiJogMvTo[5].ShowWindow(SW_HIDE);
	}

	if (!pMtrZ)
	{
		d_UiJogMvTo[6].ShowWindow(SW_HIDE);
	}


	m_EditLight.SubclassDlgItem(IDC_EDIT_LIGHT,this);
	m_EditExp.SubclassDlgItem(IDC_EDIT_EXP,this);
	m_EditGain.SubclassDlgItem(IDC_EDIT_GAIN,this);
	m_EditScore.SubclassDlgItem(IDC_EDIT_SCORE,this);

	m_EditModWidth.SubclassDlgItem(IDC_EDIT_MOD_WIDTH,this);
	m_EditModeHeight.SubclassDlgItem(IDC_EDIT_MOD_HEIGHT,this);
	m_EditRoiWidth.SubclassDlgItem(IDC_EDIT_ROI_WIDTH,this);
	m_EditRoiHeight.SubclassDlgItem(IDC_EDIT_ROI_HEIGHT,this);

	m_BtnLightDec.SubclassDlgItem(IDC_BTN_LIGHT_DEC,this);
	m_BtnLightInc.SubclassDlgItem(IDC_BTN_LIGHT_INC,this);
	m_BtnExpDec.SubclassDlgItem(IDC_BTN_EXP_DEC,this);
	m_BtnExpInc.SubclassDlgItem(IDC_BTN_EXP_INC,this);
	m_BtnGainDec.SubclassDlgItem(IDC_BTN_GAIN_DEC,this);
	m_BtnGainInc.SubclassDlgItem(IDC_BTN_GAIN_INC,this);
	m_BtnScoreDec.SubclassDlgItem(IDC_BTN_SCORE_DEC,this);
	m_BtnScoreInc.SubclassDlgItem(IDC_BTN_SCORE_INC,this);
	m_BtnModWidthDec.SubclassDlgItem(IDC_BTN_MOD_WIDTH_DEC,this);
	m_BtnModWidthInc.SubclassDlgItem(IDC_BTN_MOD_WIDTH_INC,this);
	m_BtnModHeightDec.SubclassDlgItem(IDC_BTN_MOD_HEIGHT_DEC,this);
	m_BtnModHeightInc.SubclassDlgItem(IDC_BTN_MOD_HEIGHT_INC,this);
	m_BtnRoiWidthDec.SubclassDlgItem(IDC_BTN_ROI_WIDTH_DEC,this);
	m_BtnRoiWidthInc.SubclassDlgItem(IDC_BTN_ROI_WIDTH_INC,this);
	m_BtnRoiHeightDec.SubclassDlgItem(IDC_BTN_ROI_HEIGHT_DEC,this);
	m_BtnRoiHeightInc.SubclassDlgItem(IDC_BTN_ROI_HEIGHT_INC,this);

	m_BtnCreateMod.SubclassDlgItem(IDC_BTN_CREATE_MOD,this);
	m_BtnInsMod.SubclassDlgItem(IDC_BRN_INS_MOD,this);
	m_BtnCalMod.SubclassDlgItem(IDC_BTN_CAL_MOD,this);
	m_BtnMvToMod.SubclassDlgItem(IDC_BTN_CAL_MOD2,this);

	m_BtnStartCal.SubclassDlgItem(IDC_BTN_START_CAL,this);
	m_BtnCalFirst.SubclassDlgItem(IDC_BTN_CAL_FIRST,this);
	m_BtnCalSecond.SubclassDlgItem(IDC_BTN_CAL_SECOND,this);
	m_BtnCal.SubclassDlgItem(IDC_BTN_CAL,this);
	m_BtnEndCal.SubclassDlgItem(IDC_BTN_END_CAL,this);

	m_EditCal1X.SubclassDlgItem(IDC_EDIT_CAL1_X,this);
	m_EditCal1Y.SubclassDlgItem(IDC_EDIT_CAL1_Y,this);
	m_EditCal2X.SubclassDlgItem(IDC_EDIT_CAL2_X,this);
	m_EditCal2Y.SubclassDlgItem(IDC_EDIT_CAL2_Y,this);
	m_EditRx.SubclassDlgItem(IDC_EDIT_RX,this);
	m_EditRy.SubclassDlgItem(IDC_EDIT_RY,this);
	m_EditCurRx.SubclassDlgItem(IDC_EDIT_CUR_RX,this);
	m_EditCurRy.SubclassDlgItem(IDC_EDIT_CUR_RY,this);
	m_EditDirRx.SubclassDlgItem(IDC_EDIT_DIR_X,this);
	m_EditDirRy.SubclassDlgItem(IDC_EDIT_DIR_Y,this);

	m_EditNzX.SubclassDlgItem(IDC_EDIT_NOZZLE_X,this);
	m_EditNzY.SubclassDlgItem(IDC_EDIT_NOZZLE_Y,this);
	m_EditCamX.SubclassDlgItem(IDC_EDIT_CAM_X,this);
	m_EditCamY.SubclassDlgItem(IDC_EDIT_CAM_Y,this);
	m_EditOffX.SubclassDlgItem(IDC_EDIT_OFFSET_X,this);
	m_EditOffY.SubclassDlgItem(IDC_EDIT_OFFSET_Y,this);

	m_EditNzX2.SubclassDlgItem(IDC_EDIT_NOZZLE_X2,this);
	m_EditNzY2.SubclassDlgItem(IDC_EDIT_NOZZLE_Y2,this);
	m_EditCamX2.SubclassDlgItem(IDC_EDIT_CAM_X2,this);
	m_EditCamY2.SubclassDlgItem(IDC_EDIT_CAM_Y2,this);
	m_EditOffX2.SubclassDlgItem(IDC_EDIT_OFFSET_X2,this);
	m_EditOffY2.SubclassDlgItem(IDC_EDIT_OFFSET_Y2,this);

	m_BtnNzGet.SubclassDlgItem(IDC_BTN_NOZZLE_GET,this);
	m_BtnNzMv.SubclassDlgItem(IDC_BTN_CAM_GET,this);
	m_BtnCamGet.SubclassDlgItem(IDC_BTN_NOZZLE_MV,this);
	m_BtnCamMv.SubclassDlgItem(IDC_BTN_CAM_MV,this);
	m_BtnOffsetGet.SubclassDlgItem(IDC_BNT_OFFSET_GET,this);

	m_BtnNzGet2.SubclassDlgItem(IDC_BTN_NOZZLE_GET2,this);
	m_BtnNzMv2.SubclassDlgItem(IDC_BTN_CAM_GET2,this);
	m_BtnCamGet2.SubclassDlgItem(IDC_BTN_NOZZLE_MV2,this);
	m_BtnCamMv2.SubclassDlgItem(IDC_BTN_CAM_MV2,this);
	m_BtnOffsetGet2.SubclassDlgItem(IDC_BNT_OFFSET_GET2,this);

	m_BtnEditMod.SubclassDlgItem(IDC_BTN_EDIT_MOD,this);
	m_BtnSaveImg.SubclassDlgItem(IDC_BTN_SAVE_IMG,this);

	m_BtnOk.SubclassDlgItem(IDC_BTN_OK,this);

	m_BtnCentXOffsetDec.SubclassDlgItem(IDC_BTN_CENT_X_OFFSET_DEC, this);
	m_BtnCentXOffsetInc.SubclassDlgItem(IDC_BTN_CENT_X_OFFSET_INC, this);
	m_BtnCentYOffsetDec.SubclassDlgItem(IDC_BTN_CENT_Y_OFFSET_DEC, this);
	m_BtnCentYOffsetInc.SubclassDlgItem(IDC_BTN_CENT_Y_OFFSET_INC, this);

	m_BtnSetInkDot.SubclassDlgItem(IDC_BTN_SET_INKDOT, this);
	m_EditInkDotOffX.SubclassDlgItem(IDC_EDIT_INKDOT_OFF_X, this);
	m_EditInkDotOffY.SubclassDlgItem(IDC_EDIT_INKDOT_OFF_Y, this);
	m_EditInkDotMinArea.SubclassDlgItem(IDC_EDIT_INKDOT_MIN_AREA, this);
	m_EditInkDotThreshold.SubclassDlgItem(IDC_EDIT_INKDOT_THRESHOLD, this);

	m_EditCentXOffset.SubclassDlgItem(IDC_EDIT_CENT_X_OFFSET, this);
	m_EditCentYOffset.SubclassDlgItem(IDC_EDIT_CENT_Y_OFFSET, this);

	m_EditLight.SetParams(500000,0);
	m_EditExp.SetParams(100000,0);
	m_EditGain.SetParams(15,0);
	m_EditScore.SetParams(100,0);

	m_EditModWidth.SetParams(640,16);
	m_EditModeHeight.SetParams(480,16);
	m_EditRoiWidth.SetParams(640,16);
	m_EditRoiHeight.SetParams(480,16);

	m_EditInkDotOffX.SetParams(50, 1);
	m_EditInkDotOffY.SetParams(50, 1);
	m_EditInkDotMinArea.SetParams(1000, 1);
	m_EditInkDotThreshold.SetParams(255, 1);

	m_EditCentXOffset.SetParams(50, -50);
	m_EditCentYOffset.SetParams(50, -50);


	double dmax = 100000.0,dmin=-100000.0;
	m_EditCal1X.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCal1Y.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCal2X.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCal2Y.SetParams(dmax,dmin,_T("%.3f"));
	m_EditRx.SetParams(dmax,dmin,_T("%.6f"));
	m_EditRy.SetParams(dmax,dmin,_T("%.6f"));
	m_EditCurRx.SetParams(dmax,dmin,_T("%.6f"));
	m_EditCurRy.SetParams(dmax,dmin,_T("%.6f"));
	m_EditDirRx.SetParams(dmax,dmin,_T("%.3f"));
	m_EditDirRy.SetParams(dmax,dmin,_T("%.3f"));

	m_EditNzX.SetParams(dmax,dmin,_T("%.3f"));
	m_EditNzY.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCamX.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCamY.SetParams(dmax,dmin,_T("%.3f"));
	m_EditOffX.SetParams(dmax,dmin,_T("%.3f"));
	m_EditOffY.SetParams(dmax,dmin,_T("%.3f"));

	m_EditNzX2.SetParams(dmax,dmin,_T("%.3f"));
	m_EditNzY2.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCamX2.SetParams(dmax,dmin,_T("%.3f"));
	m_EditCamY2.SetParams(dmax,dmin,_T("%.3f"));
	m_EditOffX2.SetParams(dmax,dmin,_T("%.3f"));
	m_EditOffY2.SetParams(dmax,dmin,_T("%.3f"));

	CString str;
	//if (pMtrX&& pMtrY)
	//{
	//	str.Format("电机:%s_%s->模板编辑",pMtrX->GetMtrName(),pMtrY->GetMtrName());
	//	SetWindowText(str);
	//}
	//else
	//{
	//	if (pMtrX)
	//	{
	//		str.Format("电机:%s->模板编辑",pMtrX->GetMtrName());
	//		SetWindowText(str);
	//	}
	//	if (pMtrY)
	//	{
	//		str.Format("电机:%s->模板编辑",pMtrY->GetMtrName());
	//		SetWindowText(str);

	//	}
	//}
	
	SetTimer(1000, 50, 0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void DlgInsSet::OnBnClickedBtnOk()
{
	OnOK();
}

void DlgInsSet::SetID( eCCDName ccd,ePRName pr,CBaseMotor* x,CBaseMotor* y , CBaseMotor* z, COutPWM* pLight,double cenR,double cenX,double cenY)
{
	ccdid = ccd;
	prid = pr;
	pMtrX = x;
	pMtrY = y;
	pMtrZ = z;
	pPwm = pLight;

	
	m_ImageView.SetMtr(pMtrX,pMtrY);
	m_ImageView.SetIsRuning(FALSE);
	m_ImageView.SetCircle(cenR,cenX,cenY);
}

void DlgInsSet::SetEpMtr(CBaseMotor* x1,CBaseMotor* y1, CBaseMotor* x2, CBaseMotor* y2)
{
	pMtrEpX1 = x1;
	pMtrEpY1 = y1;
	pMtrEpX2 = x2;
	pMtrEpY2 = y2;
}


void DlgInsSet::SettingsToUi()
{
	d_UiJogMvTo[0].InitMtrBase(pMtrX,0,1);
	d_UiJogMvTo[1].InitMtrBase(pMtrY,0,1);
	if (pMtrEpX1)
	{
		d_UiJogMvTo[2].InitMtrBase(pMtrEpX1, 0, 1);
	}

	if (pMtrEpY1)
	{
		d_UiJogMvTo[3].InitMtrBase(pMtrEpY1, 0, 1);
	}

	if (pMtrEpX2)
	{
		d_UiJogMvTo[4].InitMtrBase(pMtrEpX2, 0, 1);
	}

	if (pMtrEpY2)
	{
		d_UiJogMvTo[5].InitMtrBase(pMtrEpY2, 0, 1);
	}

	
	if (pMtrZ)
	{
		d_UiJogMvTo[6].InitMtrBase(pMtrZ, 0, 1);
	}


	m_EditLight.InitVal(g_Ins.GetPara(ccdid,eLIGHT));
	m_EditExp.InitVal(g_Ins.GetPara(ccdid,eEXPOUSRE));
	m_EditGain.InitVal(g_Ins.GetPara(ccdid,eGAIN));

	m_EditScore.InitVal(g_Ins.GetPara(ccdid,prid,eSCORE));
	m_EditModWidth.InitVal(g_Ins.GetPara(ccdid,prid,eMODWIDTH));
	m_EditModeHeight.InitVal(g_Ins.GetPara(ccdid,prid,eMODHEIGHT));
	m_EditRoiWidth.InitVal(g_Ins.GetPara(ccdid,prid,eROIWIDTH));
	m_EditRoiHeight.InitVal(g_Ins.GetPara(ccdid,prid,eROIHEIGHT));

	if ((eCCD_EP1 == ccdid || eCCD_EP2 == ccdid) && 1 == m_iRadioCalEpSel)// 点胶头校准 [2022-11-28 Pizhufan]
	{
		m_EditCal1X.InitVal(g_Ins.GetParaF(ccdid, eCAL_POS1_X_EP));
		m_EditCal1Y.InitVal(g_Ins.GetParaF(ccdid,eCAL_POS1_Y_EP));
		m_EditCal2X.InitVal(g_Ins.GetParaF(ccdid,  eCAL_POS2_X_EP));
		m_EditCal2Y.InitVal(g_Ins.GetParaF(ccdid, eCAL_POS2_Y_EP));
		m_EditRx.InitVal(g_Ins.GetParaF(ccdid,  eCAL_RESULT_RX_EP));
		m_EditRy.InitVal(g_Ins.GetParaF(ccdid, eCAL_RESULT_RY_EP));
		m_EditCurRx.InitVal(g_Ins.GetParaF(ccdid,  eCAL_RESULT_RX_EP));
		m_EditCurRy.InitVal(g_Ins.GetParaF(ccdid, eCAL_RESULT_RY_EP));
		m_DirX = g_Ins.GetParaF(ccdid,  eCAL_RX_DIR_EP);
		m_DirY = g_Ins.GetParaF(ccdid,  eCAL_RY_DIR_EP);
	}
	else
	{
		m_EditCal1X.InitVal(g_Ins.GetParaF(ccdid, eCAL_POS1_X));
		m_EditCal1Y.InitVal(g_Ins.GetParaF(ccdid,eCAL_POS1_Y));
		m_EditCal2X.InitVal(g_Ins.GetParaF(ccdid,  eCAL_POS2_X));
		m_EditCal2Y.InitVal(g_Ins.GetParaF(ccdid, eCAL_POS2_Y));
		m_EditRx.InitVal(g_Ins.GetParaF(ccdid,  eCAL_RESULT_RX));
		m_EditRy.InitVal(g_Ins.GetParaF(ccdid, eCAL_RESULT_RY));
		m_EditCurRx.InitVal(g_Ins.GetParaF(ccdid,  eCAL_RESULT_RX));
		m_EditCurRy.InitVal(g_Ins.GetParaF(ccdid, eCAL_RESULT_RY));
		m_DirX = g_Ins.GetParaF(ccdid,  eCAL_RX_DIR);
		m_DirY = g_Ins.GetParaF(ccdid,  eCAL_RY_DIR);
	}

	m_EditNzX.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_NZ_X));
	m_EditNzY.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_NZ_Y));
	m_EditCamX.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_CAM_X));
	m_EditCamY.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_CAM_Y));
	m_EditOffX.InitVal(g_Ins.GetParaF(ccdid,eOFFSETX));
	m_EditOffY.InitVal(g_Ins.GetParaF(ccdid,eOFFSETY));

	/*m_EditNzX2.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_NZ_X2));
	m_EditNzY2.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_NZ_Y2));
	m_EditCamX2.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_CAM_X2));
	m_EditCamY2.InitVal(g_Ins.GetParaF(ccdid,eOFFSET_CAM_Y2));
	m_EditOffX2.InitVal(g_Ins.GetParaF(ccdid,eOFFSETX2));
	m_EditOffY2.InitVal(g_Ins.GetParaF(ccdid,eOFFSETY2));*/

	CheckDlgButton(IDC_CHK_FIND_MODE,g_Ins.GetPara(ccdid,prid,eFINDMODE));

	//if (IsDlgButtonChecked(IDC_CHK_FIND_MODE))
	//{
	//	GetDlgItem(IDC_BTN_EDIT_MOD)->EnableWindow(TRUE);
	//}
	//else
	//{
	//	GetDlgItem(IDC_BTN_EDIT_MOD)->EnableWindow(FALSE);
	//}

	CheckDlgButton(IDC_CHK_ENABLE_INKDOT, g_Ins.GetPara(ccdid, prid, eENABLE_BLOB));
	m_EditInkDotOffX.InitVal(g_Ins.GetPara(ccdid, prid, eBLOB_OFF_X));
	m_EditInkDotOffY.InitVal(g_Ins.GetPara(ccdid, prid, eBLOB_OFF_Y));
	m_EditInkDotMinArea.InitVal(g_Ins.GetPara(ccdid, prid, eBLOB_MIN_AREA));
	m_EditInkDotThreshold.InitVal(g_Ins.GetPara(ccdid, prid, eBLOB_THRESHOLD));

	m_EditCentXOffset.InitVal(g_Ins.GetPara(ccdid, prid, eCENTOFFX));
	m_EditCentYOffset.InitVal(g_Ins.GetPara(ccdid, prid, eCENTOFFY));
}

BOOL DlgInsSet::IsEpxyCal()
{
	return ((eCCD_EP1 == ccdid || eCCD_EP2 == ccdid) && 1 == m_iRadioCalEpSel);// 点胶头校准 [2022-11-28 Pizhufan]
}

void DlgInsSet::UiToSettings()
{
	g_Ins.SetPara(ccdid,eLIGHT,m_EditLight.GetNval());
	g_Ins.SetPara(ccdid,eEXPOUSRE,m_EditExp.GetNval());
	g_Ins.SetPara(ccdid,eGAIN,m_EditGain.GetNval());

	g_Ins.SetPara(ccdid,prid,eSCORE,m_EditScore.GetNval());
	g_Ins.SetPara(ccdid,prid,eMODWIDTH,m_EditModWidth.GetNval());
	g_Ins.SetPara(ccdid,prid,eMODHEIGHT,m_EditModeHeight.GetNval());
	g_Ins.SetPara(ccdid,prid,eROIWIDTH,m_EditRoiWidth.GetNval());
	g_Ins.SetPara(ccdid,prid,eROIHEIGHT,m_EditRoiHeight.GetNval());

	if (IsEpxyCal())// 点胶头校准 [2022-11-28 Pizhufan]
	{
		g_Ins.SetParaF(ccdid, eCAL_POS1_X_EP,m_EditCal1X.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_POS1_Y_EP,m_EditCal1Y.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_POS2_X_EP,m_EditCal2X.GetFval());
		g_Ins.SetParaF(ccdid, eCAL_POS2_Y_EP,m_EditCal2Y.GetFval());
		g_Ins.SetParaF(ccdid, eCAL_RESULT_RX_EP,m_EditCurRx.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_RESULT_RY_EP,m_EditCurRy.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_RX_DIR_EP,m_DirX);
		g_Ins.SetParaF(ccdid,eCAL_RY_DIR_EP,m_DirY);
	}
	else
	{
		g_Ins.SetParaF(ccdid, eCAL_POS1_X,m_EditCal1X.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_POS1_Y,m_EditCal1Y.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_POS2_X,m_EditCal2X.GetFval());
		g_Ins.SetParaF(ccdid, eCAL_POS2_Y,m_EditCal2Y.GetFval());
		//g_Ins.SetParaF(ccdid,eCAL_RESULT_RX,m_EditRx.GetNval());
		//g_Ins.SetParaF(ccdid,eCAL_RESULT_RY,m_EditRy.GetNval());
		g_Ins.SetParaF(ccdid, eCAL_RESULT_RX,m_EditCurRx.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_RESULT_RY,m_EditCurRy.GetFval());
		//g_Ins.SetParaF(ccdid,  eCAL_RX_DIR,m_EditDirRx.GetFval());
		//g_Ins.SetParaF(ccdid,eCAL_RY_DIR,m_EditDirRy.GetFval());
		g_Ins.SetParaF(ccdid,  eCAL_RX_DIR,m_DirX);
		g_Ins.SetParaF(ccdid,eCAL_RY_DIR,m_DirY);
	}
	

	g_Ins.SetParaF(ccdid,eOFFSET_NZ_X,m_EditNzX.GetFval());
	g_Ins.SetParaF(ccdid,eOFFSET_NZ_Y,m_EditNzY.GetFval());
	g_Ins.SetParaF(ccdid,eOFFSET_CAM_X,m_EditCamX.GetFval());
	g_Ins.SetParaF(ccdid,eOFFSET_CAM_Y,m_EditCamY.GetFval());
	g_Ins.SetParaF(ccdid,eOFFSETX,m_EditOffX.GetFval());
	g_Ins.SetParaF(ccdid,eOFFSETY,m_EditOffY.GetFval());

	//g_Ins.SetParaF(ccdid,eOFFSET_NZ_X2,m_EditNzX2.GetFval());
	//g_Ins.SetParaF(ccdid,eOFFSET_NZ_Y2,m_EditNzY2.GetFval());
	//g_Ins.SetParaF(ccdid,eOFFSET_CAM_X2,m_EditCamX2.GetFval());
	//g_Ins.SetParaF(ccdid,eOFFSET_CAM_Y2,m_EditCamY2.GetFval());
	//g_Ins.SetParaF(ccdid,eOFFSETX2,m_EditOffX2.GetFval());
	//g_Ins.SetParaF(ccdid,eOFFSETY2,m_EditOffY2.GetFval());

	g_Ins.SetPara(ccdid,prid,eFINDMODE,IsDlgButtonChecked(IDC_CHK_FIND_MODE));

	g_Ins.SetPara(ccdid, prid, eENABLE_BLOB, IsDlgButtonChecked(IDC_CHK_ENABLE_INKDOT));
	g_Ins.SetPara(ccdid, prid, eBLOB_OFF_X, m_EditInkDotOffX.GetNval());
	g_Ins.SetPara(ccdid, prid, eBLOB_OFF_Y, m_EditInkDotOffY.GetNval());
	g_Ins.SetPara(ccdid, prid, eBLOB_MIN_AREA, m_EditInkDotMinArea.GetNval());
	g_Ins.SetPara(ccdid, prid, eBLOB_THRESHOLD, m_EditInkDotThreshold.GetNval());

	g_Ins.SetPara(ccdid, prid, eCENTOFFX, m_EditCentXOffset.GetNval());
	g_Ins.SetPara(ccdid, prid, eCENTOFFY, m_EditCentYOffset.GetNval());

	m_ImageView.SetInkDotMode(0);
}

void DlgInsSet::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBaseEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	if (bShow)
	{
		m_bFirstCaled = FALSE;
		m_bSecondCaled = FALSE;

		m_bFirstGet = FALSE;
		m_bSecondGet = FALSE;

		SettingsToUi();
		ShowOffset2(FALSE);
		if (ccdid == eCCD_WH1 || ccdid == eCCD_WF1 || ccdid == eCCD_WH2 || ccdid == eCCD_WF2)
		{
			ShowOffset(FALSE);
		}

		if (ccdid == eCCD_WF1|| ccdid == eCCD_WF2)
		{
			ShowInkDot(TRUE);
		}
		else
		{
			ShowInkDot(FALSE);
		}
		//if (ccdid == eCCD_PK_RC )
		//{
		//	if (prid == ePR_PT) 
		//	{
		//		ShowOffset2(FALSE);
		//	}
		//	else if (prid == ePR_ALG1)
		//	{
		//		ShowOffset(FALSE);
		//		ShowOffset2(TRUE);
		//	}		
		//}
		//else if (ccdid == eCCD_EPA || ccdid == eCCD_BD_RC)
		//{
		//	ShowOffset2(bShow);
		//}
		//else
		//{
		//	ShowOffset2(!bShow);
		//}
	}
	else
	{
		UiToSettings();
	}
}


void DlgInsSet::OnBnClickedBtnLightDec()
{
	int  val = m_EditLight.GetNval();
	--val;
	if (val < 0)
	{
		val=0;
	}
	if (pPwm)
	{
		pPwm->Out(val);
	}
	m_EditLight.InitVal(val);
}


void DlgInsSet::OnBnClickedBtnLightInc()
{
	int val = m_EditLight.GetNval();
	++val;
	if (val>1000)
	{
		val=1000;
	}
	if (pPwm)
	{
		pPwm->Out(val);
	}
	m_EditLight.InitVal(val);
}


void DlgInsSet::OnBnClickedBtnExpDec()
{
	int Exp = m_EditExp.GetNval();
	--Exp;
	if (Exp < 1)
	{
		Exp = 1;
	}
	g_Ins.SetPara(ccdid,eEXPOUSRE,Exp);
	m_EditExp.InitVal(Exp);
	g_Ins.SetCCDPara(ccdid);
}


void DlgInsSet::OnBnClickedBtnExpInc()
{
	int Exp = m_EditExp.GetNval();
	++Exp;
	if (Exp > 100000)
	{
		Exp = 100000;
	}
	g_Ins.SetPara(ccdid,eEXPOUSRE,Exp);
	m_EditExp.InitVal(Exp);
	g_Ins.SetCCDPara(ccdid);
}


void DlgInsSet::OnBnClickedBtnGainDec()
{
	int Gain = m_EditGain.GetNval();
	--Gain;
	if (Gain < 0)
	{
		Gain = 0;
	}
	g_Ins.SetPara(ccdid,eGAIN,Gain);
	m_EditGain.InitVal(Gain);
	g_Ins.SetCCDPara(ccdid);
}


void DlgInsSet::OnBnClickedBtnGainInc()
{
	int Gain = m_EditGain.GetNval();
	++Gain;
	if (Gain > 15)
	{
		Gain = 15;
	}
	g_Ins.SetPara(ccdid,eGAIN,Gain);
	m_EditGain.InitVal(Gain);
	g_Ins.SetCCDPara(ccdid);
}


void DlgInsSet::OnBnClickedBtnScoreDec()
{
	int score = m_EditScore.GetNval();
	--score;
	if (score < 1)
	{
		score = 1;
	}
	m_EditScore.InitVal(score);
	g_Ins.SetPara(ccdid,prid,eSCORE,score);
}


void DlgInsSet::OnBnClickedBtnScoreInc()
{
	int score = m_EditScore.GetNval();
	++score;
	if (score > 100)
	{
		score = 100;
	}
	m_EditScore.InitVal(score);
	g_Ins.SetPara(ccdid,prid,eSCORE,score);
}


void DlgInsSet::OnBnClickedBtnModWidthDec()
{
	int width = m_EditModWidth.GetNval();
	width = width/2*2 - 2;
	if (width < 1)
	{
		width = 1;
	}
	m_EditModWidth.InitVal(width);
	g_Ins.SetPara(ccdid,prid,eMODWIDTH,width);
}


void DlgInsSet::OnBnClickedBtnModWidthInc()
{
	int width = m_EditModWidth.GetNval();;
	width = width/2*2 + 2;
	if (width > CCD_W)
	{
		width = CCD_W;
	}
	m_EditModWidth.InitVal(width);
	g_Ins.SetPara(ccdid,prid,eMODWIDTH,width);
}


void DlgInsSet::OnBnClickedBtnModHeightDec()
{
	int height = m_EditModeHeight.GetNval();
	height = height/2*2-2;
	if (height < 1)
	{
		height = 1;
	}
	m_EditModeHeight.InitVal(height);
	g_Ins.SetPara(ccdid,prid,eMODHEIGHT,height);
}


void DlgInsSet::OnBnClickedBtnModHeightInc()
{
	int height = m_EditModeHeight.GetNval();
	height = height/2*2+2;
	if (height > CCD_H)
	{
		height = CCD_H;
	}
	m_EditModeHeight.InitVal(height);
	g_Ins.SetPara(ccdid,prid,eMODHEIGHT,height);
}


void DlgInsSet::OnBnClickedBtnRoiWidthDec()
{
	int width = m_EditRoiWidth.GetNval();
	width = width/2*2 - 2;
	if (width < 16)
	{
		width = 16;
	}
	m_EditRoiWidth.InitVal(width);
	g_Ins.SetPara(ccdid,prid,eROIWIDTH,width);
}


void DlgInsSet::OnBnClickedBtnRoiWidthInc()
{
	int width = m_EditRoiWidth.GetNval();
	width = width/2*2 + 2;
	if (width > CCD_W)
	{
		width = CCD_W;
	}
	m_EditRoiWidth.InitVal(width);
	g_Ins.SetPara(ccdid,prid,eROIWIDTH,width);
}


void DlgInsSet::OnBnClickedBtnRoiHeightDec()
{
	int height = m_EditRoiHeight.GetNval();
	height = height/2*2-2;
	if (height < 16)
	{
		height = 16;
	}
	m_EditRoiHeight.InitVal(height);
	g_Ins.SetPara(ccdid,prid,eROIHEIGHT,height);
}


void DlgInsSet::OnBnClickedBtnRoiHeightInc()
{
	int height = m_EditRoiHeight.GetNval();
	height = height/2*2+2;
	if (height > CCD_H)
	{
		height = CCD_H;
	}
	m_EditRoiHeight.InitVal(height);
	g_Ins.SetPara(ccdid,prid,eROIHEIGHT,height);
}


void DlgInsSet::OnBnClickedBtnCreateMod()
{
	pMtrX->WaitStop();
	pMtrY->WaitStop();
	g_Ins.SetParaF(ccdid,prid,ePT_POS1_X,pMtrX->GetPosMm());
	g_Ins.SetParaF(ccdid,prid,ePT_POS1_Y,pMtrY->GetPosMm());
	g_Ins.Create(ccdid,prid);
}


void DlgInsSet::OnBnClickedBtnEditMod()
{
	g_Ins.EditMod(ccdid,prid);
}


void DlgInsSet::OnBnClickedBrnInsMod()
{
	g_Ins.DoSerach(ccdid,prid);

	if (ccdid == eCCD_WF1 || ccdid == eCCD_WF2)
	{
		g_Ins.GetResult(ccdid,prid,&m_Num,m_Score,m_Posx,m_Posy,m_Angle,&m_Time);

		CString str;
		if (m_Num >= 1)
		{
			str.Format("识别OK--个数：%d,时间：%.0f ms, 分数：%.1f",m_Num,m_Time,m_Score[0]);
		}
		else
		{
			str.Format("识别NG--时间：%.0f ms",m_Time);
		}			

		GetDlgItem(IDC_STATIC_STS)->SetWindowText(str);
	}
	else
	{
		double score,x,y,angle;
		g_Ins.GetResult(ccdid,prid,&score,&x,&y,&angle,&m_Time);
		CString str;
		if (score < m_EditScore.GetNval())
		{
			str.Format("识别NG--分数：%.1f,时间：%.0f ms",score,m_Time);
		}
		else
		{
			str.Format("识别OK--分数：%.1f,x偏移:%.1f,y偏移:%.1f,时间：%.0f ms",score,x,y,m_Time);
		}
		GetDlgItem(IDC_STATIC_STS)->SetWindowText(str);

	}
}

double DlgInsSet::GetCenterPos( double& posx,double& posy )
{
	CTRealPoint RpCenter(CCD_W/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFX),CCD_H/2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY));
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	for (int i=0;i<m_Num;i++)
	{
		RpTemp.Set(m_Posx[i],m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			dist1 = dist;
			posx = m_Posx[i]- (CCD_W / 2+g_Ins.GetPara(ccdid,prid,eCENTOFFX));
			posy = m_Posy[i]- (CCD_H / 2 + g_Ins.GetPara(ccdid, prid, eCENTOFFY));
		}
	}
	return dist1;
}


void DlgInsSet::OnBnClickedBtnCalMod()
{
	if (pMtrZ)
	{
		pMtrZ->MoveAbs(0);
		pMtrZ->WaitStop();
	}
	g_Ins.DoSerach(ccdid,prid);
	double score,x,y,angle,time;
	
	if (ccdid == eCCD_WF1 || ccdid == eCCD_WF2)
	{
		g_Ins.GetResult(ccdid,prid,&m_Num,m_Score,m_Posx,m_Posy,m_Angle,&m_Time);
		CString str;
		if (m_Num >= 1)
		{
			str.Format("识别OK--个数：%d,时间：%.0f ms",m_Num,m_Time);	
		}
		else
		{
			str.Format("识别NG--时间：%.0f ms",m_Time);
			GetDlgItem(IDC_STATIC_STS)->SetWindowText(str);
			return;
		}			
		GetDlgItem(IDC_STATIC_STS)->SetWindowText(str);
		GetCenterPos(x,y);
	}
	else
	{
		g_Ins.GetResult(ccdid,prid,&score,&x,&y,&angle,&time);
		CString str;
		if (score < m_EditScore.GetNval())
		{
			str.Format("识别NG--分数：%.1f,时间：%.0f ms",score,m_Time);
			GetDlgItem(IDC_STATIC_STS)->SetWindowText(str);
			return;
		}
		else
		{
			str.Format("识别OK--分数：%.1f,x偏移:%.1f,y偏移:%.1f,时间：%.0f ms",score,x,y,m_Time);
		}
		GetDlgItem(IDC_STATIC_STS)->SetWindowText(str);
	}
	
	if (pMtrX && pMtrY)
	{
		double xpos = pMtrX->GetPosMm();
		double ypos = pMtrY->GetPosMm();
		TRACE("当前位置 xpos = %.6f, ypos = %.6f\n",xpos,ypos);

		double ratex = m_EditCurRx.GetFval();
		double ratey = m_EditCurRy.GetFval();
		TRACE("比列 ratex = %.6f, ratey = %.6f\n",ratex,ratey);
		//double rateXDir = m_EditDirRx.GetFval() > 0 ? 1.0:-1.0;
		//double rateYDir = m_EditDirRy.GetFval() > 0 ? 1.0:-1.0;

		double rateXDir = m_DirX;
		double rateYDir = m_DirY;
		TRACE("方向 x = %.6f,  y = %.6f\n",rateXDir,rateYDir);
		if (ratex < 0.000001 || ratey < 0.000001)
		{
			MessageBox("请先做好标定，再定位!");
			return;
		}

		double xx = x*ratex*rateXDir + xpos;
		double yy = y*ratey*rateYDir + ypos;

		TRACE("计算位置 xx = %.6f, yy = %.6f\n",x*ratex*rateXDir,y*ratey*rateYDir);

		pMtrX->MoveAbsMm(xx);
		pMtrY->MoveAbsMm(yy);
		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
}


void DlgInsSet::OnBnClickedBtnStartCal()
{
	m_bFirstCaled  = FALSE;
	m_bSecondCaled = FALSE;
	m_ImageView.SetCalMode(TRUE);
	m_ImageView.SetCalNum(1);
	m_BtnStartCal.EnableWindow(FALSE);
	m_BtnCalFirst.EnableWindow(TRUE);
	m_BtnCalSecond.EnableWindow(FALSE);
	m_BtnCal.EnableWindow(FALSE);
	m_BtnEndCal.EnableWindow(TRUE);
	if (m_pRadioEph)
	{
		m_pRadioEph->EnableWindow(FALSE);
	}
	if (m_pRadioEpxy)
	{
		m_pRadioEpxy->EnableWindow(FALSE);
	}
}


void DlgInsSet::OnBnClickedBtnCalFirst()
{

	m_ImageView.SetCalMode(TRUE);
	m_ImageView.SetCalNum(2);

	if (IsEpxyCal())
	{
		if (ccdid == eCCD_EP1)
		{
			if (pMtrEpX1)
			{
				m_dPosX = pMtrEpX1->GetPosMm();
			}
			if (pMtrEpY1)
			{
				m_dPosY = pMtrEpY1->GetPosMm();
			}
		}
		else
		{

			if (pMtrEpX2)
			{
				m_dPosX = pMtrEpX2->GetPosMm();
			}
			if (pMtrEpY2)
			{
				m_dPosY = pMtrEpY2->GetPosMm();
			}
		}
		
	}
	else
	{
		if (pMtrX)
		{
			m_dPosX = pMtrX->GetPosMm();
		}
		if (pMtrY)
		{
			m_dPosY = pMtrY->GetPosMm();
		}
	}
	
	m_EditCal1X.InitVal(m_dPosX);
	m_EditCal1Y.InitVal(m_dPosY);
	m_bFirstCaled  = TRUE;

	m_BtnStartCal.EnableWindow(FALSE);
	m_BtnCalFirst.EnableWindow(FALSE);
	m_BtnCalSecond.EnableWindow(TRUE);
	m_BtnCal.EnableWindow(FALSE);
	m_BtnEndCal.EnableWindow(TRUE);
}


void DlgInsSet::OnBnClickedBtnCalSecond()
{
	m_ImageView.SetCalNum(3);
	if (IsEpxyCal())
	{
		if (ccdid == eCCD_EP1)
		{
			if (pMtrEpX1)
			{
				m_dPosX = pMtrEpX1->GetPosMm();
			}
			if (pMtrEpY1)
			{
				m_dPosY = pMtrEpY1->GetPosMm();
			}
		}
		else
		{
			if (pMtrEpX2)
			{
				m_dPosX = pMtrEpX2->GetPosMm();
			}
			if (pMtrEpY2)
			{
				m_dPosY = pMtrEpY2->GetPosMm();
			}
		}

	}
	else
	{
		if (pMtrX)
		{
			m_dPosX = pMtrX->GetPosMm();
		}
		if (pMtrY)
		{
			m_dPosY = pMtrY->GetPosMm();
		}
	}
	
	m_EditCal2X.InitVal(m_dPosX);
	m_EditCal2Y.InitVal(m_dPosY);
	m_bSecondCaled  = TRUE;

	m_BtnStartCal.EnableWindow(FALSE);
	m_BtnCalFirst.EnableWindow(FALSE);
	m_BtnCalSecond.EnableWindow(FALSE);
	m_BtnCal.EnableWindow(TRUE);
	m_BtnEndCal.EnableWindow(TRUE);
}


void DlgInsSet::OnBnClickedBtnCal()
{
	if ( m_bFirstCaled && m_bSecondCaled )
	{
		m_bFirstCaled = FALSE;
		m_bSecondCaled = FALSE;
		m_dRateX = fabs((m_EditCal2X.GetFval() - m_EditCal1X.GetFval()) / 200.0);
		m_dRateY = fabs((m_EditCal2Y.GetFval() - m_EditCal1Y.GetFval()) / 200.0);

		if (m_EditCal2X.GetFval() > m_EditCal1X.GetFval()) //X方向右边大于左边
		{
			m_DirX = -1.0; //从左到右，脉冲方向增大，但是要回到中心，所以取反
		}
		else
		{
			m_DirX = 1.0;
		}
		if (m_EditCal2Y.GetFval() > m_EditCal1Y.GetFval()) //Y方向下边大于上边
		{
			m_DirY = -1.0; //从上到下，脉冲方向增大，但是要回到中心，所以取反
		}
		else
		{
			m_DirY = 1.0;
		}
		m_EditRx.InitVal(m_dRateX);
		m_EditRy.InitVal(m_dRateY);
	}
	m_BtnStartCal.EnableWindow(FALSE);
	m_BtnCalFirst.EnableWindow(FALSE);
	m_BtnCalSecond.EnableWindow(FALSE);
	m_BtnCal.EnableWindow(FALSE);
	m_BtnEndCal.EnableWindow(TRUE);
}


void DlgInsSet::OnBnClickedBtnEndCal()
{
	m_ImageView.SetCalMode(FALSE);

	if ((m_EditRx.GetFval() != m_EditCurRx.GetFval()) || m_EditRy.GetFval() != m_EditCurRy.GetFval() )
	{
		if (IDOK == MessageBox("是否更新标定结果","",MB_OKCANCEL))
		{
			m_EditCurRx.InitVal(m_EditRx.GetFval());
			m_EditCurRy.InitVal(m_EditRy.GetFval());

			
			if (IsEpxyCal())// 点胶头校准
			{
				g_Ins.SetParaF(ccdid,eCAL_RESULT_RX_EP,m_EditCurRx.GetFval());
				g_Ins.SetParaF(ccdid,eCAL_RESULT_RY_EP,m_EditCurRy.GetFval());
				g_Ins.SetParaF(ccdid,eCAL_RX_DIR_EP,m_DirX);
				g_Ins.SetParaF(ccdid,eCAL_RY_DIR_EP,m_DirY);
			}
			else
			{
				g_Ins.SetParaF(ccdid,eCAL_RESULT_RX,m_EditCurRx.GetFval());
				g_Ins.SetParaF(ccdid,eCAL_RESULT_RY,m_EditCurRy.GetFval());
				g_Ins.SetParaF(ccdid,eCAL_RX_DIR,m_DirX);
				g_Ins.SetParaF(ccdid,eCAL_RY_DIR,m_DirY);
			}
		}
	}

	m_BtnStartCal.EnableWindow(TRUE);
	m_BtnCalFirst.EnableWindow(FALSE);
	m_BtnCalSecond.EnableWindow(FALSE);
	m_BtnCal.EnableWindow(FALSE);
	m_BtnEndCal.EnableWindow(TRUE);
	if (m_pRadioEph)
	{
		m_pRadioEph->EnableWindow(TRUE);
	}
	if (m_pRadioEpxy)
	{
		m_pRadioEpxy->EnableWindow(TRUE);
	}
}


void DlgInsSet::OnBnClickedBtnNozzleGet()
{
	if (pMtrX && pMtrY)
	{
		m_bFirstGet = TRUE;
		m_EditNzX.InitVal(pMtrX->GetPosMm());
		m_EditNzY.InitVal(pMtrY->GetPosMm());
	}	
}


void DlgInsSet::OnBnClickedBtnNozzleMv()
{
	if (pMtrZ)
	{
		pMtrZ->MoveAbs(0);
		pMtrZ->WaitStop();
	}
	if (pMtrX && pMtrY)
	{
		pMtrX->MoveAbsMm(m_EditNzX.GetFval());
		pMtrY->MoveAbsMm(m_EditNzY.GetFval());
		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
}


void DlgInsSet::OnBnClickedBtnCamGet()
{
	if (pMtrX && pMtrY)
	{
		m_bSecondGet = TRUE;
		m_EditCamX.InitVal(pMtrX->GetPosMm());
		m_EditCamY.InitVal(pMtrY->GetPosMm());
	}	
}


void DlgInsSet::OnBnClickedBtnCamMv()
{
	if (pMtrZ)
	{
		pMtrZ->MoveAbs(0);
		pMtrZ->WaitStop();
	}
	if (pMtrX && pMtrY)
	{
		pMtrX->MoveAbsMm(m_EditCamX.GetFval());
		pMtrY->MoveAbsMm(m_EditCamY.GetFval());
		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
}


void DlgInsSet::OnBnClickedBntOffsetGet()
{
	if (1) //m_bFirstGet && m_bSecondGet)
	{
		double offx,offy;
		offx = m_EditNzX.GetFval() - m_EditCamX.GetFval();
		offy = m_EditNzY.GetFval() - m_EditCamY.GetFval();
		m_EditOffX.InitVal(offx);
		m_EditOffY.InitVal(offy);
	}
	else
	{
		MessageBox("请先获取吸嘴中心和相机中心！");
	}
}


LRESULT DlgInsSet::OnEndEdit( WPARAM wp,LPARAM lp )
{
	UINT iID = wp;
	switch (iID)
	{
	case IDC_EDIT_LIGHT:
		{	
			if (pPwm)
			{
				pPwm->Out(m_EditLight.GetNval());
			}
		}
		break;

	case IDC_EDIT_EXP:
		{
			g_Ins.SetPara(ccdid,eEXPOUSRE,m_EditExp.GetNval());
			g_Ins.SetCCDPara(ccdid);
		}
		break;

	case IDC_EDIT_GAIN:
		{	
			g_Ins.SetPara(ccdid,eEXPOUSRE,m_EditGain.GetNval());
			g_Ins.SetCCDPara(ccdid);
		}
		break;

	case IDC_EDIT_SCORE:
		{
			g_Ins.SetPara(ccdid,prid,eSCORE,m_EditScore.GetNval());
		}
		break;

	case IDC_EDIT_MOD_WIDTH:
		{
			g_Ins.SetPara(ccdid,prid,eMODWIDTH,m_EditModWidth.GetNval());
		}
		break;

	case IDC_EDIT_MOD_HEIGHT:
		{
			g_Ins.SetPara(ccdid,prid,eMODHEIGHT,m_EditModeHeight.GetNval());
		}
		break;

	case IDC_EDIT_ROI_WIDTH:
		{
			g_Ins.SetPara(ccdid,prid,eROIWIDTH,m_EditRoiWidth.GetNval());
		}
		break;

	case IDC_EDIT_ROI_HEIGHT:
		{
			g_Ins.SetPara(ccdid,prid,eROIHEIGHT,m_EditRoiHeight.GetNval());
		}
		break;

	case IDC_EDIT_CENT_X_OFFSET:
	{
		g_Ins.SetPara(ccdid, prid, eCENTOFFX, m_EditCentXOffset.GetNval());
	}
	break;

	case IDC_EDIT_CENT_Y_OFFSET:
	{
		g_Ins.SetPara(ccdid, prid, eCENTOFFY, m_EditCentYOffset.GetNval());
	}
	break;
	}
	return 0;
}

BOOL DlgInsSet::DestroyWindow()
{
	// TODO: 在此添加专用代码和/或调用基类
	UiToSettings();
	g_Ins.Save();
	g_Ins.SaveMach();
	return CDialogBaseEx::DestroyWindow();
}


void DlgInsSet::OnBnClickedBtnNozzleGet2()
{
	if (pMtrX && pMtrY)
	{
		m_bFirstGet2 = TRUE;
		m_EditNzX2.InitVal(pMtrX->GetPosMm());
		m_EditNzY2.InitVal(pMtrY->GetPosMm());
	}	
}


void DlgInsSet::OnBnClickedBtnNozzleMv2()
{
	if (pMtrZ)
	{
		pMtrZ->MoveAbs(0);
		pMtrZ->WaitStop();
	}
	if (pMtrX && pMtrY)
	{
		pMtrX->MoveAbsMm(m_EditNzX2.GetFval());
		pMtrY->MoveAbsMm(m_EditNzY2.GetFval());
		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
}


void DlgInsSet::OnBnClickedBtnCamGet2()
{
	if (pMtrZ)
	{
		pMtrZ->MoveAbs(0);
		pMtrZ->WaitStop();
	}
	if (pMtrX && pMtrY)
	{
		m_bSecondGet2 = TRUE;
		m_EditCamX2.InitVal(pMtrX->GetPosMm());
		m_EditCamY2.InitVal(pMtrY->GetPosMm());
	}	
}


void DlgInsSet::OnBnClickedBtnCamMv2()
{
	if (pMtrX && pMtrY)
	{
		pMtrX->MoveAbsMm(m_EditCamX2.GetFval());
		pMtrY->MoveAbsMm(m_EditCamY2.GetFval());
		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
}


void DlgInsSet::OnBnClickedBntOffsetGet2()
{
	if (1) //m_bFirstGet2 && m_bSecondGet2)
	{
		double offx,offy;
		offx = m_EditNzX2.GetFval() - m_EditCamX2.GetFval();
		offy = m_EditNzY2.GetFval() - m_EditCamY2.GetFval();
		m_EditOffX2.InitVal(offx);
		m_EditOffY2.InitVal(offy);
	}
	else
	{
		MessageBox("请先获取吸嘴中心和相机中心！");
	}
}


void DlgInsSet::ShowOffset(BOOL bShow)
{
	GetDlgItem(IDC_STATIC_CAM)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_X)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_Y)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_CAM_C)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_NZ_C)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_OFFSET)->ShowWindow(bShow);

	GetDlgItem(IDC_EDIT_NOZZLE_X)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_NOZZLE_Y)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_NOZZLE_GET)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_NOZZLE_MV)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_CAM_X)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_CAM_Y)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_CAM_GET)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_CAM_MV)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_OFFSET_X)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_OFFSET_Y)->ShowWindow(bShow);
	GetDlgItem(IDC_BNT_OFFSET_GET)->ShowWindow(bShow);
}

void DlgInsSet::ShowOffset2(BOOL bShow)
{
	GetDlgItem(IDC_STATIC_CAM2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_X2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_Y2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_CAM_C2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_NZ_C2)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_OFFSET2)->ShowWindow(bShow);

	GetDlgItem(IDC_EDIT_NOZZLE_X2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_NOZZLE_Y2)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_NOZZLE_GET2)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_NOZZLE_MV2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_CAM_X2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_CAM_Y2)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_CAM_GET2)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_CAM_MV2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_OFFSET_X2)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_OFFSET_Y2)->ShowWindow(bShow);
	GetDlgItem(IDC_BNT_OFFSET_GET2)->ShowWindow(bShow);
}


void DlgInsSet::OnBnClickedBtnCalMod2()
{
	if (pMtrZ)
	{
		pMtrZ->MoveAbs(0);
		pMtrZ->WaitStop();
	}
	double posx = g_Ins.GetParaF(ccdid,prid,ePT_POS1_X);
	double posy = g_Ins.GetParaF(ccdid,prid,ePT_POS1_Y);
	pMtrX->MoveAbsMm(posx);
	pMtrY->MoveAbsMm(posy);
	pMtrX->WaitStop();
	pMtrY->WaitStop();
}



void DlgInsSet::OnBnClickedChkFindMode()
{
	g_Ins.SetPara(ccdid,prid,eFINDMODE,IsDlgButtonChecked(IDC_CHK_FIND_MODE)); 

	/*if (IsDlgButtonChecked(IDC_CHK_FIND_MODE))
	{
		GetDlgItem(IDC_BTN_EDIT_MOD)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_BTN_EDIT_MOD)->EnableWindow(FALSE);
	}*/
}


void DlgInsSet::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (1000 == nIDEvent)
	{
		g_Ins.SoftTrig(ccdid);
		m_ImageView.DrawView();// 触发后需要主动刷新  [2023-1-9 Pizhufan]
	}

	CDialogBaseEx::OnTimer(nIDEvent);
}




void DlgInsSet::OnBnClickedBtnSaveImg()
{
	g_Ins.SaveImg(ccdid);
}

int ii=0;
void DlgInsSet::OnBnClickedBtnPrepImg()
{
	g_Ins.SetImgNum(ccdid,ii++);
}


void DlgInsSet::OnBnClickedBtnNextImg()
{
	g_Ins.SetImgNum(ccdid,ii--);
}


void DlgInsSet::OnBnClickedChkEnableInkdot()
{
	BOOL bEnable = IsDlgButtonChecked(IDC_CHK_ENABLE_INKDOT);
	g_Ins.SetPara(ccdid, prid, eENABLE_BLOB, bEnable);
}


void DlgInsSet::OnBnClickedBtnSetInkdot()
{
	g_Ins.SetPara(ccdid, prid, eBLOB_OFF_X, m_EditInkDotOffX.GetNval());
	g_Ins.SetPara(ccdid, prid, eBLOB_OFF_Y, m_EditInkDotOffY.GetNval());
	g_Ins.SetPara(ccdid, prid, eBLOB_MIN_AREA, m_EditInkDotMinArea.GetNval());
	g_Ins.SetPara(ccdid, prid, eBLOB_THRESHOLD, m_EditInkDotThreshold.GetNval());
}


void DlgInsSet::OnBnClickedChkInkdotView()
{
	m_ImageView.SetInkDotMode(IsDlgButtonChecked(IDC_CHK_INKDOT_VIEW));
}

void DlgInsSet::ShowInkDot(BOOL bShow)
{
	GetDlgItem(IDC_STATIC_INKDOT)->ShowWindow(bShow);
	GetDlgItem(IDC_CHK_ENABLE_INKDOT)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_INKDOT_OFF_X)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_INKDOT_OFF_Y)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_INKDOT_MIN_AREA)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_INKDOT_THRESHOLD)->ShowWindow(bShow);

	GetDlgItem(IDC_EDIT_INKDOT_OFF_X)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_INKDOT_OFF_Y)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_INKDOT_MIN_AREA)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_INKDOT_THRESHOLD)->ShowWindow(bShow);

	GetDlgItem(IDC_BTN_SET_INKDOT)->ShowWindow(bShow);
	GetDlgItem(IDC_CHK_INKDOT_VIEW)->ShowWindow(bShow);

}


void DlgInsSet::OnBnClickedBtnCentXOffsetDec()
{
	int offx = m_EditCentXOffset.GetNval();
	--offx;
	if (offx < -50)
	{
		offx = -50;
	}
	m_EditCentXOffset.InitVal(offx);
	g_Ins.SetPara(ccdid, prid, eCENTOFFX, offx);
}


void DlgInsSet::OnBnClickedBtnCentXOffsetInc()
{
	int offx = m_EditCentXOffset.GetNval();
	++offx;
	if (offx > 50)
	{
		offx = 50;
	}
	m_EditCentXOffset.InitVal(offx);
	g_Ins.SetPara(ccdid, prid, eCENTOFFX, offx);
}


void DlgInsSet::OnBnClickedBtnCentYOffsetDec()
{
	int offy = m_EditCentYOffset.GetNval();
	--offy;
	if (offy < -50)
	{
		offy = -50;
	}
	m_EditCentYOffset.InitVal(offy);
	g_Ins.SetPara(ccdid, prid, eCENTOFFY, offy);
}


void DlgInsSet::OnBnClickedBtnCentYOffsetInc()
{
	int offy = m_EditCentYOffset.GetNval();
	++offy;
	if (offy > 50)
	{
		offy = 50;
	}
	m_EditCentYOffset.InitVal(offy);
	g_Ins.SetPara(ccdid, prid, eCENTOFFY, offy);
}


void DlgInsSet::OnBnClickedRadioEph()
{
	m_iRadioCalEpSel = 0;
	SettingsToUi();
}


void DlgInsSet::OnBnClickedRadioEpxy()
{
	m_iRadioCalEpSel = 1;
	SettingsToUi();
}
