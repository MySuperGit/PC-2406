#ifndef MACHINE_DATE_H_
#define MACHINE_DATE_H_

#define MAX_MACH_DATA 2000

enum MsgMode
{
	OK_CAN_RED = 0,
	OK_CAN_YEW,
	OK_RED,
	OK_YEW,
	OK_ABORT,						//弹出急停信号触发，这时候不能弹其他框，检测到正常信号要消失
	OK_CAN_INPUT_LC,				//进料料槽
	OK_CAN_STEP,					//step运行
};

enum MainMsgMode
{
	ENABLE_ALL_BTN=0,
	SWITCH_CAM,
	DO_RECEIVE_STRIP,// 接收到上一部分软件的出料料片处理
	DO_KYE_MSG, // 物理按键响应
};

enum WFSrhMode
{
	WFSRH_CLOSE=0,					// 关闭搜晶
	WFSRH_CAM,						// 相机识别
	WFSRH_POS,						// 点位识别
	WFSRH_PRG,						// 编程识别
	WFSRH_END
};

typedef enum MachID					//ctrl_ID
{
	id_cur_st,
	id_cur_prg,
	MACH_LANID,						// 语言id

#pragma region 50晶圆上下料
	MACH_WF_CHANGE_INOUT_START = 50,
	MACH_WF_CHANGE_R_READY_POS,		// R#准备位置
	MACH_WF_CHANGE_R_PK_POS,		// R#取料位置
	MACH_WF_CHANGE_R_PUT1_POS,		// R#放料位置1
	MACH_WF_CHANGE_R_PUT2_POS,		// R#放料位置2
	MACH_WF_CHANGE_R_RECYCLE_POS,	// R#收料位置
	MACH_WF_CHANGE_Z_READY_POS,		// 准备位置
	MACH_WF_CHANGE_Z_DECT_OFF_POS,	// 探测偏移
	MACH_WF_CHANGE_Z_PK_POS,
	MACH_WF_CHANGE_Z_PUT_POS,
	MACH_ENABLE_AUTO_WF_INOUT,		// 开启自动上下晶圆

	MACH_WF_CHANGE_INOUT_END,
#pragma endregion

#pragma region 100固晶参数
	MACH_BD_TAB_START = 100,		// A#固晶参数起始值
	MACH_BA_PICK_POS,				// 摆臂R取晶位
	MACH_BA_PICK_PRE,				// 摆臂R预取位
	MACH_BA_BOND_POS,				// 摆臂R固晶位
	MACH_BA_BOND_PRE,				// 摆臂R预固位
	MACH_BA_CLEAR_POS,				// 摆臂R清洗位
	MACH_BZ_PICK_POS,				// 摆臂Z取晶位
	MACH_BZ_PICK_RESET,				// 摆臂Z预取位
	MACH_BZ_PICK_DIV_STEP,			// 摆臂Z取晶补偿
	MACH_BZ_BOND_POS,				// 摆臂Z固晶位
	MACH_BZ_BOND_RESET,				// 摆臂Z预固位
	MACH_BZ_BOND_DIV_STEP,			// 摆臂Z固晶补偿
	MACH_EJP_PICK_POS,				// 顶针Z取晶位
	MACH_EJP_RESET,	  				// 顶针Z重置位
	MACH_BDTAB_PREP_INPUT_X,        // 固晶台预进料位置
	MACH_BDTAB_PREP_INPUT_Y,
	MACH_BDTAB_INPUT_X,				// 固晶台进料位置X
	MACH_BDTAB_INPUT_Y,				// 固晶台进料位置Y
	MACH_BDTAB_PREP_OUTPUT_X,		// 固晶台预出料位置X
	MACH_BDTAB_PREP_OUTPUT_Y,		// 固晶台预出料位置Y
	MACH_BDTAB_OUTPUT_X,			// 固晶台出料位置X
	MACH_BDTAB_OUTPUT_Y,			// 固晶台出料位置Y
	MACH_BDTAB_INOUT_X_VEL,			// 固晶台进出料X速度	
	MACH_BDTAB_INOUT_Y_VEL,			// 固晶台进出料Y速度
	MACH_JUMP_BD,					// 跳过固晶
	MACH_WF_CHANGE_X,				// 晶圆台自动下料位置
	MACH_WF_CHANGE_Y,
	MACH_DEL_LAST_BD_NUM,			// 反向删除固晶点数量
	MACH_F_SEND_CLAW2_PK_POS,		// 送料爪2进料位置
	MACH_F_SEND_CLAW2_OUT_POS,		// 送料爪2出料位置
	MACH_F_SEND_CLAW2_SATE_POS,		// 送料爪2安全位置
	MACH_F_SEND_CLAW1_PK_POS,		// 送料爪1进料位置
	MACH_F_SEND_CLAW1_OUT_POS,		// 送料爪1出料位置
	MACH_F_SEND_CLAW1_SATE_POS,		// 送料爪1安全位置
	MACH_PK_CLAW_PK_POS,			// 取料爪进料位置
	MACH_PK_CLAW_PUT_POS,			// 取料爪出料位置
	MACH_PK_CLAW_SAFE_POS,			// 取料爪安全位置
	MACH_WF_CHANGE_X2,				// 晶圆台手动下料位置
	MACH_WF_CHANGE_Y2,
	MACH_BD_TAB_END,				// A#固晶参数最大索引值
	MACH_BD_TAB_START_B = 150,		// B#固晶参数
	MACH_BD_TAB_END_B = MACH_BD_TAB_START_B - MACH_BD_TAB_START + MACH_BD_TAB_END, // B#固晶参数最大索引值

#pragma endregion

#pragma region 200下片取料刷胶合片
	MACH_DNPKSJ_START = 200,
	MACH_DN_PK_Z_READY_POS,
	MACH_DN_SJTAB_PK_Y_POS,			// 取料爪取料位置
	MACH_DN_PK_Z_OFF_POS,
	MACH_DN_SJTAB_PUT_Y_POS,
	MACH_DN_PK_PREP_PUT_Z_POS,
	MACH_DN_PK_PUT_Z_POS,
	MACH_DN_BDTAB_PUT_Y_POS,		// 刷胶后放料位置
	MACH_DN_BD_PREP_PUT_Z_POS,
	MACH_DN_BD_PUT_Z_POS,			//
	MACH_DN_SJ_READY_Z_POS,			// Z# 刷胶准备高度 
	MACH_DN_SJ_SJ_Z_POS,			// Z# 刷胶高度 
	MACH_DN_SJ_START_X_POS,			// X# 刷胶起始位置 
	MACH_DN_SJ_END_X_POS,			// X# 刷胶结束位置	
	MACH_DN_SJ_TIMES,				// 刷胶次数	
	MACH_DN_SJ_MAX_TIMES,			// 最大刷胶次数
	MACH_DN_SJ_CUR_TIMES,			// 当前刷胶次数
	MACH_DN_SJTAB_IN_X_POS,			// X# 刷胶台进料位置
	MACH_DN_SJTAB_IN_Y_POS,			// Y# 刷胶台进料位置
	MACH_DN_SJTAB_SJ_X_POS,			// X# 刷胶台刷胶位置 
	MACH_DN_SJTAB_SJ_Y_POS,			// Y# 刷胶台刷胶位置 
	MACH_DN_SJTAB_GET_Z_POS,
	MACH_SJ_MODE,					// 0:刷胶A网版，1刷胶B网版
	MACH_WB_A_MAX_TIMES,
	MACH_WB_B_MAX_TIMES,
	MACH_PRPE_INS_PK_Y_POS,
	MACH_PRPE_SJ_ROLLBACK_POS,		// Z# 刷胶的脱胶高度
	MACH_PRPE_SJ_ROLLBACK_TIME,		// Z# 刷胶的脱胶时间
	MACH_PRPE_SJ_ROLLBACK_NUM,		// Z# 刷胶的脱胶次数
	MACH_PRPE_SJ_ROLLBACK_SPEED,	// Z# 刷胶的脱胶速度
	MACH_DNPKSJ_END,
#pragma endregion

// 添加点胶相关参数
#pragma region 300点胶跳线参数
	MACH_EP_RC_START = 300,
	MACH_EP1_Z_READY_POS,			// Z#准备高度
	MACH_EP_Z_PREP_EP_POS,			// Z#预点胶高度
	MACH_EP_Z_EP_POS,				// Z1点胶高度
	MACH_EP_Z2_EP_POS,				// Z2点胶高度
	MACH_PK_RC_Z_READY_POS,
	MACH_PK_RC_Z_PREP_PK_POS,
	MACH_PK_RC_Z_PK_POS,
	MACH_BD_RC_Z_PRPE_POS,
	MACH_BD_RC_Z_POS,

	MACH_RC_SP_IN_TOTAL_LAYER,
	MACH_RC_SP_IN_CUR_LAYER,

	MACH_RC_SP_OUT_TOTAL_LAYER,
	MACH_RC_SP_OUT_CUR_LAYER,

	MACH_RC_SP_Z_READY_POS,
	MACH_RC_SP_Z_DL_POS,
	MACH_RC_SP_Z_JL_POS,

	MACH_F_EP1_X_READY_POS,// 点胶头1准备位置X
	MACH_F_EP1_Y_READY_POS,// 点胶头1准备位置Y
	MACH_F_PK_RC_X_PK_POS,
	MACH_F_PK_RC_Y_PK_POS,
	MACH_F_PK_RC_BAD_POS,

	MACH_F_RC_SP_IN_POS,
	MACH_F_RC_SP_OUT_POS,

	MACH_F_BD_RC_X_POS,
	MACH_F_BD_RC_Y_POS,
	MACH_F_PK_RC_BD_Y_POS,     

	MACH_EPTAB_PREP_IN_POS_X,//点胶台预进料位置x
	MACH_EPTAB_PREP_IN_POS_Y,//点胶台预进料位置Y
	MACH_EPTAB_INPUT_X,//点胶台进料位置x
	MACH_EPTAB_INPUT_Y,//点胶台进料位置Y
	MACH_EPTAB_PREP_OUT_POS_X,//点胶台预出料位置x
	MACH_EPTAB_PREP_OUT_POS_Y,//点胶台预出料位置Y
	MACH_EPTAB_OUTPUT_X,//点胶台出料位置x
	MACH_EPTAB_OUTPUT_Y,//点胶台出料位置Y

	MACH_RCTAB_PREP_IN_POS_X,
	MACH_RCTAB_PREP_IN_POS_Y,

	MACH_RCTAB_IN_POS_X,
	MACH_RCTAB_IN_POS_Y,
	MACH_RCTAB_OUT_POS_X,
	MACH_RCTAB_OUT_POS_Y,

	MACH_RC_JMP4_RC2_FLAG,
	MACH_RC_PK_PURG_FLAG,	//漏取调线去清洗位
	MACH_RC_FAIL_MODE,  //0去下一点，1去下一组群

	MACH_AFTER_CLOSE_EP2,// 多少点位后关闭点胶2

	MACH_JUMP_EP,// 跳过点胶
	MACH_JUMP_RC,// 跳过

	MACH_EP_ALG_MODE,			//对点开关 0：不对点，1：对点
	MACH_EP_PREPT_SWITCH,		//预滴胶定位开关
	MACH_EPO_PREPT_PCS,			//预滴胶定位单元点数量

	MACH_EP2_Z_READY_POS,// Z1准备高度
	MACH_F_EP2_X_READY_POS,// 点胶头2准备位置X
	MACH_F_EP2_Y_READY_POS,// 点胶头2准备位置Y
	MACH_EP2_Z_PREP_EP_POS,// Z2预点胶高度
	MACH_EP1_X_OFFSET,// 点胶头1-X#轴偏移补偿(点胶头离镜筒中心距离)
	MACH_EP1_Y_OFFSET,// 点胶头1-Y#轴偏移补偿(点胶头离镜筒中心距离)
	MACH_EP2_X_OFFSET,// 点胶头2-X#轴偏移补偿(点胶头离镜筒中心距离)
	MACH_EP2_Y_OFFSET,// 点胶头2-Y#轴偏移补偿(点胶头离镜筒中心距离)

	MACH_EPTAB_TRIP_POS_X,//点胶台排胶位置x
	MACH_EPTAB_TRIP_POS_Y,//点胶台排胶位置Y
	MACH_EPC_Z1,//点胶头1排胶高度
	MACH_EPC_Z2,//点胶头2排胶高度
	MACH_EPC_NUM,//排胶数量，0表示关闭
	MACH_EPC_AFTIMER,//排胶时间间隔
	MACH_SEND2_VAC_OFF,// 点胶送料爪真空提前关闭
	MACH_EPTAB_CLEAN_POS_X,//点胶台清洗位置x
	MACH_EPTAB_CLEAN_POS_Y,//点胶台清洗位置Y
	MACH_EPC_Z_BACK,//排胶高度回退距离
	
	MACH_EP_RC_END,
#pragma endregion

#pragma region 500延时参数
	MACH_DELAY_START = 500,

	MACH_SJ_SYN1_DELAY,//刷胶气缸1延时
	MACH_SJ_SYN2_DELAY,//刷胶气缸2延时
	MACH_WF_KJ_SYN_DELAY,//晶圆夹紧气缸延时
	MACH_SEND_CLAW_UD_SYN_DELAY,//送料爪气缸延时

	MACH_PK_VAC_DELAY,// 取料爪真空延时
	MACH_PK_FULL_DELAY, // 取料爪上下气缸延时

	MACH_SJ_TAB_VAC_DELAY,// 点胶台真空延时
	MACH_BD_TAB_VAC_DELAY,// A#固晶台真空延时
	MACH_SEND_CLAW_VAC_DELAY,

	MACH_INS_CAM_DELAY,// 10--检测相机后延时
	MACH_CCD_FREQ_DELAY, // 11--相机刷新间隔延时(null)


	MACH_EP_PREP_EP_DELAY,//预点胶延时
	MACH_EP_EP_DELAY,//点胶延时
	MACH_EP_AFTER_EP_DELAY,//点胶后延时

	MACH_SEND2_CLAW_UD_SYN_DELAY,// 送料爪2气缸延时
	MACH_SEND2_CLAW_VAC_DELAY,// 送料爪2真空延时
	MACH_BD_TAB_B_VAC_DELAY,// B#固晶台真空延时
	MACH_BLUERAPE_CLAW_UD_SYN_DELAY,// 蓝膜料爪气缸延时
	MACH_BLUERAPE_CLAW_VAC_DELAY,// 蓝膜料爪真空延时
	ACH_BLUERAPE_LC_Y_SYN_DELAY,// 蓝膜料槽Y气缸延时
	MACH_EP_PREP_CAL_DELAY,// 预校准扫描延时

	
	MACH_UP_SJ_SYN1_DELAY,// B#刷胶延时1
	MACH_UP_SJ_SYN2_DELAY,// B#刷胶延时2
	MACH_UP_PK_UD_SYN_DELAY,// B#取料爪上下气缸延时
	MACH_UP_PK_VAC_DELAY, //  B#取料真空延时
	MACH_UP_PK_FALL_DELAY,//  B#取料掉落延时
	MACH_FZ_FIX_SYN_DELAY,// 翻转台固定气缸延时
	MACH_SM_PK_UD_SYN_DELAY,// 取石墨上下气缸延时
	MACH_SM_FIX_SYN_DELAY,// 取石墨延时
	MACH_FZ_MTR_DELAY,//  翻转马达延时
	MACH_FZ_PREP_DELAY,//  预翻转延时
	MACH_FZ_TAB_VAC_DELAY,//  翻转台真空延时
	MACH_FZTAB_FULL_DELAY,//  翻转掉落延时

	MACH_DELAY_END,
#pragma endregion

#pragma region 800产量统计
	MACH_TT_BD = 800,
	MACH_ENABLE_INSPECT,
	MACH_ENABLE_INSPECT2,
	MACH_ENABLE_INSPECT3,
	MACH_INPECT1_SAMPLING,
	MACH_INPECT2_SAMPLING,
	MACH_INPECT3_SAMPLING,
	MACH_INSPECT1_LIGHT_VAL,
	MACH_INSPECT1_CCD_VAL,		
	MACH_INSPECT2_LIGHT_VAL,
	MACH_INSPECT2_CCD_VAL,
	MACH_INSPECT3_LIGHT_VAL,
	MACH_INSPECT3_CCD_VAL,
	MACH_DIE_BD_TOTAL,
	MACH_CUR_GROUP,
	MACH_CUR_PT,
	MACH_CUR_FD,
	MACH_SJ_A_TIMES,			// 刷胶次数计数
	MACH_SJ_B_TIMES,			// 刷胶次数计数
	MACH_MISS_DIE_TIMES,		// 漏晶次数计数
	MACH_NZ_NUM_MAX,			// 吸嘴使用次数上限
	MACH_CURR_NZ_NUM,			// 当前吸嘴使用次数
	MACH_EJP_NUM_MAX,			// 顶针使用次数上限
	MACH_CURR_EJP_NUM,
	MACH_UP_SJ_MAX_TIMES,
	MACH_UP_SJ_CUR_TIMES,

#pragma endregion

#pragma region 900光源
	MACH_SJ_LIGHT = 900,	// 下片（A#）刷胶检测光源
	MACH_BD_LIGHT,
	MACH_WF_LIGHT,
	MACH_EPCAL_LIGHT,
	MACH_PK_RC_LIGHT,
	MACH_WF_LIGHT2,
	MACH_RC_LIGHT,
	MACH_EP_LIGHT1,
	MACH_EP_LIGHT2,
	MACH_WF_LIGHT2_B,
	MACH_SJ_LIGHT_B,		// 上片（B#）刷胶检测光源
#pragma endregion

//--------------------------------------------
#pragma region 1000固晶延时
	MACH_BD_DELAY_START = 1000,
	MACH_BA_PICK_PRE_DELAY,			// 预取延迟
	MACH_BA_PICK_DELAY,				// 取晶时间
	MACH_BA_PICK_POST_DELAY,		// 取晶后延迟
	MACH_BA_BOND_PRE_DELAY,			// 预固延迟
	MACH_BA_BOND_DELAY,				// 固晶时间
	MACH_BA_BOND_POST_DELAY,		// 固晶后延迟
	MACH_BA_BOND_WEAK_BLOW_DELAY,	// 弱吹时间
	MACH_BA_BOND_CEAR_BLOW_DELAY,	// 清洗位吹气时间
	MACH_BA_BOND_BLOW_DELAY,		// 强吹时间
	MACH_BA_MISSDIE_CNT,			// 漏晶检测次数
	MACH_WH_CCD_DELAY,				// WH CCD 拍照延迟
	MACH_WF_CCD_DELAY,				// WF_CCD拍照延迟
	MACH_EJP_VAC_DELAY,				// 顶针真空延时
	MACH_BD_DELAY_END,

	MACH_BD_ALG_MODE=1090,			// 0.不对点1.组群对点2.每次对点
	MACH_ENABLE_MISSDIE,			// 开启漏晶检测
	MACH_EJP_CONT,					// EJP_使用次数
	MACH_COLLET_CONT,				// 吸咀_使用次数

	MACH_BD_ALG_MODE_B,				// 0.不对点1.组群对点2.每次对点
	MACH_ENABLE_MISSDIE_B,			// 开启漏晶检测
	MACH_EJP_CONT_B,				// EJP_使用次数
	MACH_COLLET_CONT_B,				// 吸咀_使用次数
	MACH_MISSBOND_CNT_A,			// A#漏固检测次数
	MACH_MISSBOND_CNT_B,			// B#漏固检测次数
		//1099已是极限值，不能再此地增加参数，否则跟晶圆参数冲突
#pragma endregion

#pragma region 1100晶圆参数
	MACH_WF_START = 1100,
	MACH_WF_CHG_X_POS,		//晶圆换料位X
	MACH_WF_CHG_Y_POS,	  	//晶圆换料位Y


	MACH_WF_DIE_SIZE_X,		//WF_晶片大小X
	MACH_WF_DIE_SIZE_Y,		//WF_晶片大小Y


	MACH_WF_SRCH_DIR_X,		//WF_晶片搜查方向X
	MACH_WF_SRCH_DIR_Y,		//WF_晶片搜查方向Y

	MACH_WF_SRH_MODE,	  	//晶圆搜查模式0,不识别1.自动识别
	PROG_WF_MISS_DIE_NUM,   //晶圆漏空个数
	PROG_WF_LOC_TIMES,      //晶圆定位次数

	MACH_WH_CCD_EXP,	  	//相机曝光
	MACH_WH_CCD_GAIN,	  	//相机增益
	MACH_WF_CCD_EXP,	  	//相机曝光
	MACH_WF_CCD_GAIN,	  	//相机增益

	ID_IMG_DRAW_WH_LX,
	ID_IMG_DRAW_WH_LY,
	ID_IMG_DRAW_WH_RX,
	ID_IMG_DRAW_WH_RY,

	ID_IMG_DRAW_WF_LX,
	ID_IMG_DRAW_WF_LY,
	ID_IMG_DRAW_WF_RX,
	ID_IMG_DRAW_WF_RY,


	MACH_PROG_ALG_MODE,
	MACH_PROG_ADJ_MODE,
	MACH_PROG_CHECK_DIE,	//漏晶次数
	MACH_PROG_RUN_MODE,

	//------
	MACH_CHK_SJ_POS1_DISABLE,//刷胶工位1禁用标志[1禁用，0启用]
	MACH_CHK_SJ_POS2_DISABLE,//刷胶工位2禁用标志[1禁用，0启用]

	MACH_CHK_RC_RAW12_DISABLE,//跳线料爪1-2禁用标志[1禁用，0启用]
	MACH_CHK_RC_RAW34_DISABLE,//跳线料爪3-4禁用标志[1禁用，0启用]

	MACH_CHK_PICK_PUSH_ZUP_ENABLE,//向上顶掉的取料方式

	MACH_WF_END,
#pragma endregion

#pragma region 1200晶圆旋转参数
	MACH_WF_CENT_START = 1200,
	MACH_WF_ROTATE_CENT_X,// 旋转中心点X
	MACH_WF_ROTATE_CENT_Y,// 旋转中心点Y
	MACH_WF_ROTATE_CENT_R,
	MACH_WF_R_PULSE_PER_DEG, //每度多少个脉冲
	MACH_WF_R_CENT_A_X,// 旋转中心设置点A
	MACH_WF_R_CENT_A_Y,
	MACH_WF_R_CENT_B_X,// 旋转中心设置点B
	MACH_WF_R_CENT_B_Y,
	MACH_WF_R_CENT_C_X,// 旋转中心设置点C
	MACH_WF_R_CENT_C_Y,

	MACH_WF_JL_R_POS,// 晶圆盘加料R位置

	MACH_WF_ROTATE_CAL_START_POS,
	MACH_WF_ROTATE_CAL_END_POS,

	MACH_WF_R_PULSE_PER_CIRCLE,

	MACH_WF_ANGLE_ALARM,

	MACH_ENABLE_AUTO_ANGLE_CAL,// 自动校正角度开关

	MACH_WF_CENT_END,

	MACH_WF_CENT_START_B = 1250,
	MACH_WF_ROTATE_CENT_X_B,// 旋转中心点X
	MACH_WF_ROTATE_CENT_Y_B,// 旋转中心点T
	MACH_WF_ROTATE_CENT_R_B,// 旋转中心R
	MACH_WF_R_PULSE_PER_DEG_B, //每度多少个脉冲
	MACH_WF_R_CENT_A_X_B,// 旋转中心设置点A
	MACH_WF_R_CENT_A_Y_B,
	MACH_WF_R_CENT_B_X_B,// 旋转中心设置点B
	MACH_WF_R_CENT_B_Y_B,
	MACH_WF_R_CENT_C_X_B,// 旋转中心设置点C
	MACH_WF_R_CENT_C_Y_B,

	MACH_WF_JL_R_POS_B,

	MACH_WF_ROTATE_CAL_START_POS_B,
	MACH_WF_ROTATE_CAL_END_POS_B,

	MACH_WF_R_PULSE_PER_CIRCLE_B,

	MACH_WF_ANGLE_ALARM_B,

	MACH_ENABLE_AUTO_ANGLE_CAL_B,

	MACH_WF_CENT_END_B,
#pragma endregion


#pragma region 1300上片取料刷胶合片--右
		MACH_UPPKSJFZ_START = 1300,
		MACH_UP_PK_Z_READY_POS,
		MACH_UP_SJTAB_PK_X_POS,
		MACH_UP_SJTAB_PK_Y_POS,
		MACH_UP_PK_Z_OFF_POS,
		MACH_UP_SJTAB_PUT_X_POS,
		MACH_UP_SJTAB_PUT_Y_POS,
		MACH_UP_PK_PREP_PUT_Z_POS,
		MACH_UP_PK_PUT_Z_POS,
		MACH_UP_PK_INPUT_X_POS,
		MACH_UP_PK_INPUT_Y_POS,

		MACH_UP_FOR_HP_X_POS,
		MACH_UP_FOR_HP_Y_POS,
		MACH_UP_BACK_HP_X_POS,
		MACH_UP_BACK_HP_Y_POS,

		MACH_UP_SJ_READY_Z_POS,
		MACH_UP_SJ_SJ_Z_POS,
		MACH_UP_SJ_START_X_POS,
		MACH_UP_SJ_END_X_POS,
		MACH_UP_SJ_TIMES,
		MACH_UP_SJTAB_SJ_X_POS,
		MACH_UP_SJTAB_SJ_Y_POS,

		MACH_UP_FZTAB_READY_POS,
		MACH_UP_FZTAB_FZ_POS,

		MACH_SEND_OUT_X_POS,
		MACH_UP_WORKTAB2_FOR_IN_X_POS,
		MACH_UP_WORKTAB2_FOR_IN_Y_POS,
		MACH_UP_WORKTAB2_BACK_IN_X_POS,
		MACH_UP_WORKTAB2_BACK_IN_Y_POS,
		MACH_HPTAB_HP_Y_RDRPOS,	//RDR pos

		MACH_HP_SINGLE_FLAG,// 单合片开关
		MACH_UPPKSJFZ_END,
#pragma endregion


#pragma region 1400石墨盘
		MACH_SMP_START = 1400,
		MACH_SMCLAW_DEBUG_Z_POS,
		MACH_SMCLAW_READY_Z_POS,
		MACH_SMCLAW_READY_Y_POS,// 准备位置
		MACH_SMCLAW_PK_Y_POS,
		MACH_SMCLAW_SEND_Y_POS,//放石墨盘位置[出料爪Y轴]
		MACH_SMCLAW_SEND_Z_POS,
		MACH_SMCLAW_OUT_Y_POS,

		MACH_SMTAB_INSM_X_POS,
		MACH_SMTAB_INSM_Y_POS,

		MACH_HPTAB_HP_X_POS,
		MACH_HPTAB_HP_Y_POS,

		MACH_SMTAB_PREP_HP_X_POS,// 预合片位置
		MACH_SMTAB_PREP_HP_Y_POS,
		MACH_SMTAB_FOR_HP_X_POS,// 前合片位置
		MACH_SMTAB_FOR_HP_Y_POS,
		MACH_SMTAB_BACK_HP_X_POS,// 后合片位置
		MACH_SMTAB_BACK_HP_Y_POS,

		MACH_SM_OUT_POS,
		MACH_SM_TT_LAYER,
		MACH_SM_TOP,
		MACH_SM_BOTTOM,
		MACH_SM_DIST,
		MACH_SM_CUR_LAYER,

		MACH_SMCLAW_OUT_Z_POS,
		MACH_SMTAB_INSM_X_POS_PRE,
		MACH_SMTAB_INSM_Y_POS_PRE,
		MACH_SMP_END,
#pragma endregion
};

