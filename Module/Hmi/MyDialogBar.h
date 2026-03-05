#pragma once



// CMyDialogBar 对话框

class CMyDialogBar : public CDialogBar
{
	DECLARE_DYNAMIC(CMyDialogBar)

public:
	CMyDialogBar();// 标准构造函数
	virtual ~CMyDialogBar();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog()=0;

	DECLARE_MESSAGE_MAP()
private:
	afx_msg LONG OnInitDialogMsg(UINT, LONG);
};
