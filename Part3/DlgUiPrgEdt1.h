#if !defined(AFX_DLGUIPRGEDT1_H__BB891FF3_8CBA_4ADB_9BFA_4B19091268D1__INCLUDED_)
#define AFX_DLGUIPRGEDT1_H__BB891FF3_8CBA_4ADB_9BFA_4B19091268D1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiPrgEdt1.h : header file
//

#include "ins.h"
#include "IoCheckButton.h"
#include "Algthms.h"
/////////////////////////////////////////////////////////////////////////////
// DlgUiPrgEdt1 dialog

class DlgUiPrgEdt1 : public CDialogBasEx
{
// Construction
public:
	DlgUiPrgEdt1(CWnd* pParent = NULL);   // standard constructor
	~DlgUiPrgEdt1();
	void ForceOnShow();
	void SaveUIToData();
// Dialog Data
	//{{AFX_DATA(DlgUiPrgEdt1)
	enum { IDD = IDD_UIDLG_PRG_EDT_N };
	CMyColorSmartEdit	m_EdtRows;
	CMyColorSmartEdit	m_EdtCols;

	CMyColorSmartEdit	m_EdtBdGrpTotal;
	CMyColorSmartEdit	m_EdtBdPtTotal;
	CMyColorSmartEdit	m_EditCur;

	CMyColorSmartEdit	m_EdtGrpRows;
	CMyColorSmartEdit	m_EdtGrpCols;	

	CMyColorSmartEdit m_EditFdOffSetX;
	CMyColorSmartEdit m_EditFdOffSetY;

	CMyColorSmartEdit m_EditBdOffX;
	CMyColorSmartEdit m_EditBdOffY;
	CMyColorSmartEdit m_EditDelLastNum;

	CMyColorSmartEdit m_EditStart;
	CMyColorSmartEdit m_EditEnd;
	CMyColorSmartEdit m_EditCOPY_CNT;

	CMyColorSmartEdit m_EditCurGrp;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;
	
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiPrgEdt1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiPrgEdt1)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	afx_msg void OnBtnPrgPtAdd();
	afx_msg void OnBtnPrgPtDel();

	afx_msg void OnBtnPrgSetPt1();
	afx_msg void OnBtnPrgToPt1();
	afx_msg void OnBtnPrgSetPt2();
	afx_msg void OnBtnPrgToPt2();
	afx_msg void OnBtnPrgSetPt3();
	afx_msg void OnBtnPrgToPt3();
	afx_msg void OnBtnPrgRectCal();

	afx_msg void OnBtnPtPrev();
	afx_msg void OnBtnPtNext();
	afx_msg void OnBtnPtJmp();
	afx_msg void OnBtnPtChg();

	afx_msg void OnBtnPrgSetGrpPt1();
	afx_msg void OnBtnPrgSetGrpPt2();
	afx_msg void OnBtnPrgSetGrpPt3();
	afx_msg void OnBtnPrgToGrpPt1();
	afx_msg void OnBtnPrgToGrpPt2();
	afx_msg void OnBtnPrgToGrpPt3();
	afx_msg void OnBtnPrgRectGrpCal();

	afx_msg void OnBtnGrpAdd();
	afx_msg void OnBtnGrpChange();
	afx_msg void OnBnClickedBtnGrpChange();
	afx_msg void OnBtnPrvGrp();
	afx_msg void OnBtnNxtGrp();

	afx_msg void OnBtnGetAlg1();
	afx_msg void OnBtnToAlg1();
	afx_msg void OnBtnToAlg2();
	afx_msg void OnBtnGetAlg2();
	afx_msg void OnBtnPradjAlg1();
	afx_msg void OnBtnPradjAlg2();
	afx_msg void OnBnClickedBtnAlg1ptTpEdt();
	afx_msg void OnBnClickedBtnAlg2ptTpEdt();

	afx_msg void OnBnClickedBtnPrptTpEdt();
	afx_msg void OnBnClickedBtnSrchPt();
	afx_msg void OnBnClickedBtnCalPt();

	afx_msg void OnBnClickedChkEnableFd();
	afx_msg void OnBnClickedBtnAddFd();
	afx_msg void OnBnClickedBtnChangeFd();
	afx_msg void OnBnClickedBtnDelFd();
	afx_msg void OnBnClickedBtnPrepFd();
	afx_msg void OnBnClickedBtnNextFd();
	afx_msg void OnBnClickedBtnGetFdXy();

	afx_msg void OnBnClickedBtnPtCopySig();
	afx_msg void OnBnClickedBtnPtCopyMul();
	afx_msg void OnBnClickedBtnCopyGetPt1();
	afx_msg void OnBnClickedBtnCopyGetPt2();
	afx_msg void OnBnClickedBtnCopyMvPt1();
	afx_msg void OnBnClickedBtnCopyMvPt2();

	LRESULT OnEndEdit(WPARAM wp, LPARAM lp);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	int SetPrgIDName();
	int UpdatePrgInfo();
	int CheckGroupInit();
	void EnableAlg(BOOL bEnable);

public:
	int GetPos_X();
	int GetPos_Y();

	int MoveAbs_X(int pos);
	int MoveAbs_Y(int pos);

	int WaitStop_X();
	int WaitStop_Y();
	void WhTableMove(int x, int y);

private:
	int pposx;
	int pposy;
public:
	int d_pt_no;
	int d_grp_no;
	int d_pt_total;
	int d_grp_total;

public:
	CBaseMotor *pMtrTabX;
	CBaseMotor *pMtrTabY;
	CProgData *m_pProgData;
	eCCDName m_ccdid;
	ePRName  m_prid;
	int m_nSub_Prog_ID; //指定程式编号

private:
	int algx1,algy1,algx2,algy2;

public:
	int d_x1;
	int d_y1;
	int d_flag1;//参数设置的是否有效
	int d_x2;
	int d_y2;
	int d_flag2;
	int d_x3;
	int d_y3;
	int d_flag3;
public:
	int d_grp_x1;
	int d_grp_y1;
	int d_grp_flag1;//参数设置的是否有效
	int d_grp_x2;
	int d_grp_y2;
	int d_grp_flag2;
	int d_grp_x3;
	int d_grp_y3;
	int d_grp_flag3;


public:
	

public:
	int d_copy_multi_Cnt;
	int d_copy_pt_x1;
	int d_copy_pt_y1;
	int d_copy_pt_flg1;
	int d_copy_pt_x2;
	int d_copy_pt_y2;	
	int d_copy_pt_flg2;

public:
	BOOL m_bEnableCam;

	public:
		void RefreshFd();
		void ShowFd(BOOL bShow);
		void RefrushFdPos();
		void MoveToCurFd();

		void SetCcdPrId(enum eCCDName ccdid,enum ePRName prid)
		{
			m_ccdid = ccdid;
			m_prid  = prid;
		};

	private:
		

public:
	char m_chtmpStr[MAX_PATH];

public:
	void Update_UI();

	void ShowOffMdu(BOOL bShow);

	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnGrpDel();
	afx_msg void OnBnClickedBtnPrptTpEdt2();
	afx_msg void OnBnClickedBtnSrchPt2();
	afx_msg void OnBnClickedBtnCalPt2();
	afx_msg void OnEnChangeEditBdOffX();
	afx_msg void OnEnChangeEditBdOffY();
	afx_msg void OnEnChangeEditDelLastNum();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIPRGEDT1_H__BB891FF3_8CBA_4ADB_9BFA_4B19091268D1__INCLUDED_)
