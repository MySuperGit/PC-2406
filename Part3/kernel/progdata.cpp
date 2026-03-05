#include "stdafx.h"
#include <direct.h>
#include <math.h>
#include "progdata.h"

static char s_prog_path[30]=".\\product";
static char s_ProgMa[30]=".\\ParaMa";


ProgInfo_Blk g_ProgInfo[PROG_TOTAL];


CProgData g_ProgDataBd(PRO_WH1); //A固晶
CProgData g_ProgDataBd_B(PRO_WH2); //B固晶
CProgData g_ProgDataEp(PRO_EP1); //点胶B
CProgData g_ProgDataWf1(PRO_WF1); //A晶圆
CProgData g_ProgDataWf_B(PRO_WF2); //B晶圆
CProgData g_ProgBdRc(PRO_RC);

int GetProgInfo(int prg_no, ProgInfo_Blk& ProgInfo,int sub_id)
{
	//外部调用（for循环）获取所有程式的信息
	if (prg_no < 0) return 0;

	ProgInfo.prg = prg_no;
	char file_name[255];
	FILE* pFile;

	sprintf(file_name, "%s\\%03d_%03d.prg", s_prog_path, prg_no,sub_id);
	pFile = fopen(file_name, "rb");
	if(!pFile)
	{
		return 0;	
	}
	int no = 0;
	fread(&no, sizeof(int), 1, pFile);
//	ASSERT(no==prg_no);



	int len = 0;
	fread(&len, sizeof(int), 1, pFile);
	if(len>0)
	{
		fread(ProgInfo.name, sizeof(char), len, pFile);
	}
	ProgInfo.name[len] = 0;
	fread(&ProgInfo.group_total, sizeof(int), 1, pFile);
	fread(&ProgInfo.pos_total, sizeof(int), 1, pFile);
	fclose(pFile);

	if (0)
	{
		CFileFind ff;
		CTime time;
		CString stname;
		stname.Format(_T(".\\product\\%03d_%03d.prg"),prg_no,sub_id);
		if(ff.FindFile(stname))
		{
			ff.GetLastWriteTime(time);
			CString str;
			str.Format(_T("%02d.%02d/%04d %02d:%02d:%02d"), 
				time.GetMonth(), time.GetDay(), time.GetYear(),
				time.GetHour(), time.GetMinute(), time.GetSecond());

			sprintf(ProgInfo.lasttime,"%s\n",str.GetBuffer(str.GetLength()));
				
		}
		ff.Close();

	}
	return 1;

}

void UpdateCurProcProgInfo()
{
//	return;

	ProgInfo_Blk& CurProcProgInfo = g_ProgInfo[g_SysData.GetCurProcProg()-1];
	CurProcProgInfo.group_total = g_ProgDataBd.GetGroupTotal();
	CurProcProgInfo.pos_total = g_ProgDataBd.GetPosTotal();
	if(strlen(g_ProgDataBd.GetName()))
		strcpy(CurProcProgInfo.name, g_ProgDataBd.GetName());
	else
		CurProcProgInfo.name[0] = 0;

}
///////////////////////////////////
CProgData::CProgData(int subid)
{
	m_nSubID = subid;
	m_iTTFd = 0;
	m_iCurFd = 0;
	m_bOnlyLastGrpDelNum = TRUE;
}
CProgData::~CProgData()
{
}

int CProgData::SetPrgID(int prgid)
{
	d_ParaBlk.no = prgid;
		return 0;
}

int CProgData::DeletFile(int prg)
{
	if (prg < 0) return 0;
	if (prg > PROG_TOTAL) return 0;

	char name[255];
	FILE* pFile=NULL;
	sprintf(name, "%s\\%03d_%03d.prg", s_prog_path, prg,m_nSubID);
	DeleteFile(name);
	return 1;
}


int CProgData::Load(int prg)
{
	Empty();
	//ASSERT(prg>0 && prg<=PROG_TOTAL);

	if (prg < 0) return 0;

	char name[255];
	FILE* pFile;
	sprintf(name, "%s\\%03d_%03d.prg", s_prog_path, prg,m_nSubID);
	pFile = fopen(name, "rb");
	if(!pFile)
	{
		d_ParaBlk.no = prg;
		return 0;	
	}
	fread(&(d_ParaBlk.no), sizeof(int), 1, pFile);
	
	//ASSERT(d_ParaBlk.no==prg);

	Load(pFile);
	fclose(pFile);



	return 1;
}

