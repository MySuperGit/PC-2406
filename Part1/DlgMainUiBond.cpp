// DlgMainUiBond.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUiBond.h"


#include "DialogKeybd.h"
#include "DialogKeybdt.h"

#include "math.h"
#include "..\\tools\\Takescreen.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiBond dialog


void DlgMainUiBond::DoRecSocketData(LPSTR pBuf, LPVOID para)
{
    DlgMainUiBond* dlg = (DlgMainUiBond*)para;
    if (NULL == pBuf && g_AllFlag.m_bExit)
    {
        return;
    }
    int nHeadLen = sizeof(HEAD_INFO) - 1;
    CString strMsg, str;
    strMsg.Format(_T("%s"), pBuf);
    if (strMsg.GetLength() < nHeadLen)
    {
        return;
    }

    str = strMsg.Left(nHeadLen);
    if (str != HEAD_INFO)
    {
        return;
    }

    // 去掉包头
    strMsg = strMsg.Right(strMsg.GetLength() - nHeadLen);

    int nPos = strMsg.Find(',');
    if (nPos < 1)
    {
        return;
    }
    int nIndex = _ttoi(strMsg.Left(nPos));
    int nValue = _ttoi(strMsg.Right(strMsg.GetLength() - nPos - 1));

    switch (nIndex)
    {
    case SOCKET_BDTAB2_OUT_CLAW_OK:     // Part1->Part3 出料过程中
        g_AllFlag.m_bPart1DnOk          = nValue;
        break;
    case SOCKET_EPTAB_IN_SAFE_POS:      // Part3点胶台在上料位, 0下料位，1其他位置
        g_AllFlag.m_bPart2TabInPosReady = nValue;
        break;
    case SOCKET_BDTAB2_READY:           // 点胶台有料状态, 0无料，1有料 004
        //g_AllFlag.m_bPart2TabReady      = nValue;
        break;
    case SOCKET_DB2_OUT_CLAW:           // Part1出料爪状态, 0无料，1有料
        g_AllFlag.m_bPart1InOutPos      = nValue;
        g_AutoBdTab2Out.m_pClaw->bClawReady = nValue;
		if (gDlgMainBondWnd)
		{
			gDlgMainBondWnd->PostMessage(WM_USER_SENDX2_MOVE, nValue, 0); // 同步送料爪2
		}
        break;
    case SOCKET_ACK:
        g_MySocket.SetAckStatus(nValue, TRUE);
        break;
    default:
        break;
    }

}

UINT ThreadReadData(LPVOID para)
{
    Sleep(1000);
    while (1)
    {
        if (g_AllFlag.m_bExit) break;

        // 正在出料过程
        //g_MySocket.DoSendMsg(SOCKET_BDTAB2_OUT_CLAW_OK, g_AllFlag.m_bRunFlag);// Part1

        if (g_AllFlag.m_bPart1DnOk)
        {
            int nVal = 0;
			if (d_run.pMtrWHX_B->GetEncPos() < g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_X, 1) + 100)
			{
				nVal = 1;
			}
			else
			{
				nVal = 0;
			}
			//g_MySocket.DoSendMsg(SOCKET_BDTAB2_OUT_CLAW_OK, /*nVal*/1);
        }
        Sleep(10);
    }
    return 0;
}

// 绘制视觉框架
UINT ThreadTrigCam(LPVOID para)
{
    Sleep(5000);
    while (1)
    {
        if (g_AllFlag.m_bExit)
        {
            break;
        }
        if (!g_AllFlag.m_bRunFlag)
        {
            for (int i = 0; i < eCCD_END; i++)
            {
                g_Ins.SoftTrig((eCCDName)i);
                if (g_bOffLineWork && gDlgMainBondWnd) 
                    gDlgMainBondWnd->m_pImageView[i].DrawView();
            }
        }
        Sleep(50);
    }
    return 0;
}

UINT ThreadTrigKey(LPVOID para)
{
    DlgMainUiBond* pDlgMainUiBond = (DlgMainUiBond*)para;

    DWORD dwTimeCount[16 * MAX_CARD] = { 0 };
    int nGet[16 * MAX_CARD] = { 0 };
    int nKeyID = 0;

    Sleep(5000);
    while (TRUE)
    {
        if (g_AllFlag.m_bExit)
        {
            break;
        }

        if (!d_run.IsAllMtrHomeOK() || g_bOffLineWork)
        {
            Sleep(50);
            continue;
        }

        // 软件启动
        nKeyID = IN_AUTO_START_KEY;
        if (d_run.pInBit[nKeyID]->Get())
        {
            if (nGet[nKeyID] == 0)
            {
                nGet[nKeyID] = 1;
                dwTimeCount[nKeyID] = 0;
            }
            else
            {
                dwTimeCount[nKeyID]++;
            }
        }
        else
        {
            nGet[nKeyID] = 0;
            dwTimeCount[nKeyID] = 0;
        }

        // 软件停止键
        nKeyID = IN_AUTO_STOP_KEY;
        if (d_run.pInBit[nKeyID]->Get())
        {
            if (nGet[nKeyID] == 0)
            {
                nGet[nKeyID] = 1;
                dwTimeCount[nKeyID] = 0;
            }
            else
            {
                dwTimeCount[nKeyID]++;
            }
        }
        else
        {
            nGet[nKeyID] = 0;
            dwTimeCount[nKeyID] = 0;
        }


        if (dwTimeCount[IN_AUTO_START_KEY] == 2)// 软件启动
        {
            if (!g_AllFlag.m_bRunFlag)
            {
                if (pDlgMainUiBond && !g_UserMsgBox.GetUserMsgFlag())
                {
                    ::PostMessage(pDlgMainUiBond->GetSafeHwnd(), WM_USER_NOTIFY_MAIN, DO_KYE_MSG, IN_AUTO_START_KEY);
                }
            }
        }
        else if (dwTimeCount[IN_AUTO_STOP_KEY] == 2)// 软件停止键
        {
            if (pDlgMainUiBond && !g_UserMsgBox.GetUserMsgFlag())
            {
                ::PostMessage(pDlgMainUiBond->GetSafeHwnd(), WM_USER_NOTIFY_MAIN, DO_KYE_MSG, IN_AUTO_STOP_KEY);
            }
        }
        else
        {
            //...
        }
        Sleep(50);
    }
    return 0;
}

