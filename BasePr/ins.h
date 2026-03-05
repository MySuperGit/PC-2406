#pragma once
#include "CPRTemp.h"

class CBaseMotor;
class COutPWM;
class AFX_CLASS_EXPORT CIns
{
public:
	CIns(void);
	~CIns(void);

public:	
	int Init(int cam,int nBand);//cam 第几组相机，0为第一组，每组相机最大数：eCCD_END
	int Exit();
	int Load();
	int Save();
	int LoadMach();
	int SaveMach();

	//数据
public:
	void SetEpMtr(CBaseMotor* x1,CBaseMotor* y1, CBaseMotor* x2, CBaseMotor* y2);
	int SetPara(eCCDName ccdid,ePRName prid,ePRPara para,int value);
	int GetPara(eCCDName ccdid,ePRName prid,ePRPara para);

	int SetParaF(eCCDName ccdid,ePRName prid,ePRParaF para,double value);
	double GetParaF(eCCDName ccdid,ePRName prid,ePRParaF para);

	int SetPara(eCCDName ccdid,eInsPara para,int value);
	int GetPara(eCCDName ccdid,eInsPara para);

	int SetParaF(eCCDName ccdid,eInsParaF para,double value);
	double GetParaF(eCCDName ccdid,eInsParaF para);

	int SetPara(enum eCCDName ccdid,enum eMachParaI para,int value);
	int GetPara(enum eCCDName ccdid,enum eMachParaI para);
	int SetParaF(enum eCCDName ccdid,enum eMachParaF para,double value);
	double GetParaF(enum eCCDName ccdid,enum eMachParaF para);

public:
	int GetImageBuf(eCCDName ccdid,PBYTE pBuf);
	int GetImageBufDirect(eCCDName ccdid, PBYTE pBuf);
	int SaveImg(eCCDName ccdid);
	void SetCCDPara( eCCDName ccdid);//设置相机参数
	int SetTrigMode( eCCDName ccdid,int mode);
	int SoftTrig( eCCDName ccdid);
	int GetImageOk(eCCDName ccdid);
	int WaitImageOk(eCCDName ccdid);

	int Create(eCCDName ccdid,ePRName prid);//创建模板
	int EditMod(eCCDName ccdid,ePRName prid);
	int DoSerach(eCCDName ccdid,ePRName prid);
	int GetResult(eCCDName ccdid,ePRName prid,double* score,double* posx,double* posy,double* angle,double* time);
	int GetResult(eCCDName ccdid,ePRName prid,int* num,double* score,double* posx,double* posy,double* angle,double* time); 
	void GetTpBuf(eCCDName ccdid,ePRName prid,PBYTE pBuf);

	void SetImgNum(eCCDName ccdid,int num);
	void SetImgWnd(eCCDName ccdid,HWND hWnd);

public:
	int ShowDlg(eCCDName ccdid,ePRName prid,CBaseMotor* x,CBaseMotor* y , CBaseMotor* z, COutPWM* pLight,
		double cenR=0,double cenX=0,double cenY=0);
	void SetProg( int id );

private:
	CPRTemp* pIns; //6个相机
	CMach_Data* pMachData;
	int m_curProg;
	CBaseMotor* pMtrEpX1;
	CBaseMotor* pMtrEpY1;
	CBaseMotor* pMtrEpX2;
	CBaseMotor* pMtrEpY2;

};

AFX_CLASS_EXPORT extern CIns g_Ins;