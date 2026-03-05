#pragma once


class CLogIn
{
public:
	CLogIn(void);
	~CLogIn(void);
public:
	int GetCurLogLevel();
	BOOL SetCurLogLevel(int level,CString password = "");
	void ChangeCurLevelPass(int level,CString password);
	void LogOut();

	void Load();
	void Save();

private:
	int m_CurLogLevel; //0:操作员，1:管理员

	CString MangerPass;
};