int CProgData::Save()
{//=
//	g_EpxProgData.SaveParaEpx();

	/*if (GetPosTotal()<=0)
	{
		return -1;
	}*/

	char name[255];
	sprintf(name, "%s", s_prog_path);
	_mkdir(s_prog_path);// 先保证目录的存在

	FILE* pFile;
	sprintf(name, "%s\\%03d_%03d.prg", s_prog_path, d_ParaBlk.no,m_nSubID);
	pFile = fopen(name, "wb");
	if(!pFile)
		return 0;	
	Save(pFile);
	fflush(pFile);
	fclose(pFile);


	//===========================
	sprintf(name, "%s", s_ProgMa);
	_mkdir(s_ProgMa);
	sprintf(name, "%s\\ProgPar_%03d.dat", s_ProgMa,m_nSubID);
	pFile = fopen(name, "wb");
	if(!pFile)
		return 0;	
	fwrite(&d_ProgPara, sizeof(d_ProgPara), 1, pFile);

	fflush(pFile);
	fclose(pFile);


	return 1;
}

int CProgData::SaveParaDB()
{
	if (GetPosTotal()<=0)
	{
		return -1;
	}

	FILE* pFile;

	char name[255];
	sprintf(name, "%s", s_prog_path);
	_mkdir(s_prog_path);// 先保证目录的存在

	sprintf(name, "%s", s_ProgMa);
	_mkdir(s_ProgMa);
	sprintf(name, "%s\\ProgPar_%03d.dat", s_ProgMa,m_nSubID);
	pFile = fopen(name, "wb");
	if(!pFile)
		return 0;	
	fwrite(&d_ProgPara, sizeof(d_ProgPara), 1, pFile);

	fflush(pFile);
	fclose(pFile);

	return 1;
}

int CProgData::LoadParaDB()
{		
//	g_EpxProgData.LoadParaEpx();

	FILE* pFilepp;
	char name[255];
	sprintf(name, "%s\\ProgPar_%03d.dat", s_ProgMa,m_nSubID);
	pFilepp = fopen(name, "rb");
	if(!pFilepp)
		return 0;	
	fread(&d_ProgPara, sizeof(d_ProgPara), 1, pFilepp);
	fclose(pFilepp);

	return 1;	
}
int CProgData::Import(char* file_name)
{
	ASSERT(file_name);
	Empty();
	FILE* pFile;
	pFile = fopen(file_name, "rb");
	if(!pFile)
	{
		return 0;	
	}
	fseek(pFile, sizeof(int), SEEK_SET);//跳过第一个变量表示文件内的程式号
	Load(pFile);
	fclose(pFile);
	return 1;
}
int CProgData::Export(char* file_name)
{
	ASSERT(file_name);
	FILE* pFile;
	pFile = fopen(file_name, "wb");
	if(!pFile)
		return 0;	
	Save(pFile);

	fflush(pFile);
	fclose(pFile);
	return 1;
}
void CProgData::Empty()
{
	//int rt = ::AfxMessageBox("是否删除编程数据3，点击[是]清空数据，[否]返回",MB_YESNO);
	//if (rt!=IDYES)
	//{
	//	return;
	//}

	d_ParaBlk.name[0] = 0;
	d_ParaBlk.base_x = 0;
	d_ParaBlk.base_y = 0;
	d_ParaBlk.base_angle = 0.0;
	d_PosVec.clear();
	d_GroupVec.clear();
	m_Pos[0].x = 0;
	m_Pos[0].y = 0;
	m_Pos[1].x = 0;
	m_Pos[1].y = 0;
	m_Pos[2].x = 0;
	m_Pos[2].y = 0;

	m_GrpPos[0].x = 0;
	m_GrpPos[0].y = 0;
	m_GrpPos[1].x = 0;
	m_GrpPos[1].y = 0;
	m_GrpPos[2].x = 0;
	m_GrpPos[2].y = 0;

	m_row = 0;
	m_col = 0;

	m_GrpRow = 0;
	m_GrpCol = 0;

	m_BdLight = 0;
	m_CalLight = 0;
	m_PkLight = 0;
	memset(d_MachProg.m_iVal,0,MAX_PROG_MACH*sizeof(int));
	memset(d_MachProg.m_fVal,0,MAX_PROG_MACH*sizeof(double));
}

void CProgData::EmptyGroup()
{

	int rt = ::AfxMessageBox("是否删除组群信息1，点击[是]清空数据，[否]返回",MB_YESNO);
	if (rt!=IDYES)
	{
		return;
	}
	d_GroupVec.clear();
}
void CProgData::EmptyPt()
{
	//int rt = ::AfxMessageBox("是否删除点位信息2，点击[是]清空数据，[否]返回",MB_YESNO);
	//if (rt!=IDYES)
	//{
	//	return;
	//}
	d_PosVec.clear();	
}

