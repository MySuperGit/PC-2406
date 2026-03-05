#pragma once


class DlgMainUiDebug : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgMainUiDebug)

public:
	DlgMainUiDebug(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgMainUiDebug();

// 对话框数据
//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MAIN_UI_DEBUG };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
