#include "StdAfx.h"
#include "MilPattern.h"

extern MIL_ID milApplication;
extern MIL_ID milSystem;


CMilPat::CMilPat()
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

	centOffX = 0;
	centOffY = 0;

	m_bSaveImage = 0;

	pMilBlob = new CMilBlob();

	m_bEnableBlob = FALSE;
	m_iBlobOffX = 0;
	m_iBlobOffY = 0;
	m_iThreashold = 50;
	m_iBlobArea = 10;
}

CMilPat::~CMilPat()
{
	if (pMilBlob)
	{
		delete pMilBlob;
		pMilBlob = NULL;
	}
}

int CMilPat::Init()
{
	if (milSystem == M_NULL)
	{
		return 0;
	}
	MbufAllocColor(milSystem,1,imageW,imageH,8+M_UNSIGNED,M_IMAGE+M_PROC,&SrhImage);
	MbufClear(SrhImage,0);

	MbufAllocColor(milSystem,1,100,100,8+M_UNSIGNED,M_IMAGE+M_PROC,&PRTpImg);
	MbufClear(PRTpImg,0);

	pMilBlob->Init();

	return 1;
}

int CMilPat::Exit()
{
	MbufFree(SrhImage);
	MpatFree(PRTp);
	MpatFree(PRResult);

	SrhImage = M_NULL;
	PRTp	 = M_NULL;
	PRResult = M_NULL;

	pMilBlob->Exit();

	return 1;
}

PBYTE CMilPat::GetBufferPtr()
{
	return pImageBuf;
}

int CMilPat::PreProcess()
{
	if (PRTp == M_NULL)
	{
		return 0;
	}

	//设置查找目标为1
	MpatSetNumber(PRTp,SreachNum);
	//设置匹配速度 
	/* Set the search model speed. */
	MpatSetSpeed(PRTp, M_VERY_HIGH);
	//设置匹配精度  
	/* Set the position search accuracy. */
	MpatSetAccuracy(PRTp, M_LOW);
	/*设置匹配角度相关*/  
	/* Activate the search model angle mode. */
	MpatSetAngle(PRTp, M_SEARCH_ANGLE_MODE, M_ENABLE);
	/* Set the search model range angle. */
	MpatSetAngle(PRTp, M_SEARCH_ANGLE_DELTA_NEG, angleMin);
	//
	MpatSetAngle(PRTp, M_SEARCH_ANGLE_DELTA_POS, angleMax);
	//搜索角度精度  
	/* Set the search model angle accuracy. */
	MpatSetAngle(PRTp, M_SEARCH_ANGLE_ACCURACY, 1);

	MpatSetAngle(PRTp, M_SEARCH_ANGLE_TOLERANCE,1);
	//搜索角度插补方式  
	/* Set the search model angle interpolation mode to bilinear. */
	MpatSetAngle(PRTp, M_SEARCH_ANGLE_INTERPOLATION_MODE, M_BILINEAR);

	//MpatSetSearchParameter(PRTp, M_FAST_FIND,  M_ENABLE );

	MpatSetAcceptance(PRTp,CertainScore-10 < 1?10:CertainScore-10);
	MpatSetCertainty(PRTp ,CertainScore);

	MpatSetPosition(PRTp,roiX,roiY,roiW,roiH);

	
	long value;
	MpatInquire(PRTp,M_PREPROCESSED+M_TYPE_LONG,&value);
	if (!value)
	{
		MpatPreprocModel(SrhImage,PRTp,M_DEFAULT);
	}
	return 0;
}

int CMilPat::Create(BOOL bLoad)
{
	if (milSystem == M_NULL)
	{
		return 0;
	}
	if (!bLoad)
	{
		MbufPutColor(SrhImage,M_SINGLE_BAND,M_ALL_BANDS,pImageBuf);
		memcpy(pRegImgBuf,pImageBuf,CCD_W*CCD_H);
	}
	else
	{
		MbufPutColor(SrhImage,M_SINGLE_BAND,M_ALL_BANDS,pRegImgBuf);
	}

	if (PRTp)
	{
		MpatFree(PRTp);
	}
	MpatAllocModel(milSystem,SrhImage, dx,dy,dw,dh,M_NORMALIZED, &PRTp);

	MpatDraw(M_DEFAULT,PRTp,SrhImage,M_DRAW_IMAGE+M_DRAW_BOX+M_DRAW_POSITION,M_DEFAULT,M_ORIGINAL);	
	MbufSave("D:\\bmp1\\1.bmp",SrhImage);

	MIL_ID mim;
	MbufAllocColor(milSystem,1,dw,dh,8+M_UNSIGNED,M_IMAGE+M_PROC,&mim);
	MbufClear(mim,0);
	MpatCopy(PRTp,mim, M_DEFAULT);

	double dx = 100;
	double dy = 100;

	dx /= dw;
	dy /= dh; 

	if( dx > dy)
		dx = dy;
	else
		dy = dx;

	MbufClear(PRTpImg,0);
	MimResize(mim, PRTpImg,dx,dy,M_DEFAULT);

	MimTranslate(PRTpImg,PRTpImg,(100-dw*dx)/2,(100-dh*dy)/2,M_BILINEAR + M_OVERSCAN_CLEAR);

	MbufGetColor(PRTpImg, M_SINGLE_BAND,M_FLIP|M_ALL_BAND, TPImgBuf);

	MpatFree(PRResult);
	PRResult=M_NULL;
	MpatAllocResult(milSystem,SreachNum, &PRResult);

	bCreated = 1;

	PreProcess();

	return bCreated;
}

