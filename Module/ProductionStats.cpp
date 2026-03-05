// 根据小时绘制图形
// 若最近12小时没有数据，则将数据置为零
// 若没有数据的文件，则新建文件并且置零
// 除本小时的总产量存放在m_SumA/B中，使用固晶总数减去这个值，便是当前小时的产量
// 若同一小时有多个数据，会进行累加
// 图形不会实时更新，


#include "stdafx.h" // 预编译头
#include "ProductionStats.h" // 类的头文件
#include <ctime> // 时间库
#include <fstream> // 文件流库
#include <iostream> // 标准输入输出流库
#include <algorithm> // 算法库
#include <sstream> // 用于字符串流
#include <numeric> // 用于 std::accumulate
#include "allwork.h"
// 构造函数，初始化成员变量
ProductionStats::ProductionStats()
    :m_productionCycleA(_T("0")), // 初始化生产周期信息
    m_SumA(0),
    m_SumB(0),
    m_bFirstRun(true),
    m_hoveredButtonIndex(-1),
    m_isClearButtonPressed(false)
{
    //onFirstRun();
}
// 添加A的产量数据，每次进入时均刷新一次
void ProductionStats::addProductionA(int value)
{
    m_currentProductionA.productionNum = value - m_SumA; // 当前小时的A产量为当前累计值减去上一个小时的累计值
    m_currentProductionA.time = COleDateTime::GetCurrentTime();
}

// 添加B的产量数据
void ProductionStats::addProductionB(int value)
{
    m_currentProductionB.productionNum = value - m_SumB; // 当前小时的B产量为当前累计值减去上一个小时的累计值
    m_currentProductionB.time = COleDateTime::GetCurrentTime();
}

// 设置周期
void ProductionStats::setProductionCycle(const CString& cycle_A, const CString& cycle_B)
{
    m_productionCycleA = cycle_A;
    m_productionCycleB = cycle_B;
}

// 获取周期的信息
CString ProductionStats::getProductionCycle() const
{
    return m_productionCycleA;
}

void ProductionStats::resetHourlyProduction() {
}


// 从CSV文件中读取数据, 保存到drawInfo并返回
std::unordered_map<int, std::vector<ProductionStats::Data>> ProductionStats::loadDataFromCSV(const std::string& filename)
{
    std::unordered_map<int, std::vector<Data>> drawInfo;
    std::ifstream file(filename);
    if (file.is_open())
    {
        std::string line;
        std::getline(file, line); // 跳过头部
        while (std::getline(file, line)) {
            std::istringstream ss(line);
            std::string keyStr, idxStr, dataTypeStr, productionNumStr, timeStr;
            if (std::getline(ss, keyStr, ',') &&
                std::getline(ss, idxStr, ',') &&
                std::getline(ss, dataTypeStr, ',') &&
                std::getline(ss, productionNumStr, ',') &&
                std::getline(ss, timeStr, ',')) {
                int key = std::stoi(keyStr);
                ProductionStats::Data data;
                data.idx = std::stoi(idxStr);
                data.dataType = static_cast<DataType>(std::stoi(dataTypeStr));
                data.productionNum = std::stoi(productionNumStr);
                data.time = stringToTime(timeStr);
                drawInfo[key].push_back(data);

                if (m_bFirstRun)
                {
                    if (key == 1)
                    {
                        m_SumA += std::stoi(productionNumStr);
                    }
                    if (key == 2)
                    {
                        m_SumB += std::stoi(productionNumStr);
                    }
                }
            }
        }
        m_bFirstRun = false;
        file.close();
    }
    else {
        // 检查文件是否存在
        std::ifstream fileCheck(filename);
        if (!fileCheck.good())
        {
            // 如果文件不存在，创建文件并写入默认数据
            std::ofstream file(filename);
            if (file.is_open())
            {
                // 写入文件头部
                file << "key,idx,dataType,productionNum,time\n";
                file.close();
            }
        }
        else
        {
            std::cerr << "Unable to open file for writing\n";
        }

    }

    // 如果drawInfo为空，添加默认数据
    if (drawInfo.empty())
    {
        ProductionStats::Data data;
        COleDateTime currentTime = COleDateTime::GetCurrentTime();
        // 初始化 ProductionA 的数据
        data.idx = 0;
        data.dataType = ProductionA;
        data.productionNum = 0;
        data.time = currentTime;
        drawInfo[1].push_back(data);

        // 初始化 ProductionB 的数据
        data.idx = 500;
        data.dataType = ProductionB;
        data.productionNum = 0;
        data.time = currentTime;
        drawInfo[2].push_back(data);
    }
    else
    {
        COleDateTime currentTime = COleDateTime::GetCurrentTime();

        // 检查并初始化 ProductionA 的数据
        if (drawInfo.find(1) == drawInfo.end() || drawInfo[1].empty())
        {
            ProductionStats::Data data;
            data.idx = 0;
            data.dataType = ProductionA;
            data.productionNum = 0;
            data.time = currentTime;
            drawInfo[1].push_back(data);
        }

        // 检查并初始化 ProductionB 的数据
        if (drawInfo.find(2) == drawInfo.end() || drawInfo[2].empty())
        {
            ProductionStats::Data data;
            data.idx = 500;
            data.dataType = ProductionB;
            data.productionNum = 0;
            data.time = currentTime;
            drawInfo[2].push_back(data);
        }
    }
    return drawInfo;
}

// 提取最近12小时的产量以及时间
std::vector<std::pair<COleDateTime, int> > ProductionStats::getRecent12HoursProduction(DataType type, const std::unordered_map<int, std::vector<Data> >& drawInfo)
{
    std::map<COleDateTime, int> hourlyProduction;
    COleDateTime currentTime = COleDateTime::GetCurrentTime();

    // 初始化最近12小时的时间段，值为0
    for (int i = 0; i < 12; ++i)
    {
        COleDateTime hour = currentTime - COleDateTimeSpan(0, i, 0, 0); // 从当前时间往回推
        hour = COleDateTime(hour.GetYear(), hour.GetMonth(), hour.GetDay(), hour.GetHour(), 0, 0); // 只保留整点小时
        hourlyProduction[hour] = 0;
    }

    // 遍历 drawInfo 提取数据
    std::unordered_map<int, std::vector<Data> >::const_iterator it;
    for (it = drawInfo.begin(); it != drawInfo.end(); ++it)
    {
        const std::vector<Data>& dataList = it->second;
        std::vector<Data>::const_iterator dataIt;
        for (dataIt = dataList.begin(); dataIt != dataList.end(); ++dataIt)
        {
            if (dataIt->dataType == type)
            {
                COleDateTime dataTime = dataIt->time;
                // 将当前时间和数据时间的分钟和秒部分归零
                COleDateTime adjustedCurrentTime(currentTime.GetYear(), currentTime.GetMonth(), currentTime.GetDay(), currentTime.GetHour(), 0, 0);
                COleDateTime adjustedDataTime(dataTime.GetYear(), dataTime.GetMonth(), dataTime.GetDay(), dataTime.GetHour(), 0, 0);
    
                // 计算调整后的时间跨度
                COleDateTimeSpan span = adjustedCurrentTime - adjustedDataTime;                
                // 检查时间差是否在最近12小时内（包括跨天情况）
                if (span.GetTotalHours() < 12)
                {
                    // 找到该时间段的小时整点
                    COleDateTime hour = COleDateTime(dataTime.GetYear(), dataTime.GetMonth(), dataTime.GetDay(), dataTime.GetHour(), 0, 0);
                    hourlyProduction[hour] += dataIt->productionNum; // 累加该小时的产量
                }
            }
        }
    }

    // 将 map 转换为 vector
    std::vector<std::pair<COleDateTime, int> > recent12HoursProduction;
    recent12HoursProduction.reserve(12); // 预留空间以提高性能

    std::map<COleDateTime, int>::iterator hourlyIt;
    for (hourlyIt = hourlyProduction.begin(); hourlyIt != hourlyProduction.end(); ++hourlyIt)
    {
        recent12HoursProduction.push_back(std::make_pair(hourlyIt->first, hourlyIt->second));
    }

    // 确保返回的数据只有12组
    if (recent12HoursProduction.size() > 12)
    {
        recent12HoursProduction.resize(12);
    }

    return recent12HoursProduction;
}

