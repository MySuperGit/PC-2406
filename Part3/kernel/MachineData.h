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
	OK_CAN_STEP,					//Step 运行
};

enum MainMsgMode
{
	ENABLE_ALL_BTN=0,
	SWITCH_CAM,
	DO_RECEIVE_STRIP,				// 接收到上一部分软件的出料料片处理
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

#pragma region 100固晶参数
	MACH_BD_TAB_START = 100,		//A固晶参数
	MACH_BA_PICK_POS,				//摆臂R取晶位
	MACH_BA_PICK_PRE,				//摆臂R预取位
	MACH_BA_BOND_POS,				//摆臂R固晶位
	MACH_BA_BOND_PRE,				//摆臂R预固位
	MACH_BA_CLEAR_POS,				//摆臂R清洗位

	MACH_BZ_PICK_POS,				//摆臂Z取晶位
	MACH_BZ_PICK_RESET,				//摆臂Z预取位
	MACH_BZ_PICK_DIV_STEP,			//摆臂Z取晶补偿
	MACH_BZ_BOND_POS,				//摆臂Z固晶位
	MACH_BZ_BOND_RESET,				//摆臂Z预固位
	MACH_BZ_BOND_DIV_STEP,			//摆臂Z固晶补偿

	MACH_EJP_PICK_POS,				//顶针Z取晶位
	MACH_EJP_RESET,	  				//顶针Z重置位

	MACH_BDTAB_PREP_INPUT_X,// 固晶台预进料位置
	MACH_BDTAB_PREP_INPUT_Y,
	MACH_BDTAB_INPUT_X,				//固晶台进料位置X
	MACH_BDTAB_INPUT_Y,				//固晶台进料位置Y

	MACH_BDTAB_PREP_OUTPUT_X,		//固晶台预出料位置X
	MACH_BDTAB_PREP_OUTPUT_Y,		//固晶台预出料位置Y
	MACH_BDTAB_OUTPUT_X,			//固晶台出料位置X
	MACH_BDTAB_OUTPUT_Y,			//固晶台出料位置Y

	MACH_BDTAB_INOUT_X_VEL,
	MACH_BDTAB_INOUT_Y_VEL,

	MACH_JUMP_BD, // 跳过固晶

	MACH_WF_CHANGE_X,
	MACH_WF_CHANGE_Y,

	MACH_DEL_LAST_BD_NUM,// 反向删除固晶点数量

	MACH_F_SEND_CLAW2_PK_POS,// 进炉膛料爪进料位置
	MACH_F_SEND_CLAW2_OUT_POS,// 进炉膛料爪出料位置
	MACH_F_SEND_CLAW2_SATE_POS,// 进炉膛料爪安全位置

	MACH_PK_CLAW_PK_POS,// 取料爪进料位置
	MACH_PK_CLAW_PUT_POS,// 取料爪出料位置
	MACH_PK_CLAW_SATE_POS,// 取料爪安全位置 

	MACH_BD_TAB_END, // 固晶参数最大索引值

	MACH_BD_TAB_START_B = 150,		//B固晶参数
	//...
	MACH_BD_TAB_END_B=199, // B固晶参数最大索引值

#pragma endregion

#pragma region 200下片取料刷胶合片
	MACH_DNPKSJ_START = 200,
	MACH_DN_PK_Z_READY_POS,
	MACH_DN_SJTAB_PK_Y_POS,
	MACH_DN_PK_Z_OFF_POS,
	MACH_DN_SJTAB_PUT_Y_POS,
	MACH_DN_PK_PREP_PUT_Z_POS,
	MACH_DN_PK_PUT_Z_POS,
	MACH_DN_BDTAB_PUT_Y_POS,
	MACH_DN_BD_PREP_PUT_Z_POS,
	MACH_DN_BD_PUT_Z_POS,

	MACH_DN_SJ_READY_Z_POS,
	MACH_DN_SJ_SJ_Z_POS,
	MACH_DN_SJ_START_X_POS,
	MACH_DN_SJ_END_X_POS,
	MACH_DN_SJ_TIMES,
	MACH_DN_SJ_MAX_TIMES,
	MACH_DN_SJ_CUR_TIMES,