enum eBtnStartThrID
{
    BtnStartThrID,
    BtnSingleDnPk_THRID,
    BtnSingleDnSj_THRID,
    BtnSginleSjtabOut_THRID,
    BtnSingleBdtabInput_THRID,
    BtnSingleBdtabOutput_THRID,
    BtnSingleBdtab2Input_THRID,
    BtnSingleDnSjInspect_THRID,
    BtnWfSrch_THRID_A,// A#查找晶片
    BtnWfSrch_THRID_B,// B#查找晶片
    BtnWfSrchStart_THRID_A,// A#查找起点
    BtnWfSrchStart_THRID_B,// B#查找起点
    BtnNextWf_THRID_A,// A#下一晶片
    BtnNextWf_THRID_B,// B#下一晶片
    BtnWfSrchTest_THRID_A,// A#晶片测试
    BtnWfSrchTest_THRID_B,// B#晶片测试
    BtnDieBdStep_THRID_A,// A#单步固晶
    BtnDieBdStep_THRID_B,// B#单步固晶
    BTN_DBSig_THRID_A,// A#单一固晶
    BTN_DBSig_THRID_B,// B#单一固晶
    BtnDieBdAuto_THRID_A,// A#连续固晶
    BtnDieBdAuto_THRID_B,// B#连续固晶
    BtnEpTabInput_THRID,
    BtnEpTabOutput_THRID,
    BtnSingleEp_THRID,
    BtnEpAuto_THRID,
    BtnSingleDnEpInspect_THRID,
    BtnSinglePart2Input_THRID,
    BtnWfAutoIn_THRID_A,// A#晶圆自动上料
    BtnWfAutoOut_THRID_A,// A#晶圆自动下料
    BtnWfAutoIn_THRID_B,// B#晶圆自动上料
    BtnWfAutoOut_THRID_B,// B#晶圆自动下料
    BtnEndThrID
};

UINT ThreadStartSingle(LPVOID para)
{
    DlgMainUiBond* pDlgMainUiBond = (DlgMainUiBond*)para;
    if (pDlgMainUiBond != NULL)
    {
        switch (pDlgMainUiBond->m_iSingleBtn)
        {
        case BtnWfAutoIn_THRID_A:// A#晶圆自动上料
            pDlgMainUiBond->WfChangeIn(eDbPageA);
            break;
        case BtnWfAutoOut_THRID_A:// A#晶圆自动下料
            pDlgMainUiBond->WfChangeOut(eDbPageA);
            break;
        case BtnWfAutoIn_THRID_B:// B#晶圆自动上料
            pDlgMainUiBond->WfChangeIn(eDbPageB);
            break;
        case BtnWfAutoOut_THRID_B:// B#晶圆自动下料
            pDlgMainUiBond->WfChangeOut(eDbPageB);
            break;
        case BtnSinglePart2Input_THRID:
            pDlgMainUiBond->BtnSinglePart2Input();
            break;
        case BtnSingleDnEpInspect_THRID:
            pDlgMainUiBond->BtnSingleDnEpInspect();
            break;
        case BtnEpAuto_THRID:
            pDlgMainUiBond->BtnEpAuto();
            break;
        case BtnSingleEp_THRID:
            pDlgMainUiBond->BtnSingleEp();
            break;
        case BtnEpTabOutput_THRID:
            pDlgMainUiBond->BtnEpTabOutput();
            break;
        case BtnEpTabInput_THRID:
            pDlgMainUiBond->BtnEpTabInput();
            break;
        case BtnDieBdAuto_THRID_A:// A#连续固晶
            pDlgMainUiBond->BtnDieBdAuto();
            break;
        case BtnDieBdAuto_THRID_B:// B#连续固晶
            pDlgMainUiBond->BtnDieBdAuto_B();
            break;
        case BtnDieBdStep_THRID_A:// A#单步固晶
            pDlgMainUiBond->BtnDieBdStep();
            break;
        case BtnDieBdStep_THRID_B:// B#单步固晶
            pDlgMainUiBond->BtnDieBdStep_B();
            break;
        case BtnWfSrchTest_THRID_A:// A#晶片测试
            pDlgMainUiBond->BtnWfSrchTest(eDbPageA);
            break;
        case BtnWfSrchTest_THRID_B:// B#晶片测试
            pDlgMainUiBond->BtnWfSrchTest(eDbPageB);
            break;
        case BtnNextWf_THRID_A:// A#下一晶片
            pDlgMainUiBond->BtnNextWf(eDbPageA);
            break;
        case BtnNextWf_THRID_B:// B#下一晶片
            pDlgMainUiBond->BtnNextWf(eDbPageB);
            break;
        case BTN_DBSig_THRID_A:// A#单个固晶
            pDlgMainUiBond->DieBdSig(eDbPageA);
            break;
        case BTN_DBSig_THRID_B:// B#单个固晶
            pDlgMainUiBond->DieBdSig(eDbPageB);
            break;
        case BtnSingleDnPk_THRID:
            pDlgMainUiBond->BtnSingleDnPk();
            break;
        case BtnSingleDnSj_THRID:
            pDlgMainUiBond->BtnSingleDnSj();
            break;
        case BtnSginleSjtabOut_THRID:
            pDlgMainUiBond->BtnSginleSjtabOut();
            break;
        case BtnSingleBdtabInput_THRID:
            pDlgMainUiBond->BtnSingleBdtabInput();
            break;
        case BtnSingleBdtabOutput_THRID:
            pDlgMainUiBond->BtnSingleBdtabOutput();
            break;
        case BtnSingleBdtab2Input_THRID:
            pDlgMainUiBond->BtnSingleBdtab2Input();
            break;
        case BtnSingleDnSjInspect_THRID:
            pDlgMainUiBond->BtnSingleDnSjInspect();
            break;
        case BtnWfSrch_THRID_A:// A#查找晶片
            pDlgMainUiBond->BtnWfSrch(eDbPageA);
            break;
        case BtnWfSrch_THRID_B:// B#查找晶片
            pDlgMainUiBond->BtnWfSrch(eDbPageB);
            break;
        case BtnWfSrchStart_THRID_A:// A#查找起点
            pDlgMainUiBond->BtnWfSrchStart(eDbPageA);
            break;
        case BtnWfSrchStart_THRID_B:// B#查找起点
            pDlgMainUiBond->BtnWfSrchStart(eDbPageB);
            break;
        default:
            break;
        }
    }
    return 0;
}

DlgMainUiBond::DlgMainUiBond(CWnd* pParent /*=NULL*/)
    : CDialogBasEx(DlgMainUiBond::IDD, pParent),
    m_selectedDataType(ProductionStats::ProductionA) // 绘制产量
{
    m_iMaxBtn = 0;
    m_iEpCenterSel = 0;
    id = 0;
    id2 = 0;
    //m_sMsg1 = "请登录管理员权限！";
    //m_sMsg2 = "是否确认清零？";
    ProductionStats m_stats; // 绘制产量添加统计类实例
}

DlgMainUiBond::~DlgMainUiBond()
{
    if (m_pAllBtn)
    {
        delete[] m_pAllBtn;
        m_pAllBtn = NULL;
    }
}


void DlgMainUiBond::DoDataExchange(CDataExchange* pDX)
{
    CDialogBasEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_LOG, m_listboxLog);
    //{{AFX_DATA_MAP(DlgMainUiBond)
    //}}AFX_DATA_MAP
    DDX_Control(pDX, IDC_STATIC_DRAW_AREA, m_staticGraph); // 关联绘图控件
    DDX_Control(pDX, IDC_BTN_START, m_BtnStart);
    DDX_Control(pDX, IDC_BTN_STOP, m_BtnStop);
}