//set data
void CProgData::SetBaseAlg(int alg1_x, int alg1_y, int alg2_x, int alg2_y)//设置第一个组群的两个对点计算基准点
{
	d_ParaBlk.base_x = (alg1_x + alg2_x)/2;
	d_ParaBlk.base_y = (alg1_y + alg2_y)/2;
	d_ParaBlk.base_angle = atan2(alg2_y-alg1_y+0.0, alg2_x-alg1_x+0.0);
}
void CProgData::AddGroup(int alg1_x, int alg1_y)//增加组群到末尾，偏移值为输入参数和第一个组群的第一个对点的距离
{
	if(GetGroupTotal()==0)
	{
		Group_Blk Grp;
		Grp.Alg1.x = alg1_x;
		Grp.Alg1.y = alg1_y;
		d_GroupVec.push_back(Grp);
		return;
	}
	int x, y, x2, y2;
	GetAlg1(1, x, y);
	GetAlg2(1, x2, y2);
	Group_Blk Grp;
	Grp.Alg1.x = alg1_x;
	Grp.Alg1.y = alg1_y;
	Grp.Alg2.x = alg1_x - x + x2; 
	Grp.Alg2.y = alg1_y - y + y2; 
	d_GroupVec.push_back(Grp);
}
void CProgData::AddGroup(int alg1_x, int alg1_y, int grp_st, int grp_ed)//增加组群到末尾
{
	ASSERT(grp_st<=grp_ed);
	ASSERT(grp_st>0 && grp_st<=GetGroupTotal());
	ASSERT(grp_ed>0 && grp_ed<=GetGroupTotal());

	AddGroup(alg1_x, alg1_y);
	int base_x, base_y;
	GetAlg1(grp_st, base_x, base_y);
	int x, y;
	for(int i=grp_st+1; i<=grp_ed; i++)
	{
		GetAlg1(i, x, y);
		AddGroup(alg1_x+x-base_x, alg1_y+y-base_y);
	}
}
void CProgData::AddGroup(int group, int alg1_x, int alg1_y)//在group后增加组群
{
	ASSERT(group>0 && group<=GetGroupTotal());
	if(group == GetGroupTotal())
	{
		AddGroup(alg1_x, alg1_y);
		return;
	}
	int x, y, x2, y2;
	GetAlg1(1, x, y);
	GetAlg2(1, x2, y2);
	Group_Blk Grp;
	Grp.Alg1.x = alg1_x;
	Grp.Alg1.y = alg1_y;
	Grp.Alg2.x = alg1_x - x + x2; 
	Grp.Alg2.y = alg1_y - y + y2; 
	vector<Group_Blk>::iterator theit = d_GroupVec.begin() + group;	
	d_GroupVec.insert(theit, Grp);
}
void CProgData::DelGroup(int group)
{
	ASSERT(group>0 && group<=GetGroupTotal());
	vector<Group_Blk>::iterator theit = d_GroupVec.begin() + group - 1;	
	d_GroupVec.erase(theit);
}

void CProgData::SetAlg1(int group, int x, int y)//修改对点
{
	ASSERT(group>0 && group<=GetGroupTotal());
	d_GroupVec[group-1].Alg1.x = x;
	d_GroupVec[group-1].Alg1.y = y;
}

void CProgData::SetAlg2(int group, int x, int y)
{
	ASSERT(group>0 && group<=GetGroupTotal());
	d_GroupVec[group-1].Alg2.x = x;
	d_GroupVec[group-1].Alg2.y = y;
}

void CProgData::Set_Modify_GrpAlg1(int group, int x, int y)//修改组群点
{
	ASSERT(group>0 && group<=GetGroupTotal());
	
	int oldx = d_GroupVec[group-1].Alg1.x;
	int oldy = d_GroupVec[group-1].Alg1.y;
	int dd_x = oldx-x;
	int dd_y = oldy-y;

	d_GroupVec[group-1].Alg1.x = x;
	d_GroupVec[group-1].Alg1.y = y;
	
	d_GroupVec[group-1].Alg2.x = d_GroupVec[group-1].Alg2.x+dd_x;
	d_GroupVec[group-1].Alg2.y = d_GroupVec[group-1].Alg2.x+dd_y;


}