	MACH_DN_SJTAB_IN_X_POS,
	MACH_DN_SJTAB_IN_Y_POS,
	MACH_DN_SJTAB_SJ_X_POS,
	MACH_DN_SJTAB_SJ_Y_POS,

	MACH_DN_SJTAB_GET_Z_POS,

	MACH_SJ_MODE, //0:刷胶A网版，1刷胶B网版

	MACH_WB_A_MAX_TIMES,
	MACH_WB_B_MAX_TIMES,

	MACH_PRPE_INS_PK_Y_POS,

	MACH_DNPKSJ_END,
#pragma endregion

// 添加点胶相关参数 [2022-11-9 Pizhufan]
#pragma region 300点胶跳线参数
	MACH_EP_RC_START = 300,
	MACH_EP1_Z_READY_POS,// Z准备高度
	MACH_EP_Z_PREP_EP_POS,// Z预点胶高度
	MACH_EP_Z_EP_POS,// Z1点胶高度
	MACH_EP_Z2_EP_POS,// Z2点胶高度

	MACH_F_EP1_X_READY_POS,// 点胶头1准备位置X
	MACH_F_EP1_Y_READY_POS,// 点胶头1准备位置Y
	
	MACH_EPTAB_PREP_IN_POS_X,//点胶台预进料位置x
	MACH_EPTAB_PREP_IN_POS_Y,//点胶台预进料位置Y

	MACH_EPTAB_INPUT_X,//点胶台进料位置x
	MACH_EPTAB_INPUT_Y,//点胶台进料位置Y

	MACH_EPTAB_PREP_OUT_POS_X,//点胶台预出料位置x
	MACH_EPTAB_PREP_OUT_POS_Y,//点胶台预出料位置Y

	MACH_EPTAB_OUTPUT_X,//点胶台出料位置x
	MACH_EPTAB_OUTPUT_Y,//点胶台出料位置Y

	MACH_AFTER_CLOSE_EP2,		// 多少点位后关闭点胶2
	MACH_JUMP_EP,				// 跳过点胶
	MACH_EP_ALG_MODE,			// 对点开关 0：不对点，1：对点
	MACH_EP_PREPT_SWITCH,		// 预滴胶定位开关
	MACH_EPO_PREPT_PCS,			// 预滴胶定位单元点数量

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
	MACH_EPTAB_CLEAN_POS_X,			//点胶台清洗位置x
	MACH_EPTAB_CLEAN_POS_Y,			//点胶台清洗位置Y
		// 跳线参数
	MACH_PK_RC_READY_Z_POS,			// 准备上料位X#
	MACH_RC_READY_Y_POS,			// 准备位置
	MACH_RC_PK_Y_POS,				// 吸跳线位置Y1
	MACH_RC_PK_Z_POS,				// 吸跳线高度1
	MACH_RC_PK_Y_POS2,				// 吸跳线位置2
	MACH_RC_PK_Z_POS2,				// 吸跳线高度2
	MACH_RC_BD_X_POS,				// 贴跳线位置X
	MACH_RC_BD_Y_POS,				// 贴跳线位置Y
	MACH_RC_BD_Z_POS,				// 贴跳线高度
	MACH_RC_CLEAR_Y_POS,			// 吸嘴清洗位置
	MACH_RCTAB_PREP_IN_POS_X,		// 跳线台预备上料位X
	MACH_RCTAB_PREP_IN_POS_Y,		// 跳线台预备上料位Y
	MACH_RCTAB_X_IN_POS,			// 跳线台上料位X
	MACH_RCTAB_Y_IN_POS,			// 跳线台上料位Y
	MACH_RCTAB_X_PREP_OUT_POS,		// 跳线台预备下料位X
	MACH_RCTAB_Y_PREP_OUT_POS,		// 跳线台预备下料位Y
	MACH_RCTAB_X_OUT_POS,			// 跳线台下料位X
	MACH_RCTAB_Y_OUT_POS,			// 跳线台下料位Y
	MACH_SEND_RC_X_POS,				// 送跳线距离
	MACH_CUT_RC_READY_Z_POS,		// 切跳线准备高度
	MACH_CUT_RC_PREP_CUT_Z_POS,		// 切跳线预切高度
	MACH_CUT_RC_CUT_Z_POS,			// 切跳线冲切高度1
	MACH_CUT_RC_CUT_Z_POS2,			// 切跳线冲切高度2
	MACH_CUT_SPD,					// 切跳线冲切速度
	MACH_SEND_RC_START_X_POS,		// 送跳线开始位置
	MACH_SEND_RC_END_X_POS,			// 送跳线结束位置1
	MACH_SEND_RC_END_X_POS2,		// 送跳线结束位置2
	MACH_SEND_RC_NUMS,				// 跳线个数
	MACH_SEND_RC_DIST,				// 跳线间距
	MACH_ENALBE_CLEAR_RC_BLOW,		// 开启自动去清洗位吹气
	MACH_RC_BD_PREP_Z_POS,			// 跳线慢速升起高度
	MACH_RC_SLOW_SPD,				// 跳线慢速升起速度
	MACH_ENALBE_RC_SLOW_MODE,		// 开启跳线慢速升起模式
	MACH_BDRC_ENABLE_ENC,			// 贴跳线开启编码器保护
	MACH_PK_RC_Z_PREP_PK_POS,
	MACH_BD_RC_Z_PRPE_POS,
	MACH_RC_SP_IN_TOTAL_LAYER,
	MACH_RC_SP_IN_CUR_LAYER,
	MACH_RC_SP_OUT_TOTAL_LAYER,
	MACH_RC_SP_OUT_CUR_LAYER,
	MACH_RC_SP_Z_READY_POS,
	MACH_RC_SP_Z_DL_POS,
	MACH_RC_SP_Z_JL_POS,
	MACH_F_PK_RC_X_PK_POS,
	MACH_F_PK_RC_BAD_POS,
	MACH_F_RC_SP_IN_POS,
	MACH_F_RC_SP_OUT_POS,
	MACH_F_PK_RC_BD_Y_POS,
	MACH_RC_JMP4_RC2_FLAG,
	MACH_RC_PK_PURG_FLAG,			// 漏取调线去清洗位
	MACH_RC_FAIL_MODE,				// 0去下一点，1去下一组群
	MACH_JUMP_RC,					// 跳过跳线
	MACH_EPC_Z_BACK,				// 排胶高度回退距离