// 将字符串的时间转为COleDateTime
COleDateTime ProductionStats::stringToTime(const std::string& timeStr)
{
    COleDateTime time;
    int year, month, day, hour, minute, second;
    sscanf(timeStr.c_str(), "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
    time.SetDateTime(year, month, day, hour, minute, second);
    return time;
}

// 保存数据到文件
void ProductionStats::saveProductionInfoToFile(const std::string& filename)
{
    std::ofstream outFile(filename.c_str());
    if (outFile.is_open())
    {
        // 写入头部
        outFile << "Key,Index,DataType,ProductionNum,Time\n";

        // 遍历 m_productionInfo 并写入文件
        std::unordered_map<int, std::vector<Data> >::const_iterator it;
        for (it = m_productionInfo.begin(); it != m_productionInfo.end(); ++it)
        {
            int key = it->first;
            const std::vector<Data>& dataList = it->second;
            std::vector<Data>::const_iterator dataIt;
            for (dataIt = dataList.begin(); dataIt != dataList.end(); ++dataIt)
            {
                const Data& data = *dataIt;
                CString timeStr = data.time.Format(_T("%Y-%m-%d %H:%M:%S"));
                outFile << key << ","
                    << data.idx << ","
                    << static_cast<int>(data.dataType) << ","
                    << data.productionNum << ","
                    << CT2A(timeStr.GetString()) << "\n";
            }
        }
        outFile.close();
    }
    else
    {
        std::cerr << "Unable to open file for writing\n";
    }
}

void ProductionStats::updateProductionInfoByTime(int key, int value)
{
    //// 规范时间，仅精确到小时
    //COleDateTime normalizedTime(time.GetYear(), time.GetMonth(), time.GetDay(), time.GetHour(), 0, 0);

    //// 检查是否存在该 key 的数据
    //if (m_productionInfo.find(key) != m_productionInfo.end())
    //{
    //    std::vector<Data>& dataList = m_productionInfo[key];
    //    for (std::vector<Data>::iterator it = dataList.begin(); it != dataList.end(); ++it)
    //    {
    //        if (it->time.GetYear() == normalizedTime.GetYear() &&
    //            it->time.GetMonth() == normalizedTime.GetMonth() &&
    //            it->time.GetDay() == normalizedTime.GetDay() &&
    //            it->time.GetHour() == normalizedTime.GetHour() &&
    //            it->dataType == ProductionA)
    //        {
    //            // 合并数据
    //            it->productionANum += newValue;
    //            return;
    //        }
    //    }

    //    // 如果没有找到匹配的时间，则添加新数据
    //    Data newData;
    //    newData.idx = dataList.size();
    //    newData.dataType = ProductionA;
    //    newData.productionANum = newValue;
    //    newData.time = normalizedTime;
    //    dataList.push_back(newData);
    //}
    //else
    //{
    //    // 如果没有该 key，则创建新的数据项
    //    Data newData;
    //    newData.idx = 0;
    //    newData.dataType = ProductionA;
    //    newData.productionANum = newValue;
    //    newData.time = normalizedTime;
    //    m_productionInfo[key].push_back(newData);
    //}
}

ProductionStats::Data ProductionStats::findLatestProductionInfoForKey(int key)
{
    Data latestData;
    bool found = false;

    // 检查是否存在该 key 的数据
    if (m_productionInfo.find(key) != m_productionInfo.end())
    {
        std::vector<Data>& dataList = m_productionInfo[key];
        for (std::vector<Data>::iterator dataIt = dataList.begin(); dataIt != dataList.end(); ++dataIt)
        {
            // 报错
            if (!found || dataIt->time > latestData.time)
            {
                latestData = *dataIt;
                found = true;
            }
        }
    }

    if (!found)
    {
        // 如果没有找到任何数据，返回一个默认构造的 Data 对象，可以根据需要初始化
        COleDateTime currentTime = COleDateTime::GetCurrentTime();     
        if (key == 1)
        {
            latestData.idx = 0, latestData.dataType = ProductionA, latestData.productionNum = 0, latestData.time = currentTime;
        }
        
        if (key == 2)
        {
            latestData.idx = 500, latestData.dataType = ProductionB, latestData.productionNum = 0, latestData.time = currentTime;
        }
        std::cerr << "No production data found for the specified key\n";
    }

    return latestData;
}

// 保存当前小时的数据
void ProductionStats::saveCurrentHourData()
{
    // 获取当前时间并规范到小时
    COleDateTime currentTime = COleDateTime::GetCurrentTime();
    COleDateTime normalizedCurrentTime(currentTime.GetYear(), currentTime.GetMonth(), currentTime.GetDay(), currentTime.GetHour(), currentTime.GetMinute(), 0);

    // 检查当前时间与最新数据的时间是否在同一小时内
    if (normalizedCurrentTime != COleDateTime(m_latestProductionA.time.GetYear(), m_latestProductionA.time.GetMonth(),
        m_latestProductionA.time.GetDay(), m_latestProductionA.time.GetHour(), m_latestProductionA.time.GetMinute(), 0))
    {
        // 如果不在同一小时内，则将 m_currentProductionA 添加到 m_productionInfo 中
        m_currentProductionA.idx = m_latestProductionA.idx + 1;
        m_currentProductionA.time = currentTime;
        m_productionInfo[1].push_back(m_currentProductionA);
        m_SumA += m_currentProductionA.productionNum;
        m_currentProductionB.idx = m_latestProductionB.idx + 1;
        m_currentProductionB.time = currentTime;
        m_productionInfo[2].push_back(m_currentProductionB);
        m_SumB += m_currentProductionB.productionNum;

        // 保存数据到文件
        saveProductionInfoToFile("prdata\\data.csv");

        // 将 m_latestProductionA 转为 m_currentProductionA
        m_latestProductionA = m_currentProductionA;
        m_latestProductionB = m_currentProductionB;

    }
}

void ProductionStats::onFirstRun()
{
    m_productionInfo = loadDataFromCSV("prdata\\data.csv"); // 加载所有的信息
    // 提取出最近12小时的时间和产量
    //recent12HoursProduction = getRecent12HoursProduction(ProductionA, m_productionInfo); 


    // 报错点2
    m_latestProductionA = findLatestProductionInfoForKey(1); // 找到最近时间的数据
    m_latestProductionB = findLatestProductionInfoForKey(2); // 找到最近时间的数据

    m_currentProductionA.productionNum = 0;
    m_currentProductionA.dataType = ProductionA;
    m_currentProductionA.time = COleDateTime::GetCurrentTime();

    m_currentProductionB.productionNum = 0;
    m_currentProductionB.dataType = ProductionB;
    m_currentProductionB.time = COleDateTime::GetCurrentTime();

    //saveProductionInfoToFile("prdata\\data.csv");  // 保存文件
}
//void ProductionStats::DrawHourlyGraph(CDC* pDC, CWnd* pWnd, DataType type, const CRect& rect)
//{
//    if (!pWnd || !pDC) return;
//
//    std::vector<std::pair<COleDateTime, int> > recent12HoursProduction;
//
//    m_productionInfo = loadDataFromCSV("prdata\\data.csv"); // 加载所有的信息
//    recent12HoursProduction = getRecent12HoursProduction(type, m_productionInfo);
//    COleDateTime currentTime = COleDateTime::GetCurrentTime();
//
//    size_t dataSize = recent12HoursProduction.size();
//
//    CFont font;
//    LOGFONT lf = { 0 };
//    lf.lfHeight = 16;
//    lf.lfWeight = FW_NORMAL;
//    _tcscpy_s(lf.lfFaceName, _T("宋体"));
//    font.CreateFontIndirect(&lf);
//
//    // 创建内存DC和位图，确保绘图在内存中进行，避免闪烁
//    CDC memDC;
//    CBitmap bitmap;
//    memDC.CreateCompatibleDC(pDC);
//    bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
//    CBitmap* pOldBitmap = memDC.SelectObject(&bitmap);
//
//    CFont* pOldFont = memDC.SelectObject(&font); // 字体
//    memDC.SetBkMode(TRANSPARENT); // 字背景透明
//    memDC.FillSolidRect(&rect, RGB(240, 240, 240)); // 灰
//
//    const std::vector<std::pair<COleDateTime, int> >& data = recent12HoursProduction;
//
//    if (data.empty())
//    {
//        memDC.SelectObject(pOldBitmap);
//        return;
//    }
//
//    // 设置固定的最大值和刻度间隔
//    int tickInterval = 10000, max_value = 50000; // 10K ~ 50K
//    // 设置顶部和底部边距
//    int topMargin = 30, bottomMargin = 30;
//    // rect.top + topMargin  从矩形的顶部，到其下方300个像素点处
//    // 绘制完一条直线之后，会停留在笔刷最后在的地方，类似于一笔画
//    // 绘制坐标轴
//    memDC.MoveTo(rect.left + 35, rect.top + topMargin);
//    memDC.LineTo(rect.left + 35, rect.bottom - bottomMargin); // 纵坐标
//    memDC.LineTo(rect.right - 50, rect.bottom - bottomMargin); // 横坐标
//
//    // 绘制纵坐标箭头
//    memDC.MoveTo(rect.left + 30, rect.top + topMargin + 10);
//    memDC.LineTo(rect.left + 35, rect.top + topMargin);
//    memDC.LineTo(rect.left + 40, rect.top + topMargin + 10);
//
//    // 绘制横坐标箭头
//    memDC.MoveTo(rect.right - 55, rect.bottom - bottomMargin - 5);
//    memDC.LineTo(rect.right - 50, rect.bottom - bottomMargin);
//    memDC.LineTo(rect.right - 55, rect.bottom - bottomMargin + 5);
//
//    // 绘制纵坐标刻度和标签
//    int yAxisHeight = rect.Height() - topMargin - bottomMargin - 30;
//    for (int tickValue = 0; tickValue <= max_value; tickValue += tickInterval)
//    {
//        int y = rect.bottom - bottomMargin - (tickValue * yAxisHeight) / max_value;
//        memDC.MoveTo(rect.left + 35, y);
//        memDC.LineTo(rect.left + 40, y);
//
//        CString label;
//        label.Format(_T("%dK"), tickValue / 1000); // 将刻度显示为/k
//        memDC.TextOut(rect.left + 8, y - 10, label);
//    }
//
//    // 添加“产量/个”标签
//    int labelY = rect.bottom - bottomMargin - (50000 * yAxisHeight) / max_value - 20; // 在50K的上方10像素处
//    memDC.TextOut(rect.left + 5, labelY - 28, _T("产量/pcs"));
//
//    // 添加横坐标和纵坐标标签
//    memDC.TextOut(rect.right - 60, rect.bottom - bottomMargin + 5, _T("时间/h"));
//
//    // 计算条形图的起始位置和每个条形图之间的间隔，确保左右的空白对称
//    int availableWidth = rect.Width() - 100; // 预留两侧各50像素的空白
//    int barWidth = availableWidth / dataSize;
//    int startX = rect.left + 55; // 左侧留出一点空白
//
//    CBrush brush(RGB(35, 180, 250)); // 蓝色柱
//    CBrush* pOldBrush = memDC.SelectObject(&brush);
//
//
//    // 绘制条形图
//    for (size_t i = 0; i < dataSize; ++i)
//    {
//        int barHeight = ((data[i].second) * yAxisHeight) / max_value;
//        CRect barRect(startX + i * barWidth, rect.bottom - bottomMargin - barHeight, startX + (i + 1) * barWidth - 10, rect.bottom - bottomMargin);
//        memDC.Rectangle(barRect);
//
//        // 清除矩形的底边
//        memDC.FillSolidRect(barRect.left, barRect.bottom - 1, barRect.Width(), 1, RGB(255, 255, 255));
//
//        CString timeStr = data[i].first.Format(_T("%H"));
//        // 绘制横坐标的数字
//        memDC.TextOut(barRect.left + barWidth / 2 - 15, rect.bottom - bottomMargin + 3, timeStr);
//    }
//    memDC.SelectObject(pOldBrush);// 恢复画刷
//
//
//    // 绘制30K的虚线
//    int line30KY = rect.bottom - bottomMargin - (30000 * yAxisHeight) / max_value;
//    CPen dashedPen(PS_DASH, 2, RGB(255, 0, 0)); // 红色虚线，加粗
//    CPen* pOldPen = memDC.SelectObject(&dashedPen);
//    memDC.MoveTo(rect.left + 50, line30KY);
//    for (int x = rect.left + 50; x < rect.right - 20; x += 10)
//    {
//        memDC.LineTo(x, line30KY);
//        x += 10;
//        memDC.MoveTo(x, line30KY);
//    }
//    memDC.SelectObject(pOldPen);
//    dashedPen.DeleteObject();
//
//    // 在虚线上添加30K说明
//    memDC.TextOut((rect.left + rect.right) / 2 + 260, line30KY - 15, _T("30K"));
//
//    // 显示生产周期信息
//    memDC.TextOut((rect.left + rect.right) / 2 + 120, rect.top + 15, _T("生产周期: ") + m_productionCycle); // 放在顶部的空白区域
//
//    // 显示当前日期信息
//    CString currentDateStr = currentTime.Format(_T("%Y-%m-%d"));
//    memDC.TextOut((rect.left + rect.right) / 2 - 70, rect.top + 15, _T("当前日期: ") + currentDateStr); // 放在顶部的空白区域
//
//
//    // 将内存DC的内容复制到屏幕DC
//    pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memDC, rect.left, rect.top, SRCCOPY);
//
//    // 释放资源
//    memDC.SelectObject(pOldBitmap);
//    memDC.SelectObject(pOldFont);
//    memDC.SelectObject(pOldBitmap);
//}
void ProductionStats::DrawHourlyGraph(CDC* pDC, CWnd* pWnd, DataType type, const CRect& rect)
{
    if (!pWnd || !pDC) return;

    std::vector<std::pair<COleDateTime, int> > recent12HoursProduction;

    m_productionInfo = loadDataFromCSV("prdata\\data.csv"); // 加载所有的信息
    recent12HoursProduction = getRecent12HoursProduction(type, m_productionInfo);
    COleDateTime currentTime = COleDateTime::GetCurrentTime();

    size_t dataSize = recent12HoursProduction.size();

    CFont font;
    LOGFONT lf = { 0 };
    lf.lfHeight = 16;
    lf.lfWeight = FW_NORMAL;
    _tcscpy_s(lf.lfFaceName, _T("宋体"));
    font.CreateFontIndirect(&lf);

    // 创建内存DC和位图，确保绘图在内存中进行，避免闪烁
    CDC memDC;
    CBitmap bitmap;
    memDC.CreateCompatibleDC(pDC);
    bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
    CBitmap* pOldBitmap = memDC.SelectObject(&bitmap);

    CFont* pOldFont = memDC.SelectObject(&font); // 字体
    memDC.SetBkMode(TRANSPARENT); // 字背景透明
    memDC.FillSolidRect(&rect, RGB(240, 240, 240)); // 灰

    const std::vector<std::pair<COleDateTime, int> >& data = recent12HoursProduction;

    if (data.empty())
    {
        memDC.SelectObject(pOldBitmap);
        return;
    }

    // 设置固定的最大值和刻度间隔
    int tickInterval = 10000, max_value = 50000; // 10K ~ 50K
    // 设置顶部和底部边距
    int topMargin = 30, bottomMargin = 30;
    // rect.top + topMargin  从矩形的顶部，到其下方300个像素点处
    // 绘制完一条直线之后，会停留在笔刷最后在的地方，类似于一笔画
    // 绘制坐标轴
    memDC.MoveTo(rect.left + 35, rect.top + topMargin);
    memDC.LineTo(rect.left + 35, rect.bottom - bottomMargin); // 纵坐标
    memDC.LineTo(rect.right - 50, rect.bottom - bottomMargin); // 横坐标

    // 绘制纵坐标箭头
    memDC.MoveTo(rect.left + 30, rect.top + topMargin + 10);
    memDC.LineTo(rect.left + 35, rect.top + topMargin);
    memDC.LineTo(rect.left + 40, rect.top + topMargin + 10);

    // 绘制横坐标箭头
    memDC.MoveTo(rect.right - 55, rect.bottom - bottomMargin - 5);
    memDC.LineTo(rect.right - 50, rect.bottom - bottomMargin);
    memDC.LineTo(rect.right - 55, rect.bottom - bottomMargin + 5);

    // 绘制纵坐标刻度和标签
    int yAxisHeight = rect.Height() - topMargin - bottomMargin - 30;
    for (int tickValue = 0; tickValue <= max_value; tickValue += tickInterval)
    {
        int y = rect.bottom - bottomMargin - (tickValue * yAxisHeight) / max_value;
        memDC.MoveTo(rect.left + 35, y);
        memDC.LineTo(rect.left + 40, y);

        CString label;
        label.Format(_T("%dK"), tickValue / 1000); // 将刻度显示为/k
        memDC.TextOut(rect.left + 8, y - 10, label);
    }

    // 添加“产量/个”标签
    int labelY = rect.bottom - bottomMargin - (50000 * yAxisHeight) / max_value - 20; // 在50K的上方10像素处
    memDC.TextOut(rect.left + 5, labelY - 28, _T("产量/pcs"));

    // 添加横坐标和纵坐标标签
    memDC.TextOut(rect.right - 60, rect.bottom - bottomMargin + 5, _T("时间/h"));

    // 计算条形图的起始位置和每个条形图之间的间隔，确保左右的空白对称
    int availableWidth = rect.Width() - 100; // 预留两侧各50像素的空白
    int barWidth = availableWidth / dataSize;
    int startX = rect.left + 55; // 左侧留出一点空白

    CBrush brush(RGB(35, 180, 250)); // 蓝色柱
    CBrush* pOldBrush = memDC.SelectObject(&brush);

    // 绘制条形图
    for (size_t i = 0; i < dataSize; ++i)
    {
        int barHeight = ((data[i].second) * yAxisHeight) / max_value;
        CRect barRect(startX + i * barWidth, rect.bottom - bottomMargin - barHeight, startX + (i + 1) * barWidth - 10, rect.bottom - bottomMargin);
        memDC.Rectangle(barRect);

        // 清除矩形的底边
        memDC.FillSolidRect(barRect.left, barRect.bottom - 1, barRect.Width(), 1, RGB(255, 255, 255));

        CString timeStr = data[i].first.Format(_T("%H"));
        // 绘制横坐标的数字
        memDC.TextOut(barRect.left + barWidth / 2 - 15, rect.bottom - bottomMargin + 3, timeStr);
    }
    memDC.SelectObject(pOldBrush);// 恢复画刷

    // 绘制30K的虚线
    int line30KY = rect.bottom - bottomMargin - (30000 * yAxisHeight) / max_value;
    CPen dashedPen(PS_DASH, 2, RGB(255, 0, 0)); // 红色虚线，加粗
    CPen* pOldPen = memDC.SelectObject(&dashedPen);
    memDC.MoveTo(rect.left + 50, line30KY);
    for (int x = rect.left + 50; x < rect.right - 20; x += 10)
    {
        memDC.LineTo(x, line30KY);
        x += 10;
        memDC.MoveTo(x, line30KY);
    }
    memDC.SelectObject(pOldPen);
    dashedPen.DeleteObject();

    // 在虚线上添加30K说明
    memDC.TextOut((rect.left + rect.right) / 2 + 260, line30KY - 15, _T("30K"));

    // 显示生产周期信息
    CString cycle;
    if (type == ProductionA)
    {
        cycle = m_productionCycleA;
    }

    else if (type == ProductionB)
    {
        cycle = m_productionCycleB;
    }
    memDC.TextOut((rect.left + rect.right) / 2 + 120, rect.top + 15, _T("生产周期: ") + cycle); // 放在顶部的空白区域

    // 注释掉显示当前日期信息
    // CString currentDateStr = currentTime.Format(_T("%Y-%m-%d"));
    // memDC.TextOut((rect.left + rect.right) / 2 - 70, rect.top + 15, _T("当前日期: ") + currentDateStr); // 放在顶部的空白区域

    // 计算最近12小时的总产量
    int totalProduction = 0;
    for (std::vector<std::pair<COleDateTime, int> >::const_iterator it = recent12HoursProduction.begin(); it != recent12HoursProduction.end(); ++it)
    {
        totalProduction += it->second;
    }
    CString totalProductionStr;
    totalProductionStr.Format(_T("最近12小时总产量: %d"), totalProduction);
    memDC.TextOut((rect.left + rect.right) / 2 - 90, rect.top + 15, totalProductionStr); // 显示总产量信息

    // 将内存DC的内容复制到屏幕DC
    pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memDC, rect.left, rect.top, SRCCOPY);

    // 释放资源
    memDC.SelectObject(pOldBitmap);
    memDC.SelectObject(pOldFont);
    memDC.SelectObject(pOldBitmap);
}


