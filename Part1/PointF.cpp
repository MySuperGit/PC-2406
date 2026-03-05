#include "StdAfx.h"
#include "PointF.h"

double Get_Dist(CpointF pt1,CpointF pt2)
{
	double fdst = sqrt(((pt1.x-pt2.x)*(pt1.x-pt2.x))+((pt1.y-pt2.y)*(pt1.y-pt2.y)));
	return fdst;
}

int Find_Circle1(CpointF pt1, CpointF pt2, CpointF pt3,CircleData&CD)
{  
	if (Get_Dist(pt1,pt2)<100)
		return 0;

	if (Get_Dist(pt1,pt3)<100)
		return 0;

	if (Get_Dist(pt2,pt3)<100)
		return 0;


	//定义两个点，分别表示两个中点  
	CpointF midpt1, midpt2;  
	//求出点1和点2的中点  
	midpt1.x = (pt2.x + pt1.x) / 2;  
	midpt1.y = (pt2.y + pt1.y) / 2;  
	//求出点3和点1的中点  
	midpt2.x = (pt3.x + pt1.x) / 2;  
	midpt2.y = (pt3.y + pt1.y) / 2;  
	//求出分别与直线pt1pt2，pt1pt3垂直的直线的斜率  
	double k1 = -(pt2.x - pt1.x) / (pt2.y - pt1.y);  
	double k2 = -(pt3.x - pt1.x) / (pt3.y - pt1.y);  
	//然后求出过中点midpt1，斜率为k1的直线方程（既pt1pt2的中垂线）：y - midPt1.y = k1( x - midPt1.x)  
	//以及过中点midpt2，斜率为k2的直线方程（既pt1pt3的中垂线）：y - midPt2.y = k2( x - midPt2.x)  
	//定义一个圆的数据的结构体对象CD  
	//CircleData CD;  
	//连立两条中垂线方程求解交点得到：  
	CD.center.x = (midpt2.y - midpt1.y - k2* midpt2.x + k1*midpt1.x) / (k1 - k2);  
	CD.center.y = midpt1.y + k1*(midpt2.y - midpt1.y - k2*midpt2.x + k2*midpt1.x) / (k1 - k2);  
	//用圆心和其中一个点求距离得到半径：  
	CD.radius = sqrt((CD.center.x - pt1.x)*(CD.center.x - pt1.x) + (CD.center.y - pt1.y)*(CD.center.y - pt1.y));  
	return 1;  
}  


//计算圆心和半径
int Find_Circle2(CpointF pt1, CpointF pt2, CpointF pt3,CircleData &CD)  
{  

	if (Get_Dist(pt1,pt2)<100)
		return 0;

	if (Get_Dist(pt1,pt3)<100)
		return 0;

	if (Get_Dist(pt2,pt3)<100)
		return 0;

	//令：  
	//A1 = 2 * pt2.x - 2 * pt1.x      B1 = 2 * pt1.y - 2 * pt2.y       C1 = pt1.y2 + pt2.x2 - pt1.x2 - pt2.y2  
	//A2 = 2 * pt3.x - 2 * pt2.x      B2 = 2 * pt2.y - 2 * pt3.y       C2 = pt2.y2 + pt3.x2 - pt2.x2 - pt3.y2  
	double A1, A2, B1, B2, C1, C2, temp;  
	A1 = pt1.x - pt2.x;  
	B1 = pt1.y - pt2.y;  
	C1 = (pow(pt1.x, 2) - pow(pt2.x, 2) + pow(pt1.y, 2) - pow(pt2.y, 2)) / 2;  
	A2 = pt3.x - pt2.x;  
	B2 = pt3.y - pt2.y;  
	C2 = (pow(pt3.x, 2) - pow(pt2.x, 2) + pow(pt3.y, 2) - pow(pt2.y, 2)) / 2;  
	//为了方便编写程序，令temp = A1*B2 - A2*B1  
	temp = A1*B2 - A2*B1;  
	//定义一个圆的数据的结构体对象CD  
	//CircleData CD;  
	//判断三点是否共线  
	if (temp == 0){  
		//共线则将第一个点pt1作为圆心  
		CD.center.x = pt1.x;  
		CD.center.y = pt1.y; 
		CD.radius = 0;
		return 1;
	}  
	else{  
		//不共线则求出圆心：  
		//center.x = (C1*B2 - C2*B1) / A1*B2 - A2*B1;  
		//center.y = (A1*C2 - A2*C1) / A1*B2 - A2*B1;  
		CD.center.x = (C1*B2 - C2*B1) / temp;  
		CD.center.y = (A1*C2 - A2*C1) / temp;  
	}  

	CD.radius = sqrt((CD.center.x - pt1.x)*(CD.center.x - pt1.x) + (CD.center.y - pt1.y)*(CD.center.y - pt1.y));  
	return 1;  
}  


int CheckWFLimit_R(CircleData WFR1,double x, double y)
{
	int rt=0;

	CpointF pt(x,y);

	if (Get_Dist(pt,WFR1.center) <= WFR1.radius)
	{
		rt=1;
	}

	return rt;	
}
