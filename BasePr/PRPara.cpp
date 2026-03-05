#include "StdAfx.h"
#include "PRPara.h"

CPR_Data::CPR_Data()
{
	memset(m_iPRPara,0,100*sizeof(int));
	memset(m_dPRPara,0,100*sizeof(double));
}

CPR_Data::~CPR_Data()
{

}

void CPR_Data::Load( FILE* pFile )
{
	fread(&m_iPRPara,sizeof(m_iPRPara),1,pFile);
	fread(&m_dPRPara,sizeof(m_dPRPara),1,pFile);
}

void CPR_Data::Save( FILE* pFile )
{
	fwrite(&m_iPRPara,sizeof(m_iPRPara),1,pFile);
	fwrite(&m_dPRPara,sizeof(m_dPRPara),1,pFile);
}

void CPR_Data::SetPRPara( ePRPara id, int val )
{	
	m_iPRPara[id] = val;
}

int CPR_Data::GetPRPara( ePRPara id )
{
	return m_iPRPara[id];
}

void CPR_Data::SetPRParaF( ePRParaF id, double para_val )
{
	m_dPRPara[id] = para_val;
}

double CPR_Data::GetPRParaF( ePRParaF id )
{
	return m_dPRPara[id];
}



CIns_Data::CIns_Data()
{
	memset(m_insPara,0,100*sizeof(int));
	memset(m_dInsPara,0,100*sizeof(double));
}

CIns_Data::~CIns_Data()
{

}

void CIns_Data::Load( FILE* pFile )
{
	fread(&m_insPara,sizeof(m_insPara),1,pFile);
	fread(&m_dInsPara,sizeof(m_dInsPara),1,pFile);
}

void CIns_Data::Save( FILE* pFile)
{
	fwrite(&m_insPara,sizeof(m_insPara),1,pFile);
	fwrite(&m_dInsPara,sizeof(m_dInsPara),1,pFile);
}

void CIns_Data::SetInsPara( eInsPara id, int val )
{
	m_insPara[id] = val;
}

int CIns_Data::GetInsPara( eInsPara id )
{
	return m_insPara[id];
}

void CIns_Data::SetInsParaF( eInsParaF id, double para_val )
{
	m_dInsPara[id] = para_val;
}

double CIns_Data::GetInsParaF( eInsParaF id )
{
	return m_dInsPara[id];
}



CMach_Data::CMach_Data()
{
	Clear();
}

CMach_Data::~CMach_Data()
{

}

void CMach_Data::Load( FILE* pFile )
{
	fread(&m_iMachPara,sizeof(m_iMachPara),1,pFile);
	fread(&m_dMachPara,sizeof(m_dMachPara),1,pFile);
}

void CMach_Data::Save( FILE* pFile )
{
	fwrite(&m_iMachPara,sizeof(m_iMachPara),1,pFile);
	fwrite(&m_dMachPara,sizeof(m_dMachPara),1,pFile);
}

void CMach_Data::Clear()
{
	memset(m_iMachPara,0,100*sizeof(int));
	memset(m_dMachPara,0,100*sizeof(double));
}

void CMach_Data::SetMachPara(enum  eMachParaI id, int val )
{
	m_iMachPara[id] = val;
}

int CMach_Data::GetMachPara(enum  eMachParaI id )
{
	return m_iMachPara[id];
}

void CMach_Data::SetMachParaF(enum  eMachParaF id, double para_val )
{
	m_dMachPara[id] = para_val;
}

double CMach_Data::GetMachParaF(enum  eMachParaF id )
{
	return m_dMachPara[id];
}
