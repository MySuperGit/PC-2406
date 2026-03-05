// DlgMainUiPrg.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUiPrg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiPrg dialog

#define SetChkCtrl(xx,rt) ((CButton*)GetDlgItem(xx))->SetCheck(rt)

ProgInfo_Blk ProgInfo;
DlgMainUiPrg *g_pPrgSel=NULL;
DlgMainUiPrg::DlgMainUiPrg(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgMainUiPrg::IDD, pParent)
{
	for (int i=0;i<10;i++){
		pDlg[i] =NULL;
	}
}
void DlgMainUiPrg::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgMainUiPrg)
	DDX_Control(pDX, IDC_BTN_PRG_SAVEAS, mBtnPrgSaveAs);
	DDX_Control(pDX, IDC_BTN_PRG_EMPTY, mBtnPrgEmpty);
	DDX_Control(pDX, IDC_BTN_PRG_LOAD, mBtnPrgLoad);
	DDX_Control(pDX, IDC_BTN_PRG_SAVE, mBtnPrgSave);
	DDX_Control(pDX, IDC_BTN_PRG_NEW, mBtnPrgNew);
	DDX_Control(pDX, IDC_BTN_PRG_LOAD1, mBtnPrgLoad1);
	DDX_Control(pDX, IDC_TAB1_CTRL, MyTabCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgMainUiPrg, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgMainUiPrg)
	ON_BN_CLICKED(IDC_BTN_PRG_LOAD, OnBtnPrgLoad)
	ON_BN_CLICKED(IDC_BTN_PRG_NEW, OnBtnPrgNew)
	ON_BN_CLICKED(IDC_BTN_PRG_SAVE, OnBtnPrgSave)
	ON_BN_CLICKED(IDC_BTN_PRG_SAVEAS, OnBtnPrgSaveas)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_PRG_EMPTY, OnBtnPrgEmpty)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1_CTRL, OnSelchangeTab1Ctrl)
	ON_BN_CLICKED(IDC_BTN_PRG_LOAD1, OnBtnPrgLoad1)
	//}}AFX_MSG_MAP
	ON_MESSAGE(ID_WM_MY_PRG_CHANG,Msg_PrgChng)
	ON_MESSAGE(ID_WM_MY_PRG_SAVE,Msg_PrgSave)

	END_MESSAGE_MAP()

LRESULT DlgMainUiPrg::Msg_PrgChng(WPARAM w,LPARAM l)
{
	UpdatePrgTotal();
	return 0;
}