BEGIN_MESSAGE_MAP(DlgMainUiBond, CDialogBasEx)
    //{{AFX_MSG_MAP(DlgMainUiBond)
    ON_WM_SIZE()
    ON_WM_SHOWWINDOW()
    ON_WM_TIMER()
    //}}AFX_MSG_MAP
    ON_MESSAGE(WM_USER_NOTIFY_MAIN, OnUserNotifyMain)
    ON_BN_CLICKED(IDC_BTN_START, OnBtnStart)
    ON_BN_CLICKED(IDC_BTN_STOP, OnBtnStop)
    ON_BN_CLICKED(IDC_CHECK_DEMO, &DlgMainUiBond::OnBnClickedCheckDemo)
    ON_BN_CLICKED(IDC_CHK_LASTONE, &DlgMainUiBond::OnBnClickedChkLastone)
    ON_BN_CLICKED(IDC_RADIO_CAMERA, &DlgMainUiBond::OnBnClickedRadioCamera)
    ON_BN_CLICKED(IDC_RADIO_EPXY, &DlgMainUiBond::OnBnClickedRadioEpxy)
    ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &DlgMainUiBond::OnCbnSelchangeComboType)
    ON_BN_CLICKED(IDC_BTN_SAVE, &DlgMainUiBond::OnBnClickedBtnSave)
    ON_BN_CLICKED(IDC_BTN_LOG_CLR, OnStcLogClr)
    ON_MESSAGE(WM_USER_LOG_TO_LIST, OnLogToList)
    ON_WM_CTLCOLOR()
    ON_BN_CLICKED(IDC_RADIO_PRODUCTION_A, &DlgMainUiBond::OnBnClickedRadioProductionA) // 柱图单选按钮
    ON_BN_CLICKED(IDC_RADIO_PRODUCTION_B, &DlgMainUiBond::OnBnClickedRadioProductionB)
    ON_WM_CTLCOLOR()
    ON_BN_CLICKED(IDC_Consumables, &DlgMainUiBond::OnBnClickedConsumables)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiBond message handlers

void DlgMainUiBond::OnSize(UINT nType, int cx, int cy)
{
    CDialog::OnSize(nType, cx, cy);
    //GetDlgItem(IDC_STATIC_LOG_OUT)->MoveWindow(0, 0, cx / 2, cy - 5);
    //GetDlgItem(IDC_LIST_LOG)->MoveWindow(10, 30, cx / 2 - 20, cy - 45);
    //GetDlgItem(IDC_STC_LOG_CLR)->MoveWindow(cx / 2 - 50, 10, 50, 20);
}

void DlgMainUiBond::UpdateEpCenterRadio()
{
    CButton* pBtn = NULL;
    if (m_iEpCenterSel == 0)
    {
        pBtn = (CButton*)GetDlgItem(IDC_RADIO_CAMERA);
    }
    else
    {
        pBtn = (CButton*)GetDlgItem(IDC_RADIO_EPXY);
    }
    if (pBtn != NULL)
    {
        pBtn->SetCheck(1);
    }
}

BOOL DlgMainUiBond::OnInitDialog()
{
    CDialogBasEx::OnInitDialog();
    UpdateEpCenterRadio();

    // 初始化网络
    if (!g_MySocket.CreatSocket(PART1_PORT, PART3_PORT, PART3_IP)) // 程序1 与3(炉子)程序连接
    {
        g_Log.LogShow(L"网络1创建失败...");
    }
    g_MySocket.RegisterCallbackReceive(DoRecSocketData, this);
    //if (!g_MySocket.CreatSocket(PART1_PORT, PART2_PORT, PART2_IP)) // 程序1 与2程序连接

    g_AutoDbDb_A.Init(eDbPageA);
    g_AutoDbWh_A.Init(eDbPageA);
    g_AutoDbWf_A.Init(eDbPageA);
    g_AutoDbDb_B.Init(eDbPageB);
    g_AutoDbWh_B.Init(eDbPageB);
    g_AutoDbWf_B.Init(eDbPageB);

    m_VecBtnID.push_back(IDC_BTN_SAVE);
    m_VecBtnID.push_back(IDC_BTN_LOG_CLR);

    m_iMaxBtn = m_VecBtnID.size();
    m_pAllBtn = new CButtonEx[m_iMaxBtn];
    for (int i = 0; i < m_iMaxBtn; i++)
    {
        m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i], this);
    }

    AfxBeginThread(ThreadReadData, this);// 网络
    AfxBeginThread(ThreadTrigCam, NULL);// 视觉框架
    AfxBeginThread(ThreadTrigKey, this);// 实体触发按键

    // 开始与停止按钮  使用位图
    //m_BtnStart.SetBackgroundColors(RGB(0, 255, 0), RGB(255, 200, 100), RGB(255, 200, 100), RGB(240,240,240));
    //m_BtnStop.SetBackgroundColors(RGB(255, 100, 100), RGB(255, 200, 100), RGB(255, 200, 100), RGB(240, 240, 240));
    m_BtnStart.UseBitmap(TRUE);
    m_BtnStop.UseBitmap(TRUE);
    //m_BtnStop.SetFontSize(2.0);
    //m_BtnStart.SetFontSize(2.0);
    m_BtnStart.SetBitmap(IDB_BMP_START_NOR, IDB_BMP_START_DOWN, IDB_BMP_START_DOWN, IDB_BMP_START_DOWN, IDB_BMP_START_DIS); 
    m_BtnStop.SetBitmap(IDB_BMP_STOP_NOR, IDB_BMP_STOP_DOWN, IDB_BMP_STOP_DOWN, IDB_BMP_STOP_DOWN, IDB_BMP_START_DIS);
   
    // 日志记录，右下角开始，Y轴向上偏移30
    CRect logRect;
    g_Log.SetHwnd(GetSafeHwnd()); // 日志窗口句柄
    this->GetClientRect(&logRect);
    int x = logRect.left + 466 + 310;
    int y = logRect.bottom - (501 + 30);
    m_listboxLog.MoveWindow(x, y, 466, 500);
    m_listBgColor.CreateSolidBrush(RGB(240, 240, 240)); // 背景灰色

    InitDrawInfo(); // 绘制产量相关初始化
    SetTimer(1001, 100, 0); // 生产统计
    //SetTimer(1001, 100, 0);
    //SetTimer(1007, 100, 0);
    SetTimer(1008, 100, 0);
    return TRUE;
}

void DlgMainUiBond::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CDialogBasEx::OnShowWindow(bShow, nStatus);
    if (bShow)
    {
        if (g_LogIn.GetCurLogLevel() && !g_AllFlag.m_bRunFlag)
        {
            GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(TRUE);
            GetDlgItem(IDC_BTN_SAVE)->EnableWindow(TRUE);
        }
        else
        {
            GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(FALSE);
            GetDlgItem(IDC_BTN_SAVE)->EnableWindow(FALSE);
        }

        if (gDlgMainBondWnd)
        {
            gDlgMainBondWnd->m_pImageView[eCCD_WH1].SetID(eCCD_WH1, ePR_PT);
        }

    }
    else
    {
        
    }
}