typedef enum MachIdF
{
#pragma region 0晶圆参数
	MACH_F_WF_START = 0,
	MACH_F_DIE_STREET1_X,// 晶片间距设置点1
	MACH_F_DIE_STREET1_Y,
	MACH_F_DIE_STREET2_X,// 晶片间距设置点2
	MACH_F_DIE_STREET2_Y,
	MACH_F_DIE_STREET3_X,// 晶片间距设置点3
	MACH_F_DIE_STREET3_Y,

	MACH_F_WF_DIE_DIST_X,// WF_晶片间距X---脉冲
	MACH_F_WF_DIE_DIST_Y,// WF_晶片间距Y---脉冲

	MACH_F_WF_CEN_PT1_X,// 晶圆行程中心设置点1
	MACH_F_WF_CEN_PT1_Y,
	MACH_F_WF_CEN_PT2_X,// 晶圆行程中心设置点2
	MACH_F_WF_CEN_PT2_Y,
	MACH_F_WF_CEN_PT3_X,// 晶圆行程中心设置点3
	MACH_F_WF_CEN_PT3_Y,

	MACH_F_WF_CEN_X,// 晶圆行程中心X
	MACH_F_WF_CEN_Y,// 晶圆行程中心Y
	MACH_F_WF_CEN_R,// 晶圆行程中心R

	MACH_F_WF_PIX_DIST_X,  //WF_晶片间距X---像素
	MACH_F_WF_PIX_DIST_Y,  //WF_晶片间距Y---像素

	MACH_F_AGNLE_STEP,// 单次旋转角度

	PROG_F_DIST_X,// NULL
	PROG_F_DIST_Y,// NULL

	PROG_F_ANGLE_MIN,// 转动最小角度要求

	// B晶圆参数
	MACH_F_WF_B_START = 50,

	MACH_F_WF_B_END=100,

	MACH_F_WF_END,
#pragma endregion
};


class CMachDat
{
public:
	CMachDat();
	~CMachDat();
public:
	int Load();
	int Save();

public:
	int GetPageXPara(enum MachID id, int nTabID);
	void SetPageXPara(enum MachID id, int val, int nTabID);

	int GetPara(enum MachID id);
	int GetPara(enum MachID id,int &val);
	void SetPara(enum MachID id,int val); 

	double GetWfPara(enum MachIdF id, int nTabID);
	void SetWfPara(enum MachIdF id, double val, int nTabID);

	void GetParaF(enum MachIdF id,double &val);
	double GetParaF(enum MachIdF id);
	void SetParaF(enum MachIdF id,double val); 
private:
	int		m_iVal[MAX_MACH_DATA];
	double  m_dVal[MAX_MACH_DATA];
};

extern CMachDat g_MachDat;
#endif