void CProgData::AddPos(int x, int y)
{
	Pos_Blk Pos;
	Pos.x = x;
	Pos.y = y;
	d_PosVec.push_back(Pos);
}
void CProgData::AddPos(int x, int y, int pos_st, int pos_ed)
{
	ASSERT(pos_st<=pos_ed);
	ASSERT(pos_st>0 && pos_st<=GetPosTotal());
	ASSERT(pos_ed>0 && pos_ed<=GetPosTotal());

	AddPos(x, y);
	int base_x, base_y;
	GetPos(1, pos_st, base_x, base_y);
	int pos_x, pos_y;
	for(int i=pos_st+1; i<=pos_ed; i++)
	{
		GetPos(1, i, pos_x, pos_y);
		AddPos(x+pos_x-base_x, y+pos_y-base_y);
	}
}
void CProgData::AddPos(int pos, int x, int y)//在pos后增加固晶点
{
	ASSERT(pos>0 && pos<=GetPosTotal());
	Pos_Blk Pos;
	Pos.x = x;
	Pos.y = y;
	if(pos==GetPosTotal())
	{
		d_PosVec.push_back(Pos);
	}
	else
	{
		vector<Pos_Blk>::iterator theit = d_PosVec.begin()+pos;
		d_PosVec.insert(theit, Pos);
	}
}
void CProgData::DelPos(int pos)
{
	ASSERT(pos>0 && pos<=GetPosTotal());

	vector<Pos_Blk>::iterator theit = d_PosVec.begin()+pos-1;
	d_PosVec.erase(theit);
}
void CProgData::SetPos(int pos, int x, int y)//修改固晶点
{
	ASSERT(pos>0 && pos<=GetPosTotal());
	d_PosVec[pos-1].x = x;
	d_PosVec[pos-1].y = y;
}
void CProgData::SetRefAlg(int group, int alg1_x, int alg1_y, int alg2_x, int alg2_y)//在对点找完后设置新找到的对点
{
	ASSERT(group>0 && group<=GetGroupTotal());
	d_GroupVec[group-1].ref_x = (alg1_x + alg2_x)/2;
	d_GroupVec[group-1].ref_y = (alg1_y + alg2_y)/2;
	d_GroupVec[group-1].ref_angle = atan2(alg2_y-alg1_y+0.0, alg2_x-alg1_x+0.0);
}
//get data
int CProgData::GetGroupTotal()
{
	return d_GroupVec.size();
}
int CProgData::GetPosTotal()
{
	return d_PosVec.size();
}

void CProgData::GetAlg1(int group, int& outx, int& outy)//base 1
{
//	ASSERT(group>0 && group<=GetGroupTotal()); //
	ASSERT(group>0 && group<=GetGroupTotal()); //

	
	if (group>GetGroupTotal())
	{
		group = GetGroupTotal();
	}

	if (group<=0)
	{
		outx=0;
		outy=0;
		return ;
	}

	outx = d_GroupVec[group-1].Alg1.x;
	outy = d_GroupVec[group-1].Alg1.y;
}
void CProgData::GetAlg2(int group, int& outx, int& outy)	
{
//	ASSERT(group>0 && group<=GetGroupTotal());
	ASSERT(group>0 && group<=GetGroupTotal());
	
	if (group>GetGroupTotal())
	{
		group = GetGroupTotal();
	}

	if (group<=0)
	{
		outx=0;
		outy=0;
		return ;
	}

	outx = d_GroupVec[group-1].Alg2.x;
	outy = d_GroupVec[group-1].Alg2.y;
}

void CProgData::GetPos(int group, int pt, int& out_x, int& out_y)//base 1
{
	ASSERT(group>0 && group<=GetGroupTotal());
	ASSERT(pt>0 && pt<=GetPosTotal());
	out_x=0;
	out_y=0;
	
	if (GetPosTotal() <= 0)
	{
		return;
	}

	if (pt>GetPosTotal())
	{
		pt = GetPosTotal();
	}


	if (pt<=0)
	{
		return;
	}

	int x = d_PosVec[pt-1].x;
	int y = d_PosVec[pt-1].y;
	if(group==1)
	{
		out_x = x;
		out_y = y;
	}
	else
	{
		int x1, y1, x2, y2;
		GetAlg1(1, x1, y1);
		GetAlg1(group, x2, y2);
		out_x = x + x2- x1;
		out_y = y + y2 - y1;
	}
}

BOOL CProgData::IsDisabledPt(int group, int pt)
{
	if (pt > GetPosTotal() || group > GetGroupTotal())
	{
		return TRUE;
	}

	if (m_iDelLastNum > 0)
	{
		int iPosTotal = 0;
		int nCurPos = 0;
		if (m_bOnlyLastGrpDelNum)// 只删除最后一组的点数
		{
			iPosTotal = GetGroupTotal() * GetPosTotal() - m_iDelLastNum;// 总点数
			nCurPos = (group - 1) * GetPosTotal() + pt;// 当前点数
		}
		else// 每一组都需要删除最后点数
		{
			iPosTotal = GetPosTotal() - m_iDelLastNum;// 总点数
			nCurPos = pt;// 当前点数
		}

		if (nCurPos > iPosTotal)
		{
			return TRUE;
		}
	}
	
	return FALSE;
}