void DlgMainUiBond::OnTimer(UINT nIDEvent)
{
    if (1001 == nIDEvent)
    {
        // 绘制产量添加A和B的产量数据
        m_stats.addProductionA(g_AutoDbDb_A.m_Die_Bd_TT);
        m_stats.addProductionB(g_AutoDbDb_B.m_Die_Bd_TT);
        m_stats.saveCurrentHourData(); // 保存当前小时的所有数据

        int cycleValueA = g_AutoDbDb_A.m_iBdCycle;
        CString cycleStrA;
        cycleStrA.Format(_T("%d"), cycleValueA);
        int cycleValueB = g_AutoDbDb_A.m_iBdCycle;
        CString cycleStrB;
        cycleStrB.Format(_T("%d"), cycleValueB);
        m_stats.setProductionCycle(cycleStrA, cycleStrB);

    }
    if (1008 == nIDEvent) CheckAbort();

    CDialogBasEx::OnTimer(nIDEvent);
}

double DlgMainUiBond::GetCenterPos(double& posx, double& posy)
{
    CTRealPoint RpCenter(CCD_W / 2, CCD_H / 2);
    CTRealPoint RpTemp;
    double dist1 = 10000;
    double dist = 0;
    for (int i = 0; i < m_Num; i++)
    {
        RpTemp.Set(m_Posx[i], m_Posy[i]);
        dist = RpCenter.CalDist(RpTemp);
        if (dist < dist1)
        {
            dist1 = dist;
            posx = m_Posx[i] - CCD_W / 2;
            posy = m_Posy[i] - CCD_H / 2;
        }
    }
    return dist1;
}

double DlgMainUiBond::GetCenterPos(double& xpos, double& ypos, double& angle)
{
    CTRealPoint RpCenter(CCD_W / 2, CCD_H / 2);
    CTRealPoint RpTemp;
    double dist1 = 10000;
    double dist = 0;
    double tmpAngle = 0;
    for (int i = 0; i < m_Num; i++)
    {
        RpTemp.Set(m_Posx[i], m_Posy[i]);
        dist = RpCenter.CalDist(RpTemp);
        if (dist < dist1)
        {
            xpos = m_Posx[i];
            ypos = m_Posy[i];
            dist1 = dist;
            tmpAngle = m_Angle[i];
        }
    }
    if (tmpAngle > 180)
    {
        tmpAngle = tmpAngle - 360;
    }
    angle = tmpAngle;
    return dist1;
}

void DlgMainUiBond::CheckAbort()
{
    if (g_bOffLineWork) return;// 离线状态不检查

    if (g_UserMsgBox.GetUserMsgFlag()) return; //弹出框了，不能再弹

    if (d_run.m_bAbortError)   //急停信号触发了
    {
        if (!d_run.pInBit[IN_ABORT]->Get()) //急停信号
        {
            int rtn = g_UserMsgBox.ShowUserMsgBox("检测到机台重新上电，是否执行归位操作？", OK_CAN_RED);
            if (IDOK == rtn)
            {
                if (gDlgMainBondWnd)
                {
                    gDlgMainBondWnd->OnBnClickedBtnAllHome();
                    d_run.m_iAbortErrorCount = 0;
                    d_run.m_bAbortError = FALSE;
                }
            }
        }
    }

    if (d_run.pInBit[IN_ABORT]->Get()) //急停信号 
    {
        if (!d_run.m_bAbortError)
        {
            d_run.m_iAbortErrorCount++;
            if (d_run.m_iAbortErrorCount >= 3)
            {
                d_run.m_bAbortError = TRUE;
                g_AllFlag.m_bAbort = TRUE;
                d_run.AbortAllMtr();
                g_UserMsgBox.ShowUserMsgBox("扫描--急停信号触发！", OK_ABORT);
            }
        }
    }
    else
    {
        d_run.m_bAbortError = FALSE;
        d_run.m_iAbortErrorCount = 0;
    }

    if (!g_AllFlag.m_bRunFlag) return;// 非运行状态不检查

    if (d_run.pInBit[IN_ALL_SYN]->Get()) //
    {
        if (!d_run.m_bAllSynError)
        {
            d_run.m_iAllSynErrorCount++;
            if (d_run.m_iAllSynErrorCount >= 3)
            {
                d_run.m_bAllSynError = TRUE;
                g_AllFlag.m_bAbort = TRUE;
                d_run.AbortAllMtr();
                g_UserMsgBox.ShowUserMsgBox("扫描--正压保护信号报警！", OK_RED);
            }
        }
    }
    else
    {
        d_run.m_bAllSynError = FALSE;
        d_run.m_iAllSynErrorCount = 0;
    }

    static int nAvcErrorCount = 0;
    if (d_run.pInBit[IN_ALL_VAC]->Get()) //
    {
        nAvcErrorCount++;
        if (nAvcErrorCount == 3)
        {
            g_AllFlag.m_bStop = TRUE;
            g_UserMsgBox.ShowUserMsgBox("扫描--负压保护信号报警！", OK_RED);
        }
    }
    else
    {
        nAvcErrorCount = 0;
    }
}

void DlgMainUiBond::OnPaint()
{
    CPaintDC dc(this);

}

LRESULT DlgMainUiBond::OnUserNotifyMain(WPARAM wParam, LPARAM lParam)
{
    MainMsgMode mode = (MainMsgMode)wParam;
    switch (mode)
    {
    case ENABLE_ALL_BTN:
    {
        EnableAllBtn(lParam);
    }
    break;
    case DO_KYE_MSG:
    {
        DoKeyMsg(int(lParam));
    }
    break;
    }

    return 0;
}


void DlgMainUiBond::DoKeyMsg(int nKeyID)
{
    switch (nKeyID)
    {
    case IN_AUTO_START_KEY:// 软件启动
    {
        if (gDlgMainBondWnd)
        {
            gDlgMainBondWnd->SwitchWnd(0);// 先回主界面
        }
        OnBtnStart();
    }
    break;
    case IN_AUTO_STOP_KEY:// 软件停止键
    {
        OnBtnStop();
    }
    break;
    default:
        break;
    }
}

void DlgMainUiBond::EnableAllBtn(BOOL bEnable)
{
    if (gDlgMainBondWnd)
    {
        gDlgMainBondWnd->EnableALlBtn(bEnable);
    }

    m_BtnStart.EnableWindow(bEnable);

    for (int i = 0; i < m_iMaxBtn; i++)
    {
        m_pAllBtn[i].EnableWindow(bEnable);
    }

    //for (int i = 0; i < m_iMaxChk; i++)
    //{
    //	m_pAllChk[i].EnableWindow(bEnable);
    //}

    if (bEnable)
    {
    	if (g_AllFlag.m_bDemoMode)
    	{
    		for (int i = 0; i < m_iMaxChkSns; i++)
    		{
    			m_pAllChkSns[i].EnableWindow(bEnable);
    		}
    	}
    	GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(g_LogIn.GetCurLogLevel());
    }
    else
    {
    	for (int i = 0; i < m_iMaxChkSns; i++)
    	{
    		m_pAllChkSns[i].EnableWindow(bEnable);
    	}
    	GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(FALSE);
    }


    if (bEnable)
    {
        //ManualRefresh();

    }
}

