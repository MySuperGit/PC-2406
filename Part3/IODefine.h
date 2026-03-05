#ifndef _IO_DEFINE_H
#define _IO_DEFINE_H

#define CUR_CAN_NO 0
#define MAX_CARD 4
#define MAX_AXIS 8
#define ACT_AXIS 32 // 实际使用轴数

enum Led_Status
{
	LED_RED = 0,
	LED_YEW,
	LED_GREEN
};

enum In_BitID
{
	// 1-1
	//IN_RX_PART2				= 16 * 0 + 1,		// 接收2号机下料信号
	// 1-2
	IN_AUTO_START_KEY			= 16 * 0 + 2,		// 软件启动键
	IN_AUTO_STOP_KEY			= 16 * 0 + 3,		// 软件停止键
	// 1-3
	IN_SJ_TAB_READY				= 16 * 0 + 4,		// 点胶台有料感应
	IN_ABORT					= 16 * 0 + 5,		// 急停保护信号
	// 1-4
	IN_ALL_SYN					= 16 * 0 + 6,		// 正压保护信号
	IN_ALL_VAC					= 16 * 0 + 7,		// 负压保护信号
	// 1-5
	IN_RC_TAB_READY				= 16 * 0 + 8,		// 跳线台有料感应
	// 1-6
	IN_PK_RC_READY1				= 16 * 0 + 10,		// 吸跳线真空感应1
	IN_PK_RC_READY2				= 16 * 0 + 11,		// 吸跳线真空感应2
	// 1-7
	// part1准备下料信号
	IN_PART1_READY				= 16 * 0 + 13,		// part1下料信号
	// 1-8
	IN_SEND_CLAW_TOP			= 16 * 0 + 14,		// 中转爪复位感应
	IN_SEND_CLAW_READY			= 16 * 0 + 15,		// 中转爪有料感应

	//2卡///////////////////////////////////////////////////////////////////////////
	// 2-1
	IN_CLIP_CLAW_TOP			= 16 * 1 + 0,		// 送跳线气缸感应
	IN_CLIP_TRIP_READY			= 16 * 1 + 1,		// 切跳线有料感应
	// 2-2
	IN_CLIP_POS_READY			= 16 * 1 + 2,		// 跳线带定位信号
	IN_CLIP_SEND_READY			= 16 * 1 + 3,		// 送跳线圏检测 && 跳线台有料检测
	// 2-3
	IN_OVEN_NITROGEN			= 16 * 1 + 4,		// 氮气保护信号
	// 2-4
	// 2-5
	// 2-6
	// 2-7
	// 2-8

	//3卡///////////////////////////////////////////////////////////////////////////
	// 3-1
	IN_SEND_CLAW2_TOP			= 16 * 2 + 0,		// 进炉气缸感应
	IN_SEND_CLAW2_READY			= 16 * 2 + 1,		// 进炉真空感应
	// 3-2
	IN_OVEN_IN_A_READY			= 16 * 2 + 2,		// A#进炉有料感应 -- 外
	IN_OVEN_IN_B_READY			= 16 * 2 + 3,		// B#进炉有料感应 -- 内
	// 3-3
	IN_OVEN_OUT_A_READY			= 16 * 2 + 4,		// A#出炉有料感应 -- 内
	IN_OVEN_OUT_B_READY			= 16 * 2 + 5,		// B#出炉有料感应 -- 外
	// 3-4
	IN_OVEN_OUT_SYN_READY		= 16 * 2 + 6,		// 出炉气缸复位感应 -- 上位
	IN_RMAG_PUSH_READY			= 16 * 2 + 7,		// 出炉卡料感应
	// 3-5
	IN_RMAG_PUSH_ERROR			= 16 * 2 + 8,		// 进料盒卡料信号
	IN_RMAG_FULL				= 16 * 2 + 9,		// 料盒排满感应
	// 3-6
	IN_RMAG_LOCK_READY			= 16 * 2 + 10,		// 1料盒夹紧气缸复位感应 -- 锁定到位
	IN_RMAG_LOCK_READY2			= 16 * 3 + 11,		// 2料盒夹紧气缸复位感应 -- 锁定到位
	// 3-7
	IN_RMAG_READY				= 16 * 2 + 12,		// 料盒到位感应1
	IN_RMAG_READY2				= 16 * 3 + 13,		// 料盒到位感应2
	// 3-8
	IN_WATER_T_READY			= 16 * 2 + 14,		// 水温度感应
	IN_WATER_REDAY				= 16 * 2 + 15,		// 水流量感应



