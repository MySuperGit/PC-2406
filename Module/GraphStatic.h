#pragma once

#include "afxwin.h"
#include "ProductionStats.h"

class CGraphStatic : public CStatic
{
public:
	CGraphStatic();
	virtual ~CGraphStatic();

	void SetProductionStats(ProductionStats* pStats);
	void SetSelectedDataType(ProductionStats::DataType dataType);
	void CheckRtn(int value);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
protected:
	afx_msg void OnPaint();
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()

private:
	ProductionStats* m_pStats;
	ProductionStats::DataType m_selectedDataType; // 当前选中的数据类型
    int m_hoveredButtonIndex; // 用于跟踪悬停的按钮索引
	UINT_PTR m_nTimerID; // 定时器ID
	bool m_updateInfoFlag;
	void RedrawConsumablesInfo();
	int testNum;
};
