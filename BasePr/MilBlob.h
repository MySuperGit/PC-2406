#pragma once



class CMilBlob
{
public:
	CMilBlob();
	~CMilBlob();

public:
	int Init();
	int Exit();

	BOOL DoSerach(MIL_ID image,int threshold,int Area);
	BOOL GetResult();

	void SetImage(MIL_ID image) { SrhImage = image; }
private:
	MIL_ID  SrhImage; //search image buffer
	MIL_ID  milBlobFeatureList;
	MIL_ID milBlobResult;

	int m_iMinArea;
	BOOL m_bResultOK;
};