#include "StdAfx.h"
#include "MilBlob.h"

extern MIL_ID milApplication;
extern MIL_ID milSystem;

CMilBlob::CMilBlob()
{
	m_iMinArea = 100;
	m_bResultOK = FALSE;
}

CMilBlob::~CMilBlob()
{

}

int CMilBlob::Init()
{
	if (milSystem == M_NULL)
	{
		return 0;
	}

	// Allocate a feature list. 
	MblobAllocFeatureList(milSystem, &milBlobFeatureList);

	// Enable the Area and Center Of Gravity feature calculation.  
	MblobSelectFeature(milBlobFeatureList, M_AREA);
	//MblobSelectFeature(milBlobFeatureList, M_CENTER_OF_GRAVITY);

    // Allocate a blob result buffer. 
	MblobAllocResult(milSystem, &milBlobResult);
	return 0;
}

int CMilBlob::Exit()
{
	MblobFree(milBlobResult);
	MblobFree(milBlobFeatureList);
	milBlobFeatureList = M_NULL;
	milBlobResult = M_NULL;
	return 0;
}

BOOL CMilBlob::DoSerach(MIL_ID image, int threshold, int Area)
{
	m_bResultOK = FALSE;
	SrhImage = image;
	m_iMinArea = Area;
	MimBinarize(SrhImage, SrhImage, M_LESS_OR_EQUAL, threshold, M_NULL);
	MimOpen(SrhImage, SrhImage, 1L, M_BINARY);
	MimDilate(SrhImage, SrhImage, 1L, M_BINARY);
	//MbufExport("D:\\bmp1\\4.bmp", M_BMP, SrhImage);
	//Calculate selected features for each blob. 
	MblobCalculate(SrhImage, M_NULL, milBlobFeatureList, milBlobResult);

	MblobSelect(milBlobResult, M_EXCLUDE, M_AREA, M_LESS_OR_EQUAL,
		m_iMinArea, M_NULL);

	long TotalBlobs = 0;
	MblobGetNumber(milBlobResult, &TotalBlobs);
	if (TotalBlobs >= 1)
	{
		m_bResultOK = TRUE;
	}
	return m_bResultOK;
}

BOOL CMilBlob::GetResult()
{
	return m_bResultOK;
}