LRESULT DlgMainUiPrg::Msg_PrgSave(WPARAM w,LPARAM l)
{
	OnBtnPrgSave();
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiPrg message handlers

#include "DlgFileprg.h"

void DlgMainUiPrg::OnBtnPrgLoad() 
{
	//程式选择
	DlgFileprg dlg;
	int rt = dlg.DoModal();
	theApp.SaveProg(theApp.cur_prg);// 保存
	
	if (rt==IDOK)
	{
		CString stname = dlg.GetProductName();
		int prg  =atoi(stname);
		theApp.cur_prg = prg;
		g_MachDat.SetPara(id_cur_prg,prg);
	
		g_ProgDataBd.Load(prg);
		g_ProgDataBd.LoadParaDB();
		
		g_ProgDataWf1.Load(prg);
		g_ProgDataWf1.LoadParaDB();

		g_ProgDataBd_B.Load(prg);
		g_ProgDataBd_B.LoadParaDB();

		g_ProgDataWf_B.Load(prg);
		g_ProgDataWf_B.LoadParaDB();

		g_ProgDataEp.Load(prg);
		g_ProgDataEp.LoadParaDB();

		g_InsData1.Load(prg);
		g_InsData2.Load(prg);
		g_InsData3.Load(prg);
		g_InsDataWf_A.Load(prg);
		g_InsDataWf_B.Load(prg);


		g_Ins.SetProg(prg);
		g_Ins.Load();

		::PostMessageA(gDlgMainBondWnd->GetSafeHwnd(),WM_USER_SWITCH_PROG,0,0);
	}
}

int DlgMainUiPrg::UpdatePrgInfo(int prg)
{
	GetProgInfo(prg,ProgInfo,eCCD_WH1);

	CString st;
	st.Format("%03d",ProgInfo.prg);
	SetDlgItemText(IDC_EDIT_PRG_NAME,st);

	st.Format("%s",ProgInfo.name);
	SetDlgItemText(IDC_EDIT_PRG_DESC,st);
	
	st.Format("%d",ProgInfo.group_total);
	SetDlgItemText(IDC_EDIT_PRG_GRP,st);	

	st.Format("%d",ProgInfo.pos_total);
	SetDlgItemText(IDC_EDIT_PRG_TOTAL,st);

	return 0;
}

int DlgMainUiPrg::UpdatePrgTotal()
{
	CString st;
	st.Format("%d",ProgInfo.group_total);
	SetDlgItemText(IDC_EDIT_PRG_GRP,st);
	
	
	st.Format("%d",ProgInfo.pos_total);
	SetDlgItemText(IDC_EDIT_PRG_TOTAL,st);

	return 0;

}

#include "DlgPrgName.h"

void DlgMainUiPrg::OnBtnPrgNew() 
{
	DlgPrgName dlg;
	sprintf(dlg.stname,"%03d",theApp.cur_prg+1);
	sprintf(dlg.stDesc1,"%s","");
	int rt = dlg.DoModal();
	if (rt==IDOK)
	{
		theApp.cur_prg = atoi(dlg.stname);
		sprintf(ProgInfo.name,"%s",dlg.stDesc1);

		g_MachDat.SetPara(id_cur_prg,theApp.cur_prg);
	//	PRSelectCurProg(theApp.cur_prg);
		
		theApp.LoadCurProg();
		UpdatePrgInfo(theApp.cur_prg);

		d_DlgUiPrgEdtEpA1.UpdatePrgInfo();
		g_Log.LogShow("清空程式信息");

		OnCheckPrgEdt1();
		::PostMessageA(gDlgMainBondWnd->GetSafeHwnd(),WM_USER_SWITCH_PROG,0,0);	
	}
}

void DlgMainUiPrg::OnBtnPrgSave() 
{
	CString st;
	GetDlgItemText(IDC_EDIT_PRG_DESC,st);
	if (st.GetLength()>0)
	{
		g_ProgDataBd.SetName(st.GetBuffer(st.GetLength()));
		g_ProgDataBd_B.SetName(st.GetBuffer(st.GetLength()));
		g_ProgDataWf1.SetName(st.GetBuffer(st.GetLength()));
		g_ProgDataWf_B.SetName(st.GetBuffer(st.GetLength()));
		g_ProgDataEp.SetName(st.GetBuffer(st.GetLength()));
	}
	theApp.SaveProg(theApp.cur_prg);
	g_Log.LogShow(st+"保存程式");


}

#include "DlgSaveAs.h"
void DlgMainUiPrg::OnBtnPrgSaveas() 
{
	DlgSaveAs dlg;
	sprintf(dlg.stname,"%03d",theApp.cur_prg);
	sprintf(dlg.stDesc1,"%s",ProgInfo.name);
	dlg.DoModal();

	
}

void DlgMainUiPrg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	if (bShow)
	{	
		UpdatePrgInfo(theApp.cur_prg);
		ShowWnd(MyTabCtrl.GetCurSel());
		Update_UI();
	}
	else
	{
		HideWnd();
	}
}

void DlgMainUiPrg::OnBtnPrgEmpty() 
{
	
	CString st;
	st.Format("是否确定清空当前程式%d==",theApp.cur_prg);
	int rt= g_UserMsgBox.ShowUserMsgBox(st);
	if (rt==IDOK)
	{
		g_ProgDataBd.EmptyGroup();
		g_ProgDataBd.EmptyPt();
		g_ProgDataWf1.EmptyGroup();
		g_ProgDataWf1.EmptyPt();
		g_ProgDataBd_B.EmptyGroup();
		g_ProgDataBd_B.EmptyPt();
		g_ProgDataWf_B.EmptyGroup();
		g_ProgDataWf_B.EmptyPt();
		g_Log.LogShow("清空程式数据");

		theApp.SaveProg(theApp.cur_prg);
		UpdatePrgInfo(theApp.cur_prg);

		d_DlgUiPrgEdtEpA1.UpdatePrgInfo();
	}	
}

