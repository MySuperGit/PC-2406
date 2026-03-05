#ifndef _MY_SPLITTERWND_H_
#define _MY_SPLITTERWND_H_

class CMySplitterWnd:public CSplitterWnd
{
public:
	CMySplitterWnd()
	{
	}
	
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
		
protected:
private:
};


#endif