	INBIT_INDEX_END,			// 有效输入口最大值
	IN_BD_RC_LOC_TOP,			// 贴跳线压料复位信号
	IN_SKIP_FULL_READY,			// 废料筒满料信号
	IN_SKIP_READY,				// 废料筒感应信号
	IN_DN_PK_LC_REAY,			// 下片取料料槽感应
	IN_SJ_SYN_RESET1,			// 刷胶气缸复位感应1
	IN_SJ_SYN_RESET2,			// 刷胶气缸复位感应2
	IN_DN_PK_CLAW_TO,			// 取料爪复位信号
	IN_DN_PK_CLAW_READY,		// 取料爪有料信号
	IN_BD_TAB1_REDAY,			// A#固晶台有料感应
	IN_WF_TAB1_REDAY,			// A#晶圆台有料感应
	IN_WF_TAB1_UNLOCK_REDAY,	// A#晶圆台夹料复位感应
	IN_EJP1_READY,				// A#顶针真空感应
	IN_MISS_DIE,				// VR1
	IN_BD_TAB2_REDAY,
	IN_MISS_DIE2,				// VR2
	IN_BD_TAB2_UNLOCK_REDAY,
	//IN_OVEN_OUT_READY,		// 出炉感应
	//IN_OVEN_IN_READY,			// 进
	IN_OVEN_IN_TOP,				// 
	IN_OVEN_OUT_TOP,			
	IN_SEPARATE_TRACK_SM_READY,	// 分离轨道有石墨感应
	IN_SEPARATE_CLAW_TRIKP_TOP,	// 分离取料爪上复位感应
	IN_SEPARATE_CLAW_SM_TOP,	// 分离取石墨爪上复位感应
	IN_SEPARATE_CLAW_TRIP_READY,// 分离取料片有料感应
	IN_SEPARATE_CLAW_SM_READY,	// 分离取石墨有料感应
	IN_SM_CLAW_BACK,			// 石墨料爪后到位感应
	IN_SM_CLAW_TOP,				// 石墨料爪上复位感应
	IN_SM_CLAW_READY,			// 石墨料爪有料感应
	IN_ROLL_SM_READY,			// 传送带有石墨感应
	IN_ROLL_SM_FULL_READY,		// 传送带满料感应
	IN_SM_CLAW_FRONT,			// 石墨料爪前到位感应
	IN_OVEN_SM_READY,			// (烤炉)结合轨道有石墨感应
	IN_SEPARATE_CLAW_TRIP_TOP,	// 分离取料爪上复位感应
	IN_RMAG_PUSH_TRACK_READY,
	IN_RX_PART2,				// 通信: 有料信号
};

//输出
enum Out_BitID
{
	//1卡------------------------------------------------------------------
	OUT_SEND1_UD_SYN	= 16 * 0 + 0,		// 中转爪上下气缸
	OUT_SEND_CLAW1_VAC	= 16 * 0 + 1,		// 中转爪真空	
	OUT_PK_RC_VAC1		= 16 * 0 + 2,		// 取跳线真空1	
	OUT_PK_RC_VAC2		= 16 * 0 + 3,		// 取跳线真空2	
	OUT_LED_RED			= 16 * 0 + 4,		// 红灯	
	OUT_LED_YELLOW		= 16 * 0 + 5,		// 黄灯
	OUT_LED_GREEN		= 16 * 0 + 6,		// 绿灯
	OUT_PART3_READY		= 16 * 0 + 7,		// part3准备接料信号
	//2卡------------------------------------------------------------------
	OUT_CLIP_CLAW_SYN	= 16 * 1 + 0,		// 送跳线上下气缸
	OUT_EP1_TRIG		= 16 * 1 + 5,		// 点胶1触发
	OUT_EP2_TRIG		= 16 * 1 + 6,		// 点胶2触发
	OUT_EP3_TRIG		= 16 * 1 + 7,		// 点胶3触发