//
//
//void CProgData::GetTempPos()
//{	
//	d_AllPosVec_temp.clear();
//	
//	
//	int x=0;
//	int y=0;
//	Pos_Blk Pos;
//	
//	for (int bt=1; bt <= g_ProgDataBd.GetPosTotal(); bt++)
//	{				
//		GetAdjPos(1, bt, x, y);
//		
//		Pos.x = x;
//		Pos.y = y;
//		
//		d_AllPosVec_temp.push_back(Pos);
//	}
//	
//	
//}
//
//void CProgData::SetTempPos(int x, int y)
//{	
//	d_AllPosVec_temp.clear();	
//	
//	int a=0;
//	int b=0;
//	Pos_Blk Pos;
//	
//	for (int bt=1; bt <= g_ProgDataBd.GetPosTotal(); bt++)
//	{				
//		GetPos(1, bt, a, b);
//		int x1=a+x;
//		int y1=b+y;
//		
//		Pos.x = x1;
//		Pos.y = y1;
//		
//		d_AllPosVec_temp.push_back(Pos);
//	}
//	
//	d_PosVec.clear();
//	
//	d_PosVec = d_AllPosVec_temp;
//	
//	g_ProgDataBd.Save();
//	
//}


void CProgData::GetRectPoint( int num,Pos_Blk& pos )
{
	pos.x = 0;
	pos.y = 0;
	if (num < 0 || num > 3)
	{
		return;
	}
	switch (num)
	{
	case 0:
		pos.x = m_Pos[0].x;
		pos.y = m_Pos[0].y;
		break;
	case 1:
		pos.x = m_Pos[1].x;
		pos.y = m_Pos[1].y;
		break;
	case 2:
		pos.x = m_Pos[2].x;
		pos.y = m_Pos[2].y;
		break;
	}
	return;
}

void CProgData::SetRectPoint( int num,Pos_Blk pos )
{
	if (num < 0 || num > 3)
	{
		return;
	}
	switch (num)
	{
	case 0:
		m_Pos[0].x = pos.x;
		m_Pos[0].y = pos.y;
		break;
	case 1:
		m_Pos[1].x = pos.x;
		m_Pos[1].y = pos.y;
		break;
	case 2:
		m_Pos[2].x = pos.x;
		m_Pos[2].y = pos.y;
		break;
	}
}

int CProgData::GetMachPara( int id )
{
	if (id < 0 || id >= MAX_PROG_MACH)
	{
		return -1;
	}
	return d_MachProg.m_iVal[id];
}

int CProgData::SetMachPara( int id,int val )
{
	if (id < 0 || id >= MAX_PROG_MACH)
	{
		return -1;
	}
	d_MachProg.m_iVal[id] = val;
	return 0;
}

int CProgData::GetMachParaF( int id,double &val )
{
	if (id < 0 || id >= MAX_PROG_MACH)
	{
		val = -1.0;
		return -1;
	}
    val = d_MachProg.m_fVal[id];
	 return 0;
}

int CProgData::SetMachParaF( int id,double val )
{
	if (id < 0 || id >= MAX_PROG_MACH)
	{
		val = -1.0;
		return -1;
	}
	d_MachProg.m_fVal[id] = val ;
	return 0;
}

//void CProgData::ResetProgPoint()
//{
//	d_PosVec.clear();
//	
//	d_PosVec = d_AllPosVec_temp;
//	
//	g_ProgDataBd.Save();
//	
//}

///---
void CProgData::GetAdjPos(int group, int pt, int& out_x, int& out_y)//base 1
{
	ASSERT(group>0 && group<=GetGroupTotal());
	ASSERT(pt>0 && pt<=GetPosTotal());

	GetPos( group, pt, out_x, out_y);
	return;
	out_x=0;
	out_y=0;


	if (GetPosTotal() <= 0)
	{
		return;
	}

	int x = d_PosVec[pt-1].x;
	int y = d_PosVec[pt-1].y;
	//计算固晶点与基点的极坐标关系
	double distx ,disty;
	distx = x-d_ParaBlk.base_x;
	disty = y-d_ParaBlk.base_y;
	double r = sqrt(distx*distx + disty*disty);
	double a = atan2(disty, distx);

	double a1=d_GroupVec[group-1].ref_angle;
	double a2=d_ParaBlk.base_angle;

	//求得新对点后的固晶点坐标
	a += d_GroupVec[group-1].ref_angle-d_ParaBlk.base_angle;
	out_x = int(r*cos(a)) + d_GroupVec[group-1].ref_x;
	out_y = int(r*sin(a)) + d_GroupVec[group-1].ref_y;

	//out_x = int(r*cos(a)) + d_GroupVec[group-1].ref_x - d_ParaBlk.base_x;
    //out_y = int(r*sin(a)) + d_GroupVec[group-1].ref_y - d_ParaBlk.base_y;
}

//other data
int CProgData::GetProgNo()
{
	return d_ParaBlk.no; 
}
void CProgData::SetName(char* name)
{
	ASSERT(name);
	strcpy(d_ParaBlk.name, name);
}
char* CProgData::GetName()
{
	return d_ParaBlk.name;
}

