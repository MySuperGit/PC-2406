#include "StdAfx.h"
#include "MilMod.h"

extern MIL_ID milApplication;
extern MIL_ID milSystem;
extern int g_CurPrg;
extern CString GetAppFolder();

CMilMod::CMilMod()
{
	SrhImage = M_NULL;
	PRTp	 = M_NULL;
	PRResult = M_NULL;
	memset(pImageBuf,0,CCD_W*CCD_H);
	memset(TPImgBuf,0,100*100);
	imageW = CCD_W;
	imageH = CCD_H;
	SreachNum = 1;
	bCreated = 0;
	angleMin = 10;
	angleMax = 10;
	ResultNum = 0;

	centOffX = 0;
	centOffY = 0;

	m_bSaveImage = 0;

    m_ccdid = 0;
	m_prid = 0;

	pMilBlob = new CMilBlob();

	m_bEnableBlob = FALSE;
    m_iBlobOffX = 0;
    m_iBlobOffY = 0;
	m_iThreashold = 50;
	m_iBlobArea = 10;
}

CMilMod::~CMilMod()
{
	if (pMilBlob)
	{
		delete pMilBlob;
		pMilBlob = NULL;
	}
}

int CMilMod::Init()
{
	if (milSystem == M_NULL)
	{
		return 0;
	}
	MbufAllocColor(milSystem,1,imageW,imageH,8+M_UNSIGNED,M_IMAGE+M_PROC,&SrhImage);
	MbufClear(SrhImage,0);

	MbufAllocColor(milSystem,1,100,100,8+M_UNSIGNED,M_IMAGE+M_PROC,&PRTpImg);
	MbufClear(PRTpImg,0);	

	MbufAllocColor(milSystem,1,imageW,imageH,8+M_UNSIGNED,M_IMAGE+M_PROC,&SavImage);
	MbufClear(SavImage,0);
	
	pMilBlob->Init();
	return 1;
}

int CMilMod::Exit()
{
	MbufFree(SrhImage);
	MmodFree(PRTp);
	MmodFree(PRResult);
	MbufFree(SavImage);

	SrhImage = M_NULL;
	PRTp	 = M_NULL;
	PRResult = M_NULL;

	pMilBlob->Exit();
	return 1;
}

PBYTE CMilMod::GetBufferPtr()
{
	return pImageBuf;
}

int CMilMod::PreProcess()
{
	if (PRTp == M_NULL)
	{
		return 0;
	}
	MmodControl(PRTp, M_CONTEXT, M_SMOOTHNESS, 60);

	MmodControl(PRTp, M_CONTEXT, M_SPEED,  M_VERY_HIGH);
	MmodControl(PRTp, M_CONTEXT, M_DETAIL_LEVEL, M_DEFAULT );

	///* Modify the acceptance and the certainty for all the models that were defined. */

	MmodControl(PRTp, M_DEFAULT, M_ACCEPTANCE,50);//60);
	MmodControl(PRTp, M_DEFAULT, M_CERTAINTY,  70);
	MmodControl(PRTp, M_DEFAULT, M_ACCEPTANCE_TARGET,50);//60);
	MmodControl(PRTp, M_DEFAULT, M_CERTAINTY_TARGET,  70);

	MmodControl(PRTp, M_DEFAULT, M_NUMBER,  SreachNum);

	MmodControl(PRTp,M_DEFAULT,M_ACCURACY,M_DEFAULT );

	MmodControl(PRTp,M_CONTEXT,M_SEARCH_ANGLE_RANGE,M_ENABLE);
	MmodControl(PRTp, M_ALL,M_ANGLE,0.0);
	MmodControl(PRTp, M_ALL,M_ANGLE_DELTA_NEG,angleMin);
	MmodControl(PRTp, M_ALL,M_ANGLE_DELTA_POS,angleMax);
	//MmodControl(PRTp, M_ALL,M_ANGLE_DELTA_NEG,10.0);
	//MmodControl(PRTp, M_ALL,M_ANGLE_DELTA_POS,10.0);

	MmodControl(PRTp,M_CONTEXT,M_SEARCH_SCALE_RANGE,M_DISABLE);
	////MmodControl(PRTp,M_CONTEXT,M_SEARCH_SCALE_RANGE,M_ENABLE);
	////MmodControl(PRTp, M_CONTEXT, M_SCALE , 1.0);
	////MmodControl(PRTp, M_CONTEXT, M_SCALE_MIN_FACTOR , 0.9);
	////MmodControl(PRTp, M_CONTEXT, M_SCALE_MAX_FACTOR , 1.1);

	MmodControl(PRTp,M_ALL,M_POLARITY,M_SAME);

	MmodControl(PRTp, M_CONTEXT,M_TIMEOUT,1000);

	SetRoiSize(roiX,roiY,roiW,roiH);
	long value;
	MmodInquire(PRTp,M_DEFAULT,M_PREPROCESSED+M_TYPE_LONG,&value);
	if (!value)
		MmodPreprocess(PRTp, M_DEFAULT);
	return 0;
}

