// DlgFileprg.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgFileprg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgFileprg dialog


DlgFileprg::DlgFileprg(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgFileprg::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgFileprg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_nIndex=-1;
}


void DlgFileprg::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgFileprg)
	DDX_Control(pDX, IDC_LIST1, m_ctrlProductList);
	DDX_Control(pDX, IDC_BTN_DELETE,m_btnDeleteProduct);
	DDX_Control(pDX, IDOK,m_btnOK);
	DDX_Control(pDX, IDCANCEL,m_btnCancel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgFileprg, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgFileprg)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_DELETE, OnBtnDelete)
	ON_NOTIFY(NM_CLICK, IDC_LIST1, OnClickList1)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &DlgFileprg::OnBnClickedOk)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgFileprg message handlers

void DlgFileprg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

void DlgFileprg::OnOK() 
{

	/*int nIndex;
	
	nIndex = m_ctrlProductList.GetSelectionMark();
	if(nIndex<0) {
		AfxMessageBox(_T("请选择产品"));
		return ;
	}
	if(m_ctrlProductList.GetItemState(nIndex, LVIS_SELECTED)==0) {
		AfxMessageBox(_T("请选择产品"));
		return ;
	}
	m_strProductName = m_ctrlProductList.GetItemText(nIndex, 1);
*/

	if (m_nIndex<0)
	{
		AfxMessageBox(_T("请选择产品"));
		return;
	}

	m_strProductName = m_ctrlProductList.GetItemText(m_nIndex, 1);
	
	

	CDialog::OnOK();
}

void DlgFileprg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

CString DlgFileprg::GetProductName()
{
	return m_strProductName;
}