	MACH_EP_RC_END,
#pragma endregion

#pragma region 500延时参数
	MACH_DELAY_START = 500,
	MACH_SJ_SYN1_DELAY,
	MACH_SJ_SYN2_DELAY,

	MACH_PK_SYN_DELAY, // 料带爪上下气缸延时
	MACH_PK_VAC_DELAY,//  取料爪真空延时

	MACH_SEND_CLAW_UD_SYN_DELAY,// 送料爪1气缸延时
	MACH_SEND_CLAW_VAC_DELAY,//  送料爪1真空延时

	MACH_SEND2_CLAW_UD_SYN_DELAY,// 送料爪2气缸延时
	MACH_SEND2_CLAW_VAC_DELAY,// 送料爪2真空延时

	MACH_SJ_TAB_VAC_DELAY,// 点胶台真空延时
	MACH_RC_TAB_VAC_DELAY,// 跳线台真空延时
	
	MACH_INS_CAM_DELAY,// 检测相机后延时
	MACH_CCD_FREQ_DELAY, // 相机刷新间隔延时

	MACH_BDRC_SYN_LOC_DELAY, // 贴跳线压料气缸延时

	MACH_EP_PREP_EP_DELAY,//预点胶延时
	MACH_EP_EP_DELAY,//点胶延时
	MACH_EP_AFTER_EP_DELAY,//点胶后延时

	MACH_SM_CLAW_UD_SYN_DELAY, // 石墨爪上下气缸延时
	MACH_SM_CLAW_LR_SYN_DELAY, // 石墨爪左右气缸延时

	MACH_OVEN_INX_UD_SYN_DELAY, // 进炉X上下气缸延时
	MACH_OVEN_OUTX_UD_SYN_DELAY, // 出炉X上下气缸延时

