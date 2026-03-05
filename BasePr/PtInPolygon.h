#ifndef _PT_INPOLYGON_H_
#define _PT_INPOLYGON_H_


class AFX_CLASS_EXPORT	CCPtInPolygon
{
public:
	CCPtInPolygon();
	virtual ~CCPtInPolygon();
	
public:
	void Reset();
	int AddPolygon(int x,int y);
	
	int GetSize();
	int ptInpolygon(int x,int y);

	int GetPolygonPt(int idx,int &x,int &y);	
protected:
private:

};


#endif