BOOL DlgFileprg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_ctrlProductList.SetExtendedStyle(m_ctrlProductList.GetExtendedStyle()|
		LVS_EX_SUBITEMIMAGES|LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
	
	int nIndex;
	int nCurIndex;
	int nRet;
	nIndex = 0;

	nRet = m_ctrlProductList.InsertColumn(nIndex++, _T("序号"), LVCFMT_CENTER, 50);
	nRet = m_ctrlProductList.InsertColumn(nIndex++, _T("产品编号"), LVCFMT_CENTER,80);
	nRet = m_ctrlProductList.InsertColumn(nIndex++, _T("产品名称"), LVCFMT_CENTER, 120);
	nRet = m_ctrlProductList.InsertColumn(nIndex++, _T("创建日期"), LVCFMT_CENTER, 160);
	nRet = m_ctrlProductList.InsertColumn(nIndex++, _T("修改日期"), LVCFMT_CENTER, 160);
	nRet = m_ctrlProductList.InsertColumn(nIndex++, _T("备注"), LVCFMT_CENTER, 80);

	ProgInfo_Blk progInfo;

	{
		CFileFind ff;
		BOOL bOk;
		CTime time;
		if(ff.FindFile(_T(".\\product\\*_000.prg"))) {
			nIndex = 0;
			do {
				bOk = ff.FindNextFile();
				
				CString str;
				str.Format(_T("%d"), nIndex+1);
				nCurIndex = m_ctrlProductList.InsertItem(nIndex++, str);
				str = ff.GetFileTitle();
				OutputDebugString(str);
				CString strNo;
				strNo = str.Left(3);
				m_ctrlProductList.SetItemText(nCurIndex, 1, strNo);

				GetProgInfo(atoi(strNo),progInfo, PRO_WH1);
				m_ctrlProductList.SetItemText(nCurIndex, 2,progInfo.name);

				ff.GetCreationTime(time);
				str.Format(_T("%02d.%02d/%04d %02d:%02d:%02d"), 
					time.GetMonth(), time.GetDay(), time.GetYear(),
					time.GetHour(), time.GetMinute(), time.GetSecond());
				m_ctrlProductList.SetItemText(nCurIndex, 3, str);

				ff.GetLastWriteTime(time);
				str.Format(_T("%02d.%02d/%04d %02d:%02d:%02d"), 
					time.GetMonth(), time.GetDay(), time.GetYear(),
					time.GetHour(), time.GetMinute(), time.GetSecond());
				m_ctrlProductList.SetItemText(nCurIndex, 4, str);
			} while (bOk);
		}
	}
	m_btnDeleteProduct.EnableWindow(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgFileprg::OnBtnDelete() 
{

	CString str;
	CString strProductName;
	
	if(m_nIndex<0) {
		return ;
	}

	/*
	if(m_ctrlProductList.GetItemState(nIndex, LVIS_SELECTED)==0) {
		return ;
	}
	*/

	//str = m_pSysData->m_pPrgData->GetFileName();	


	str.Format("%03d",g_ProgDataBd.GetProgNo());
	
	strProductName.Format(_T("%s"), m_ctrlProductList.GetItemText(m_nIndex, 1));
	if(str==strProductName) {
		g_UserMsgBox.ShowUserMsgBox(_T(MSG_UnerasableData),OK_YEW);
		return ;
	}

	CString st;
	st.Format(_T("确定删除程式编号为%s的数据，点击【确定】删除，点击【取消】保留"), strProductName);

	int rt1 = g_UserMsgBox.ShowUserMsgBox(st);
	if (rt1!=IDOK)
	{
		return;
	}

	int rt4=0;
	CString st33 = m_ctrlProductList.GetItemText(m_nIndex, 1);
	rt4 = atol(st33);


	strProductName.Format(_T("%s\\product\\%03d_000.prg"), GetAppFolder(), rt4);
	DeleteFile(strProductName.GetBuffer(strProductName.GetLength()));
	strProductName.Format(_T("%s\\product\\%03d_001.prg"),GetAppFolder(),rt4);
	DeleteFile(strProductName.GetBuffer(strProductName.GetLength()));
	strProductName.Format(_T("%s\\product\\%03d_002.prg"),GetAppFolder(),rt4);
	DeleteFile(strProductName.GetBuffer(strProductName.GetLength()));
	strProductName.Format(_T("%s\\product\\%03d_003.prg"),GetAppFolder(),rt4);
	DeleteFile(strProductName.GetBuffer(strProductName.GetLength()));
	strProductName.Format(_T("%s\\product\\%03d_004.prg"),GetAppFolder(),rt4);
	DeleteFile(strProductName.GetBuffer(strProductName.GetLength()));
	strProductName.Format(_T("%s\\product\\%03d_005.prg"), GetAppFolder(), rt4);
	DeleteFile(strProductName.GetBuffer(strProductName.GetLength()));


	m_ctrlProductList.DeleteItem(m_nIndex);
	
	
}


void DlgFileprg::OnClickList1(NMHDR* pNMHDR, LRESULT* pResult) 
{

	DWORD dwPos = GetMessagePos();              
    CPoint point( LOWORD(dwPos), HIWORD(dwPos) );                
    m_ctrlProductList.ScreenToClient(&point);                
    LVHITTESTINFO lvinfo;              
    lvinfo.pt = point;             
    lvinfo.flags = LVHT_ABOVE;                   
    int nItem = m_ctrlProductList.SubItemHitTest(&lvinfo);              
    if(nItem != -1)              
    {                   
        CString strtemp;                   
        strtemp.Format(_T("单击的是第%d行第%d列"), lvinfo.iItem, lvinfo.iSubItem);  
		int idx = lvinfo.iItem;
		m_nIndex = idx;
        //AfxMessageBox(strtemp);     
        m_btnDeleteProduct.EnableWindow(TRUE);
    } 
	else
	{
		m_nIndex=-1;
		m_btnDeleteProduct.EnableWindow(FALSE);
		  
	}

	*pResult = 0;
}


void DlgFileprg::OnBnClickedOk()
{
	OnOK();
}
