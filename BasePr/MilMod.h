#pragma once
#include "MilBlob.h"

class CMilMod
{
public:
	CMilMod();
	~CMilMod();
public:
	int Init();
	int Exit();
	PBYTE GetBufferPtr();
	int PreProcess();
	int Create(BOOL bLoad = FALSE);
	int EditMod();
	int DoSearch();
	int GetResult(double* score,double* posx,double* posy,double* angle,double* time);
	int GetResult(int* num,double* score,double* posx,double* posy,double* angle,double* time); 
	void GetTpBuf(PBYTE pBuf);

	int Save(FILE* pFile);
	int Load(FILE* pFile);
public:
	int SetModSize(int x,int y,int w,int h);
	int SetRoiSize(int x,int y,int w,int h);
	int SetScore(int score);
	int SetId(int ccdid,int prid);
	int SetSerachNum(int num);
	int SetAngle(int angle);
	int SetCentOff(int x, int y);

	void SaveMod();
	void LoadMod();
	void SaveImage();
private: //mil参数
	MIL_ID  SrhImage; //search image buffer
	MIL_ID	PRTp;    //模板ID
	MIL_ID	PRResult; //查找ID
	MIL_ID  PRTpImg;   //100*100
	MIL_ID  SavImage;
	CMSZCamera* pCamera;
	BYTE pImageBuf[CCD_W*CCD_H];
	BYTE pRegImgBuf[CCD_W*CCD_H];
	BYTE TPImgBuf[100*100];
private: //参数
	int m_dx,m_dy,dw,dh; //模型大小
	int roiX,roiY,roiW,roiH; //roi大小
	int imageW,imageH;//图像大小
	int SreachNum; //查找个数
	int angleMin,angleMax; //角度范围
	int AccepScore;			//可接受分数
	int CertainScore;		//确定分数

	int centOffX, centOffY;
	
	int bCreated;

	long ResultNum;			//识别个数
	int    findTime;

	double TarGetetScore[100];
	double PRScore[100];
	double PRposx[100];
	double PRposy[100];
	double PRangle[100];

	//判定后的
	double PRScore2[100];
	double PRposx2[100];
	double PRposy2[100];
	double PRangle2[100];
	long   ResultNum2;
	CCpuTimer tm;

	BOOL m_bSaveImage;

	int m_ccdid,m_prid;

private:
	CMilBlob* pMilBlob;
	BOOL m_bEnableBlob;
	int m_iBlobOffX;
	int m_iBlobOffY;
	int m_iThreashold;
	int m_iBlobArea;
public:
	void SetEnableBlob(BOOL enable) { m_bEnableBlob = enable; }
	void SetBlobOff(int offx, int offy)
	{
		m_iBlobOffX = offx;
		m_iBlobOffY = offy;
	}
	void SetBlobArea(int area)
	{
		m_iBlobArea = area;
	}
	void SetBlobThreshold(int threshold)
	{
		m_iThreashold = threshold;
	}

};