int CMilPat::DoSearch()
{
	if (milSystem == M_NULL)
	{
		return 0;
	}

	MbufPutColor(SrhImage,M_SINGLE_BAND,M_ALL_BANDS,pImageBuf);
	tm.Start();
	MpatFindModel(SrhImage,PRTp,PRResult);

	findTime = tm.Getms();
	ResultNum= MpatGetNumber(PRResult,M_NULL);

	if (ResultNum < 1 || ResultNum > 100)
	{
		memset(PRposx,0,100*sizeof(double));
		memset(PRposy,0,100*sizeof(double));
		memset(PRangle,0,100*sizeof(double));
		memset(PRScore,0,100*sizeof(double));
	}
	else
	{
		MpatGetResult(PRResult, M_POSITION_X, PRposx);
		MpatGetResult(PRResult, M_POSITION_Y, PRposy);
		MpatGetResult(PRResult, M_ANGLE , PRangle);
		MpatGetResult(PRResult, M_SCORE, PRScore);
	}

	int j = 0;
	for (int i = 0; i < ResultNum; i++)
	{
		if (PRScore[i] >= CertainScore )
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
				//MbufExport("D:\\bmp1\\3.bmp", M_BMP, tempImage);
				if (pMilBlob->DoSerach(tempImage, m_iThreashold, m_iBlobArea))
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
		MpatDraw(M_DEFAULT, PRResult, SrhImage,
			M_DRAW_BOX + M_DRAW_POSITION, M_DEFAULT, M_DEFAULT);
		MbufExport("D:\\bmp1\\2.bmp", M_BMP, SrhImage);
	}


	return 1;
}

int CMilPat::GetResult(double* score,double* posx,double* posy,double* angle,double* time)
{
	*score = PRScore[0];
	*posx  = (PRposx[0]-(CCD_W/2+centOffX))+0.5;
	*posy  = (PRposy[0]-(CCD_H/2+centOffY))+0.5;
	*angle = PRangle[0];
	*time  = (double)findTime;

	return 1;
}

int CMilPat::GetResult( int* num,double* score,double* posx,double* posy,double* angle,double* time )
{
	for (int i = 0; i < ResultNum2; i++)
	{
		score[i] = PRScore2[i];
		posx[i] = PRposx2[i] + 0.5;
		posy[i] = PRposy2[i] + 0.5;
		angle[i] = PRangle2[i];
	}
	*num   = ResultNum2;
	*time  = (double)findTime;
	return 1;
}

void CMilPat::GetTpBuf( PBYTE pBuf)
{
	memcpy(pBuf,TPImgBuf,100*100);
	return ;
}

int CMilPat::Save(FILE* pFile )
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

int CMilPat::Load( FILE* pFile )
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

int CMilPat::SetModSize( int x,int y,int w,int h )
{
	dx = x + centOffX;
	dy = y + centOffY;
	dw = w;
	dh = h;
	return 1;
}

int CMilPat::SetRoiSize( int x,int y,int w,int h )
{
	roiX = x + centOffX;
	roiY = y + centOffY;
	roiW = w;
	roiH = h;
	if (PRTp)
	{
		MpatSetPosition(PRTp,roiX,roiY,roiW,roiH);
	}
	
	return 1;
}

int CMilPat::SetScore( int score )
{
	CertainScore = score;
	return 1;
}

int CMilPat::SetId( int ccdid,int prid )
{
	m_ccdid = ccdid;
	m_prid = prid;
	return 0;
}

int CMilPat::SetSerachNum( int num )
{
	SreachNum = num;
	return 0;
}

int CMilPat::SetAngle(int angle)
{
	angleMin = angle;
	angleMax = angle;
	return 0;
}

int CMilPat::SetCentOff(int x, int y)
{
	centOffX = x;
	centOffY = y;
	return 0;
}