//////////////////////////////////////////////////////////
int CProgData::Load(FILE* pFile)
{	
	//先读取para，再读取point，最后image
	int len = 0;
	fread(&len, sizeof(int), 1, pFile);
	if(len>0)
	{
		char name[255];
		fread(name, sizeof(char), len, pFile);
		name[len] = 0;
		SetName(name);
	}
	int grp_total = 0;
	fread(&grp_total, sizeof(int), 1, pFile);
	int pos_total = 0;
	fread(&pos_total, sizeof(int), 1, pFile);
	
	fread(&(d_ParaBlk.base_x), sizeof(int), 1, pFile);
	fread(&(d_ParaBlk.base_y), sizeof(int), 1, pFile);
	fread(&(d_ParaBlk.base_angle), sizeof(double), 1, pFile);
//	fread(d_ParaBlk.AllProgPara.all_para, sizeof(d_ParaBlk.AllProgPara.all_para), 1, pFile);

	int val[4];
	int i = 0;
	for(i=0; i<grp_total; i++)
	{
		fread(val, sizeof(int), 4, pFile);
		Group_Blk Grp;
		Grp.Alg1.x = val[0];
		Grp.Alg1.y = val[1];
		Grp.Alg2.x = val[2];
		Grp.Alg2.y = val[3];
		d_GroupVec.push_back(Grp);
	}
	for(i=0; i<pos_total; i++)
	{
		fread(val, sizeof(int), 2, pFile);
		Pos_Blk Pos;
		Pos.x = val[0];
		Pos.y = val[1];
		d_PosVec.push_back(Pos);
	}
	fread(&m_row,sizeof(int),1,pFile);
	fread(&m_col,sizeof(int),1,pFile);
	for (i=0;i<3;i++)
	{
		fread(&m_Pos[i],sizeof(Pos_Blk),1,pFile);
	}
	fread(&m_BdLight,sizeof(int),1,pFile);
	fread(&m_CalLight,sizeof(int),1,pFile);
	fread(&m_PkLight,sizeof(int),1,pFile);

	if (m_nSubID == PRO_WH1 && m_nSubID == PRO_WH2)
	{
		fread(&d_MachProg.m_iVal,sizeof(int),MAX_PROG_MACH,pFile);
		fread(&d_MachProg.m_fVal,sizeof(double),MAX_PROG_MACH,pFile);
	}
	fread(&m_iTTFd,sizeof(int),1,pFile);
	fread(&m_iCurFd,sizeof(int),1,pFile);
	fread(&m_dFdX,sizeof(double),100,pFile);
	fread(&m_dFdY,sizeof(double),100,pFile);
	fread(&m_bEnableFd,sizeof(int),1,pFile);

	fread(&m_GrpRow,sizeof(int),1,pFile);
	fread(&m_GrpCol,sizeof(int),1,pFile);
	for (i=0;i<3;i++)
	{
		fread(&m_GrpPos[i],sizeof(Pos_Blk),1,pFile);
	}
	fread(&m_iBdOffX, sizeof(int), 1, pFile);
	fread(&m_iBdOffY, sizeof(int), 1, pFile);
	fread(&m_iDelLastNum, sizeof(int), 1, pFile);
	/*
	int img_len = 0;
	fread(d_PrWf.AllPrPara.all_para, sizeof(d_PrWf.AllPrPara.all_para), 1, pFile);
	if(d_PrWf.AllPrPara.PrPara.valid)//wf img
	{
		img_len = d_PrWf.AllPrPara.PrPara.w * d_PrWf.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fread(d_PrWf.pimage, sizeof(unsigned char), img_len, pFile);
	}

	fread(d_PrPt.AllPrPara.all_para, sizeof(d_PrPt.AllPrPara.all_para), 1, pFile);
	if(d_PrPt.AllPrPara.PrPara.valid)//pt img
	{
		img_len = d_PrPt.AllPrPara.PrPara.w * d_PrPt.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fread(d_PrPt.pimage, sizeof(unsigned char), img_len, pFile);
	}

	fread(d_PrAlg1.AllPrPara.all_para, sizeof(d_PrAlg1.AllPrPara.all_para), 1, pFile);
	if(d_PrAlg1.AllPrPara.PrPara.valid)//alg1 img
	{
		img_len = d_PrAlg1.AllPrPara.PrPara.w * d_PrAlg1.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fread(d_PrAlg1.pimage, sizeof(unsigned char), img_len, pFile);
	}

	fread(d_PrAlg2.AllPrPara.all_para, sizeof(d_PrAlg2.AllPrPara.all_para), 1, pFile);
	if(d_PrAlg2.AllPrPara.PrPara.valid)//alg2 img
	{
		img_len = d_PrAlg2.AllPrPara.PrPara.w * d_PrAlg2.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fread(d_PrAlg2.pimage, sizeof(unsigned char), img_len, pFile);
	}*/

	return 1;
}

