#include "StdAfx.h"
#include "CPRTemp.h"

CPRTemp::CPRTemp()
{
	pCamera = new CMSZCamera();
	ASSERT(pCamera);
	pPrData = new CPR_Data[ePR_END];
	ASSERT(pPrData);
	pMilPat = new CMilPat[ePR_END];
	ASSERT(pMilPat);
	pMilMod = new CMilMod[ePR_END];
	ASSERT(pMilMod);
	pInsData = new CIns_Data();
	ASSERT(pInsData);
}

CPRTemp::~CPRTemp()
{
	if (pPrData)
	{
		delete [] pPrData;
		pPrData = NULL;
	}
	if (pCamera)
	{
		delete pCamera;
		pCamera = NULL;
	}
	if (pMilPat)
	{
		delete [] pMilPat;
		pMilPat = NULL;
	}
	if (pMilMod)
	{
		delete [] pMilMod;
		pMilMod = NULL;
	}
	if (pInsData)
	{
		delete pInsData;
		pInsData = NULL;
	}
}

int CPRTemp::SetInsID(int id)
{
	if (id < 0 || id > eCCD_END)
	{
		return 0;
	}
	m_InsNum = id;
	return 1;
}

int CPRTemp::Init(int cam, int nBand)
{
	for (int i=0;i<ePR_END;i++)
	{
		pMilPat[i].Init();
		pMilMod[i].Init();
	}
	int id = m_InsNum + eCCD_END*cam;
	pCamera->Create(nBand);
	pCamera->SetID(id);
	pCamera->Init();
	
	return 1;
}

int CPRTemp::Exit()
{
	for (int i=0;i<ePR_END;i++)
	{
		pMilPat[i].Exit();
		pMilMod[i].Exit();
	}
	pCamera->Exit();
	return 1;
}

int CPRTemp::Save( FILE* pFile )
{
	//先保存整体
	pInsData->Save(pFile);
	//参数数据
	for (int i=0;i<ePR_END;i++)
	{
		pPrData[i].Save(pFile);		
	}
	for (int i=0;i<ePR_END;i++)
	{
		if (pPrData[i].GetPRPara(ePATCREATED))
		{
			pMilPat[i].Save(pFile);		
			pMilMod[i].Save(pFile);
		}
	}	
	return 1;
}

int CPRTemp::Load( FILE* pFile )
{
	pInsData->Load(pFile);
	SetCCDPara();// 针对的是相机，不是样本  [2023-1-9 Pizhufan]

	for (int i=0;i<ePR_END;i++)
	{
		pPrData[i].Load(pFile);		
	}
	for (int i=0;i<ePR_END;i++)
	{
		if (pPrData[i].GetPRPara(ePATCREATED))
		{
			pMilPat[i].Load(pFile);
			pMilMod[i].Load(pFile);
			SetPrSettings((ePRName)i);
			//SetCCDPara();
			pMilPat[i].Create(TRUE);
			pMilMod[i].Create(TRUE);
		}
	}
	return 1;
}

int CPRTemp::SetPrPara( ePRName prid,ePRPara para,int value )
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	pPrData[prid].SetPRPara(para,value);
	SetPrSettings(prid);
	return 1;
}

int CPRTemp::GetPrPara( ePRName prid,ePRPara para )
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	return pPrData[prid].GetPRPara(para);
}

int CPRTemp::SetPrParaF( ePRName prid,ePRParaF para,double value )
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	pPrData[prid].SetPRParaF(para,value);
//	SetPrSettings(prid);
	return 1;
}

double CPRTemp::GetPrParaF( ePRName prid,ePRParaF para )
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	return pPrData[prid].GetPRParaF(para);
}

int CPRTemp::SetInsPara(eInsPara para,int value )
{
	 pInsData->SetInsPara(para,value);
	 return 1;
}

int CPRTemp::GetInsPara(eInsPara para )
{
	return pInsData->GetInsPara(para);
}

int CPRTemp::SetInsParaF(eInsParaF para,double value )
{
	 pInsData->SetInsParaF(para,value);
	 return 1;
}

double CPRTemp::GetInsParaF(eInsParaF para )
{
	return pInsData->GetInsParaF(para);
}

void CPRTemp::PutImageBuf( ePRName prid )
{
	if (GetPrPara(prid,eFINDMODE) == 0)
	{
		pCamera->GetImageBuf(pMilPat[prid].GetBufferPtr());
	}
	else
	{
		pCamera->GetImageBuf(pMilMod[prid].GetBufferPtr());
	}
	
}

int CPRTemp::GetImageBuf( PBYTE pBuf )
{
	return pCamera->GetImageBuf(pBuf);
}

int CPRTemp::GetImageBufDirect(PBYTE pBuf)
{
	return pCamera->GetImageBufDirect(pBuf);
}

void CPRTemp::SetCCDPara()
{
	int exp,gain;
	exp = GetInsPara(eEXPOUSRE);
	gain = GetInsPara(eGAIN);
	pCamera->SetCCDPara(exp,gain);
}

int CPRTemp::SetTrigMode( int mode )
{
	return pCamera->SetTrigMode(mode);
}

int CPRTemp::SoftTrig()
{
	return pCamera->SoftTrig();
}

int CPRTemp::GetImageOk()
{
	return pCamera->GetImageOk();
}

int CPRTemp::WaitImageOk()
{
	return pCamera->WaitImageOk();
}

