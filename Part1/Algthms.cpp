#include "StdAfx.h"
#include "Algthms.h"

double PI = 3.1415926;
//----- calculate the angle with radian
double Radian2Angle(double radian)
{
	double angle = radian*180/PI;
	
	return(angle);
}

//----- calculate the radian with angle
double Angle2Radian(double angle)
{
	double radian = angle*PI/180;
	
	return(radian);
}

//------ class for point in X/Y coordinate system -----------
//
CTRealPoint::CTRealPoint() 
{ 
	Set(0, 0);
}

CTRealPoint::CTRealPoint(double xx, double yy) 
{ 
	Set(xx, yy);
}

CTRealPoint::~CTRealPoint()
{
    Set(0, 0);	
}

void CTRealPoint::Set(double xx, double yy) 
{ 
	X = xx; 
	Y = yy;
}

//calculate the distance between two points
double CTRealPoint::CalDist(CTRealPoint &p)
{
	double d = 0;
	
	double dx = CalDX(p);
	double dy = CalDY(p);
	
	d = dx*dx + dy*dy;
	
	d = sqrt(d);
	
	return(d);
}

double CTRealPoint::CalDX(CTRealPoint &p)
{
	double d = 0;
	
	d = p.X-X;
	
	return(d);
}

double CTRealPoint::CalDY(CTRealPoint &p)
{
	double d = 0;
	
	d = p.Y-Y;
	return(d);
}

double CTRealPoint::CalTan(CTRealPoint &p)
{
	double d = 0;
	
	d = tan(CalRadian(p));
	
	return(d);
}

double CTRealPoint::CalSin(CTRealPoint &p)
{
	double d = 0;
	
	d = sin(CalRadian(p));
	
	return(d);
}

double CTRealPoint::CalCos(CTRealPoint &p)
{
	double d = 0;
	
	d = cos(CalRadian(p));
	
	return(d);
}

double CTRealPoint::CalRadian(CTRealPoint &p)
{
	double d = 0;
	
	double dx = CalDX(p);
	double dy = CalDY(p);
	
	d = atan2(dy, dx);
	
	return(d);
}

double CTRealPoint::CalAngle(CTRealPoint &p)
{
	double d = 0;
	
	d=Radian2Angle(CalRadian(p));
	
	return(d);
}

double CTRealPoint::Rotate2R(CTRealPoint *p, double radian)
{
	double d = CalDist(*p);
	
	double ra= CalRadian(*p);
	
	ra += radian;
	
	//calculate the dist from current pos
	double dx = d * cos(ra);
	double dy = d * sin(ra);
	
	p->X = X + dx;
	p->Y = Y + dy;
	
	return(ra);
}

double CTRealPoint::Rotate2A(CTRealPoint *p, double angle)
{
	double d = 0;
	
	d = Rotate2R(p, Angle2Radian(angle));
	
	d = Radian2Angle(d);
	
	return(d);
}

double CTRealPoint::Add(double dx, double dy) //add the shift
{
	X += dx;
	Y += dy;
	
	return(dx);
}



CTBeeLine::CTBeeLine()
{
	Create(0, 0, 0);
}

//create the function by set coefficients
CTBeeLine::CTBeeLine(double a, double b, double c)
{
    Create(a, b, c);
}

CTBeeLine::CTBeeLine(double ax, double ay, double bx, double by)
{
   Create(ax, ay, bx, by);
}

CTBeeLine::CTBeeLine(CTRealPoint &a, CTRealPoint &b)  
{
   Create(a.X, a.Y, b.X, b.Y);
}

CTBeeLine::~CTBeeLine()
{
   Create(0, 0, 0);
}

//get x/Y of point
double CTBeeLine::CalX(double y) //x= 0-(b*y+c)/a;
{
   double x = 0;
   
   if(A == 0)
   {
   	  return(0);
   }
   
   x = (B*y+C)/A;
   x = 0 - x;

   return(x);
}

double CTBeeLine::CalY(double x) //y= 0-(a*x+c)/b;
{
   double y = 0;
   
   if (B == 0)
   {
   	  return(0);
   }
   
   y = (A*x+C)/B;
   y = 0 - y;

   return(y);
}

void CTBeeLine::GetFunc(double *a, double *b, double *c)
{
    *a = A;
    *b = B;
    *c = C;
}

//create the function by set coefficients
void CTBeeLine::Create(double a, double b, double c)
{
    A = a;
    B = b;
    C = c;
}

