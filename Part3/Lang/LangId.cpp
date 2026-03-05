#include "stdafx.h"
#include "LangId.h"

CMarkup CLangId::m_Lang;
CShareMemory CLangId::m_share;
int CLangId::m_iDefaultLang = -1;
bool CLangId::m_bInit =  FALSE;
CString CLangId::m_szCatalog;
CString CLangId::m_szLang = _T("Chinese.xml");
CLangId::CLangId()
{

}

BOOL CLangId::SetLanguage(LANG_NAME iLang)
{
	if (m_iDefaultLang == iLang)
	{
		return TRUE;
	}

	m_iDefaultLang = iLang;
	switch (iLang)
	{
	case LANG_CHS:
		m_szLang = _T("Chinese.xml");
		break;
	case LANG_ENG:
		m_szLang = _T("English.xml");
		break;
	default:
		m_szLang = _T("Chinese.xml");
		break;
	}
	m_Lang.Load(m_szCatalog+m_szLang);
	m_Lang.ResetMainPos();
	if (m_Lang.FindElem(_T("Language")))
	{
		ParseLang();

		return TRUE, m_bInit = true;
	}
	else
	{
		//OUTMSG(_T("CLangId::SetLanguage Can not Parse language xml***"));
		return FALSE, m_bInit = false;
		
	}
}


CString CLangId::GetStrById(int id)//根据id从内存读取字符串
{
	CString str_value = _T("");
	if(!m_bInit)
	{
		return str_value;
	}
	if (id < 1)
	{
		//OUTMSG(_T("UI-ERROR: GetStrById : the id is can not find\r\n"));
		return str_value;
	}

	LANG_ITEM Item_Read = {0};
	pLANG_ITEM pRead = &Item_Read;
	DWORD iSize = sizeof(LANG_ITEM); 
	int iCount = 0;
	if (m_share.Open(LANG_SHARE_NAME,sizeof(int)*2))
	{
		if (m_share.Read(&iCount,sizeof(int),4))
		{
			int iTmp = (int)iCount;
			if (m_share.Read(pRead,iSize,sizeof(int)*2+iSize*(id-1)))
			{
				str_value = pRead->szLang;
			} 
		}
		//m_share.Close();
	}
	return str_value;
	
}

int CLangId::GetLanguage()
{
	return m_iDefaultLang;
	/*int iCount = -1;
	if (m_share.Open(LANG_SHARE_NAME,sizeof(int)))
	{
		m_share.Read(&iCount,sizeof(int),0);
	}
	return iCount;*/
}

//解析语言文件并将其写入共享内存，文本必须是连续的从1到N的排列顺序
void CLangId::ParseLang()
{
	Map_Lang m_map;//定义一个映射表，用于存储语言文件中的数据
	//读取xml文件，将数据存储到映射表中
	while( m_Lang.FindChildElem() )
	{
		CString strTag,strData;
		strTag = m_Lang.GetChildTagName(); //获取子元素的标签名
		strData = m_Lang.GetChildData(); //获取子元素的数据
		int d=0; _stscanf(strTag, _T("sz_%d"), &d);//将字符串转换为数字
		m_map[d-1] = strData;//将数据存储到映射表中
	}
	m_Lang.ResetChildPos();//重置子元素的位置
	if (m_map.size() > 0)//如果映射表中有数据
	{
		const int iCount = m_map.size();//获取映射表中数据的数量
		pLANG_ITEM Lang_Data = new LANG_ITEM[iCount];//定义一个LANG_ITEM类型的数组，用于存储语言数据
		pLANG_ITEM pWrite = Lang_Data;//定义一个指针，用于向LANG_ITEM数组中写入数据
		int iSize = iCount*sizeof(LANG_ITEM);//计算LANG_ITEM数组的大小
		for (int i = 0;i < iCount; i++)//遍历映射表中的数据
		{
			pWrite->id = (WORD)(i+1);//将数据的ID设置为当前的索引值+1
			ZeroMemory(pWrite->szLang,MAX_STRING*sizeof(TCHAR));//将szLang数组清零
			if (m_map[i].GetLength() < MAX_STRING)//如果数据的长度小于MAX_STRING
			{
				_tcscpy_s(pWrite->szLang,MAX_STRING,m_map[i].GetBuffer());//将数据复制到szLang数组中
				m_map[i].ReleaseBuffer();//释放缓冲区
			} 
			pWrite++;//指针向后移动
		}
		m_share.Close();//关闭共享内存
		if (m_share.Open(LANG_SHARE_NAME,iSize+sizeof(int)*2) != 0)//打开共享内存
		{
			if (Lang_Data != NULL)//如果LANG_ITEM数组不为空
			{
				if (m_share.Write(&m_iDefaultLang,sizeof(int),0) 
					&& m_share.Write(&iSize,sizeof(int),4))
				{
					m_share.Write(Lang_Data,iSize,sizeof(int)*2);//将LANG_ITEM数组写入共享内存中
				}	
			}	
		}

		if(Lang_Data!=NULL)//如果LANG_ITEM数组不为空
		{
			delete []Lang_Data;//释放内存
		}
	}
}