	MACH_SEPARATE_STRIP_CLAW_UD_SYN_DELAY, // 分离取料片爪上下气缸延时
	MACH_SEPARATE_SM_CLAW_UD_SYN_DELAY, // 分离取石墨爪上下气缸延时
	MACH_SEPARATE_STRIP_CLAW_VAC_DELAY, // 分离取料片爪真空延时
	MACH_SEPARATE_SM_CLAW_VAC_DELAY, // 分离取石墨爪真空延时

	MACH_RMAG_LOCK_SYN_DELAY, // 料盒固定气缸延时
	MACH_BELT_ROOL_DELAY, // 料带单次滚动时间
	MACH_OVEN_INOUT_X_TIMES, // 烤炉推料需要时间(秒)

	
	MACH_BD_TAB_B_VAC_DELAY,// B固晶台真空延时
	MACH_EP_PREP_CAL_DELAY,// 预校准扫描延时
	MACH_WF_KJ_SYN_DELAY,
	MACH_DELAY_END,

	MACH_BD_TAB_VAC_DELAY,// A固晶台真空延时
#pragma endregion

#pragma region 600料盒参数
		MACH_MAG_START = 600,
		MACH_LMAG_START= MACH_MAG_START,// 左料盒参数 [6/19/2023 Pillers]
		MACH_LMAG_Z_LAYERS,// 左料盒层数
		MACH_CURMAGSLOT_L,//--- 左料盒当前层数
		MACH_LMAG_Z_GAPSTEP,		//--- 左料盒层间距
		MACH_LMAG_Z_FIRSTPOS,	//--- 左料盒首层 pos
		MACH_LMAG_Z_LASTPOS,		//--- 左料盒尾层 pos
		MACH_LMAG_Z_LOADPOS,// 左料盒加载高度
		MACH_LMAG_Z_LOAD_BACKPOS,// 左料盒加载回退高度
		MACH_LMAG_Z_UNLOADPOS,// 左料盒排出高度
		MACH_LMAG_Z_UNLOAD_BACKPOS,// 左料盒排出回退高度
		MACH_LMAG_Y_UNLOAD_PK,// 左料盒排出取料Y位置
		MACH_LMAG_Y_UNLOAD_OUT,// 左料盒排出Y位置
		MACH_LMAG_Z_UNLOCK_POS,// 左料盒排出松开高度
		MACH_TRIPOUT_ROLLS,// 出料滚动圈数
		MACH_TRIPOUT_ROLLSPD,// 出料滚动速度
		
		MACH_RMAG_START=620,// 右料盒参数
		MACH_RMAG_Z_LAYERS,// 右料盒层数
		MACH_CURMAGSLOT_R,//--- 右料盒当前层数
		MACH_RMAG_Z_GAPSTEP,		//--- 右料盒层间距
		MACH_RMAG_Z_FIRSTPOS,	//--- 右料盒首层 pos
		MACH_RMAG_Z_LASTPOS,		//--- 右料盒尾层 pos
		MACH_RMAG_Z_LOADPOS,// 右料盒加载高度
		MACH_RMAG_Z_LOAD_BACKPOS,// 右料盒加载回退高度
		MACH_RMAG_Z_UNLOADPOS,// 右料盒排出高度
		MACH_RMAG_Z_UNLOAD_BACKPOS,// 右料盒排出回退高度
		MACH_RMAG_Y_UNLOAD_PK,			// 料盒排出Y开始位置
		MACH_RMAG_Y_UNLOAD_OUT,			// 料盒排出Y结束位置
		MACH_RMAG_Z_UNLOCK_POS,// 右料盒排出松开高度
		MACH_TRIPIN_ROLLS,// 进料滚动圈数
		MACH_TRIPIN_ROLLSPD,// 进料滚动速度
		MACH_RMAG_PUSH_X_START_POS,// 右料盒推料X开始位置
		MACH_RMAG_PUSH_X_END_POS,// 右料盒推料X结束位置
		MACH_MAG_END,
#pragma endregion

#pragma region 700烤炉参数
		MACH_OVEN_START = 700,
		MACH_SM_OUT_PK_POS, // 分离爪--取石墨位置
		MACH_SM_OUT_PUT_POS, // 分离爪--放石墨位置
		MACH_STIRP_OUT_PK_POS, // 分离爪--取料片位置
		MACH_STIRP_OUT_PUT_POS, // 分离爪--放料片位置

