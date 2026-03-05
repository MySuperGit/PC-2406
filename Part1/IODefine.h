#ifndef _IO_DEFINE_H
#define _IO_DEFINE_H


#define DOULBE_CAN  0   // 双can模式

#define CAN_1_ID    0   // CAN1 id
#define CAN_2_ID    1	// CAN2 id

#if DOULBE_CAN
#define CAN_1_CARD_MAX 2   //CAN1 卡数量
#define CAN_2_CARD_MAX 2   //CAN2 卡数量
#else
#define CAN_1_CARD_MAX 4   //CAN1 卡数量
#define CAN_2_CARD_MAX 0   //CAN2 卡数量
#endif

#define MAX_CARD (CAN_1_CARD_MAX+CAN_2_CARD_MAX) // 卡总数量
#define MAX_AXIS 8 //单张卡轴数
#define ACT_AXIS 32 //实际使用轴数
#define MAX_CLAW 5 // 料爪个数


enum DB_PAGEID
{
	eDbPageA,// 固晶A
	eDbPageB,// 固晶B
	eDbPageEnd
};

enum Led_Status
{
	LED_RED = 0,
	LED_YEW,
	LED_GREEN
};

enum In_BitID
{
	//1-1
	IN_DN_PK_CLAW_TOP = 0,// 取料爪复位信号  -- 气缸上位
	IN_DN_PK_CLAW_READY = 1,// 取料爪有料信号
	//1-2
	IN_ABORT = 2,// 急停保护信号
	//1-3
	IN_SJ_SYN_RESET1 = 4,// 刷胶气缸复位感应1
	IN_SJ_SYN_RESET2 = 5,// 刷胶气缸复位感应2
	//1-4
	IN_SJ_TAB_READY = 6,// 刷胶台有料感应
	IN_DN_PK_LC_REAY = 7,// 下片取料料槽感应
	//1-5
	IN_ALL_SYN = 8,// 正压保护信号
	IN_ALL_VAC = 9,// 负压保护信号
	//1-6
	IN_BLUE_TAPE_CLAW_READY = 11,// 蓝膜料爪有料感应
	//1-7
	IN_BLUE_TAPE_LC_READY = 12,// 蓝膜料槽有料感应
    IN_BLUE_TAPE_CLAW_TOP = 13,// 蓝膜料爪复位感应
	// 1-8
	IN_AUTO_START_KEY = 14,// 软件启动键
	IN_AUTO_STOP_KEY = 15,// 软件停止键

	// 2-1
	IN_WF_TAB1_REDAY = 16 * 1 + 0,			// A#晶圆环卡料
	//IN_WF_TAB1_LOCK_RESET = 16 * 1 + 1,	// A#晶圆锁料复位感应
	// 2-2
	IN_BLUE_TAPE_LC_IN = 16 * 1 + 2,		// 蓝膜料槽上料感应
	IN_BLUE_TAPE_LC_OUT = 16 * 1 + 3,		// 蓝膜料槽下料感应
	// 2-3
	IN_EJP1_READY = 16 * 1 + 4,				// A#顶针真空感应
	IN_EJP1_SYN_RESET = 16 * 1 + 5,			// A#顶针气缸复位
	// 2-4
	IN_BD_TAB1_REDAY = 16 * 1 + 6,			// 固晶台A#有料感应
	// 2-6
	IN_MISS_DIE = 16 * 1 + 10,				// VR1
	// 2-7
	IN_SEND_CLAW_TOP = 16 * 1 + 12,			// 1送料爪复位感应
	IN_SEND_CLAW_READY = 16 * 1 + 13,		// 1送料爪料片感应
	// 2-8
	IN_SEND_CLAW2_TOP = 16 * 1 + 14,		// 2送料爪复位感应
	IN_SEND_CLAW2_READY = 16 * 1 + 15,		// 2送料爪料片感应

	// 3-1
	IN_MISS_DIE2 = 16 * 2 + 0,				// VR2
	// 3-3
	IN_EJP2_READY = 16 * 2 + 4,				// B#顶针真空感应
	IN_EJP2_SYN_RESET = 16 * 2 + 5,			// A#顶针气缸复位
	// 3-4
	IN_BD_TAB2_REDAY = 16 * 2 + 6,			// 固晶台B有料感应
	// 3-6
	IN_WF_TAB2_REDAY = 16 * 2 + 10,			// B#晶圆环卡料
	//IN_WF_TAB2_LOCK_RESET = 16 * 2 + 11,	// B晶圆锁料复位感应
	// 3-7
	IN_PART3_READY = 16 * 2 + 13,			// 点胶站到位接料信号

