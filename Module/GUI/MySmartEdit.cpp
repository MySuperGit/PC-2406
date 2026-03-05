#include "stdafx.h"
#include "mysmartedit.h"

BEGIN_MESSAGE_MAP(CMySmartEdit, CSmartEdit)
//{{AFX_MSG_MAP(CMySmartEdit)
ON_WM_KILLFOCUS()
ON_WM_CHAR()
ON_WM_CREATE()
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMySmartEdit::CMySmartEdit()
{
//	strcpy(d_format,"0.3f");
	d_check_range = false;
	SetParseType(SES_ALL);//default is this
}
CMySmartEdit::~CMySmartEdit()
{
}
void CMySmartEdit::InitVal(CString strVal)
{
//	ASSERT(!strVal.IsEmpty());
	m_strInitText = strVal;
	SetWindowText(strVal);
	m_bVK_ESCAPE = 0;
}
void CMySmartEdit::InitVal(int val)
{
	CString str;
	str.Format("%d", val);
	InitVal(str);
}
void CMySmartEdit::InitVal(double fval)
{
	CString str;
	str.Format(d_format, fval);
	InitVal(str);
}

int CMySmartEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CSmartEdit::OnCreate(lpCreateStruct) == -1)		
		return -1;	
	
	CFont* font = GetParent()->GetFont();
	SetFont(font);
	SetWindowText(m_strInitText);
	SetFocus();	
	SetSel(0, 0);
	return 0;
}
BOOL CMySmartEdit::PreTranslateMessage(MSG* pMsg)
{
	if( pMsg->message == WM_KEYDOWN )	
	{		
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_DELETE || pMsg->wParam == VK_ESCAPE)// || GetKeyState( VK_CONTROL))
		{			
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return 1;
		}	
	}
	return CSmartEdit::PreTranslateMessage(pMsg);
}
void CMySmartEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if( nChar == VK_ESCAPE || nChar == VK_RETURN)	
	{		
		if( nChar == VK_ESCAPE)
			m_bVK_ESCAPE = 1;
		UpdateEditContent();
		return;	
	}
	m_bVK_ESCAPE = 0;
	
	CSmartEdit::OnChar(nChar, nRepCnt, nFlags);
}

bool CMySmartEdit::SetParams(int imax, int imin)
{
	if(imax<imin)
	{
		int temp = imax;
		imax = imin;
		imin = temp;
	}
	m_iMin = imin;
	m_iMax = imax;
	d_check_range = true;
	m_bUseFp = FALSE;
	SetParseType(SES_NUMBERS|SES_SIGNED);
	return true;
}
bool CMySmartEdit::SetParams(double dmax, double dmin, const char* fmt)
{
	if(dmax-dmin<0.0001)
	{
		double temp = dmax;
		dmax = dmin;
		dmin = temp;
	}
	m_dMin = dmin;
	m_dMax = dmax;
	d_check_range = true;
	m_bUseFp = TRUE;
	SetParseType(SES_NUMBERS|SES_FLOATINGPT);
	strcpy(d_format, fmt);
	return true;
}
int CMySmartEdit::GetNval()
{
	ASSERT(d_check_range);
	ASSERT(!m_bUseFp);
	CString str;
	GetWindowText(str);
	return atoi(str.GetBuffer(0));
}
double CMySmartEdit::GetFval()
{
	ASSERT(d_check_range);
	ASSERT(m_bUseFp);
	CString str;
	GetWindowText(str);
	return atof(str.GetBuffer(0));
}

void CMySmartEdit::SetFvalFlag(int flag)
{
	m_bUseFp = flag;
}

void CMySmartEdit::OnKillFocus(CWnd* pNewWnd) 
{
	CSmartEdit::OnKillFocus(pNewWnd);

	// TODO: Add your message handler code here
	UpdateEditContent();
}
void CMySmartEdit::UpdateEditContent()
{
	CheckData();
	if(m_bVK_ESCAPE)
		SetWindowText(m_strInitText);
	else
	{
		GetWindowText(m_strInitText);
		GetParent()->SendMessage(WM_END_MYEDIT, GetDlgCtrlID(), 0);
	}
}
void CMySmartEdit::CheckData()
{
	if(m_bVK_ESCAPE)
		return;

	if(!d_check_range)//没有设置范围，则不用检查
		return;
		
	CString str;
	GetWindowText(str);
	int find_error = 0;
	if(m_bUseFp)
	{
		m_dValue = atof( str.GetBuffer(0) );
		if( m_dValue < m_dMin )
		{
			m_dValue = m_dMin;
			find_error = 1;
		}
		else if( m_dValue > m_dMax )
		{
			m_dValue = m_dMax;
			find_error = 1;
		}
		str.Format(d_format, m_dValue);
		SetWindowText(str);

		if(find_error)
		{
			OnBadInput();
			str.Format(_T("请输入数字从%f到%f之间"), m_dMin, m_dMax);
			AfxMessageBox(str);
		}		
	}
	else
	{
		m_iValue = atoi( str.GetBuffer(0) );
		if( m_iValue < m_iMin )
		{
			m_iValue = m_iMin;
			find_error = 1;
		}
		else if( m_iValue > m_iMax )
		{
			m_iValue = m_iMax;
			find_error = 1;
		}
		str.Format("%d", m_iValue);
		SetWindowText(str);
		
		if(find_error)
		{
			OnBadInput();
			str.Format(_T("请输入数字从%d到%d之间"), m_iMin, m_iMax);
			AfxMessageBox(str);			
		}		
	}
}