void DlgMainUiBond::OnBtnStart()
{
    if (!d_run.Get_AllReadOk())
        return;

    if (g_ProgDataBd.GetPosTotal() == 0)
    {
        g_UserMsgBox.ShowUserMsgBox("A#固晶没有编程", OK_RED);
        return;
    }

    if (g_ProgDataBd_B.GetPosTotal() == 0)
    {
        g_UserMsgBox.ShowUserMsgBox("B#固晶没有编程", OK_RED);
        return;
    }

    /*if (g_ProgDataEp.GetPosTotal() == 0)
    {
        g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData, OK_RED);
        return;
    }*/

    g_Log.LogArray("手动开始-------------------------------------------\\r\n\r\n");
    g_Log.LogShow("手动开始-------------------------------------------\\r\n\r\n");
    Sleep(10);

    /*if (!g_AllFlag.m_bDemoMode)
    {
        g_AutoDbWf_A.m_bWfTabReady = d_run.WfTabIsReady(0);
        g_AutoDbWf_B.m_bWfTabReady = d_run.WfTabIsReady(1);
    }*/

    d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
    d_run.pMtrBLueTapePkR->WaitStop();

    AfxBeginThread(ThreadAllAuto, this->GetSafeHwnd());

}

void DlgMainUiBond::OnBtnStop()
{
    g_Log.LogArray("手动停止------------------------------\r\n\r\n");
    g_Log.LogShow("手动停止------------------------------\r\n\r\n");
    Sleep(10);
    g_AllFlag.m_bStop = TRUE;
}

void DlgMainUiBond::OnBnClickedCheckDemo()
{
    g_AllFlag.m_bDemoMode = IsDlgButtonChecked(IDC_CHECK_DEMO);
    if (g_AllFlag.m_bDemoMode)
    { 
    	for (int i = 0; i < m_iMaxChkSns; i++)
    	{
    		m_pAllChkSns[i].EnableWindow(TRUE);
    	}
    }
    else
    {
    	for (int i = 0; i < m_iMaxChkSns; i++)
    	{
    		m_pAllChkSns[i].EnableWindow(FALSE);
    	}
    }
}

void DlgMainUiBond::OnBnClickedChkLastone()
{
    g_AllFlag.m_bLastOne = IsDlgButtonChecked(IDC_CHK_LASTONE);
}

void DlgMainUiBond::BtnWfSrch(DB_PAGEID ePageId)
{
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AutoDbWf_A.m_bSingleWfSerach = TRUE;
        g_AutoDbWf_A.Reset();

        AfxBeginThread(ThreadAutoDbWf_A, NULL);
        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_A;
            Sleep(100);
            DoEvent();
        }
        g_AutoDbWf_A.m_bSingleWfSerach = FALSE;
    }
    else
    {
        g_AutoDbWf_B.m_bSingleWfSerach = TRUE;
        g_AutoDbWf_B.Reset();

        AfxBeginThread(ThreadAutoDbWf_B, NULL);
        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_B;
            Sleep(100);
            DoEvent();
        }
        g_AutoDbWf_B.m_bSingleWfSerach = FALSE;
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiBond::BtnWfSrchStart(DB_PAGEID ePageId)
{
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AutoDbWf_A.m_bSingleWfSerachStart = TRUE;
        AfxBeginThread(ThreadAutoDbWf_A, NULL);
        Sleep(100);
        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_A;
            Sleep(100);
            DoEvent();
        }

        g_AutoDbWf_A.m_bSingleWfSerachStart = FALSE;
        g_AutoDbWf_A.Reset();
    }
    else
    {
        g_AutoDbWf_B.m_bSingleWfSerachStart = TRUE;
        AfxBeginThread(ThreadAutoDbWf_B, NULL);
        Sleep(100);
        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_B;
            Sleep(100);
            DoEvent();
        }

        g_AutoDbWf_B.m_bSingleWfSerachStart = FALSE;
        g_AutoDbWf_B.Reset();
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;

}

// 下一晶片
void DlgMainUiBond::BtnNextWf(DB_PAGEID ePageId)
{
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AutoDbWf_A.m_bSingleWfNextDie = TRUE;
        AfxBeginThread(ThreadAutoDbWf_A, NULL);
        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_A;
            Sleep(100);
            DoEvent();
        }

        g_AutoDbWf_A.m_bSingleWfNextDie = FALSE;
    }
    else
    {
        g_AutoDbWf_B.m_bSingleWfNextDie = TRUE;
        AfxBeginThread(ThreadAutoDbWf_B, NULL);
        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_B;
            Sleep(100);
            DoEvent();
        }

        g_AutoDbWf_B.m_bSingleWfNextDie = FALSE;
    }


    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;
}

void DlgMainUiBond::BtnWfSrchTest(DB_PAGEID ePageId)
{
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AutoDbWf_A.m_bSingleWfTestDie = TRUE;
        AfxBeginThread(ThreadAutoDbWf_A, NULL);

        Sleep(100);


        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_A;
            Sleep(100);
            DoEvent();
        }

        g_AutoDbWf_A.m_bSingleWfTestDie = FALSE;
    }
    else
    {
        g_AutoDbWf_B.m_bSingleWfTestDie = TRUE;
        AfxBeginThread(ThreadAutoDbWf_B, NULL);

        Sleep(100);


        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bDbWfIsRuning_B;
            Sleep(100);
            DoEvent();
        }

        g_AutoDbWf_B.m_bSingleWfTestDie = FALSE;
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;
}

void DlgMainUiBond::BtnDieBdStep()
{
    g_AutoDbDb_A.m_bSingleStepBd = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AutoDbDb_A.m_bCanBd = TRUE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoDbWh_A, NULL);
    AfxBeginThread(ThreadAutoDbDb_A, NULL);
    AfxBeginThread(ThreadAutoDbWf_A, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AutoDbDb_A.m_bDbWhIsRuning;
        rt += g_AllFlag.m_bDbDbIsRuning_A;
        rt += g_AllFlag.m_bDbWfIsRuning_A;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_A.m_bSingleStepBd = FALSE;
}

