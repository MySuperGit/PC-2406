#pragma once
#include <string>
#include <atlimage.h>
#include <assert.h>
#include <afx.h>
#include <map>
using namespace std;

#ifdef UNICODE
typedef std::wstring tstring;
#else
typedef std::string  tstring;
#endif


#ifdef _USRDLL
#define DLLIMG_PORT __declspec(dllexport)
#else
#ifdef USRDLLSRC  // 使用源文件
#define DLLIMG_PORT 
#else
#define DLLIMG_PORT __declspec(dllimport)
#endif
#endif

class DLLIMG_PORT CMyImage
{
public:
	CMyImage(void);
	virtual ~CMyImage(void);
	void Destroy();

	BOOL IsValid();
	int GetWidth();
	int GetHeight();
	virtual bool Load(LPCTSTR strFileName);
	BOOL Draw(HDC hDestDC, int xDest, int yDest, int nDestWidth, int nDestHeight, int xSrc, int ySrc, int nSrcWidth, int nSrcHeight);
	BOOL Draw(HDC hDestDC, int xDest, int yDest, int nDestWidth, int nDestHeight);

public:
	CImage* m_pImg;
	CString m_sFileName;
};

class DLLIMG_PORT  CSkinManager;
class DLLIMG_PORT  CResImage :public CMyImage
{
public:
	friend class CSkinManager;
public:


protected:// 禁止
	CResImage();
	~CResImage();
	bool Load(LPCTSTR name);
};

class DLLIMG_PORT  CSkinManager
{
public:
	static CResImage* Load(LPCTSTR name);
	static void DestroyImage();
	static void Destroy();
protected:
	static map<CString, CResImage*>* m_ImgArry;
};

