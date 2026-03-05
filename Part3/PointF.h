#pragma once

class CpointF
{
public:
	CpointF():x(0),y(0)
	{
	}
	CpointF(double x,double y)
	{
		this->x = x;
		this->y = y;
	}

	~CpointF()
	{
		x =0;
		y =0;
	}

	CpointF &operator=(CpointF &pt)
	{
		this->x = pt.x;
		this->y = pt.y;
		return *this;
	}

	CpointF &operator+(CpointF &pt1)
	{
		this->x += pt1.x;
		this->y += pt1.y;
		return *this;
	}

	CpointF &operator-(CpointF &pt1)
	{
		this->x -= pt1.x;
		this->y -= pt1.y;
		return *this;
	}
public:
	double x;
	double y;
};

struct CircleData  
{  
	CpointF center;  
	double radius;  
};  

double Get_Dist(CpointF pt1,CpointF pt2);
int Find_Circle1(CpointF pt1, CpointF pt2, CpointF pt3,CircleData&CD);
//¼ÆËãÔ²ÐÄºÍ°ë¾¶
int Find_Circle2(CpointF pt1, CpointF pt2, CpointF pt3,CircleData &CD);  
int CheckWFLimit_R(CircleData WFR1,double x, double y);