int CProgData::Save(FILE* pFile)
{
	//先存para，再存point，最后存img
	fwrite(&(d_ParaBlk.no), sizeof(int), 1, pFile);
	int len = strlen(GetName());
	fwrite(&len, sizeof(int), 1, pFile);
	if(len>0)
		fwrite(GetName(), sizeof(char), len, pFile);
	int grp_total = GetGroupTotal();
	fwrite(&grp_total, sizeof(int), 1, pFile);//该信息是为了程式选择时显示基本信息
	int pos_total = GetPosTotal();
	fwrite(&pos_total, sizeof(int), 1, pFile);
	
	fwrite(&(d_ParaBlk.base_x), sizeof(int), 1, pFile);
	fwrite(&(d_ParaBlk.base_y), sizeof(int), 1, pFile);
	fwrite(&(d_ParaBlk.base_angle), sizeof(double), 1, pFile);
//	fwrite(d_ParaBlk.AllProgPara.all_para, sizeof(d_ParaBlk.AllProgPara.all_para), 1, pFile);

	int val[4];
	int i=0;
	for(i=0; i<grp_total; i++)
	{
		val[0] = d_GroupVec[i].Alg1.x;
		val[1] = d_GroupVec[i].Alg1.y;
		val[2] = d_GroupVec[i].Alg2.x;
		val[3] = d_GroupVec[i].Alg2.y;
		fwrite(val, sizeof(int), 4, pFile);
	}
	for(i=0; i<pos_total; i++)
	{
		val[0] = d_PosVec[i].x;
		val[1] = d_PosVec[i].y;
		fwrite(val, sizeof(int), 2, pFile);
	}
	//row,col,三点
	fwrite(&m_row,sizeof(int),1,pFile);
	fwrite(&m_col,sizeof(int),1,pFile);
	for (i=0;i<3;i++)
	{
		fwrite(&m_Pos[i],sizeof(Pos_Blk),1,pFile);
	}

	fwrite(&m_BdLight,sizeof(int),1,pFile);
	fwrite(&m_CalLight,sizeof(int),1,pFile);
	fwrite(&m_PkLight,sizeof(int),1,pFile);

	if (m_nSubID == PRO_WH1 && m_nSubID == PRO_WH2)
	{
		fwrite(&d_MachProg.m_iVal,sizeof(int),MAX_PROG_MACH,pFile);
		fwrite(&d_MachProg.m_fVal,sizeof(double),MAX_PROG_MACH,pFile);
	}

	fwrite(&m_iTTFd,sizeof(int),1,pFile);
	fwrite(&m_iCurFd,sizeof(int),1,pFile);
	fwrite(&m_dFdX,sizeof(double),100,pFile);
	fwrite(&m_dFdY,sizeof(double),100,pFile);
	fwrite(&m_bEnableFd,sizeof(int),1,pFile);

	fwrite(&m_GrpRow,sizeof(int),1,pFile);
	fwrite(&m_GrpCol,sizeof(int),1,pFile);
	for (i=0;i<3;i++)
	{
		fwrite(&m_GrpPos[i],sizeof(Pos_Blk),1,pFile);
	}
	fwrite(&m_iBdOffX, sizeof(int), 1, pFile);
	fwrite(&m_iBdOffY, sizeof(int), 1, pFile);
	fwrite(&m_iDelLastNum, sizeof(int), 1, pFile);
/*
	int img_len = 0;
	fwrite(d_PrWf.AllPrPara.all_para, sizeof(d_PrWf.AllPrPara.all_para), 1, pFile);
	if(d_PrWf.AllPrPara.PrPara.valid)//wf img
	{
		img_len = d_PrWf.AllPrPara.PrPara.w * d_PrWf.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fwrite(d_PrWf.pimage, sizeof(unsigned char), img_len, pFile);
	}

	fwrite(d_PrPt.AllPrPara.all_para, sizeof(d_PrPt.AllPrPara.all_para), 1, pFile);
	if(d_PrPt.AllPrPara.PrPara.valid)//pt img
	{
		img_len = d_PrPt.AllPrPara.PrPara.w * d_PrPt.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fwrite(d_PrPt.pimage, sizeof(unsigned char), img_len, pFile);
	}

	fwrite(d_PrAlg1.AllPrPara.all_para, sizeof(d_PrAlg1.AllPrPara.all_para), 1, pFile);
	if(d_PrAlg1.AllPrPara.PrPara.valid)//alg1 img
	{
		img_len = d_PrAlg1.AllPrPara.PrPara.w * d_PrAlg1.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fwrite(d_PrAlg1.pimage, sizeof(unsigned char), img_len, pFile);
	}

	fwrite(d_PrAlg2.AllPrPara.all_para, sizeof(d_PrAlg2.AllPrPara.all_para), 1, pFile);
	if(d_PrAlg2.AllPrPara.PrPara.valid)//alg2 img
	{
		img_len = d_PrAlg2.AllPrPara.PrPara.w * d_PrAlg2.AllPrPara.PrPara.h;
		ASSERT(img_len>25);
		fwrite(d_PrAlg2.pimage, sizeof(unsigned char), img_len, pFile);
	}*/

	return 1;
}

