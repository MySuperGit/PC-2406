#pragma once

#include <vector>
#include <unordered_map>
#include <ctime>
#include <afxwin.h> // MFC 头文件
#include <atlstr.h> // CString
#include <utility> // for std::pair
#include <map>


// 未生产不绘图，不刷新
// 

class ProductionStats
{
public:
     // 定义枚举类型
    enum DataType
    {
        ProductionA,
        ProductionB,
        Consumables
    };
    // 按钮索引常量
    enum ClearButtonIndex 
    {
        BUTTON_MTBA = 0,
        BUTTON_MTBF = 1,
        BUTTON_A_NOZZLE_USAGE = 2,
        BUTTON_A_EJECTOR_USAGE = 3,
        BUTTON_B_NOZZLE_USAGE = 4,
        BUTTON_B_EJECTOR_USAGE = 5
    };
    // 定义结构体
    struct Data
    {
        int idx;
        DataType dataType;
        int productionNum;
        COleDateTime time;
    };
	
    Data m_latestProductionA;
    Data m_latestProductionB;

    Data m_currentProductionA;
    Data m_currentProductionB;

	// 创建一个无序映射来存储多个Data向量，每个产品类型编号作为键
    std::unordered_map<int, std::vector<Data>> m_productionInfo;
    std::vector<std::pair<int, COleDateTime> > m_drawInfo;

        
    bool m_bFirstRun; // 标志是否绘制图形
    CString m_productionCycleA; // 生产周期信息
    CString m_productionCycleB;
    int m_SumA;
    int m_SumB;
    bool m_isClearButtonPressed; // 标记清零按钮是否被按下
    int m_pressedButtonIndex; // 记录按下的按钮索引
    int m_hoveredButtonIndex;  // 指针悬浮在按钮上的索引
    std::vector<CRect> m_clearButtonRects; // 清零按钮区域
    // 用于存储生产A和B的周期和UPH区域
    CRect m_bondCycleRectA;
    CRect m_uphRectA;
    CRect m_bondCycleRectB;
    CRect m_uphRectB;

    // 初次运行初始化
    void onFirstRun();

    ProductionStats(); // 构造函数
    void addProductionA(int value); // 添加A的产量数据
    void addProductionB(int value); // 添加B的产量数据
    void resetHourlyProduction(); // 重置每小时的生产数据

    // 从CSV文件中读取数据
    std::unordered_map<int, std::vector<Data> > loadDataFromCSV(const std::string& filename);
    
    // 将字符串转换为时间
    COleDateTime stringToTime(const std::string& timeStr);
    // 提取产量以及时间
    //std::vector<std::pair<int, COleDateTime> > getProductionData(DataType type, const std::unordered_map<int, std::vector<Data> >& drawInfo);

    // 提取最近12小时的产量以及时间
    std::vector<std::pair<COleDateTime, int> > getRecent12HoursProduction(DataType type, const std::unordered_map<int, std::vector<Data> >& drawInfo);
   
    // 保存所有数据
    void saveProductionInfoToFile(const std::string& filename);

    // 保存当前小时数据
    void saveCurrentHourData();

    // 更新当前的产量数据
    void updateProductionInfoByTime(int key, int value);
    
    // 寻找产品的最近时间的数据
    ProductionStats::Data findLatestProductionInfoForKey(int key);

    // 绘图函数，选择绘制A或B的产量数据
    void DrawHourlyGraph(CDC* pDC, CWnd* pWnd, DataType type, const CRect& rect); 
    
    // 绘制消耗品信息的函数
    void DisplayConsumablesInfo(CDC* pDC, CWnd* pWnd, const CRect& rect);
    // 计算坐标间隔
    int CalculateTickInterval(int max_value);

public:
    void setProductionCycle(const CString& cycle_A, const CString& cycle_B); // 设置生产周期信息
    CString getProductionCycle() const; // 获取生产周期信息

    bool IsPointInClearButtonRect(CPoint point, int& outIndex);
    
    void ClearConsumablesData(int index);

};
