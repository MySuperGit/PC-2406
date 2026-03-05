#include "StdAfx.h"
#include "PtInPolygon.h"

#include <CMATH>
#include <algorithm>
#include <VECTOR>
using namespace std;


struct Pointf {
	
	double x, y;
	
};


const double INFINITY1 = 1e10;

const double ESP = 1e-5;

const int MAX_N = 1000;


struct LineSegment {
	
	Pointf pt1, pt2;
	
};

typedef vector<Pointf> ptPolygon;


double Multiply(Pointf p1, Pointf p2, Pointf p0)
{
	
	return ( (p1.x - p0.x) * (p2.y - p0.y) - (p2.x - p0.x) * (p1.y - p0.y) );
	
}

bool IsOnline(Pointf point, LineSegment line)
{
	
	return( ( fabs(Multiply(line.pt1, line.pt2, point)) < ESP ) &&
		
		( ( point.x - line.pt1.x ) * ( point.x - line.pt2.x ) <= 0 ) &&
		
		( ( point.y - line.pt1.y ) * ( point.y - line.pt2.y ) <= 0 ) );
	
}



bool Intersect(LineSegment L1, LineSegment L2)
{
	
	return( (max(L1.pt1.x, L1.pt2.x) >= min(L2.pt1.x, L2.pt2.x)) &&
		
		(max(L2.pt1.x, L2.pt2.x) >= min(L1.pt1.x, L1.pt2.x)) &&
		
		(max(L1.pt1.y, L1.pt2.y) >= min(L2.pt1.y, L2.pt2.y)) &&
		
		(max(L2.pt1.y, L2.pt2.y) >= min(L1.pt1.y, L1.pt2.y)) &&
		
		(Multiply(L2.pt1, L1.pt2, L1.pt1) * Multiply(L1.pt2, L2.pt2, L1.pt1) >= 0) &&
		
		(Multiply(L1.pt1, L2.pt2, L2.pt1) * Multiply(L2.pt2, L1.pt2, L2.pt1) >= 0)
		
		);
	
}


int InPolygon(const ptPolygon& polygon, Pointf point)
{
	
	int n = polygon.size();
	
	int count = 0;
	
	LineSegment line;
	
	line.pt1 = point;
	
	line.pt2.y = point.y;
	
	line.pt2.x = - INFINITY1;
	
	for( int i = 0; i < n; i++ ) {
		
	
		LineSegment side;
		
		side.pt1 = polygon[i];
		
		side.pt2 = polygon[(i + 1) % n];
		
		
		
		if( IsOnline(point, side) ) {
			
			return 1 ;
			
		}
		
		
		if( fabs(side.pt1.y - side.pt2.y) < ESP ) {
			
			continue;
			
		}
		
		if( IsOnline(side.pt1, line) ) {
			
			if( side.pt1.y > side.pt2.y ) count++;
			
		} else if( IsOnline(side.pt2, line) ) {
			
			if( side.pt2.y > side.pt1.y ) count++;
			
		} else if( Intersect(line, side) ) {
			
			count++;
			
		}
		
	}
	
	if ( count % 2 == 1 ) {return 0;}
	
	else { return 2;}
	
}


ptPolygon d_Polygon;


Pointf pt;
CCPtInPolygon::CCPtInPolygon()
{
}

CCPtInPolygon::~CCPtInPolygon()
{
}

void CCPtInPolygon::Reset()
{
	d_Polygon.clear();
}

int CCPtInPolygon::AddPolygon(int x,int y)
{
	pt.x = x;
	pt.y = y;

	d_Polygon.push_back(pt);
	return 0;
}

int CCPtInPolygon::GetPolygonPt(int idx,int &x,int &y)
{
	if (GetSize()<=0)
	{
		x=0;
		y=0;
		return -1;
	}

	if (idx>=GetSize())
	{
		x=0;
		y=0;
		return -2;
	}

	x = CV_TO_INT(d_Polygon[idx].x);
	y = CV_TO_INT(d_Polygon[idx].y);
	
	return 1;



}

int CCPtInPolygon::GetSize()
{
	return d_Polygon.size();
}

int CCPtInPolygon::ptInpolygon(int x,int y)
{
	if (GetSize()<3)
		return 1;

	pt.x = x;
	pt.y = y;

	int rt = InPolygon(d_Polygon,pt);
	if (rt==1 || rt==0)
	{
		return 1;
	}
	else
	{
		return 0;
	}	
}