	//3卡------------------------------------------------------------------
	OUT_SEND_CLAW2_VAC	= 16 * 2 + 0,		// 进炉真空电磁阀
	OUT_SEND_CLAW2_SYN  = 16 * 2 + 1,		// 进炉气缸
	OUT_OVEN_OUT_VAC	= 16 * 2 + 2,		// 出炉气缸
	OUT_RMAG_LOCK_SYN	= 16 * 2 + 6,		// 夹料盒气缸

	
	OutBitEnd,
	OUT_SJ_SYN1,	//刷胶气缸1
	OUT_SJ_SYN2,	//刷胶气缸2  
	OUT_BD_RC_LOC_SYN,// 贴跳线压料气缸
	OUT_EJPTAB_Z_VAC,//顶针座气缸---NULL
	OUT_DN_EPTAB_LOCK_SYN,  // 下片点胶台气缸
	OUT_SJ_TAB_VAC,   //刷胶台真空
	OUT_DN_SJ_TAB_SYN,    //刷胶台气缸----NULL
	OUT_DN_WHTAB_LOCK_SYN,  // 下片固晶台气缸
	OUT_BD_TAB1_SYN,    //固晶台1气缸	----NULL
	OUT_PK_CLAW_UD_SYN,    //取料爪上下气缸
	OUT_PK_CLAW_VAC,    //取料爪真空
	OUT_BD_TAB_VAC,   //A#固晶台真空 
	OUT_NZ_VAC,   //A#吸嘴真空 
	OUT_NZ_WEAK_BLOW,//A#吸嘴弱吹 
	OUT_NZ_BLOW,   //A#吸嘴吹气
	OUT_EJP_VAC,	//A#顶针真空
	OUT_WFTAB_A_LOCK_SYN,
	OUT_NZ_B_VAC,   //B#吸嘴真空 
	OUT_NZ_B_WEAK_BLOW,//B#吸嘴弱吹 
	OUT_NZ_B_BLOW,   //B#吸嘴吹气
	OUT_EJP_B_VAC,	//B#顶针真空
	OUT_BDTAB_B_VAC,   //B#固晶台真空 
	OUT_PK_RC_BLOW,		// 吸跳线弱吹 
	OUT_TX_PART2,//输出到2号机——3号机上料
	OUT_SEPARATE_CALW_TRIP_VAC,	//分离爪取料真空
	OUT_SEPARATE_CALW_TRIP_UD_SYN,	//分离爪取料气缸
	OUT_SEPARATE_CALW_SM_VAC,   // 分离爪取盘真空
	OUT_SM_CLAW_LR_SYN,		// 石墨料爪左右气缸
	OUT_SM_CLAW_UD_SYN,		// 石墨料爪上下气缸
	OUT_OVEN_OUT_SYN,		// 出炉气缸
	OUT_BELT_ROLL_SW,		// 传送带启停
	OUT_SEPARATE_CALW_SM_UD_SYN,   // 分离爪取盘气缸
	OUT_SM_CLAW_VAC,			// 石墨料爪真空
	OUT_EPTABLE_VAC,			// 点胶台真空
	OUT_RCTABLE_VAC,			// 跳线台真空
	OUT_OVEN_IN_SYN,			// 进炉气缸
	OUT_OVEN_IN_VAC,			// 进炉真空		
};

#endif
