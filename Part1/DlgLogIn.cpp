// DlgLogIn.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgLogIn.h"
#include "afxdialogex.h"
#include "DialogKeybd.h"


// DlgLogIn 对话框

IMPLEMENT_DYNAMIC(DlgLogIn, CDialogBasEx)

	DlgLogIn::DlgLogIn(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgLogIn::IDD, pParent)
{
	//if (mBrush.GetSafeHandle())
	//{
	//	mBrush.DeleteObject();
	//}
	//mBrush.CreateSolidBrush(RGB(150, 211, 250));
}

DlgLogIn::~DlgLogIn()
{
}

void DlgLogIn::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgLogIn, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_LOGIN, &DlgLogIn::OnBnClickedBtnLogin)
	ON_BN_CLICKED(IDC_BTN_LOGOUT, &DlgLogIn::OnBnClickedBtnLogout)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &DlgLogIn::OnCbnSelchangeComboType)
	ON_BN_CLICKED(IDC_BTN_CHANGE, &DlgLogIn::OnBnClickedBtnChange)
END_MESSAGE_MAP()


// DlgLogIn 消息处理程序


BOOL DlgLogIn::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	//ModifyStyle(WS_CAPTION, 0); // 移除标题栏
	m_BtnLogIn.SubclassDlgItem(IDC_BTN_LOGIN, this);
	m_BtnLogOut.SubclassDlgItem(IDC_BTN_LOGOUT, this);
	m_BtnChange.SubclassDlgItem(IDC_BTN_CHANGE, this);
	m_ComBoxType.SubclassDlgItem(IDC_COMBO_TYPE, this);
	m_EditPassWord.SubclassDlgItem(IDC_EDIT_PASSWORD, this);
	m_EditPassWord.SetPassword();	

	m_ComBoxType.AddString("操作员");	// 操作员
	m_ComBoxType.AddString("管理员");	// 管理员
	m_ComBoxType.SetCurSel(g_LogIn.GetCurLogLevel());
	m_EditPassWord.SetFocus();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void DlgLogIn::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
}


void DlgLogIn::OnBnClickedBtnLogin()
{
	CString pass;
	m_EditPassWord.GetWindowText(pass);
	if (!g_LogIn.SetCurLogLevel(m_ComBoxType.GetCurSel(), pass))
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_LogIn_Poss);
	}
	else
	{
		OnOK();
	}

}


void DlgLogIn::OnBnClickedBtnLogout()
{
	g_LogIn.SetCurLogLevel(0);
}


void DlgLogIn::OnCbnSelchangeComboType()
{
	// TODO: 在此添加控件通知处理程序代码
}


void DlgLogIn::OnBnClickedBtnChange()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_LogIn_Admin, OK_YEW);
		return;
	}

	DialogKeybd keyb;
	keyb.m_KeybData = "";
	keyb.m_KeybData2 = "";
	keyb.m_bPass = TRUE;
	if (IDOK == keyb.DoModal())
	{
		if (keyb.m_KeybData.GetLength() < 6)
		{
			g_UserMsgBox.ShowUserMsgBox(MSG_LogIn_Incorrect_Pwd, OK_YEW);
			return;
		}
		g_LogIn.ChangeCurLevelPass(1, keyb.m_KeybData);
		g_Log.LogShow2("修改密码成功！");
	}

}