		MACH_OVEN_IN_READY_POS, // 进炉X轴--准备位置
		MACH_OVEN_IN_PRESS_POS, // 进炉X轴--压料位置
		MACH_OVEN_IN_START_POS, // 进炉X轴--开始位置
		MACH_OVEN_IN_END_POS, // 进炉X轴--结束位置

		MACH_OVEN_OUT_START_POS, // 出炉X轴--开始位置
		MACH_OVEN_OUT_END_POS, // 出炉X轴--结束位置

		MACH_OVEN_X_START_POS, // 烤炉前推--开始位置
		MACH_OVEN_X_END_POS, // 烤炉前推--结束位置
		MACH_OVEN_Z_UP_POS, // 烤炉Z--上位
		MACH_OVEN_Z_DN_POS, // 烤炉Z--下位
		MACH_OVEN_LOOP_TIME, // 烤炉循环时间

		MACH_OVEN_COM_PORT,// 烤炉串口号
		MACH_WATER_ERROR_SW,//水流量监控开关
		MACH_WATERT_ERROR_SW,//水温监控开关
		MACH_NITROGEN_ERROR_SW,//氮气监控开关
		MACH_OVENT_ERROR_SW,//炉温监控开关

		MACH_OVEN_END,
#pragma endregion

#pragma region 800产量统计
MACH_TT_BD = 800,
MACH_ENABLE_INSPECT,
MACH_ENABLE_INSPECT2, // 点胶检测是否开启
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

MACH_SJ_A_TIMES,
MACH_SJ_B_TIMES,
MACH_MISS_DIE_TIMES,

MACH_NZ_NUM_MAX,// 吸嘴使用次数上限
MACH_CURR_NZ_NUM,

MACH_EJP_NUM_MAX,// 顶针使用次数上限
MACH_CURR_EJP_NUM,

MACH_CUT_LIMIT,// 磨具裁切次数上限
MACH_CUT_TOTAL, // 磨具裁切次数统计
MACH_SM_OUT_TOTAL,// 出石墨数统计

MACH_UP_SJ_MAX_TIMES,
MACH_UP_SJ_CUR_TIMES,

MACH_EP_CUR_GRP,// 点胶当前组
MACH_EP_CUR_PT,
MACH_EP_CUR_FD,

MACH_RC_CUR_GRP,// 跳线当前组
MACH_RC_CUR_PT,
MACH_RC_CUR_FD,

#pragma endregion

#pragma region 900光源
MACH_SJ_LIGHT = 900,
MACH_BD_LIGHT,
MACH_WF_LIGHT,
MACH_EPCAL_LIGHT,
MACH_PK_RC_LIGHT,
MACH_WF_LIGHT2,
MACH_RC_LIGHT,
MACH_EP_LIGHT1,
MACH_EP_LIGHT2,
MACH_WF_LIGHT2_B,
#pragma endregion

//--------------------------------------------
#pragma region 1000固晶延时
MACH_BD_DELAY_START = 1000,
MACH_BA_PICK_PRE_DELAY,		//预取延迟
MACH_BA_PICK_DELAY,			//取晶时间
MACH_BA_PICK_POST_DELAY,	//取晶后延迟
MACH_BA_BOND_PRE_DELAY,		//预固延迟
MACH_BA_BOND_DELAY,		    //固晶时间
MACH_BA_BOND_POST_DELAY,	//固晶后延迟
MACH_BA_BOND_WEAK_BLOW_DELAY,		//弱吹时间
MACH_BA_BOND_CEAR_BLOW_DELAY,		//清洗位吹气时间
MACH_BA_BOND_BLOW_DELAY,		    //强吹时间
MACH_BA_MISSDIE_CNT,		//漏晶检测次数
//--------------------------------------------
MACH_WH_CCD_DELAY,			//WH CCD 拍照延迟
MACH_WF_CCD_DELAY,			//WF_CCD拍照延迟
MACH_BD_DELAY_END,

	MACH_BD_ALG_MODE=1090, //0.不对点1.组群对点2.每次对点
	MACH_ENABLE_MISSDIE,	//开启漏晶检测
	MACH_EJP_CONT,			//EJP_使用次数
	MACH_COLLET_CONT,		//吸咀_使用次数

