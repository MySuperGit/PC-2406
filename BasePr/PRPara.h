#pragma once

enum ePRPara//模型参数
{
	PR_INT_START = 0,
	eSCORE,// 分数
	eMODWIDTH,// 模型宽度
	eMODHEIGHT,// 模型高度
	eROIWIDTH,// 识别区域宽度
	eROIHEIGHT,// 识别区域高度
	ePATCREATED,// 创建模型
	eMODCREATED,// 创建模型
	eFINDMODE, // 识别模式：0,灰度，1几何

	eENABLE_BLOB,// 亮度检测开关
	eBLOB_OFF_X,// 偏移X
	eBLOB_OFF_Y,// 偏移Y
	eBLOB_MIN_AREA,// 最小面积
	eBLOB_THRESHOLD,// 亮度阈值

	eCENTOFFX,// 中心偏移X
	eCENTOFFY,// 中心偏移Y

	PR_INT_END=99
};

enum ePRParaF
{
	PR_DOUBLE_START = 0,
	ePT_POS1_X,// 样本位置X值
	ePT_POS1_Y,// 样本位置Y值



	//eOFFSET_NZ_X,
	//eOFFSET_NZ_Y,
	//eOFFSET_CAM_X,
	//eOFFSET_CAM_Y,
	//eOFFSETX,
	//eOFFSETY,



	PR_DOUBLE_END=99
};

enum eInsPara//影像参数
{
	INS_INT_START = 0,
	eLIGHT,// 亮度
	eEXPOUSRE,// 曝光
	eGAIN,// 增益

	INS_INT_END = 99
};

enum eInsParaF//标定参数
{
	INS_DOUBLE_START = 0,

	//标定参数
	eCAL_POS1_X,// 第一点坐标X
	eCAL_POS1_Y,// 第一点坐标Y
	eCAL_POS2_X,// 第二点坐标X
	eCAL_POS2_Y,// 第二点坐标Y
	eCAL_RESULT_RX,// 标定结果X
	eCAL_RESULT_RY,// 标定结果Y
	eCAL_RX_DIR,// 标定方向X
	eCAL_RY_DIR,// 标定方向Y
	eCAL_POS1_X_EP,// 点胶头专用
	eCAL_POS1_Y_EP,// 点胶头专用
	eCAL_POS2_X_EP,// 点胶头专用
	eCAL_POS2_Y_EP,// 点胶头专用
	eCAL_RESULT_RX_EP,// 点胶头专用
	eCAL_RESULT_RY_EP,// 点胶头专用
	eCAL_RX_DIR_EP,// 点胶头专用
	eCAL_RY_DIR_EP,// 点胶头专用
	
	//吸嘴偏移
	eOFFSET_NZ_X,// 吸嘴中心X
	eOFFSET_NZ_Y,// 吸嘴中心Y
	eOFFSET_CAM_X,// 相机中心X
	eOFFSET_CAM_Y,// 相机中心Y
	eOFFSETX,// 吸嘴偏移X
	eOFFSETY,// 吸嘴偏移Y
	//eINS_POS1_X,
	//eINS_POS1_Y,
	//eOFFSET_NZ_X2,
	//eOFFSET_NZ_Y2,
	//eOFFSET_CAM_X2,// 相机中心x
	//eOFFSET_CAM_Y2,// 相机中心y

	INS_DOUBLE_END = 99
};

enum eMachParaI
{
	MACH_INT_START = 0,

	MACH_INT_END = 99,
};

enum eMachParaF
{
	MACH_DOUBLE_START = 0,

	MACH_DOUBLE_END =99,
};

enum ePRName
{
	ePR_PT = 0,
	ePR_ALG1,
	ePR_ALG2,	//固晶位置prID
	ePR_END
};

enum eCCDName
{
	eCCD_STRAT = 0,
	eCCD_WH1 = eCCD_STRAT,
	eCCD_WF1,
	eCCD_WH2,
	eCCD_WF2,
	eCCD_END,
	eCCD_EP1,
	eCCD_EP2,
	eCCD_EP3,
	eCCD_EP4,
};

class CPR_Data
{
public:
	CPR_Data();
	~CPR_Data();
public:
	void Load(FILE* pFile);
	void Save(FILE* pFile);
	//void Init(); //界面不能设置的参数初始化
	//void Empty();

public:
	void SetPRPara(ePRPara id, int val);
	int  GetPRPara(ePRPara id);

	void SetPRParaF(ePRParaF id, double para_val);
	double  GetPRParaF(ePRParaF id);

private:
	int m_iPRPara[100];
	double m_dPRPara[100];
};

class CIns_Data
{
public:
	CIns_Data();
	~CIns_Data();
public:
	void Load(FILE* pFile);
	void Save(FILE* pFile);
	//void Init(); //界面不能设置的参数初始化
	//void Empty();

public:
	void SetInsPara(eInsPara id, int val);
	int  GetInsPara(eInsPara id);

	void SetInsParaF(eInsParaF id, double para_val);
	double  GetInsParaF(eInsParaF id);

private:
	int m_insPara[100];
	double m_dInsPara[100];
};

class CMach_Data
{
public:
	CMach_Data();
	~CMach_Data();
public:
	void Load(FILE* pFile);
	void Save(FILE* pFile);
	//void Init(); //界面不能设置的参数初始化
	void Clear();

public:
	void SetMachPara(enum eMachParaI id, int val);
	int  GetMachPara(enum eMachParaI id);

	void SetMachParaF(enum eMachParaF id, double para_val);
	double  GetMachParaF(enum eMachParaF id);

private:
	int m_iMachPara[100];
	double m_dMachPara[100];
};