//create the function by set 2 point
void CTBeeLine::Create(double ax, double ay, double bx, double by)
{
   A = ay - by;
   B = bx - ax;
   C = ax*by - ay*bx; 
}


// //X=(B1C2-B2C1)/(A1B2-A2B1) Y=(A2C1-A1C2)/(A1B2-A2B1)
// if (A1B2-A2B1) =0 ,they are parallel lines or the same line
int CTBeeLine::Intersect(CTBeeLine &line) //return 1 for intersect with line
{
	double x, y;
	
	return(GetPtI(line, &x, &y));
}

//X=(B1C2-B2C1)/(A1B2-A2B1) Y=(A2C1-A1C2)/(A1B2-A2B1)
int CTBeeLine::GetPtI(CTBeeLine& line, double *x, double *y) //return 1 for intersect with line,x,y is point
{
	*x = 0;
	*y = 0;
	
	double a, b, c;
	double d;
	
	line.GetFunc(&a, &b, &c);
	d = A*b-a*B;
	
	if (d == 0) 
	{
	   return(0);
	}
	
	*x = (B*c-b*C)/d;
	*y = (a*C-A*c)/d;

	return(1);
}


CTPBLine::CTPBLine():CTBeeLine()
{
	
}

//create the function by set coefficients
CTPBLine::CTPBLine(double a, double b, double c):CTBeeLine(a, b, c)
{
	
}

CTPBLine::CTPBLine(double ax, double ay, double bx, double by) : CTBeeLine(ax, ay, bx, by)
{  
	Create(ax, ay, bx, by);
}

CTPBLine::CTPBLine(CTRealPoint &a, CTRealPoint &b)  
{
	Create(a.X, a.Y, b.X, b.Y);
}

CTPBLine::~CTPBLine()
{
	
}

//create the function by set 2 point
void CTPBLine::Create(double ax, double ay, double bx, double by)
{
	A = 2*(bx-ax);
    B = 2*(by-ay);
    C = ax*ax + ay*ay - bx*bx - by*by; 
}



CTCircle::CTCircle()
{
	Center.X = 0;
	Center.Y = 0;
	R = 0;
}

CTCircle::~CTCircle()
{

}

CTCircle::CTCircle(CTRealPoint &c, double r)
{
	Create(c, r);
}

CTCircle::CTCircle(CTRealPoint &a, CTRealPoint &b, CTRealPoint &c)  //3 point
{
	Create(a, b, c);
}

double CTCircle::Create(CTRealPoint &c, double r)
{
	Center.X = c.X;
	Center.Y = c.Y;
   
	R = r;

	return(R);
}

double CTCircle::Create(CTRealPoint &a,CTRealPoint &b, CTRealPoint &c)  //3 point
{
	Center.X = 0;
	Center.Y = 0;
	R = 0;
   
	CTPBLine lineab(a, b);
	CTPBLine lineac(a, c);
   
	double x = 0;
	double y = 0;
   
	if (lineab.GetPtI(lineac, &x, &y))
	{
		//Trace("Create circle OK, center point at %f:%f \n ", x, y);          
	}
	else 
	{
		//Trace(" Create circle failure \n ");
	}
  
	Center.X = x;
	Center.Y = y;
  
	R = Center.CalDist(a);  //cal 

	return(R);
}

void CTCircle::GetCenter(double &x, double &y)
{
	x = Center.X;
	y = Center.Y;
}

double CTCircle::GetR()
{
	return(R);
}

//(x-cx)(x-cx)+(y-cy)(y-cy)=r*r 
//2 point, xl is the point on left of center line(Y),xr is the right one. 
int CTCircle::CalX(double y, double &xl, double &xr)
{
	double d = 0;

    xl = 0;
    xr = 0;
    
    d = fabs(y-Center.Y);
    
    if (d > R) //out of circle
    {      
       return(0);
    }  

    d = (R*R) - (y-Center.Y) * (y-Center.Y);
    d = fabs(d);      
    d = sqrt(d);
    
    xl = Center.X-d;
    xr = Center.X+d;
   
    return(1);          
}

//2 point, ya is the point on above of center line(X),yu is the under one. 
int CTCircle::CalY(double x, double &ya, double &yu)
{
    double d = 0;
	ya = 0;
    yu = 0;
    
    d = fabs(x - Center.X); 
    
    if (d > R) //out of circle    
	{
       return(0);
    }  
    
    d=(R*R)-(x-Center.X)*(x-Center.X);
    d=fabs(d);         
    d=sqrt(d);
    
    ya=Center.Y+d;
    yu=Center.Y-d; 
    
	return(1);      
}