void CProgData::GetFdPos(int idx,double &x,double &y)
{
	//ASSERT(idx>0 && idx<= 100);
	if (idx <= 0 || idx > 100)
	{
		x = 0.0;
		y = 0.0;
		return;
	}
	x = m_dFdX[idx-1];
	y = m_dFdY[idx-1];
}
void CProgData::SetFdPos(int idx,double x,double y)
{
	//ASSERT(idx>0 && idx<= 100);
	if (idx <= 0 || idx > 100)
	{
		return;
	}
	m_dFdX[idx-1] = x;
	m_dFdY[idx-1] = y;
}

void CProgData::AddFdPos(double x,double y)
{
	m_iTTFd++;
	m_iCurFd++;
	ASSERT(m_iTTFd>0 && m_iTTFd<= 100);
	SetFdPos(m_iCurFd,x,y);	
}

void CProgData::ChangeFdPos(int idx,double x,double y)
{
	SetFdPos(idx,x,y);
}

void CProgData::DelFdPos()//删除最后一个
{
	SetFdPos(m_iTTFd,0.0,0.0);
	m_iTTFd--;
	if (m_iCurFd > m_iTTFd)
	{
		m_iCurFd=m_iTTFd;
	}
}


void CProgData::SetCurFd(int idx)
{
	m_iCurFd = idx;
}

int CProgData::LoadEpc()
{	
	char name[255]; 
	sprintf(name, "%s\\Epc.prg", s_prog_path);
	FILE* pFile;
	pFile = fopen(name, "rb");
	if(!pFile)
	{
		return 0;	
	}

	d_PosVecEpc.clear();

	int pos_total = 0;
	fread(&pos_total, sizeof(int), 1, pFile);

	int i=0;
	int val[2];
	POINT Pos;
	for(i=0; i<pos_total; i++)
	{
		fread(val, sizeof(int), 2, pFile);
		Pos.x = val[0];
		Pos.y = val[1];
		d_PosVecEpc.push_back(Pos);
	}

	fread(&m_iEpcRow, sizeof(int), 1, pFile);
	fread(&m_iEpcCol, sizeof(int), 1, pFile);
	for (i = 0; i < 3; i++)
	{
		fread(&m_iEpcPosArry[i], sizeof(Pos_Blk), 1, pFile);
	}

	fclose(pFile);

	return 1;
}


int CProgData::SaveEpc()
{
	char name[255];
	sprintf(name, "%s", s_prog_path);
	mkdir(s_prog_path);

	sprintf(name, "%s\\Epc.prg", s_prog_path);

	FILE* pFile;
	pFile = fopen(name, "wb");
	if(!pFile)
		return 0;

	int pos_total = GetPosTotalEpc();
	fwrite(&pos_total, sizeof(int), 1, pFile);
	int i=0;
	int val[2];
	for(i=0; i<pos_total; i++)
	{
		val[0] = d_PosVecEpc[i].x;
		val[1] = d_PosVecEpc[i].y;
		fwrite(val, sizeof(int), 2, pFile);
	}

	//row,col,三点
	fwrite(&m_iEpcRow, sizeof(int), 1, pFile);
	fwrite(&m_iEpcCol, sizeof(int), 1, pFile);
	for (i = 0; i < 3; i++)
	{
		fwrite(&m_iEpcPosArry[i], sizeof(Pos_Blk), 1, pFile);
	}

	fclose(pFile);

	return 1;
}

void CProgData::AddPosEpc(int x, int y)
{
	POINT Pos;
	Pos.x = x;
	Pos.y = y;
	d_PosVecEpc.push_back(Pos);
}


void CProgData::GetPosEpc(int pt, int& out_x, int& out_y)
{
	out_x=0;
	out_y=0;

	if (GetPosTotalEpc() <= 0)
	{
		return;
	}

	if(pt <= 0 || pt > GetPosTotalEpc())
	{
		pt=1;
	}

	out_x = d_PosVecEpc[pt-1].x;
	out_y = d_PosVecEpc[pt-1].y;
}

int CProgData::GetPosTotalEpc()
{
	return d_PosVecEpc.size();
}

void CProgData::EmptyPtEpc()
{
	d_PosVecEpc.clear();
}
