#include "stdafx.h"
#include "ins.h"
#include "DlgInsSet.h"
#include "MilSystem.h"

CMILSystem d_MilSystem;
CIns g_Ins;
int g_CurPrg = 0;

BOOL MakeFolder(CString lPath)
{
	CFileFind find;
	if(!find.FindFile(lPath))
	{
		::SHCreateDirectoryEx(0,lPath,NULL);
		find.Close();
		return FALSE;
	}
	find.Close();
	return TRUE;
}

CString GetAppFolder()
{	
	CString csFolder;

	TCHAR szFileName[MAX_PATH];
	memset(szFileName, 0, sizeof(szFileName));

	DWORD dwLength = ::GetModuleFileName(AfxGetInstanceHandle(), szFileName, MAX_PATH);

	szFileName[dwLength] = _T('\0');
	csFolder = szFileName;

	int iPos = csFolder.ReverseFind(_T('\\'));
	ASSERT(iPos != -1);

	return csFolder.Left(iPos + 1);
}


CIns::CIns(void)
{
	m_curProg = -1;
	pIns = new CPRTemp[eCCD_END];
	ASSERT(pIns);
	pMachData = new CMach_Data[eCCD_END];
	ASSERT(pMachData);

	pMtrEpX1=NULL;
	pMtrEpY1=NULL;
	pMtrEpX2=NULL;
	pMtrEpY2=NULL;

}


CIns::~CIns(void)
{
	if (pIns)
	{
		delete [] pIns;
		pIns = NULL;
	}
	if (pMachData)
	{
		delete [] pMachData;
		pMachData = NULL;
	}
}



int CIns::Init(int cam,int nBand)
{
	d_MilSystem.InitMIL();
	for (int i=0;i<eCCD_END;i++)// id=eCCD_END*cam+i [2022-11-2 Pizhufan]
	{
		pIns[i].SetInsID(i);
		pIns[i].Init(cam,nBand);
	}
	return 1;
}

int CIns::Exit()
{
	for (int i=0;i<eCCD_END;i++)
	{
		pIns[i].Exit();
	}
	d_MilSystem.ExitMIL();
	return 1;
}

int CIns::SetPara( eCCDName ccdid,ePRName prid,ePRPara para,int value )
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	pIns[ccdid].SetPrPara(prid,para,value);
	return 1;
}



int CIns::GetPara( eCCDName ccdid,ePRName prid,ePRPara para )
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	return pIns[ccdid].GetPrPara(prid,para);
}


int CIns::SetParaF( eCCDName ccdid,ePRName prid,ePRParaF para,double value )
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	pIns[ccdid].SetPrParaF(prid,para,value);
	return 1;
}

double CIns::GetParaF( eCCDName ccdid,ePRName prid,ePRParaF para )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0;
	}
	return pIns[ccdid].GetPrParaF(prid,para);
}

int CIns::SetPara( enum eCCDName ccdid,enum eMachParaI para,int value )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0;
	}
	pMachData[ccdid].SetMachPara(para,value);
	return 1;
}
int CIns::GetPara( enum eCCDName ccdid,enum eMachParaI para )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0;
	}
	return pMachData[ccdid].GetMachPara(para);
}

int CIns::SetParaF( enum eCCDName ccdid,enum eMachParaF para,double value )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0;
	}
	pMachData[ccdid].SetMachParaF(para,value);
	return 1;
}


double CIns::GetParaF( enum eCCDName ccdid,enum eMachParaF para )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0;
	}
	return pMachData[ccdid].GetMachParaF(para);
}


int CIns::GetImageBuf( eCCDName ccdid,PBYTE pBuf )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0;
	}
	return pIns[ccdid].GetImageBuf(pBuf);
}

int CIns::GetImageBufDirect(eCCDName ccdid, PBYTE pBuf)
{
	if (ccdid < 0 || ccdid >= eCCD_END)
	{
		return 0;
	}
	return pIns[ccdid].GetImageBufDirect(pBuf);
}

int CIns::SaveImg(eCCDName ccdid)
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return 0 ;
	}
	return pIns[ccdid].SaveImg();
}

void CIns::SetCCDPara( eCCDName ccdid)
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return ;
	}
	return pIns[ccdid].SetCCDPara();
}

int CIns::SetTrigMode(  eCCDName ccdid,int mode )
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return -1;
	}
	return pIns[ccdid].SetTrigMode(mode);
}

int CIns::SoftTrig( eCCDName ccdid)
{
	if (ccdid <0 || ccdid >= eCCD_END )
	{
		return -1;
	}
	return pIns[ccdid].SoftTrig();
}

int CIns::GetImageOk(eCCDName ccdid)
{
	if (ccdid < 0 || ccdid >= eCCD_END)
	{
		return 0;
	}
	return pIns[ccdid].GetImageOk();
}

int CIns::WaitImageOk(eCCDName ccdid)
{
	if (ccdid < 0 || ccdid >= eCCD_END)
	{
		return 0;
	}
	return pIns[ccdid].WaitImageOk();
}

int CIns::Create( eCCDName ccdid,ePRName prid )
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	return pIns[ccdid].Create(prid);
}

int CIns::EditMod( eCCDName ccdid,ePRName prid )
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	return pIns[ccdid].EditMod(prid);
}

int CIns::DoSerach( eCCDName ccdid,ePRName prid )
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	return pIns[ccdid].DoSerach(prid);
}

