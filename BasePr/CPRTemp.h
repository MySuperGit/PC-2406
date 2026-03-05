#pragma once
#include "PRPara.h"

#include "MilPattern.h"
#include "MilMod.h"

//同一个相机的PR
class CPRTemp
{
public:
	CPRTemp();
	~CPRTemp();
	 
public:
	int SetInsID(int id);
	int Init(int cam,int nBand);
	int Exit();

	int Save(FILE* pFile);
	int Load(FILE* pFile);

	int SetPrPara(ePRName prid,ePRPara para,int value);
	int GetPrPara(ePRName prid,ePRPara para);

	int SetPrParaF(ePRName prid,ePRParaF para,double value);
	double GetPrParaF(ePRName prid,ePRParaF para);

	int SetInsPara(eInsPara para,int value);
	int GetInsPara(eInsPara para);

	int SetInsParaF(eInsParaF para,double value);
	double GetInsParaF(eInsParaF para);

public:
	void PutImageBuf(ePRName prid);
	void SetModSize();
	void SetRoiSize();
	int GetImageBuf(PBYTE pBuf);
	int GetImageBufDirect(PBYTE pBuf);
	void SetCCDPara();
	int SetTrigMode(int mode);
	int SoftTrig();
	void SetPrSettings(ePRName prid);
	int GetImageOk();
	int WaitImageOk();

	int Create(ePRName prid);//创建模板
	int EditMod(ePRName prid);
	int DoSerach(ePRName prid);
	int GetResult(ePRName prid,double* score,double* posx,double* posy,double* angle,double* time);
	int GetResult(ePRName prid,int* num,double* score,double* posx,double* posy,double* angle,double* time);
	void GetTpBuf(ePRName prid,PBYTE pBuf);

	int SaveImg();
	void SetImgNum(int num);
	void SetImgWnd(HWND hWnd);

private:
	//检测序号1:点胶，2固晶筛盘，3固晶，4点胶2,5跳线筛盘，6贴跳线
	int m_InsNum;	
	int m_Exps;
	int m_Gain;
	int m_Ligth;
	
	CPR_Data*   pPrData;
	CMSZCamera* pCamera;
	CMilPat*    pMilPat;// 灰度
	CMilMod*    pMilMod;// 几何
	CIns_Data*  pInsData;
};