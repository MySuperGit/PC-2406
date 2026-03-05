#include "stdafx.h"
#include "GraphStatic.h"


BEGIN_MESSAGE_MAP(CGraphStatic, CStatic)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE() // 添加鼠标移动消息处理
    ON_WM_DESTROY()
    ON_WM_TIMER()
END_MESSAGE_MAP()

CGraphStatic::CGraphStatic() : m_pStats(nullptr),
m_selectedDataType(ProductionStats::ProductionA),
m_hoveredButtonIndex(-1),
testNum(100)
{
}

CGraphStatic::~CGraphStatic()
{
}

void CGraphStatic::SetProductionStats(ProductionStats* pStats)
{
    m_pStats = pStats;
    Invalidate(); // 强制重绘
}

void CGraphStatic::SetSelectedDataType(ProductionStats::DataType dataType)
{
    m_selectedDataType = dataType;
    Invalidate(); // 强制重绘
    UpdateWindow(); // 立即更新窗口
    SetTimer(1, 1000, nullptr);
}

void CGraphStatic::OnPaint()
{
    CPaintDC dc(this); // 用于绘画的设备上下文

    CRect rect;
    GetClientRect(&rect);

    if (!m_pStats)
    {
        return;
    }
    if (m_selectedDataType == ProductionStats::ProductionA
        || m_selectedDataType == ProductionStats::ProductionB)
    {
        m_pStats->DrawHourlyGraph(&dc, this, m_selectedDataType, rect);
    }

    if (m_selectedDataType == ProductionStats::Consumables)
    {
        m_pStats->DisplayConsumablesInfo(&dc, this, rect);

        // 在重绘按钮时更改按钮颜色
        for (size_t i = 0; i < m_pStats->m_clearButtonRects.size(); ++i)
        {
            CRect buttonRect = m_pStats->m_clearButtonRects[i];
            COLORREF buttonColor;

            // 根据按钮状态设置颜色
            if (m_pStats->m_isClearButtonPressed && m_pStats->m_pressedButtonIndex == i)
            {
                buttonColor = RGB(255, 0, 0); // 红色，表示按下状态
            }
            else if (i == m_hoveredButtonIndex)
            {
                buttonColor = RGB(70, 210, 255); // 浅蓝色，表示悬停状态
            }
            else
            {
                buttonColor = RGB(35, 180, 250); // 默认颜色
            }

            dc.FillSolidRect(buttonRect, buttonColor);
            dc.DrawEdge(buttonRect, EDGE_RAISED, BF_RECT);
            dc.DrawText(_T("清零"), buttonRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }

        if (m_updateInfoFlag && m_selectedDataType == ProductionStats::Consumables)
        {
            // 创建字体
            CFont font;
            LOGFONT lf = { 0 };
            lf.lfHeight = 18; // 增大字体
            lf.lfWeight = FW_BOLD; // 加粗字体
            _tcscpy_s(lf.lfFaceName, _T("宋体"));
            font.CreateFontIndirect(&lf);
            // 保存当前字体
            CFont* pOldFont = dc.SelectObject(&font);

            // 设置文本颜色和背景透明
            dc.SetTextColor(RGB(0, 0, 0));
            dc.SetBkMode(TRANSPARENT); 
            rect = m_pStats->m_bondCycleRectA;
            dc.FillSolidRect(rect, RGB(240, 240, 240)); // 使用240, 240, 240背景色
            rect = m_pStats->m_uphRectA;
            dc.FillSolidRect(rect, RGB(240, 240, 240));
            rect = m_pStats->m_bondCycleRectB;
            dc.FillSolidRect(rect, RGB(240, 240, 240));
            rect = m_pStats->m_uphRectB;
            dc.FillSolidRect(rect, RGB(240, 240, 240));
            double uph_A = 0;
            double cycle = 0;
            cycle = _ttoi(m_pStats->m_productionCycleA);
            if (cycle != 0)
            {
                uph_A = 3600 / (cycle * 1.0);
            }
            else
            {
                uph_A = 0;
            }
            CString strUph_A;
            strUph_A.Format(_T("%d"), uph_A);

            double uph_B = 0;
            cycle = _ttoi(m_pStats->m_productionCycleB);
            if (cycle != 0)
            {
                uph_B = 3600 / (cycle * 1.0);               
            }
            else
            {
                uph_B = 0;
            }
            CString strUph_B;
            strUph_B.Format(_T("%d"), uph_B);
            // 测试代码 ----------------------------------------------------------------
            /*testNum++;
            CString str;
            str.Format(_T("%d"), testNum);
            m_pStats->m_productionCycleA = str;*/
            // ----------------------------------------------------------------------
            dc.DrawText(m_pStats->m_productionCycleA, &m_pStats->m_bondCycleRectA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            dc.DrawText(strUph_A, &m_pStats->m_uphRectA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            dc.DrawText(m_pStats->m_productionCycleB, &m_pStats->m_bondCycleRectB, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            dc.DrawText(strUph_B, &m_pStats->m_uphRectB, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

            // 恢复原字体
            dc.SelectObject(pOldFont);
        }

    }
}

void CGraphStatic::CheckRtn(int value)
{
    switch (value)
    {
    case 0:
        //g_UserMsgBox.ShowUserMsgBox("文件读取失败", OK_RED);
        break;
    case 998:
        //g_UserMsgBox.ShowUserMsgBox("文件读取失败", OK_RED);
        break;
    case 999:
        //g_UserMsgBox.ShowUserMsgBox("文件写入失败", OK_RED);
        //if (g_UserMsgBox.GetUserMsgFlag()) return; //弹出框了，不能再弹
        break;
    default:
        break;
    }
    return;
}

afx_msg void CGraphStatic::OnLButtonDown(UINT nFlags, CPoint point)
{
    // 当进入的是消耗品的选项卡的时候，才进行按钮的反馈操作
    if (m_selectedDataType == ProductionStats::Consumables)
    {
        int index; // 定义一个临时变量用于存储按钮索引
        if (m_pStats && m_pStats->IsPointInClearButtonRect(point, index))
        {
            m_pStats->m_isClearButtonPressed = true; // 标记按钮被按下
            m_pStats->m_pressedButtonIndex = index; // 记录按下的按钮索引
            InvalidateRect(&m_pStats->m_clearButtonRects[index]); // 只重绘按钮区域
            UpdateWindow(); // 立即更新窗口
        }
    }

    CStatic::OnLButtonDown(nFlags, point);
}

afx_msg void CGraphStatic::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_selectedDataType == ProductionStats::Consumables)
    {
        if (m_pStats && m_pStats->m_isClearButtonPressed)
        {
            bool buttonReleasedOnSameButton = false;
            for (size_t i = 0; i < m_pStats->m_clearButtonRects.size(); ++i)
            {
                if (m_pStats->m_clearButtonRects[i].PtInRect(point))
                {
                    if (m_pStats->m_pressedButtonIndex == i)
                    {
                        m_pStats->ClearConsumablesData(i); // 执行清零操作
                        buttonReleasedOnSameButton = true;
                    }
                    break;
                }
            }

            // 重置按钮按下状态
            m_pStats->m_isClearButtonPressed = false;

            // 重绘按钮区域，恢复默认颜色
            InvalidateRect(&m_pStats->m_clearButtonRects[m_pStats->m_pressedButtonIndex]);
            if (!buttonReleasedOnSameButton && m_hoveredButtonIndex != -1)
            {
                InvalidateRect(&m_pStats->m_clearButtonRects[m_hoveredButtonIndex]);
            }
            UpdateWindow(); // 立即更新窗口
        }
    }

    CStatic::OnLButtonUp(nFlags, point);
}

void CGraphStatic::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_selectedDataType == ProductionStats::Consumables)
    {
        int hoveredButtonIndex = -1;

        // 检查鼠标是否悬停在任何按钮上
        if (m_pStats)
        {
            for (size_t i = 0; i < m_pStats->m_clearButtonRects.size(); ++i)
            {
                if (m_pStats->m_clearButtonRects[i].PtInRect(point))
                {
                    hoveredButtonIndex = i;
                    break;
                }
            }
        }

        // 如果悬停状态改变，则重新绘制
        if (hoveredButtonIndex != m_hoveredButtonIndex)
        {
            int previousHoveredButtonIndex = m_hoveredButtonIndex;
            m_hoveredButtonIndex = hoveredButtonIndex;

            // 只重绘悬停状态改变的按钮
            if (previousHoveredButtonIndex != -1)
            {
                InvalidateRect(&m_pStats->m_clearButtonRects[previousHoveredButtonIndex]);
            }
            if (m_hoveredButtonIndex != -1)
            {
                InvalidateRect(&m_pStats->m_clearButtonRects[m_hoveredButtonIndex]);
            }

            UpdateWindow(); // 立即更新窗口
        }
    }

    CStatic::OnMouseMove(nFlags, point);
}


void CGraphStatic::OnDestroy()
{
    KillTimer(1);
    CStatic::OnDestroy();
}

void CGraphStatic::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == 1)
    {
        // 仅使特定区域无效
        InvalidateRect(&m_pStats->m_bondCycleRectA);
        InvalidateRect(&m_pStats->m_uphRectA);
        InvalidateRect(&m_pStats->m_bondCycleRectB);
        InvalidateRect(&m_pStats->m_uphRectB);
        m_updateInfoFlag = TRUE; // 将标志位置为1 ，以通知可以重绘此区域
    }
    CStatic::OnTimer(nIDEvent);
}

void CGraphStatic::RedrawConsumablesInfo()
{
    if (!m_pStats)
    {
        return;
    }

    // 获取当前设备上下文
    CClientDC dc(this);

    // 仅重绘周期和 UPH 相关区域
    m_pStats->DisplayConsumablesInfo(&dc, this, m_pStats->m_bondCycleRectA);
    m_pStats->DisplayConsumablesInfo(&dc, this, m_pStats->m_uphRectA);
    m_pStats->DisplayConsumablesInfo(&dc, this, m_pStats->m_bondCycleRectB);
    m_pStats->DisplayConsumablesInfo(&dc, this, m_pStats->m_uphRectB);

}