// A#单个固晶
void DlgMainUiBond::DieBdSig(DB_PAGEID ePageId)
{
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;

    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AutoDbDb_A.m_bCanBd = TRUE;
        g_AutoDbDb_A.m_bSingleBd = TRUE;
        AfxBeginThread(ThreadAutoDbWh_A, NULL);
        AfxBeginThread(ThreadAutoDbDb_A, NULL);
        AfxBeginThread(ThreadAutoDbWf_A, NULL);
        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AutoDbDb_A.m_bDbWhIsRuning;
            rt += g_AllFlag.m_bDbDbIsRuning_A;
            rt += g_AllFlag.m_bDbWfIsRuning_A;
            Sleep(100);
            DoEvent();
        }
        g_AutoDbDb_A.m_bSingleBd = FALSE;
    }
    else
    {
        g_AutoDbDb_B.m_bCanBd = TRUE;
        g_AutoDbDb_B.m_bSingleBd = TRUE;
        AfxBeginThread(ThreadAutoDbWh_B, NULL);
        AfxBeginThread(ThreadAutoDbDb_B, NULL);
        AfxBeginThread(ThreadAutoDbWf_B, NULL);
        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AutoDbDb_B.m_bDbWhIsRuning;
            rt += g_AllFlag.m_bDbDbIsRuning_B;
            rt += g_AllFlag.m_bDbWfIsRuning_B;
            Sleep(100);
            DoEvent();
        }
        g_AutoDbDb_B.m_bSingleBd = FALSE;
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiBond::BtnDieBdAuto()
{
    d_run.LED_Green();
    g_AutoDbDb_A.m_bSingleAutoBd = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AutoDbDb_A.m_bCanBd = TRUE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoDbWh_A, NULL);
    AfxBeginThread(ThreadAutoDbDb_A, NULL);
    AfxBeginThread(ThreadAutoDbWf_A, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AutoDbDb_A.m_bDbWhIsRuning;
        rt += g_AllFlag.m_bDbDbIsRuning_A;
        rt += g_AllFlag.m_bDbWfIsRuning_A;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    d_run.LED_Yellow();

    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_A.m_bSingleAutoBd = FALSE;
}



void DlgMainUiBond::BtnSingleDnPk()
{
    g_AllFlag.m_bSingleDnPk = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoPkDn, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bPkDnIsRunning;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSingleDnPk = FALSE;
}

void DlgMainUiBond::BtnSingleDnSj()
{
    g_AllFlag.m_bSingleDnSj = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoPkDn, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bPkDnIsRunning;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSingleDnSj = FALSE;
}

void DlgMainUiBond::BtnSingleDnSjInspect()
{
    g_AllFlag.m_bSingleDnSjInspect = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    g_InsData1.m_bInspectOk = FALSE;

    AfxBeginThread(ThreadAutoPkDn, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bPkDnIsRunning;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSingleDnSjInspect = FALSE;
}

void DlgMainUiBond::BtnSginleSjtabOut()
{
    g_AllFlag.m_bSingleSjTabOut = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoPkDn, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bPkDnIsRunning;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSingleSjTabOut = FALSE;
}

void DlgMainUiBond::BtnSingleBdtabInput()
{
    g_AutoDbDb_A.m_bSingleBdTabIn = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoPkDn, NULL);
    AfxBeginThread(ThreadAutoBdTab1, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bPkDnIsRunning;
        rt += g_AllFlag.m_bBdTabIsRunning_A;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_A.m_bSingleBdTabIn = FALSE;
}

void DlgMainUiBond::BtnSingleBdtabOutput()
{
    g_AutoDbDb_A.m_bSingleBdTabOut = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoBdTab1Out, NULL);
    AfxBeginThread(ThreadAutoBdTab1, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bBdTabOutIsRuning_A;
        rt += g_AllFlag.m_bBdTabIsRunning_A;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_A.m_bSingleBdTabOut = FALSE;
}

void DlgMainUiBond::BtnSingleBdtab2Input()
{
    g_AutoDbDb_B.m_bSingleBdTabIn = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AllFlag.m_bRunFlag = TRUE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoBdTab1Out, NULL);
    Sleep(100);

    while (g_AllFlag.m_bBdTabOutIsRuning_A)
    {
        Sleep(100);
        DoEvent();
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_B.m_bSingleBdTabIn = FALSE;


    g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, 1);//请求固晶台2移动到预出料位置
    /*CWnd* hwnd = FindWindow(NULL, "程序2");
    ::SendMessage(hwnd->GetSafeHwnd(), WM_USER_BDTAB2_INPUT, 2, 0);*/
}

void DlgMainUiBond::AngleCal(int nPageID)
{
    eCCDName eCCdid = eCCD_WF1;
    CBaseMotor* pMtrX = d_run.pMtrWFX;
    CBaseMotor* pMtrY = d_run.pMtrWFY;
    CBaseMotor* pMtrR = d_run.pMtrWFR;
    if (nPageID != eDbPageA)
    {
        eCCdid = eCCD_WF2;
        pMtrX = d_run.pMtrWFX_B;
        pMtrY = d_run.pMtrWFY_B;
        pMtrR = d_run.pMtrWFR_B;
    }

    int curPosx = pMtrX->GetPos();
    int curPosy = pMtrY->GetPos();
    int iSaveFindMode = g_Ins.GetPara(eCCdid, ePR_PT, eFINDMODE);// 保存查找模式
    g_Ins.SetPara(eCCdid, ePR_PT, eFINDMODE, 1);
    g_Ins.SoftTrig(eCCdid);
    g_Ins.WaitImageOk(eCCdid);
    g_Ins.DoSerach(eCCdid, ePR_PT);
    g_Ins.GetResult(eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
    g_Ins.SetPara(eCCdid, ePR_PT, eFINDMODE, iSaveFindMode);
    CString str;
    if (m_Num >= 1)
    {
        str.Format("识别OK--个数：%d,时间：%.0f ms", m_Num, m_Time);
        g_Log.LogShow2(str);
    }
    else
    {
        str.Format("识别NG--时间：%.0f ms", m_Time);
        g_Log.LogShow2(str);
        return;
    }
    double posx, posy, angle, OutPosX, OutPosY;
    GetCenterPos(posx, posy, angle);
    if (abs(angle) < 0.5)//	if (abs(angle) < g_MachDat.GetWfPara(PROG_F_ANGLE_MIN, 1) || abs(angle - 360) < g_MachDat.GetWfPara(PROG_F_ANGLE_MIN, 1))// 
    {
        return;
    }

    double ratex = g_Ins.GetParaF(eCCdid, eCAL_RESULT_RX);
    double ratey = g_Ins.GetParaF(eCCdid, eCAL_RESULT_RY);
    double rateXDir = g_Ins.GetParaF(eCCdid, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
    double rateYDir = g_Ins.GetParaF(eCCdid, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
    if (ratex < 0.000001 || ratey < 0.000001)
    {
        g_Log.LogShow2("请先做好标定，再定位!");
        return;
    }

    int  xx = curPosx;
    int  yy = curPosy;

    double dist = angle * g_MachDat.GetPageXPara(MACH_WF_R_PULSE_PER_DEG, nPageID);
    g_Log.LogShow2("识别角度%.2f", angle);
    pMtrR->MoveRel((int)dist);

    if (0 == nPageID)
    {
        g_HomMat2D_A.SetCenter(g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_Y, nPageID), g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_X, nPageID));
        g_HomMat2D_A.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
    }
    else
    {
        g_HomMat2D_B.SetCenter(g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_Y, nPageID), g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_X, nPageID));
        g_HomMat2D_B.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
    }

    double cx = g_MachDat.GetWfPara(MACH_F_WF_CEN_X, nPageID);
    double cy = g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, nPageID);
    double  r = g_MachDat.GetWfPara(MACH_F_WF_CEN_R, nPageID);

    double dx = OutPosX - cx;
    double dy = OutPosY - cy;
    double dr = sqrt(dx * dx + dy * dy);
    if (dr < r)//在圆内
    {
        pMtrX->MoveAbs(OutPosX);
        pMtrY->MoveAbs(OutPosY);

        pMtrX->WaitStop();
        pMtrY->WaitStop();
    }
    else
    {
        g_Log.LogShow2("超出极限范围");
    }
    pMtrR->WaitStop();

    Sleep(200);

}