void DlgMainUiPrg::OnSelchangeTab1Ctrl(NMHDR* pNMHDR, LRESULT* pResult) 
{

	ShowWnd(MyTabCtrl.GetCurSel());
	*pResult = 0;
}

BOOL DlgMainUiPrg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_EditPrgDesc.SubclassDlgItem(IDC_EDIT_PRG_DESC,this);
	m_EditPrgDesc.fEditType=2;
	m_EditPrgDesc.InitVal("");

	int tempId = 0;
	MyTabCtrl.InsertItem(tempId++, "A#固晶编程");
	MyTabCtrl.InsertItem(tempId++, "B#固晶编程");
	MyTabCtrl.InsertItem(tempId++, "A#晶圆编程");
	MyTabCtrl.InsertItem(tempId++, "B#晶圆编程");
	MyTabCtrl.InsertItem(tempId++, "A#晶圆旋转");
	MyTabCtrl.InsertItem(tempId++, "B#晶圆旋转");

	// A#固晶
	d_DlgUiPrgEdtBd.m_pProgData = &g_ProgDataBd;	
	d_DlgUiPrgEdtBd.m_nSub_Prog_ID = eCCD_WH1;
	d_DlgUiPrgEdtBd.pMtrTabX = d_run.pMtrWHX;
	d_DlgUiPrgEdtBd.pMtrTabY = d_run.pMtrWHY;
	d_DlgUiPrgEdtBd.SetCcdPrId(eCCD_WH1,ePR_PT);
	d_DlgUiPrgEdtBd.Create(DlgUiPrgEdt1::IDD, &MyTabCtrl);
	// B#固晶
	d_DlgUiPrgEdtBd_B.m_pProgData = &g_ProgDataBd_B;	
	d_DlgUiPrgEdtBd_B.m_nSub_Prog_ID = eCCD_WH2;
	d_DlgUiPrgEdtBd_B.pMtrTabX = d_run.pMtrWHX_B;
	d_DlgUiPrgEdtBd_B.pMtrTabY = d_run.pMtrWHY_B;
	d_DlgUiPrgEdtBd_B.SetCcdPrId(eCCD_WH2, ePR_PT);
	d_DlgUiPrgEdtBd_B.Create(DlgUiPrgEdt1::IDD, &MyTabCtrl);
	//d_DlgUiPrgEdtEpB.m_pProgData = &g_ProgDataEp;
	//d_DlgUiPrgEdtEpB.m_nSub_Prog_ID = eCCD_EP1;
	//d_DlgUiPrgEdtEpB.pMtrTabX = d_run.pMtrEpTabX;
	//d_DlgUiPrgEdtEpB.pMtrTabY = d_run.pMtrEpTabY;
	//d_DlgUiPrgEdtEpB.pMtrZ = d_run.pMtrEPZ1;
	//d_DlgUiPrgEdtEpB.SetCcdPrId(eCCD_EP1,ePR_PT);
	//d_DlgUiPrgEdtEpB.Create(DlgUiPrgEdt1::IDD, &MyTabCtrl);

	// A#晶圆编程
	d_DlgUiPrgRWf.SetPageID(0);
	d_DlgUiPrgRWf.m_pProgData = &g_ProgDataWf1;
	d_DlgUiPrgRWf.Create(DlgUiPrgWf1::IDD ,&MyTabCtrl);
	// B#晶圆编程
	d_DlgUiPrgRWf_B.SetPageID(1);
	d_DlgUiPrgRWf_B.m_pProgData = &g_ProgDataWf_B;
	d_DlgUiPrgRWf_B.Create(DlgUiPrgWf1::IDD, &MyTabCtrl);
	//d_prgEpcDlg.Create(CPrgEpcDlg::IDD,&MyTabCtrl);
	// A#固晶旋转
	d_DlgUiPrgWfR_A.SetPageID(0);
	d_DlgUiPrgWfR_A.Create(DlgUiPrgWfR::IDD, &MyTabCtrl);
	// B#固晶旋转
	d_DlgUiPrgWfR_B.SetPageID(1);
	d_DlgUiPrgWfR_B.Create(DlgUiPrgWfR::IDD, &MyTabCtrl);

	tempId = 0;
	pDlg[tempId++] = &d_DlgUiPrgEdtBd;
	pDlg[tempId++] = &d_DlgUiPrgEdtBd_B;
	pDlg[tempId++] = &d_DlgUiPrgRWf;
	pDlg[tempId++] = &d_DlgUiPrgRWf_B;
	pDlg[tempId++] = &d_DlgUiPrgWfR_A;
	pDlg[tempId++] = &d_DlgUiPrgWfR_B;

	CRect rc;
	LOGFONT logft;
	CFont* ft = GetFont();
	ft->GetLogFont(&logft);
	logft.lfHeight = CV_TO_I(logft.lfHeight * 1.2);
	logft.lfWidth = CV_TO_I(logft.lfWidth * 1.2);
	logft.lfWeight = FW_BOLD;

	MyTabCtrl.MoveWindow(0, 146, 1009-7, 747);
	MyTabCtrl.GetClientRect(rc);
	CSize tabSize;
	tabSize.cx = 0;
	tabSize.cy = 30;
	MyTabCtrl.SetItemSize(tabSize);
	//rc.left += 0;
	rc.top += 39;
	//rc.bottom -= 0;
	//rc.right -= 0;
	for (int i=0;i< MyTabCtrl.GetItemCount();i++)
	{
		pDlg[i]->MoveWindow(rc);		
	}	

	int id = 0;
	MyTabCtrl.SetCurSel(id);
	ShowWnd(id);	
	
	g_pPrgSel=this; 

	return TRUE;  
}