int CMilMod::Create(BOOL bLoad)
{
	if (milSystem == M_NULL)
	{
		return 0;
	}
	if (!bLoad)
	{
		MbufPutColor(SrhImage,M_SINGLE_BAND,M_ALL_BANDS,pImageBuf);
		MbufPutColor(SavImage,M_SINGLE_BAND,M_ALL_BANDS,pImageBuf);
		
		memcpy(pRegImgBuf,pImageBuf,CCD_W*CCD_H);
	}
	else
	{
		MbufPutColor(SrhImage,M_SINGLE_BAND,M_ALL_BANDS,pRegImgBuf);
		MbufPutColor(SavImage,M_SINGLE_BAND,M_ALL_BANDS,pRegImgBuf);
	}
	if (PRTp)
	{
		MmodFree(PRTp);	
	}
	MmodAlloc(milSystem,M_GEOMETRIC,M_DEFAULT,&PRTp);
	MmodDefine(PRTp,M_IMAGE,SrhImage,m_dx,m_dy,dw,dh);
	if (m_bSaveImage)
	{
		MmodDraw(M_DEFAULT,PRTp,SrhImage,M_DRAW_BOX+M_DRAW_EDGES+M_DRAW_POSITION,0,M_ORIGINAL);
		MbufSave("D:\\bmp2\\1.bmp",SrhImage);
	}


	MIL_ID mim;
	MbufAllocColor(milSystem,1,dw,dh,8+M_UNSIGNED,M_IMAGE+M_PROC,&mim);
	MbufClear(mim,0);
	MbufChild2d(SavImage,m_dx,m_dy,dw,dh,&mim);

	MIL_ID temp;
	MbufAllocColor(milSystem, 1, dw, dh, 8 + M_UNSIGNED, M_IMAGE + M_PROC, &temp);
	MbufClear(temp, 0);
	MbufCopy(mim,temp);
	
	double dx = 100;
	double dy = 100;

	dx /= dw;
	dy /= dh; 

	if( dx > dy)
		dx = dy;
	else
		dy = dx;

	MbufClear(PRTpImg,0);	
	MimResize(temp, PRTpImg,dx,dy,M_DEFAULT);

	MimTranslate(PRTpImg,PRTpImg,(100-dw*dx)/2,(100-dh*dy)/2,M_BILINEAR + M_OVERSCAN_CLEAR);

	MbufGetColor(PRTpImg, M_SINGLE_BAND,M_FLIP|M_ALL_BAND, TPImgBuf);





	if (PRResult)
	{
		MpatFree(PRResult);
		PRResult=M_NULL;		
	}
	if (temp)
	{
		MbufFree(temp);
	}
	MmodAllocResult(milSystem,M_DEFAULT,&PRResult);


	bCreated = 1;

	if (bLoad)
	{
		LoadMod();	
	}

	PreProcess();

	if (!bLoad)
	{
		SaveMod();
	}
	return bCreated;
}