void DlgMainUiBond::BtnEpAuto()
{
    d_run.LED_Green();
    EnableAllBtn(FALSE);

    g_AllFlag.m_bContEp = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AllFlag.m_bRunFlag = TRUE;

    AfxBeginThread(ThreadAutoEp, NULL);

    Sleep(100);

    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bEpIsRuning;
        Sleep(100);
        DoEvent();
    }

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bContEp = FALSE;

    EnableAllBtn(TRUE);
    d_run.LED_Yellow();
}



void DlgMainUiBond::BtnSingleEp()
{
    d_run.LED_Green();
    EnableAllBtn(FALSE);

    g_AllFlag.m_bSingleEp = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AllFlag.m_bRunFlag = TRUE;

    AfxBeginThread(ThreadAutoEp, NULL);

    Sleep(100);

    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bEpIsRuning;
        Sleep(100);
        DoEvent();
    }

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSingleEp = FALSE;

    EnableAllBtn(TRUE);
    d_run.LED_Yellow();
}

void DlgMainUiBond::BtnEpTabInput()
{
    d_run.LED_Green();
    EnableAllBtn(FALSE);

    g_AllFlag.m_bEpTabInput = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AllFlag.m_bRunFlag = TRUE;

    AfxBeginThread(ThreadAutoBdTab1Out, NULL);
    AfxBeginThread(ThreadEpTab, NULL);

    Sleep(100);

    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bBdTabOutIsRuning_A;
        rt += g_AllFlag.m_bEpTabIsRuning;
        Sleep(100);
        DoEvent();
    }

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bEpTabInput = FALSE;

    EnableAllBtn(TRUE);
    d_run.LED_Yellow();
}

void DlgMainUiBond::BtnEpTabOutput()
{
    g_AllFlag.m_bEpTabOutput = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AllFlag.m_bRunFlag = TRUE;

    AfxBeginThread(ThreadEpTabOut, NULL);
    AfxBeginThread(ThreadEpTab, NULL);

    Sleep(100);

    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bEpTabOutIsRuning;
        rt += g_AllFlag.m_bEpTabIsRuning;
        Sleep(100);
        DoEvent();
    }

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bEpTabOutput = FALSE;

    EnableAllBtn(TRUE);
    d_run.LED_Yellow();
}

void DlgMainUiBond::BtnSingleDnEpInspect()
{
    EnableAllBtn(FALSE);

    g_AllFlag.m_bSingleEpInspect = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_InsData2.m_bInspectOk = FALSE;

    AfxBeginThread(ThreadEpTab, NULL);

    Sleep(100);

    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bEpTabIsRuning;
        Sleep(100);
        DoEvent();
    }

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSingleEpInspect = FALSE;

    EnableAllBtn(TRUE);
}

void DlgMainUiBond::OnBnClickedRadioCamera()
{
    m_iEpCenterSel = 0;
    UpdateEpCenterRadio();
}


void DlgMainUiBond::OnBnClickedRadioEpxy()
{
    m_iEpCenterSel = 1;
    UpdateEpCenterRadio();
}

void DlgMainUiBond::OnCbnSelchangeComboType()
{
    int nLan = m_ComBoxType.GetCurSel();
    if (LANG_CHS != nLan)
    {
        nLan = LANG_ENG;
    }
    g_MachDat.SetPara(MACH_LANID, nLan);
    DataSwapSys(1, SWAPDATA_LAN_ID, nLan);
}

void DlgMainUiBond::BtnDieBdStep_B()
{
    g_AutoDbDb_B.m_bSingleStepBd = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AutoDbDb_B.m_bCanBd = TRUE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoDbWh_B, NULL);
    AfxBeginThread(ThreadAutoDbDb_B, NULL);
    AfxBeginThread(ThreadAutoDbWf_B, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AutoDbDb_B.m_bDbWhIsRuning;
        rt += g_AllFlag.m_bDbDbIsRuning_B;
        rt += g_AllFlag.m_bDbWfIsRuning_B;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_B.m_bSingleStepBd = FALSE;
}

void DlgMainUiBond::BtnDieBdAuto_B()
{
    d_run.LED_Green();
    g_AutoDbDb_B.m_bSingleAutoBd = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    g_AutoDbDb_B.m_bCanBd = TRUE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoDbWh_B, NULL);
    AfxBeginThread(ThreadAutoDbDb_B, NULL);
    AfxBeginThread(ThreadAutoDbWf_B, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AutoDbDb_B.m_bDbWhIsRuning;
        rt += g_AllFlag.m_bDbDbIsRuning_B;
        rt += g_AllFlag.m_bDbWfIsRuning_B;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    d_run.LED_Yellow();

    g_AllFlag.m_bRunFlag = FALSE;
    g_AutoDbDb_B.m_bSingleAutoBd = FALSE;
}

void DlgMainUiBond::BtnSinglePart2Input()
{
    g_AllFlag.m_bSinglePart2TabIn = TRUE;
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    AfxBeginThread(ThreadAutoBdTab2Out, NULL);
    //AfxBeginThread(ThreadAutoBdTab2, NULL);

    Sleep(100);


    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bBdTabOutIsRuning_B;
        //rt += g_AllFlag.m_bBdTabIsRunning_B;
        Sleep(100);
        DoEvent();
    }
    EnableAllBtn(TRUE);

    g_AllFlag.m_bRunFlag = FALSE;
    g_AllFlag.m_bSinglePart2TabIn = FALSE;
}

void  DlgMainUiBond::WfChangeIn(DB_PAGEID ePageId)
{
    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AllFlag.m_bSingleWfInPut1 = TRUE;

        AfxBeginThread(ThreadAutoWfInOut, NULL);

        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bWfInOutIsRuning;
            Sleep(100);
            DoEvent();
        }
        g_AllFlag.m_bSingleWfInPut1 = FALSE;
    }
    else
    {
        g_AllFlag.m_bSingleWfInPut2 = TRUE;

        AfxBeginThread(ThreadAutoWfInOut, NULL);

        Sleep(100);

        int rt = 1;
        while (rt)
        {
            rt = 0;
            rt += g_AllFlag.m_bWfInOutIsRuning;
            Sleep(100);
            DoEvent();
        }
        g_AllFlag.m_bSingleWfInPut2 = FALSE;
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;

}

