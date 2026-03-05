#include "StdAfx.h"
#include "MachineData.h"


//////////////////////////////////////////////////////////////////////////错误
CMachDat g_MachDat;

CMachDat::CMachDat()
{
	memset(&m_iVal,0,MAX_MACH_DATA*sizeof(int));
	memset(&m_dVal,0,MAX_MACH_DATA*sizeof(double));
	memset(&m_iSaveVal, 0, MAX_MACH_DATA * sizeof(int));
	memset(&m_dSaveVal, 0, MAX_MACH_DATA * sizeof(double));
}
	
CMachDat::~CMachDat()
{

}

int CMachDat::Load()
{
	FILE* pFile;
	char name[255];
	sprintf(name, "%s\\para\\MachDat.dat", GetAppFolder());
	pFile = fopen(name, "rb");
	if(!pFile)
		return -1;	
	fread(&m_iVal,sizeof(m_iVal),1,pFile);
	fread(&m_dVal,sizeof(m_dVal),1,pFile);

	std::copy(m_iVal, m_iVal + MAX_MACH_DATA, m_iSaveVal);
	std::copy(m_dVal, m_dVal + MAX_MACH_DATA, m_dSaveVal);

	fclose(pFile);
	return 0;
}	

int CMachDat::Save()
{
	// 数据有变化才保存，减少文件读写防止文件损坏 [06.19 add by PP]
	if (std::equal(m_iVal, m_iVal + MAX_MACH_DATA, m_iSaveVal) &&
		std::equal(m_dVal, m_dVal + MAX_MACH_DATA, m_dSaveVal))
	{
		return 0;
	}

	// 数据有变化，同步到Save数组中
	std::copy(m_iVal, m_iVal + MAX_MACH_DATA, m_iSaveVal);
	std::copy(m_dVal, m_dVal + MAX_MACH_DATA, m_dSaveVal);

	FILE* pFile;
	char name[255];
	sprintf(name, "%s\\para", GetAppFolder());
	MakeFolder(name);
	sprintf(name, "%s\\MachDat.dat",name);

	pFile = fopen(name, "wb");
	if (!pFile)
	{
		return -1;
	}
	fwrite(&m_iVal,sizeof(m_iVal),1,pFile);
	fwrite(&m_dVal,sizeof(m_dVal),1,pFile);
	fclose(pFile);
	return 0;
}

int CMachDat::GetPageXPara(enum MachID id, int nTabID)
{
	return GetPara(MachID(id + 50 * nTabID));
}

void CMachDat::SetPageXPara(enum MachID id, int val, int nTabID)
{
	SetPara(MachID(id + 50 * nTabID), val);
}

int CMachDat::GetPara(enum MachID id)
{
	ASSERT(id >= 0 && id < MAX_MACH_DATA);
	return m_iVal[id];
}
	
int CMachDat::GetPara(enum MachID id,int&val)
{
	ASSERT(id >= 0 && id < MAX_MACH_DATA);
	val= m_iVal[id];
	return 0;
}

double CMachDat::GetWfPara(enum MachIdF id, int nTabID)
{
	return GetParaF(MachIdF(id + 50 * nTabID));
}

void CMachDat::SetWfPara(enum MachIdF id, double val, int nTabID)
{
	SetParaF(MachIdF(id + 50 * nTabID), val);
}

void  CMachDat::SetPara(enum MachID id,int val)
{
	ASSERT(id >= 0 && id < MAX_MACH_DATA);
	m_iVal[id] = val;
	return ;
}

void CMachDat::GetParaF(enum MachIdF id,double &val)
{
	ASSERT(id >= 0 && id < MAX_MACH_DATA);
	val = m_dVal[id];
	return;
}
	
double CMachDat::GetParaF( enum MachIdF id)
{
	ASSERT(id >= 0 && id < MAX_MACH_DATA);
	return m_dVal[id];
}

void CMachDat::SetParaF(enum MachIdF id,double val)
{
	ASSERT(id >= 0 && id < MAX_MACH_DATA);
	m_dVal[id] = val;
	return;
}
