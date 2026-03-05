// MySocket.cpp : 实现文件
//

#include "stdafx.h"
#include "MySocket.h"

// 定义静态成员变量
CallbackReceive CMySocket::m_pCallBackReceive = nullptr;
LPVOID CMySocket::m_para = nullptr;
// CMySocket

CMySocket::CMySocket()
{
	m_sPeerAddress = _T("");
	m_nLocaPort = 6900;
	m_nPeerPort = 6901;
	m_pCallBackReceive = NULL;
	m_para = NULL;
	m_bLocCnnt = FALSE;
	AfxSocketInit();
	for (int i = 0; i < SOCKET_CMMDID_END; i++)
	{
		m_bAckArry[i] = FALSE;
	}
}

CMySocket::~CMySocket()
{
	Close();
}


// CMySocket 成员函数

BOOL CMySocket::CreatSocket(UINT nLocalPort, UINT nPeerPort, LPCTSTR lpszPeerAddress)
{
    if (IsVailed())
    {
        Close();
    }
    BOOL bRet = CSocket::Create(nLocalPort, SOCK_DGRAM); // 创建并绑定本地端口
    if (!bRet) 
    {
		g_UserMsgBox.ShowUserMsgBox(_T("网络: 创建和绑定套接字失败!"));
		g_Log.LogShow(L"网络: 创建失败...");
    }
    else
    {
        m_nLocaPort = nLocalPort;
        m_nPeerPort = nPeerPort;
        m_sPeerAddress.Format(_T("%s"), lpszPeerAddress);
		g_Log.LogShow(L"网络: 创建成功...");
    }
    return bRet;
}

void CMySocket::RegisterCallbackReceive(CallbackReceive proc, LPVOID para)
{
	m_pCallBackReceive = proc;
	m_para = para;
	g_Log.LogShow(L"网络: 注册回调函数...");
}

BOOL CMySocket::IsVailed()
{
	if (SOCKET_ERROR == m_hSocket)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL CMySocket::IsAcked(int nIndex)
{
	return m_bAckArry[nIndex];
}

void CMySocket::SetAckStatus(int nIndex, BOOL bStatus)
{
	if (nIndex < SOCKET_CMMDID_END)
	{
		m_bAckArry[nIndex] = bStatus;
	}
}

void CMySocket::OnReceive(int nErrorCode) // socket接收消息
{
	if (nErrorCode != 0)
	{
		//g_Log.LogShow(L"网络: 套接字接收错误！");
		return;
	}

	char buffer[512];
	int len = sizeof(buffer);
	int nRead = Receive(buffer, len);
	if (nRead == SOCKET_ERROR || nRead == 0)
	{
		//g_Log.LogShow(L"网络: 套接字接收失败或没有数据！");
		return;
	}

	buffer[nRead] = '\0'; // 确保字符串以 '\0' 结尾

	if (m_pCallBackReceive != NULL)
	{
	//	g_Log.LogShow(L"网络: 数据收到，调用回调！");
		m_pCallBackReceive(buffer, m_para);
	}

	//CString szIP; //存放消息来源的IP地址
	//UINT nPort = -1;   //存放消息来源的端口号
	//char buf[512] = { 0 }; //存消息
	//this->ReceiveFrom(buf, sizeof(buf), szIP, nPort);//UDP接收消息
	//if (m_pCallBackReceive != NULL && nPort == m_nPeerPort && szIP == m_sPeerAddress)
	//{
	//	m_pCallBackReceive(buf, m_para);
	//}

	CSocket::OnReceive(nErrorCode);
}

int CMySocket::DoSendMsg(int nIndex, int nValue)
{
	CString strMsg;
	strMsg.Format(_T("%s%d,%d"), HEAD_INFO, nIndex, nValue);
	if (nIndex < SOCKET_CMMDID_END)
	{
		m_bAckArry[nIndex] = FALSE;
	}
	return SendMsg(strMsg, strMsg.GetLength());
}

int CMySocket::SendMsg(LPCTSTR pMsg, int nLen)
{
	if (!pMsg)
	{
		//g_Log.LogShow(L"网络: 消息为空，发送失败！");
		return 0;
	}

	int nSent = CSocket::SendTo(pMsg, nLen, m_nPeerPort, m_sPeerAddress);

	return CSocket::SendTo(pMsg, nLen, m_nPeerPort, m_sPeerAddress);
}