	MACH_BD_ALG_MODE_B, //0.不对点1.组群对点2.每次对点
	MACH_ENABLE_MISSDIE_B,	//开启漏晶检测
	MACH_EJP_CONT_B,			//EJP_使用次数
	MACH_COLLET_CONT_B,		//吸咀_使用次数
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
	PROG_WF_MISS_DIE_NUM,//晶圆漏空个数
	PROG_WF_LOC_TIMES,//晶圆定位次数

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
	MACH_WF_ROTATE_CENT_X,
	MACH_WF_ROTATE_CENT_Y,
	MACH_WF_ROTATE_CENT_R,
	MACH_WF_R_PULSE_PER_DEG, //每度多少个脉冲
	MACH_WF_R_CENT_A_X,
	MACH_WF_R_CENT_A_Y,
	MACH_WF_R_CENT_B_X,
	MACH_WF_R_CENT_B_Y,
	MACH_WF_R_CENT_C_X,
	MACH_WF_R_CENT_C_Y,

	MACH_WF_JL_R_POS,

	MACH_WF_ROTATE_CAL_START_POS,
	MACH_WF_ROTATE_CAL_END_POS,

	MACH_WF_R_PULSE_PER_CIRCLE,

	MACH_WF_ANGLE_ALARM,

	MACH_ENABLE_AUTO_ANGLE_CAL,// 自动校正角度开关

	MACH_ENABLE_AUTO_WF_INOUT,// 晶片角度校正最小度数

	MACH_WF_CENT_END,

	MACH_WF_CENT_START_B = 1250,
	MACH_WF_ROTATE_CENT_X_B,
	MACH_WF_ROTATE_CENT_Y_B,
	MACH_WF_ROTATE_CENT_R_B,
	MACH_WF_R_PULSE_PER_DEG_B, //每度多少个脉冲
	MACH_WF_R_CENT_A_X_B,
	MACH_WF_R_CENT_A_Y_B,
	MACH_WF_R_CENT_B_X_B,
	MACH_WF_R_CENT_B_Y_B,
	MACH_WF_R_CENT_C_X_B,
	MACH_WF_R_CENT_C_Y_B,

	MACH_WF_JL_R_POS_B,

	MACH_WF_ROTATE_CAL_START_POS_B,
	MACH_WF_ROTATE_CAL_END_POS_B,

	MACH_WF_R_PULSE_PER_CIRCLE_B,

	MACH_WF_ANGLE_ALARM_B,

	MACH_ENABLE_AUTO_ANGLE_CAL_B,

	MACH_ENABLE_AUTO_WF_INOUT_B,

	MACH_WF_CENT_END_B,
#pragma endregion
};

typedef enum MachIdF
{
#pragma region 0晶圆参数
	MACH_F_WF_START = 0,
	MACH_F_DIE_STREET1_X,
	MACH_F_DIE_STREET1_Y,
	MACH_F_DIE_STREET2_X,
	MACH_F_DIE_STREET2_Y,
	MACH_F_DIE_STREET3_X,
	MACH_F_DIE_STREET3_Y,

	MACH_F_WF_DIE_DIST_X,		//WF_晶片间距X
	MACH_F_WF_DIE_DIST_Y,		//WF_晶片间距Y

	MACH_F_WF_CEN_PT1_X,
	MACH_F_WF_CEN_PT1_Y,
	MACH_F_WF_CEN_PT2_X,
	MACH_F_WF_CEN_PT2_Y,
	MACH_F_WF_CEN_PT3_X,
	MACH_F_WF_CEN_PT3_Y,

	MACH_F_WF_CEN_X,
	MACH_F_WF_CEN_Y,
	MACH_F_WF_CEN_R,

	MACH_F_WF_PIX_DIST_X,   //WF_晶片间距X像素
	MACH_F_WF_PIX_DIST_Y,

	MACH_F_AGNLE_STEP,

	PROG_F_DIST_X,// WF_晶片间距X
	PROG_F_DIST_Y,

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
	int		m_iSaveVal[MAX_MACH_DATA];

	double  m_dVal[MAX_MACH_DATA];
	double  m_dSaveVal[MAX_MACH_DATA];
};

extern CMachDat g_MachDat;
#endif