void CPRTemp::SetPrSettings( ePRName prid )
{
	int x,y,w,h;
	//先设置中心偏移
	x = GetPrPara(prid, eCENTOFFX);
	y = GetPrPara(prid, eCENTOFFY);
	pMilPat[prid].SetCentOff(x, y);
	pMilMod[prid].SetCentOff(x, y);

	x = (CCD_W-GetPrPara(prid,eMODWIDTH))/2;
	y = (CCD_H-GetPrPara(prid,eMODHEIGHT))/2;
	w = GetPrPara(prid,eMODWIDTH);
	h = GetPrPara(prid,eMODHEIGHT);
	pMilPat[prid].SetModSize(x,y,w,h);
	pMilMod[prid].SetModSize(x,y,w,h);

	x = (CCD_W-GetPrPara(prid,eROIWIDTH))/2;
	y = (CCD_H-GetPrPara(prid,eROIHEIGHT))/2;
	w = GetPrPara(prid,eROIWIDTH);
	h = GetPrPara(prid,eROIHEIGHT);
	pMilPat[prid].SetRoiSize(x,y,w,h);
	pMilMod[prid].SetRoiSize(x,y,w,h);

	int score = GetPrPara(prid,eSCORE);
	pMilPat[prid].SetScore(score);
	pMilMod[prid].SetScore(score);

	pMilPat[prid].SetId(m_InsNum,prid);
	pMilMod[prid].SetId(m_InsNum,prid);

	int SearchNum = 1;
	if (m_InsNum == (int)eCCD_WF1 || m_InsNum == (int)eCCD_WF2)
	{
		SearchNum = 100;
	}
	pMilPat[prid].SetSerachNum(SearchNum);
	pMilMod[prid].SetSerachNum(SearchNum);

	//晶圆的角度检测
	if ((m_InsNum == (int)eCCD_WF1 && prid == ePR_ALG1) 
		|| (m_InsNum == (int)eCCD_WF2 && prid == ePR_ALG1))
	{
		pMilPat[prid].SetAngle(90);
		pMilMod[prid].SetAngle(90);
	}

	pMilPat[prid].SetEnableBlob(GetPrPara(prid, eENABLE_BLOB));
	pMilPat[prid].SetBlobOff(GetPrPara(prid, eBLOB_OFF_X), GetPrPara(prid, eBLOB_OFF_Y));
	pMilPat[prid].SetBlobArea(GetPrPara(prid, eBLOB_MIN_AREA));
	pMilPat[prid].SetBlobThreshold(GetPrPara(prid, eBLOB_THRESHOLD));

	pMilMod[prid].SetEnableBlob(GetPrPara(prid,eENABLE_BLOB));
	pMilMod[prid].SetBlobOff(GetPrPara(prid, eBLOB_OFF_X), GetPrPara(prid, eBLOB_OFF_Y));
	pMilMod[prid].SetBlobArea(GetPrPara(prid, eBLOB_MIN_AREA));
	pMilMod[prid].SetBlobThreshold(GetPrPara(prid, eBLOB_THRESHOLD));
	return;
}



int CPRTemp::Create(ePRName prid)//创建模板
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	PutImageBuf(prid);
	SetPrSettings(prid);
	int bCreated1 = pMilPat[prid].Create();
	SetPrPara(prid,ePATCREATED,bCreated1);
	int bCreated2 = pMilMod[prid].Create();
	SetPrPara(prid,eMODCREATED,bCreated2);
	return GetPrPara(prid,eFINDMODE)?bCreated2:bCreated1;
}

int CPRTemp::EditMod( ePRName prid )
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	if (GetPrPara(prid,eFINDMODE) == 0)
	{
		return 0;
	}
	return pMilMod[prid].EditMod();
}

int CPRTemp::DoSerach(ePRName prid)
{
	if (prid < 0|| prid >= ePR_END)
	{
		return 0;
	}
	PutImageBuf(prid);
	int rtn = 0;
	if (GetPrPara(prid,eFINDMODE) == 0)
	{
		rtn = pMilPat[prid].DoSearch();
	}
	else
	{
		rtn = pMilMod[prid].DoSearch();
	}
	return rtn;
}

int CPRTemp::GetResult(ePRName prid,double* score,double* posx,double* posy,double* angle,double* time)
{
	*score = 0;
	*posx = 0;
	*posy = 0;
	*angle = 0;
	*time = 0;
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	int rtn = 0;
	if (GetPrPara(prid,eFINDMODE) == 0)
	{
		rtn = pMilPat[prid].GetResult(score,posx,posy,angle,time);
	}
	else
	{
		rtn = pMilMod[prid].GetResult(score,posx,posy,angle,time);
	}
	return rtn;
}

int CPRTemp::GetResult(ePRName prid,int* num,double* score,double* posx,double* posy,double* angle,double* time)
{
	if (prid < 0 || prid >= ePR_END)
	{
		return 0;
	}
	int rtn = 0;
	if (GetPrPara(prid,eFINDMODE) == 0)
	{
		rtn = pMilPat[prid].GetResult(num,score,posx,posy,angle,time);
	}
	else
	{
		rtn = pMilMod[prid].GetResult(num,score,posx,posy,angle,time);
	}
	return rtn;
}

void CPRTemp::GetTpBuf(ePRName prid, PBYTE pBuf )
{
	if (prid < 0 || prid >= ePR_END)
	{
		return ;
	}

	if (GetPrPara(prid,eFINDMODE) == 0)
	{
		pMilPat[prid].GetTpBuf(pBuf);
	}
	else
	{
		pMilMod[prid].GetTpBuf(pBuf);
	}
	return ; 
}

int CPRTemp::SaveImg()
{
	pCamera->GetImageBuf(pMilMod[0].GetBufferPtr());
	pMilMod[0].SaveImage();
	return 0;
}

void CPRTemp::SetImgNum( int num )
{
	pCamera->SetImgNum(num);
}

void CPRTemp::SetImgWnd(HWND hWnd)
{
	pCamera->SetImgWnd(hWnd);
}