int CIns::GetResult( eCCDName ccdid,ePRName prid,double* score,double* posx,double* posy,double* angle,double* time )
{
	*score = 0;
	*posx = 0;
	*posy = 0;
	*angle = 0;
	*time = 0;
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	return pIns[ccdid].GetResult(prid,score,posx,posy,angle,time);
}

int CIns::GetResult(eCCDName ccdid,ePRName prid,int* num,double* score,double* posx,double* posy,double* angle,double* time)
{
	if (ccdid < 0 || ccdid >=  eCCD_END || prid < 0 || prid >=ePR_END)
	{
		return 0;
	}
	return pIns[ccdid].GetResult(prid,num,score,posx,posy,angle,time);
}

void CIns::GetTpBuf( eCCDName ccdid,ePRName prid,PBYTE pBuf )
{
	if (ccdid < 0 || ccdid >= eCCD_END) 
	{
		return ;
	}
	return pIns[ccdid].GetTpBuf(prid,pBuf);
}

void CIns::SetImgNum( eCCDName ccdid,int num )
{
	if (ccdid < 0 || ccdid >= eCCD_END) 
	{
		return ;
	}
	return pIns[ccdid].SetImgNum(num);
}

void CIns::SetImgWnd( eCCDName ccdid,HWND hWnd )
{
	if (ccdid < 0 || ccdid >= eCCD_END) 
	{
		return ;
	}
	return pIns[ccdid].SetImgWnd(hWnd);
}

int CIns::SetPara(eCCDName ccdid,eInsPara para,int value)
{
	if (ccdid < 0 || ccdid >= eCCD_END) 
	{
		return 0;
	}
	pIns[ccdid].SetInsPara(para,value);
	return 1;
}

int CIns::GetPara(eCCDName ccdid,eInsPara para)
{
	if (ccdid < 0 || ccdid >= eCCD_END)
	{
		return 0;
	}
	return pIns[ccdid].GetInsPara(para);
}

int CIns::SetParaF(eCCDName ccdid,eInsParaF para,double value)
{
	if (ccdid < 0 || ccdid >= eCCD_END)
	{
		return 0;
	}
	return pIns[ccdid].SetInsParaF(para,value);
}

double CIns::GetParaF(eCCDName ccdid,eInsParaF para)
{
	if (ccdid < 0 || ccdid >= eCCD_END)
	{
		return 0;
	}
	return pIns[ccdid].GetInsParaF(para);
}

int CIns::Load()
{
	if (m_curProg == -1)
	{
		return -1;
	}
	g_CurPrg = m_curProg;
	FILE* pFile;
	char name[255];
	sprintf(name, "%s\\prdata\\prdata%03d.dat", GetAppFolder(),m_curProg);
	pFile = fopen(name,"rb");
	if (!pFile)
	{
		return -1;
	}
	for (int i=0;i<eCCD_END;i++)
	{
		pIns[i].Load(pFile);
	}
	fclose(pFile);
	return 0;
}

int CIns::Save()
{
	if (m_curProg == -1)
	{
		return -1;
	}
	FILE* pFile;
	char name[255];
	sprintf(name, "%s\\prdata", GetAppFolder());
	MakeFolder(name);
	sprintf(name,"%s\\prdata%03d.dat",name,m_curProg);
	pFile = fopen(name,"wb");
	if (!pFile)
	{
		return -1;
	}
	for (int i=0;i<eCCD_END;i++)
	{
		pIns[i].Save(pFile);
	}
	fclose(pFile);
	return 0;
}

int CIns::LoadMach()
{
	FILE* pFile;
	char name[255];
	sprintf(name, "%s\\prdata", GetAppFolder());
	MakeFolder(name);
	sprintf(name, "%s\\prdata\\PrMach.dat", GetAppFolder());
	pFile = fopen(name,"rb");
	if (!pFile)
	{
		for (int i=0;i<eCCD_END;i++)
		{
			pMachData[i].Clear();
		}
		return -1;
	}
	for (int i=0;i<eCCD_END;i++)
	{
		pMachData[i].Load(pFile);
	}
	fclose(pFile);
	return 0;
}

int CIns::SaveMach()
{
	FILE* pFile;
	char name[255];
	sprintf(name, "%s\\prdata", GetAppFolder());
	MakeFolder(name);
	sprintf(name, "%s\\prdata\\PrMach.dat", GetAppFolder());
	pFile = fopen(name,"wb");
	if (!pFile)
	{
		return -1;
	}
	for (int i=0;i<eCCD_END;i++)
	{
		pMachData[i].Save(pFile);
	}
	fclose(pFile);
	return 0;
}

void CIns::SetEpMtr(CBaseMotor* x1,CBaseMotor* y1, CBaseMotor* x2, CBaseMotor* y2)
{
	pMtrEpX1 = x1;
	pMtrEpY1 = y1;
	pMtrEpX2 = x2;
	pMtrEpY2 = y2;
}

int CIns::ShowDlg(eCCDName ccdid,ePRName prid,CBaseMotor* x,CBaseMotor* y , CBaseMotor* z, COutPWM* pLight,double cenR,double cenX,double cenY)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	DlgInsSet dlg;
	dlg.SetEpMtr(pMtrEpX1,pMtrEpY1,pMtrEpX2,pMtrEpY2);
	dlg.SetID(ccdid,prid,x,y,z,pLight,cenR,cenX,cenY);
	int rt = dlg.DoModal();
	return rt;
}

void CIns::SetProg( int id )
{
	//id = 1;// 样本不跟随程序走
	if (m_curProg != id)
	{
		m_curProg= id;
	}
	m_curProg= id;
	g_CurPrg = id;
}