int CMilMod::EditMod()
{
	if (PRTp == M_NULL)
	{
		return 0;
	}
	MmodMask(PRTp,M_DEFAULT,M_NULL,M_INTERACTIVE,M_DEFAULT);
	MmodPreprocess(PRTp,M_DEFAULT);

	SaveMod();

	return 1;
}

int CMilMod::DoSearch()
{
	if (milSystem == M_NULL)
	{
		return 0;
	}

	MbufPutColor(SrhImage,M_SINGLE_BAND,M_ALL_BANDS,pImageBuf);
	tm.Start();
	MmodFind(PRTp,SrhImage,PRResult);
	MmodGetResult(PRResult,M_ALL,M_NUMBER+M_TYPE_LONG,&ResultNum);
	if (ResultNum < 1 || ResultNum > 100)
	{
		memset(PRposx,0,100*sizeof(double));
		memset(PRposy,0,100*sizeof(double));
		memset(PRangle,0,100*sizeof(double));
		memset(PRScore,0,100*sizeof(double));
	}
	else
	{
		MmodGetResult(PRResult,M_DEFAULT, M_POSITION_X, PRposx);
		MmodGetResult(PRResult,M_DEFAULT, M_POSITION_Y, PRposy);
		MmodGetResult(PRResult,M_DEFAULT, M_ANGLE , PRangle);
		MmodGetResult(PRResult,M_DEFAULT, M_SCORE, PRScore);
		MmodGetResult(PRResult,M_DEFAULT, M_SCORE_TARGET, TarGetetScore);
	}
	int j = 0;
	for (int i = 0; i < ResultNum; i++)
	{
		if (PRScore[i] >= CertainScore && TarGetetScore[i] >= CertainScore)
		{
			//开启了并且找到了墨点，就算作NG
			if (m_bEnableBlob)
			{
				MIL_ID tempImage = M_NULL;
				int tpw = dw - m_iBlobOffX;
				int tph = dh - m_iBlobOffY;
				long offx = (long)(PRposx[i] - tpw / 2);
				long offy = (long)(PRposy[i] - tph / 2);

				MbufChildColor2d(SrhImage, M_ALL_BANDS, offx, offy, tpw, tph, &tempImage);
				if (pMilBlob->DoSerach(tempImage,m_iThreashold, m_iBlobArea))
				{
					MbufFree(tempImage);
					continue;
				}
				MbufFree(tempImage);					
			}
			PRScore2[j] = PRScore[i];
			PRposx2[j] = PRposx[i] + 0.5;
			PRposy2[j] = PRposy[i] + 0.5;
			PRangle2[j] = PRangle[i];
			j++;
		}
	}
	ResultNum2 = j;
	findTime = tm.Getms();

	if (m_bSaveImage)
	{
		MgraColor(M_DEFAULT, 7);
		MmodDraw(M_DEFAULT, PRResult, SrhImage, M_DRAW_BOX + M_DRAW_EDGES + M_DRAW_POSITION,//+M_DRAW_DONT_CARES,//+ M_TARGET,
			M_ALL, M_DEFAULT);
		MbufExport("D:\\bmp2\\2.bmp", M_BMP, SrhImage);
	}

	return 1;
}


int CMilMod::GetResult(double* score,double* posx,double* posy,double* angle,double* time)
{
	*score = PRScore[0];
	*posx  = (PRposx[0]- (CCD_W / 2 + centOffX))+0.5;
	*posy  = (PRposy[0]- (CCD_H / 2 + centOffY))+0.5;
	*angle = PRangle[0];
	*time  = (double)findTime;

	return 1;
}

int CMilMod::GetResult(int* num, double* score, double* posx, double* posy, double* angle, double* time)
{
	for (int i = 0; i < ResultNum2; i++)
	{
		score[i] = PRScore2[i];
		posx[i] = PRposx2[i] + 0.5;
		posy[i] = PRposy2[i] + 0.5;
		angle[i] = PRangle2[i];
	}
	*num = ResultNum2;
	*time = (double)findTime;
	return 1;
}