void DlgMainUiPrg::ShowWnd(int id)	//产品设置
{
	BOOL bShow = FALSE;
	for (int i=0;i< MyTabCtrl.GetItemCount();i++)
	{
		if ( i== id)
		{
			bShow = TRUE;
		}
		else
		{
			pDlg[i]->ShowWindow(SW_HIDE);
		}
	}	
	if (bShow)
	{
		pDlg[id]->ShowWindow(SW_SHOWNA);

		if (gDlgMainBondWnd)
		{
			gDlgMainBondWnd->SwitchMtrTab(10 + id);
		}
	}
}

void DlgMainUiPrg::HideWnd()
{
	theApp.SaveProg(theApp.cur_prg);
	for (int i=0;i< MyTabCtrl.GetItemCount();i++)
	{
		pDlg[i]->ShowWindow(SW_HIDE);		
	}
}

void DlgMainUiPrg::OnCheckPrgEdt1() 
{
	/*MyTabCtrl.SetCurSel(0);	*/
	ShowWnd(MyTabCtrl.GetCurSel());	
}

void DlgMainUiPrg::OnBtnPrgLoad1() 
{
	//程式加载·
	theApp.cur_prg = g_MachDat.GetPara(id_cur_prg);
	int prg = theApp.cur_prg;
	::PostMessageA(gDlgMainBondWnd->GetSafeHwnd(),WM_USER_SWITCH_PROG,0,0);
}

void DlgMainUiPrg::Update_UI()
{
	BOOL bEnable = FALSE;
	if (g_LogIn.GetCurLogLevel()>0)
	{
		bEnable = TRUE;
	}

	mBtnPrgSaveAs.EnableWindow(bEnable);
	mBtnPrgEmpty.EnableWindow(bEnable);
	//mBtnPrgLoad.EnableWindow(bEnable);
	mBtnPrgSave.EnableWindow(bEnable);
	mBtnPrgNew.EnableWindow(bEnable);
	mBtnPrgLoad1.EnableWindow(bEnable);
}

void DlgMainUiPrg::LanChange()
{
}