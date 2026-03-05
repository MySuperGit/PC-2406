#ifndef _CPUTIMER_H_
#define _CPUTIMER_H_

//#define Trace 	TRACE
#define Trace //	NO debug Êä³ö

class CCpuTimer
{	
public: //functions	
	CCpuTimer();
	~CCpuTimer();
	
	void SetValid(BOOL bValid);
	void  Start(); 
	int  Gets(); 
	double  Getms();
	int  Getus();
	
	void  SetTimer(int ms);  
	void  SetUsTimer(int us);  
	void  SetSecTimer(int s);  
	int  IsArrived(); 
public:
	void Delay(int ms);
	void Delayus(int us);

private: 
	double d_st_cnt;
	double d_elapse;
	BOOL m_bIsValid;
};

#endif//_CPUTIMER_H_