void ProductionStats::DisplayConsumablesInfo(CDC* pDC, CWnd* pWnd, const CRect& rect)
{
    if (!pWnd || !pDC) return;

    // 清除原有绘图
    pDC->FillSolidRect(&rect, RGB(240, 240, 240));

    // 创建字体
    CFont font;
    LOGFONT lf = { 0 };
    lf.lfHeight = 18; // 增大字体
    lf.lfWeight = FW_BOLD; // 加粗字体
    _tcscpy_s(lf.lfFaceName, _T("宋体"));
    font.CreateFontIndirect(&lf);

    // 创建加大加粗的字体用于标签
    CFont labelFont;
    LOGFONT lfLabel = { 0 };
    lfLabel.lfHeight = 24; // 增大字体
    lfLabel.lfWeight = FW_HEAVY; // 更加粗字体
    _tcscpy_s(lfLabel.lfFaceName, _T("宋体"));
    labelFont.CreateFontIndirect(&lfLabel);

    // 保存旧字体并选择新字体
    CFont* pOldFont = pDC->SelectObject(&font);

    // 设置文本颜色和背景透明
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);

    // 定义MTBA和MTNF的数据
    CString labelMTBA = _T("MTBA");
    CString dataMTBA = _T("00 : 00 : 00");
    CString labelMTBF = _T("MTBF");
    CString dataMTBF = _T("00 : 00 : 00");

    // 绘制MTBA和MTBF
    int labelWidth = 100;
    int dataWidth = 100;
    int buttonWidth = 50;
    int buttonHeight = 30;
    int height = 40;
    int spacing = 5;
    int xOffset = rect.left + 50;
    int yOffsetTop = rect.top + 10; // MTBA和MTBF放在顶部
    int adjust = -10;

    // 绘制MTBA
    CRect labelRectMTBA(xOffset - adjust, yOffsetTop, xOffset + labelWidth - adjust - 50, yOffsetTop + height);
    CRect dataRectMTBA(xOffset + labelWidth + spacing - adjust - 30, yOffsetTop, xOffset + labelWidth + spacing + dataWidth - adjust - 10, yOffsetTop + height);
    CRect buttonRectMTBA(dataRectMTBA.right + spacing, yOffsetTop + (height - buttonHeight) / 2, dataRectMTBA.right + spacing + buttonWidth, yOffsetTop + (height + buttonHeight) / 2);

    pDC->DrawText(labelMTBA, &labelRectMTBA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    pDC->DrawText(dataMTBA, &dataRectMTBA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    pDC->FillSolidRect(buttonRectMTBA, RGB(35, 180, 250));
    pDC->DrawEdge(buttonRectMTBA, EDGE_RAISED, BF_RECT);
    pDC->DrawText(_T("清零"), buttonRectMTBA, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // 绘制MTBF (调整xOffset的位置使其位于MTBA右侧)
    int xOffsetMTBF = buttonRectMTBA.right + 10 * spacing + 5;
    CRect labelRectMTBF(xOffsetMTBF - adjust, yOffsetTop, xOffsetMTBF + labelWidth - adjust - 50, yOffsetTop + height);
    CRect dataRectMTBF(xOffsetMTBF + labelWidth + spacing - adjust - 30, yOffsetTop, xOffsetMTBF + labelWidth + spacing + dataWidth - adjust - 10, yOffsetTop + height);
    CRect buttonRectMTBF(dataRectMTBF.right + spacing, yOffsetTop + (height - buttonHeight) / 2, dataRectMTBF.right + spacing + buttonWidth, yOffsetTop + (height + buttonHeight) / 2);

    pDC->DrawText(labelMTBF, &labelRectMTBF, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    pDC->DrawText(dataMTBF, &dataRectMTBF, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    pDC->FillSolidRect(buttonRectMTBF, RGB(35, 180, 250));
    pDC->DrawEdge(buttonRectMTBF, EDGE_RAISED, BF_RECT);
    pDC->DrawText(_T("清零"), buttonRectMTBF, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // 用于存储每个清零按钮的区域
    std::vector<CRect> clearButtonRects;
    clearButtonRects.push_back(buttonRectMTBA);
    clearButtonRects.push_back(buttonRectMTBF);

    double uph_A = 0;
    double cycle = 0;
    cycle = _ttoi(m_productionCycleA);
    if (cycle != 0)
    {
        uph_A = 3600 / (cycle * 1.0);
    }
    else
    {
        uph_A = 0;
    }

    double uph_B = 0;
    cycle = _ttoi(m_productionCycleB);
    if (cycle != 0)
    {
        uph_B = 3600 / (cycle * 1.0);
    }
    else
    {
        uph_B = 0;
    }

    // 定义标签和对应的数据（产品A）
    std::vector<std::pair<CString, int>> consumablesInfoA;
    consumablesInfoA.push_back(std::make_pair(_T("固晶周期"), g_AutoDbDb_A.m_iBdCycle));
    consumablesInfoA.push_back(std::make_pair(_T("UPH (K)"), uph_A));
    consumablesInfoA.push_back(std::make_pair(_T("吸嘴次数"), g_MachDat.GetPara(MACH_CURR_NZ_NUM)));
    consumablesInfoA.push_back(std::make_pair(_T("顶针次数"), g_MachDat.GetPara(MACH_CURR_EJP_NUM)));
    consumablesInfoA.push_back(std::make_pair(_T("吸嘴使用上限"), g_MachDat.GetPageXPara(MACH_NZ_NUM_MAX, 0)));
    consumablesInfoA.push_back(std::make_pair(_T("顶针使用上限"), g_MachDat.GetPageXPara(MACH_EJP_NUM_MAX, 0)));

    // 定义标签和对应的数据（产品B）
    std::vector<std::pair<CString, int>> consumablesInfoB;
    consumablesInfoB.push_back(std::make_pair(_T("固晶周期"), g_AutoDbDb_B.m_iBdCycle));
    consumablesInfoB.push_back(std::make_pair(_T("UPH (K)"), uph_B));
    consumablesInfoB.push_back(std::make_pair(_T("吸嘴次数"), g_MachDat.GetPageXPara(MACH_CURR_NZ_NUM, 1)));
    consumablesInfoB.push_back(std::make_pair(_T("顶针次数"), g_MachDat.GetPageXPara(MACH_CURR_EJP_NUM, 1)));
    consumablesInfoB.push_back(std::make_pair(_T("吸嘴使用上限"), g_MachDat.GetPageXPara(MACH_NZ_NUM_MAX, 1)));
    consumablesInfoB.push_back(std::make_pair(_T("顶针使用上限"), g_MachDat.GetPageXPara(MACH_EJP_NUM_MAX, 1)));

    // 格式化显示文本并绘制
    labelWidth = 100;
    int extendedLabelWidth = 150; // 扩展文本框宽度
    dataWidth = 100; // 默认数据宽度

    buttonWidth = 50;
    buttonHeight = 30;
    height = 40;
    spacing = 5; // 间距
    int interSpacing = 20; // 框之间的上下间距
    xOffset = rect.left + 50;
    int xOffsetShifted = xOffset + 50; // 右移50个像素
    int yOffsetA = rect.top + 80;
    int yOffsetB = yOffsetA + consumablesInfoA.size() / 2 * (height + interSpacing) + 40; // 产品B在产品A下方

    // 定义一个临界宽度
    int thresholdWidth = 100;

    // 绘制产品A区域标签和边框
    CRect productARect(xOffset - 10, yOffsetA - 20, xOffset + 2 * (extendedLabelWidth + dataWidth + buttonWidth + spacing * 2), yOffsetA + (consumablesInfoA.size() / 2 + consumablesInfoA.size() % 2) * (height + interSpacing) + 10);
    CRect labelARect(xOffset - 50, yOffsetA - 30, xOffset + 70, yOffsetA - 10); // 增加宽度确保显示A

    // 绘制产品A标签背景
    pDC->FillSolidRect(labelARect, RGB(200, 200, 255)); // 淡蓝色背景

    // 绘制产品A标签
    CString labelA = _T("固晶台 A");
    pDC->SelectObject(&labelFont); // 使用更大的字体
    pDC->SetTextColor(RGB(0, 0, 255)); // 设置字体颜色为蓝色
    pDC->DrawText(labelA, &labelARect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    pDC->SelectObject(&font); // 恢复到原字体
    pDC->SetTextColor(RGB(0, 0, 0)); // 恢复文本颜色为黑色

    // 绘制产品A数据和清零按钮，每两个一行
    for (size_t i = 0; i < consumablesInfoA.size(); ++i)
    {
        CString labelTextA = consumablesInfoA[i].first;
        int dataValueA = consumablesInfoA[i].second;
        CString dataTextA;
        dataTextA.Format(_T(" %d"), dataValueA);  // 在数字前加上一个空格

        // 测量标签文本的宽度
        CSize labelTextSize = pDC->GetTextExtent(labelTextA);
        int currentLabelWidth = (labelTextSize.cx > thresholdWidth) ? extendedLabelWidth : labelWidth;

        int row = i / 2;
        int col = i % 2;

        // 判断是否为顶针使用上限行，并添加左移调整
        int xOffsetAdjustment = (i == 4 || i == 5) ? -48 : 0; // 左移两个字符宽度

        int xOffsetCol = (i == 1 || i == 3) ? xOffsetShifted + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment
            : xOffset + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment;
        CRect labelRectA(xOffsetCol, yOffsetA + row * (height + interSpacing), xOffsetCol + currentLabelWidth, yOffsetA + (row + 1) * height + row * interSpacing);
        CRect dataRectA(xOffsetCol + currentLabelWidth + spacing, yOffsetA + row * (height + interSpacing), xOffsetCol + currentLabelWidth + spacing + dataWidth, yOffsetA + (row + 1) * height + row * interSpacing);

        // 绘制产品A标签文本
        pDC->DrawText(labelTextA, &labelRectA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

        // 绘制产品A数据文本
        pDC->DrawText(dataTextA, &dataRectA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

        // 存储周期和UPH的矩形区域
        if (labelTextA == _T("固晶周期"))
        {
            m_bondCycleRectA = dataRectA;
        }
        if (labelTextA == _T("UPH (K)"))
        {
            m_uphRectA = dataRectA;
        }

        // 仅为吸嘴次数和顶针次数添加清零按钮
        if (i == 2 || i == 3)
        {
            CRect buttonRectA(dataRectA.right + spacing, yOffsetA + row * (height + interSpacing) + (height - buttonHeight) / 2, dataRectA.right + spacing + buttonWidth, yOffsetA + row * (height + interSpacing) + (height + buttonHeight) / 2);

            // 绘制清零按钮
            COLORREF buttonColor = (m_hoveredButtonIndex == i) ? RGB(70, 210, 255) : RGB(35, 180, 250); // 鼠标悬停变色
            pDC->FillSolidRect(buttonRectA, buttonColor); // 灰色背景
            pDC->DrawEdge(buttonRectA, EDGE_RAISED, BF_RECT); // 边框
            pDC->DrawText(_T("清零"), buttonRectA, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            // 存储按钮区域
            clearButtonRects.push_back(buttonRectA);
        }
    }

    // 绘制固晶台A标签下方5像素处的虚线
    CPen pen(PS_DASH, 1, RGB(0, 0, 0)); // 黑色虚线
    CPen* pOldPen = pDC->SelectObject(&pen);
    int yOffsetALine = yOffsetA - 5;
    pDC->MoveTo(xOffset - 30, yOffsetALine);
    pDC->LineTo(xOffset + 2 * (labelWidth + dataWidth + buttonWidth + spacing * 2) + 80, yOffsetALine);

    // 绘制产品B区域标签和边框
    CRect productBRect(xOffset - 10, yOffsetB - 20, xOffset + 2 * (extendedLabelWidth + dataWidth + buttonWidth + spacing * 2), yOffsetB + (consumablesInfoB.size() / 2 + consumablesInfoB.size() % 2) * (height + interSpacing) + 10);
    CRect labelBRect(xOffset - 50, yOffsetB - 30, xOffset + 70, yOffsetB - 10); // 增加宽度确保显示B

    // 绷制产品B标签背景
    pDC->FillSolidRect(labelBRect, RGB(200, 200, 255)); // 淡蓝色背景

    // 绷制产品B标签
    CString labelB = _T("固晶台 B");
    pDC->SelectObject(&labelFont); // 使用更大的字体
    pDC->SetTextColor(RGB(0, 0, 255)); // 设置字体颜色为蓝色
    pDC->DrawText(labelB, &labelBRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    pDC->SelectObject(&font); // 恢复到原字体
    pDC->SetTextColor(RGB(0, 0, 0)); // 恢复文本颜色为黑色

    // 绷制产品B数据和清零按钮，每两个一行
    for (size_t i = 0; i < consumablesInfoB.size(); ++i)
    {
        CString labelTextB = consumablesInfoB[i].first;
        int dataValueB = consumablesInfoB[i].second;
        CString dataTextB;
        dataTextB.Format(_T(" %d"), dataValueB);  // 在数字前加上一个空格

        // 测量标签文本的宽度
        CSize labelTextSize = pDC->GetTextExtent(labelTextB);
        int currentLabelWidth = (labelTextSize.cx > thresholdWidth) ? extendedLabelWidth : labelWidth;

        int row = i / 2;
        int col = i % 2;

        // 判断是否为顶针使用上限行，并添加左移调整
        int xOffsetAdjustment = (i == 4 || i == 5) ? -48 : 0; // 左移两个字符宽度

        int xOffsetCol = (i == 1 || i == 3) ? xOffsetShifted + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment
            : xOffset + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment;
        CRect labelRectB(xOffsetCol, yOffsetB + row * (height + interSpacing), xOffsetCol + currentLabelWidth, yOffsetB + (row + 1) * height + row * interSpacing);
        CRect dataRectB(xOffsetCol + currentLabelWidth + spacing, yOffsetB + row * (height + interSpacing), xOffsetCol + currentLabelWidth + spacing + dataWidth, yOffsetB + (row + 1) * height + row * interSpacing);

        // 绷制产品B标签文本
        pDC->DrawText(labelTextB, &labelRectB, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

        // 绷制产品B数据文本
        pDC->DrawText(dataTextB, &dataRectB, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

        // 存储周期和UPH的矩形区域
        if (labelTextB == _T("固晶周期"))
        {
            m_bondCycleRectB = dataRectB;
        }
        if (labelTextB == _T("UPH (K)"))
        {
            m_uphRectB = dataRectB;
        }

        // 仅为吸嘴次数和顶针次数添加清零按钮
        if (i == 2 || i == 3)
        {
            CRect buttonRectB(dataRectB.right + spacing, yOffsetB + row * (height + interSpacing) + (height - buttonHeight) / 2, dataRectB.right + spacing + buttonWidth, yOffsetB + row * (height + interSpacing) + (height + buttonHeight) / 2);

            // 绷制清零按钮
            COLORREF buttonColor = (m_hoveredButtonIndex == consumablesInfoA.size() + i) ? RGB(70, 210, 255) : RGB(35, 180, 250); // 鼠标悬停变色
            pDC->FillSolidRect(buttonRectB, RGB(35, 180, 250)); // 灰色背景
            pDC->DrawEdge(buttonRectB, EDGE_RAISED, BF_RECT); // 边框
            pDC->DrawText(_T("清零"), buttonRectB, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            // 存储按钮区域
            clearButtonRects.push_back(buttonRectB);
        }
    }

    // 绷制固晶台B标签下方5像素处的虚线
    int yOffsetBLine = yOffsetB - 5;
    pDC->MoveTo(xOffset - 30, yOffsetBLine);
    pDC->LineTo(xOffset + 2 * (labelWidth + dataWidth + buttonWidth + spacing * 2) + 80, yOffsetBLine);

    pDC->SelectObject(pOldPen);

    // 存储所有按钮区域
    m_clearButtonRects = clearButtonRects;

    // 恢复旧字体
    pDC->SelectObject(pOldFont);
}

// 2024-07-18，修改周期信息备份
//void ProductionStats::DisplayConsumablesInfo(CDC* pDC, CWnd* pWnd, const CRect& rect)
//{
//    if (!pWnd || !pDC) return;
//
//    // 清除原有绘图
//    pDC->FillSolidRect(&rect, RGB(240, 240, 240));
//
//    // 创建字体
//    CFont font;
//    LOGFONT lf = { 0 };
//    lf.lfHeight = 18; // 增大字体
//    lf.lfWeight = FW_BOLD; // 加粗字体
//    _tcscpy_s(lf.lfFaceName, _T("宋体"));
//    font.CreateFontIndirect(&lf);
//
//    // 创建加大加粗的字体用于标签
//    CFont labelFont;
//    LOGFONT lfLabel = { 0 };
//    lfLabel.lfHeight = 24; // 增大字体
//    lfLabel.lfWeight = FW_HEAVY; // 更加粗字体
//    _tcscpy_s(lfLabel.lfFaceName, _T("宋体"));
//    labelFont.CreateFontIndirect(&lfLabel);
//
//    // 保存旧字体并选择新字体
//    CFont* pOldFont = pDC->SelectObject(&font);
//
//    // 设置文本颜色和背景透明
//    pDC->SetTextColor(RGB(0, 0, 0));
//    pDC->SetBkMode(TRANSPARENT);
//
//   
//
//    // 定义MTBA和MTNF的数据
//    CString labelMTBA = _T("MTBA");
//    CString dataMTBA = _T("00 : 00 : 00");
//    CString labelMTBF = _T("MTBF");
//    CString dataMTBF = _T("00 : 00 : 00");
//
//    // 绘制MTBA和MTBF
//    int labelWidth = 100;
//    int dataWidth = 100;
//    int buttonWidth = 50;
//    int buttonHeight = 30;
//    int height = 40;
//    int spacing = 5;
//    int xOffset = rect.left + 50;
//    int yOffsetTop = rect.top + 10; // MTBA和MTBF放在顶部
//    int adjust = -10;
//    // 绘制MTBA
//    CRect labelRectMTBA(xOffset- adjust, yOffsetTop, xOffset + labelWidth - adjust -50, yOffsetTop + height);
//    CRect dataRectMTBA(xOffset + labelWidth + spacing - adjust - 30, yOffsetTop, xOffset + labelWidth + spacing + dataWidth - adjust -10, yOffsetTop + height);
//    CRect buttonRectMTBA(dataRectMTBA.right + spacing, yOffsetTop + (height - buttonHeight) / 2, dataRectMTBA.right + spacing + buttonWidth, yOffsetTop + (height + buttonHeight) / 2);
//
//    pDC->DrawText(labelMTBA, &labelRectMTBA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//    pDC->DrawText(dataMTBA, &dataRectMTBA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//    pDC->FillSolidRect(buttonRectMTBA, RGB(35, 180, 250));
//    pDC->DrawEdge(buttonRectMTBA, EDGE_RAISED, BF_RECT);
//    pDC->DrawText(_T("清零"), buttonRectMTBA, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
//
//    // 绘制MTBF (调整xOffset的位置使其位于MTBA右侧)
//    int xOffsetMTBF = buttonRectMTBA.right + 2 * spacing;
//    CRect labelRectMTBF(xOffsetMTBF - adjust, yOffsetTop, xOffsetMTBF + labelWidth - adjust - 50, yOffsetTop + height);
//    CRect dataRectMTBF(xOffsetMTBF + labelWidth + spacing - adjust - 30, yOffsetTop, xOffsetMTBF + labelWidth + spacing + dataWidth - adjust - 10, yOffsetTop + height);
//    CRect buttonRectMTBF(dataRectMTBF.right + spacing, yOffsetTop + (height - buttonHeight) / 2, dataRectMTBF.right + spacing + buttonWidth, yOffsetTop + (height + buttonHeight) / 2);
//
//    pDC->DrawText(labelMTBF, &labelRectMTBF, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//    pDC->DrawText(dataMTBF, &dataRectMTBF, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//    pDC->FillSolidRect(buttonRectMTBF, RGB(35, 180, 250));
//    pDC->DrawEdge(buttonRectMTBF, EDGE_RAISED, BF_RECT);
//    pDC->DrawText(_T("清零"), buttonRectMTBF, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
//
//    // 用于存储每个清零按钮的区域
//    std::vector<CRect> clearButtonRects;
//    clearButtonRects.push_back(buttonRectMTBA);
//    clearButtonRects.push_back(buttonRectMTBF);
//
//    double uph_A = 0;
//    double cycle = 0;
//    cycle = _ttoi(m_productionCycleA);
//    if (cycle != 0)
//    {
//        uph_A = 3600 / (cycle * 1.0);
//    }
//    else
//    {
//        uph_A = 0;
//    }
//
//    double uph_B = 0;
//    cycle = _ttoi(m_productionCycleB);
//    if (cycle != 0)
//    {
//        uph_B = 3600 / (cycle * 1.0);
//    }
//    else
//    {
//        uph_B = 0;
//    }
//    // 定义标签和对应的数据（产品A）
//    std::vector<std::pair<CString, int>> consumablesInfoA;
//    consumablesInfoA.push_back(std::make_pair(_T("固晶周期"), g_AutoDbDb_A.m_iBdCycle));
//    consumablesInfoA.push_back(std::make_pair(_T("UPH (K)"), uph_A));
//    consumablesInfoA.push_back(std::make_pair(_T("吸嘴次数"), g_MachDat.GetPara(MACH_CURR_NZ_NUM)));
//    consumablesInfoA.push_back(std::make_pair(_T("顶针次数"), g_MachDat.GetPara(MACH_CURR_EJP_NUM)));
//    consumablesInfoA.push_back(std::make_pair(_T("吸嘴使用上限"), g_MachDat.GetPageXPara(MACH_NZ_NUM_MAX, 0)));
//    consumablesInfoA.push_back(std::make_pair(_T("顶针使用上限"), g_MachDat.GetPageXPara(MACH_EJP_NUM_MAX, 0)));
//
//    // 定义标签和对应的数据（产品B）
//    std::vector<std::pair<CString, int>> consumablesInfoB;
//    consumablesInfoB.push_back(std::make_pair(_T("固晶周期"), g_AutoDbDb_B.m_iBdCycle));
//    consumablesInfoB.push_back(std::make_pair(_T("UPH (K)"), uph_B));
//    consumablesInfoB.push_back(std::make_pair(_T("吸嘴次数"), g_MachDat.GetPageXPara(MACH_CURR_NZ_NUM, 1)));
//    consumablesInfoB.push_back(std::make_pair(_T("顶针次数"), g_MachDat.GetPageXPara(MACH_CURR_EJP_NUM, 1)));
//    consumablesInfoB.push_back(std::make_pair(_T("吸嘴使用上限"), g_MachDat.GetPageXPara(MACH_NZ_NUM_MAX, 1)));
//    consumablesInfoB.push_back(std::make_pair(_T("顶针使用上限"), g_MachDat.GetPageXPara(MACH_EJP_NUM_MAX, 1)));
//
//    // 格式化显示文本并绘制
//    labelWidth = 100;
//    int extendedLabelWidth = 150; // 扩展文本框宽度
//    dataWidth = 100; // 默认数据宽度
//
//    buttonWidth = 50;
//    buttonHeight = 30;
//    height = 40;
//    spacing = 5; // 间距
//    int interSpacing = 20; // 框之间的上下间距
//    xOffset = rect.left + 50;
//    int xOffsetShifted = xOffset + 50; // 右移50个像素
//    int yOffsetA = rect.top + 80;
//    int yOffsetB = yOffsetA + consumablesInfoA.size() / 2 * (height + interSpacing) + 40; // 产品B在产品A下方
//
//    
//
//    // 定义一个临界宽度
//    int thresholdWidth = 100;
//
//    // 绘制产品A区域标签和边框
//    CRect productARect(xOffset - 10, yOffsetA - 20, xOffset + 2 * (extendedLabelWidth + dataWidth + buttonWidth + spacing * 2), yOffsetA + (consumablesInfoA.size() / 2 + consumablesInfoA.size() % 2) * (height + interSpacing) + 10);
//    CRect labelARect(xOffset - 50, yOffsetA - 30, xOffset + 70, yOffsetA - 10); // 增加宽度确保显示A
//
//    // 绘制产品A标签背景
//    pDC->FillSolidRect(labelARect, RGB(200, 200, 255)); // 淡蓝色背景
//
//    // 绘制产品A标签
//    CString labelA = _T("固晶台 A");
//    pDC->SelectObject(&labelFont); // 使用更大的字体
//    pDC->SetTextColor(RGB(0, 0, 255)); // 设置字体颜色为蓝色
//    pDC->DrawText(labelA, &labelARect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
//    pDC->SelectObject(&font); // 恢复到原字体
//    pDC->SetTextColor(RGB(0, 0, 0)); // 恢复文本颜色为黑色
//
//    // 绘制产品A数据和清零按钮，每两个一行
//    for (size_t i = 0; i < consumablesInfoA.size(); ++i)
//    {
//        CString labelTextA = consumablesInfoA[i].first;
//        int dataValueA = consumablesInfoA[i].second;
//        CString dataTextA;
//        dataTextA.Format(_T(" %d"), dataValueA);  // 在数字前加上一个空格
//
//        // 测量标签文本的宽度
//        CSize labelTextSize = pDC->GetTextExtent(labelTextA);
//        int currentLabelWidth = (labelTextSize.cx > thresholdWidth) ? extendedLabelWidth : labelWidth;
//
//        int row = i / 2;
//        int col = i % 2;
//
//        // 判断是否为顶针使用上限行，并添加左移调整
//        int xOffsetAdjustment = (i == 4 || i == 5) ? -48 : 0; // 左移两个字符宽度
//
//        int xOffsetCol = (i == 1 || i == 3) ? xOffsetShifted + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment
//            : xOffset + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment;
//        CRect labelRectA(xOffsetCol, yOffsetA + row * (height + interSpacing), xOffsetCol + currentLabelWidth, yOffsetA + (row + 1) * height + row * interSpacing);
//        CRect dataRectA(xOffsetCol + currentLabelWidth + spacing, yOffsetA + row * (height + interSpacing), xOffsetCol + currentLabelWidth + spacing + dataWidth, yOffsetA + (row + 1) * height + row * interSpacing);
//
//        // 绘制产品A标签文本
//        pDC->DrawText(labelTextA, &labelRectA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//
//        // 绘制产品A数据文本
//        pDC->DrawText(dataTextA, &dataRectA, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//
//        // 仅为吸嘴次数和顶针次数添加清零按钮
//        if (i == 2 || i == 3)
//        {
//            CRect buttonRectA(dataRectA.right + spacing, yOffsetA + row * (height + interSpacing) + (height - buttonHeight) / 2, dataRectA.right + spacing + buttonWidth, yOffsetA + row * (height + interSpacing) + (height + buttonHeight) / 2);
//
//            // 绘制清零按钮
//            COLORREF buttonColor = (m_hoveredButtonIndex == i) ? RGB(70, 210, 255) : RGB(35, 180, 250); // 鼠标悬停变色
//            pDC->FillSolidRect(buttonRectA, buttonColor); // 灰色背景
//            pDC->DrawEdge(buttonRectA, EDGE_RAISED, BF_RECT); // 边框
//            pDC->DrawText(_T("清零"), buttonRectA, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
//
//            // 存储按钮区域
//            clearButtonRects.push_back(buttonRectA);
//        }
//    }
//
//    // 绘制固晶台A标签下方5像素处的虚线
//    CPen pen(PS_DASH, 1, RGB(0, 0, 0)); // 黑色虚线
//    CPen* pOldPen = pDC->SelectObject(&pen);
//    int yOffsetALine = yOffsetA + 5;
//    pDC->MoveTo(xOffset - 30, yOffsetALine);
//    pDC->LineTo(xOffset + 2 * (labelWidth + dataWidth + buttonWidth + spacing * 2) + 80, yOffsetALine);
//
//    // 绘制产品B区域标签和边框
//    CRect productBRect(xOffset - 10, yOffsetB - 20, xOffset + 2 * (extendedLabelWidth + dataWidth + buttonWidth + spacing * 2), yOffsetB + (consumablesInfoB.size() / 2 + consumablesInfoB.size() % 2) * (height + interSpacing) + 10);
//    CRect labelBRect(xOffset - 50, yOffsetB - 30, xOffset + 70, yOffsetB - 10); // 增加宽度确保显示B
//
//    // 绷制产品B标签背景
//    pDC->FillSolidRect(labelBRect, RGB(200, 200, 255)); // 淡蓝色背景
//
//    // 绷制产品B标签
//    CString labelB = _T("固晶台 B");
//    pDC->SelectObject(&labelFont); // 使用更大的字体
//    pDC->SetTextColor(RGB(0, 0, 255)); // 设置字体颜色为蓝色
//    pDC->DrawText(labelB, &labelBRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
//    pDC->SelectObject(&font); // 恢复到原字体
//    pDC->SetTextColor(RGB(0, 0, 0)); // 恢复文本颜色为黑色
//
//    // 绷制产品B数据和清零按钮，每两个一行
//    for (size_t i = 0; i < consumablesInfoB.size(); ++i)
//    {
//        CString labelTextB = consumablesInfoB[i].first;
//        int dataValueB = consumablesInfoB[i].second;
//        CString dataTextB;
//        dataTextB.Format(_T(" %d"), dataValueB);  // 在数字前加上一个空格
//
//        // 测量标签文本的宽度
//        CSize labelTextSize = pDC->GetTextExtent(labelTextB);
//        int currentLabelWidth = (labelTextSize.cx > thresholdWidth) ? extendedLabelWidth : labelWidth;
//
//        int row = i / 2;
//        int col = i % 2;
//
//        // 判断是否为顶针使用上限行，并添加左移调整
//        int xOffsetAdjustment = (i == 4 || i == 5) ? -48 : 0; // 左移两个字符宽度
//
//        int xOffsetCol = (i == 1 || i == 3) ? xOffsetShifted + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment
//            : xOffset + col * (currentLabelWidth + dataWidth + buttonWidth + spacing * 3) + xOffsetAdjustment;
//        CRect labelRectB(xOffsetCol, yOffsetB + row * (height + interSpacing), xOffsetCol + currentLabelWidth, yOffsetB + (row + 1) * height + row * interSpacing);
//        CRect dataRectB(xOffsetCol + currentLabelWidth + spacing, yOffsetB + row * (height + interSpacing), xOffsetCol + currentLabelWidth + spacing + dataWidth, yOffsetB + (row + 1) * height + row * interSpacing);
//
//        // 绷制产品B标签文本
//        pDC->DrawText(labelTextB, &labelRectB, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//
//        // 绷制产品B数据文本
//        pDC->DrawText(dataTextB, &dataRectB, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
//
//        // 仅为吸嘴次数和顶针次数添加清零按钮
//        if (i == 2 || i == 3)
//        {
//            CRect buttonRectB(dataRectB.right + spacing, yOffsetB + row * (height + interSpacing) + (height - buttonHeight) / 2, dataRectB.right + spacing + buttonWidth, yOffsetB + row * (height + interSpacing) + (height + buttonHeight) / 2);
//
//            // 绷制清零按钮
//            COLORREF buttonColor = (m_hoveredButtonIndex == consumablesInfoA.size() + i) ? RGB(70, 210, 255) : RGB(35, 180, 250); // 鼠标悬停变色
//            pDC->FillSolidRect(buttonRectB, RGB(35, 180, 250)); // 灰色背景
//            pDC->DrawEdge(buttonRectB, EDGE_RAISED, BF_RECT); // 边框
//            pDC->DrawText(_T("清零"), buttonRectB, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
//
//            // 存储按钮区域
//            clearButtonRects.push_back(buttonRectB);
//        }
//    }
//
//    // 绷制固晶台B标签下方5像素处的虚线
//    int yOffsetBLine = yOffsetB + 5;
//    pDC->MoveTo(xOffset - 30, yOffsetBLine);
//    pDC->LineTo(xOffset + 2 * (labelWidth + dataWidth + buttonWidth + spacing * 2) + 80, yOffsetBLine);
//
//    pDC->SelectObject(pOldPen);
//
//    // 存储所有按钮区域
//    m_clearButtonRects = clearButtonRects;
//
//    // 恢复旧字体
//    pDC->SelectObject(pOldFont);
//}

bool ProductionStats::IsPointInClearButtonRect(CPoint point, int& outIndex)
{
    for (size_t i = 0; i < m_clearButtonRects.size(); ++i)
    {
        if (m_clearButtonRects[i].PtInRect(point))
        {
            outIndex = i;
            return true;
        }
    }
    return false;
}

void ProductionStats::ClearConsumablesData(int index)
{
    switch (index)
    {
    case BUTTON_MTBA:
        int aa ;
        aa = 10;
        break;

    case BUTTON_MTBF:
        break;
    case BUTTON_A_NOZZLE_USAGE :
        if (g_LogIn.GetCurLogLevel() == 1)
        {
            g_MachDat.SetPara(MACH_CURR_NZ_NUM, 0);
            AfxMessageBox(_T("消耗品数据已清零"));
        }
        else
        {
            AfxMessageBox(_T("请提供管理员权限"));
        }
        break;
    case BUTTON_A_EJECTOR_USAGE :
        if (g_LogIn.GetCurLogLevel() == 1)
        {
            g_MachDat.SetPara(MACH_CURR_EJP_NUM, 0);
            AfxMessageBox(_T("消耗品数据已清零"));
            //g_UserMsgBox.ShowUserMsgBox("文件读取失败", OK_RED);
        }
        else
        {
            AfxMessageBox(_T("请提供管理员权限"));
        }
        break;
    case BUTTON_B_NOZZLE_USAGE :
        if (g_LogIn.GetCurLogLevel() == 1)
        {
            g_MachDat.SetPageXPara(MACH_CURR_NZ_NUM, 1, 0);
            AfxMessageBox(_T("消耗品数据已清零"));
        }
        else
        {
            AfxMessageBox(_T("请提供管理员权限"));
        }
        break;
    case BUTTON_B_EJECTOR_USAGE :
        if (g_LogIn.GetCurLogLevel() == 1)
        {
            g_MachDat.SetPageXPara(MACH_CURR_EJP_NUM, 1, 0);
            // 提示清零成功
            AfxMessageBox(_T("消耗品数据已清零"));
        }
        else
        {
            AfxMessageBox(_T("请提供管理员权限"));
        }
        break;
    default:
        break;
    }
}

int ProductionStats::CalculateTickInterval(int max_value)
{
    if (max_value <= 100)
        return 10;  // 对于小于等于100的值，使用10作为间隔
    if (max_value <= 1000)
        return 100; // 对于小于等于1000的值，使用100作为间隔
    if (max_value <= 10000)
        return 1000; // 对于小于等于10000的值，使用1000作为间隔
    return 10000; // 对于大于10000的值，使用10000作为间隔
}


