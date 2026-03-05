#pragma once

using std::vector;

struct InsPos 
{
	int X;
	int Y;
	int bChecked; //检测过
	InsPos()
	{
		X = 0;
		Y = 0;
		bChecked = 0;
	}
};

class CInspectData
{
public:
	CInspectData(int num = 0);
	~CInspectData();

public:
	int GetPosTotal();
	int AddPos(int x,int y);
	int DelPos(int iIndex); //所有iIndex从0开始
	int ChangePos(int iIndex,int x,int y);
	int GetPos(int iIndex,int &x,int &y);

	int SetPrgID(int prgid);
	int Save();
	int Load(int prg);
	int Reset();

public:
	int m_iCurInsNum; // 当前检测点
	BOOL m_bInspectOk;// 检测成功
	static BOOL m_bInspecting;// 检测ing...，所有检测共用，互斥

private:
	vector<InsPos> m_VecPos;
	int iCount;
	int m_iPrg;
};