void  DlgMainUiBond::WfChangeOut(DB_PAGEID ePageId)
{

    g_AllFlag.m_bRunFlag = TRUE;
    g_AllFlag.m_bAbort = FALSE;
    g_AllFlag.m_bStop = FALSE;
    EnableAllBtn(FALSE);

    if (eDbPageA == ePageId)
    {
        g_AllFlag.m_bSingleWfOutPut1 = TRUE;
    }
    else
    {
        g_AllFlag.m_bSingleWfOutPut2 = TRUE;
    }

    AfxBeginThread(ThreadAutoWfInOut, NULL);
    Sleep(100);

    int rt = 1;
    while (rt)
    {
        rt = 0;
        rt += g_AllFlag.m_bWfInOutIsRuning;
        Sleep(100);
        DoEvent();
    }

    if (eDbPageA == ePageId)
    {
        g_AllFlag.m_bSingleWfOutPut1 = FALSE;
    }
    else
    {
        g_AllFlag.m_bSingleWfOutPut2 = FALSE;
    }

    EnableAllBtn(TRUE);
    g_AllFlag.m_bRunFlag = FALSE;

}

// UPH/耗材/统计/日志
void DlgMainUiBond::LogText(CString st)
{
    if (1) //stOld!=st)
    {
        id += 1;
        //CTime tm = CTime::GetCurrentTime();
        //stOld = st;
        //	CString date = tm.Format("%Y-%m-%d-%H:%M:%S");
        //	int yy = tm.GetYear()%100;
        //	CString date = tm.Format("%m-%d-%H:%M");
        //	stccur.Format("[ID%d-%s]:%s",id,date,st.GetBuffer(st.GetLength()));
        SYSTEMTIME tm;
        GetLocalTime(&tm);
        stccur.Format("[ID%05d-%02d-%02d-%02d-%03d]: %s"
            , id, tm.wHour, tm.wMinute, tm.wSecond, tm.wMilliseconds, st);
        m_listboxLog.InsertString(0, stccur); // AddString(stccur);

        int nCount = m_listboxLog.GetCount();;
        //TRACE("当前日志计数: % d\n", nCount);
        
        if (nCount > 50000) m_listboxLog.ResetContent();
        //if (nCount > 0) m_listboxLog.SetCurSel(nCount - 1);
    }
}

void DlgMainUiBond::LogText2(CString st)
{
    id2 += 1;
    SYSTEMTIME tm;
    GetLocalTime(&tm);

    CString str;
    str.Format("[ID%05d-%02d-%02d-%02d-%03d]: %s"
        , id, tm.wHour, tm.wMinute, tm.wSecond, tm.wMilliseconds, st);
    m_StrArray.Add(str); // AddString(stccur);
   
    int nCount = m_StrArray.GetCount();
    //TRACE("当前日志计数: % d\n", nCount);
    if (nCount > 50000) m_StrArray.RemoveAll();
}

LRESULT DlgMainUiBond::OnLogToList(WPARAM wparam, LPARAM lParam)
{
    CString str = *(CString*)lParam;
    if (str.GetLength() > MAX_PATH) return 0; // 防止异常

    m_listboxLog.InsertString(0, str);
    int nCount = m_listboxLog.GetCount();

    // list只显示32行
    if (nCount > 31)  m_listboxLog.DeleteString(nCount - 1); //m_listboxLog.ResetContent(); // 清空多余行

    return 0;
}

HBRUSH DlgMainUiBond::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    HBRUSH hbr = CDialogBasEx::OnCtlColor(pDC, pWnd, nCtlColor);

    if (nCtlColor == CTLCOLOR_LISTBOX && pWnd->GetDlgCtrlID() == IDC_LIST_LOG)
    {
        pDC->SetBkColor(RGB(240, 240, 240)); // 背景灰色
        return m_listBgColor;
    }
    return hbr;
}

void DlgMainUiBond::OnStcLogClr()
{
    m_listboxLog.ResetContent();
    g_Log.clearShow();
    g_Log.clearArray();
    g_Log.clearArrayBd();
}

// 日志保存
void DlgMainUiBond::OnBnClickedBtnSave()
{
    g_Log.SaveShow();
    g_Log.SaveArray();
    g_Log.SaveArrayBd();

    HWND Handle = NULL;
    Handle = gDlgMainBondWnd->m_hWnd;
    CRect   rect;
    //::GetClientRect(Handle, &rect);
    //ClientToScreen(rect);
    ::GetWindowRect(Handle, &rect);
    CRect   rc;
    CString lpFileName;
    CTime   curTime = CTime::GetCurrentTime();
    CString	strTime = curTime.Format("%Y%m%d-%H%M%S");
    //
    CString strDir;
    strDir.Format("%sLog", GetAppFolder());
    //CreateDirectory(strDir, NULL);
    lpFileName.Format("%s\\%s.bmp", strDir, strTime);
    ::GetScreenAndSave(Handle, rect, lpFileName);
}

void DlgMainUiBond::OnBnClickedRadioProductionA()
{
    m_selectedDataType = ProductionStats::ProductionA;
    m_staticGraph.SetSelectedDataType(m_selectedDataType); // 设置并触发重绘
}

void DlgMainUiBond::OnBnClickedRadioProductionB()
{
    m_selectedDataType = ProductionStats::ProductionB;
    m_staticGraph.SetSelectedDataType(m_selectedDataType); // 设置并触发重绘
}


void DlgMainUiBond::OnBnClickedConsumables()
{
    // TODO: 在此添加控件通知处理程序代码
    m_selectedDataType = ProductionStats::Consumables;
    m_staticGraph.SetSelectedDataType(m_selectedDataType); // 设置并触发重绘

}
void DlgMainUiBond::InitDrawInfo()
{
	// 绘图所需初始化
	m_selectedDataType = ProductionStats::ProductionA;
	m_staticGraph.SetProductionStats(&m_stats);

	// 初始化产量值
	m_stats.onFirstRun();


    //点3
	g_AutoDbDb_A.m_Die_Bd_TT += m_stats.m_SumA;
	g_AutoDbDb_B.m_Die_Bd_TT += m_stats.m_SumB;

	// 默认选中Radio A
	CheckDlgButton(IDC_RADIO_PRODUCTION_A, BST_CHECKED);

	CWnd* pDrawArea = GetDlgItem(IDC_STATIC_DRAW_AREA);
	if (pDrawArea != nullptr)
	{
		// 左下角开始，Y轴偏移30
		CRect rectDlg;
		GetClientRect(&rectDlg);
		int x = rectDlg.left;
		int y = rectDlg.bottom - (501 + 30);
		pDrawArea->MoveWindow(x, y, 660, 500, TRUE);
	}
	else
	{
		g_UserMsgBox.ShowUserMsgBox("控件未找到", OK_RED);
	}
}
void DlgMainUiBond::CheckRtn(int value)
{
    switch (value)
    {
    case 0:
        break;
    case 998:
        g_UserMsgBox.ShowUserMsgBox("文件读取失败", OK_RED);
        break;

    case 999:
        g_UserMsgBox.ShowUserMsgBox("文件写入失败", OK_RED);
    default:
        break;
    }
    return;
}