void CMilMod::GetTpBuf( PBYTE pBuf)
{
	memcpy(pBuf,TPImgBuf,100*100);
	return ;
}

int CMilMod::Save(FILE* pFile )
{
	try
	{
		fwrite(&pRegImgBuf,sizeof(BYTE),CCD_W*CCD_H,pFile);
		fwrite(&TPImgBuf,sizeof(BYTE),100*100,pFile);
	}
	catch (CMemoryException* e)
	{

	}
	catch (CFileException* e)
	{
		TRACE("11111");
	}
	catch (CException* e)
	{
	}

	return 1;
}

int CMilMod::Load( FILE* pFile )
{
	try
	{
		fread(&pRegImgBuf,sizeof(BYTE),CCD_W*CCD_H,pFile);
		fread(&TPImgBuf,sizeof(BYTE),100*100,pFile);
	}
	catch (CMemoryException* e)
	{

	}
	catch (CFileException* e)
	{
		TRACE("Load 11111");
	}
	catch (CException* e)
	{
	}
	return 1;
}


int CMilMod::SetModSize( int x,int y,int w,int h )
{
	m_dx = x + centOffX;
	m_dy = y + centOffY;
	dw = w;
	dh = h;
	return 1;
}

int CMilMod::SetRoiSize( int x,int y,int w,int h )
{
	roiX = x + centOffX;
	roiY = y + centOffY;
	roiW = w;
	roiH = h;
	if (PRTp)
	{
		MmodControl(PRTp,M_DEFAULT, M_SEARCH_POSITION_RANGE ,M_ENABLE );
		//MmodControl(PRTp,M_DEFAULT, M_SEARCH_POSITION_RANGE ,M_DISABLE );

		MmodControl(PRTp,M_DEFAULT,M_POSITION_X,(double)CCD_W/2);
		MmodControl(PRTp,M_DEFAULT,M_POSITION_Y,(double)CCD_H/2);

		MmodControl(PRTp,M_DEFAULT,M_POSITION_DELTA_NEG_X,(double)w/2);
		MmodControl(PRTp,M_DEFAULT,M_POSITION_DELTA_NEG_Y,(double)h/2);

		MmodControl(PRTp,M_DEFAULT,M_POSITION_DELTA_POS_X,(double)w/2);
		MmodControl(PRTp,M_DEFAULT,M_POSITION_DELTA_POS_Y,(double)h/2);
	}

	return 1;
}

int CMilMod::SetScore( int score )
{
	CertainScore = score;
	return 1;
}

int CMilMod::SetId( int ccdid,int prid )
{
	m_ccdid = ccdid;
	m_prid = prid;
	return 0;
}

int CMilMod::SetSerachNum( int num )
{
	SreachNum = num;
	return 0;
}

int CMilMod::SetAngle(int angle)
{
	angleMin = angle;
	angleMax = angle;
	return 0;
}

int CMilMod::SetCentOff(int x, int y)
{
	centOffX = x;
	centOffY = y;
	return 0;
}

void CMilMod::SaveMod()
{
	char name[255];
	sprintf(name,"%s\\prdata\\prdata%03d%02d%02d.mod",GetAppFolder(),g_CurPrg,m_ccdid,m_prid);
	MmodSave(name,PRTp,M_DEFAULT); 
}

void CMilMod::LoadMod()
{
	char name[255];
	sprintf(name,"%s\\prdata\\prdata%03d%02d%02d.mod",GetAppFolder(),g_CurPrg,m_ccdid,m_prid);
	if (PathFileExists(name))
	{
		MmodRestore(name,milSystem,M_DEFAULT,&PRTp); 
	}	
}

int i = 0;
void CMilMod::SaveImage()
{
	MbufPutColor(SavImage,M_SINGLE_BAND,M_ALL_BANDS,pImageBuf);
	memcpy(pRegImgBuf,pImageBuf,CCD_W*CCD_H);
	CString str;
	str.Format("D:\\image\\image%d.bmp",i++);
	MbufExport((LPSTR)(LPCTSTR)str,M_BMP,SavImage);
}
