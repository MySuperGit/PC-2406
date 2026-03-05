#ifndef LangId_h__
#define LangId_h__
#if _MSC_VER > 1000 // VC++
#pragma once
#endif // not VC++ safe strings

#include "Markup.h"
#include "CShareMemory.h"
#include <map>
using namespace std;

#pragma warning (disable:4200)

//CLangId::SetLangPath(strXmlRoot);
//CLangId::SetLanguage(LANG_CHS);

//CLangId::GetStrById(m_nLanId)

#define MAX_STRING 128	//文本最大长度
#define LANG_SHARE_NAME _T("System_Lang")	//共享内存名称
// 语言类型
typedef enum{
	LANG_CHS,	// 中文--简体
	LANG_ENG,	// 英文
	LANG_CHT,	// 中文--繁体
	LANG_END
} LANG_NAME;

//语言结构
typedef struct tag_LANG
{
	WORD id;
	TCHAR szLang[MAX_STRING];
} LANG_ITEM,*pLANG_ITEM;

typedef map<int,CString> Map_Lang;
typedef map<int,CString>::iterator iter_lang;
class /*DLLUI*/ CMarkup;

class /*DLLUI*/ CLangId
{
public:
	CLangId();
	~CLangId(){};

public:
	static void SetLangPath(LPCTSTR lpXmlRoot){m_szCatalog = lpXmlRoot;}//Must implement this first 
	static BOOL SetLanguage(LANG_NAME iLang);//Must implement this second
	static int GetLanguage();//{return m_iDefaultLang;}
	static CString GetStrById(int id);

private:
	CLangId(const CLangId&);
	CLangId& operator= (const CLangId&);
	static void ParseLang();
protected:
	static CMarkup m_Lang;
	static CShareMemory m_share;
	static int m_iDefaultLang;
	static CString m_szCatalog;
	static CString m_szLang;
	static bool m_bInit;
};



#endif // LangId_h__