	INBIT_INDEX_END// 有效输入口最大值
};

//输出
enum Out_BitID
{
	//1卡------------------------------------------------------------------
	OUT_PK_CLAW_UD_SYN = 16 * 0 + 0,			// 取料爪上下气缸
	OUT_SJ_SYN1 = 16 * 0 + 1,					// 刷胶气缸1
	OUT_SJ_SYN2 = 16 * 0 + 2,					// 刷胶气缸2
	OUT_BLUERAPE_CLAW_UD_SYN = 16 * 0 + 3,		// 蓝膜料爪上下气缸
	OUT_PK_CLAW_VAC = 16 * 0 + 4,				// 取料爪真空
	OUT_SJ_TAB_VAC = 16 * 0 + 5,				// 刷胶台真空
	OUT_BLUERAPE_CLAW_VAC = 16 * 0 + 6,			// ----NULL
	OUT_DN_SJ_TAB_SYN = 16 * 0 + 7,				// 蓝膜料爪真空
	OUT_BD_TAB1_SYN = 16 * 0 + 8,				// ----NULL
	//2卡------------------------------------------------------------------
	OUT_NZ_VAC = 16 * 1 + 0,					// A#吸嘴真空
	OUT_NZ_WEAK_BLOW = 16 * 1 + 1,				// A#吸嘴弱吹
	OUT_NZ_BLOW = 16 * 1 + 2,					// A#吸嘴吹气
	OUT_EJP_VAC = 16 * 1 + 3,					// A#顶针真空
	OUT_EJP_SYN = 16 * 1 + 4,					// A#顶针上下气缸
	OUT_BLUETAPE_LC_Y_SYN = 16 * 1 + 5,			// 蓝膜料槽Y气缸
	OUT_SEND1_UD_SYN = 16 * 1 + 6,				// 1#送料爪上下气缸
	OUT_WFTAB_A_LOCK_SYN = 16 * 1 + 7,			// A#晶圆台夹紧气缸
	//3卡------------------------------------------------------------------
	OUT_NZ_B_VAC = 16 * 2 + 0,					// B#吸嘴真空
	OUT_NZ_B_WEAK_BLOW = 16 * 2 + 1,			// B#吸嘴弱吹
	OUT_NZ_B_BLOW = 16 * 2 + 2,					// B#吸嘴吹气
	OUT_EJP_B_VAC = 16 * 2 + 3,					// B#顶针真空
	OUT_BDTAB_B_VAC = 16 * 2 + 4,				// B#固晶台真空
	OUT_WFTAB_B_LOCK_SYN = 16 * 2 + 5,			// B#晶圆台夹紧气缸
	OUT_EJP_B_SYN = 16 * 2 + 6,					// B#顶针上下气缸
	OUT_PART1_READY = 16 * 2 + 7,				// 前段正在下料
	//4卡------------------------------------------------------------------
	OUT_LED_RED = 16 * 3 + 0,					// 红灯	
	OUT_LED_YELLOW = 16 * 3 + 1,				// 黄灯
	OUT_LED_GREEN = 16 * 3 + 2,					// 绿灯
	OUT_BD_TAB_VAC = 16 * 3 + 3,				// A#固晶台真空 
	OUT_SEND_CLAW1_VAC = 16 * 3 + 4,			// 1#送料爪真空	
	OUT_SEND_CLAW2_VAC = 16 * 3 + 5,			// 2#送料爪真空
	OUT_SEND2_UD_SYN = 16 * 3 + 6,				// 2#送料上下气缸

	OutBitEnd,
	// null
	OUT_DN_EPTAB_LOCK_SYN,		// 下片点胶台气缸
	OUT_EPTABLE_VAC,			// 点胶台真空
	OUT_DN_WHTAB_LOCK_SYN,		// 下片固晶台气缸
	OUT_EP1_TRIG,				// 下片点胶1触发
	OUT_EP2_TRIG,				// 下片点胶2触发
	OUT_EP3_TRIG,
};

#endif
