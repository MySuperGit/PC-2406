#include "StdAfx.h"
#include "MilSystem.h"

// global variable
MIL_ID milApplication = M_NULL;
MIL_ID milSystem = M_NULL;

CMILSystem::CMILSystem()
{
}

CMILSystem::~CMILSystem()
{

}

int CMILSystem::InitMIL()
{
	if (milApplication)
	{
		return 0;
	}
	//MappInit(&milApplication,&milSystem);
	MappAlloc(M_DEFAULT, &milApplication);
	MsysAlloc(M_SYSTEM_DEFAULT, M_DEFAULT, M_DEFAULT, &milSystem);
	MappControl(M_ERROR, M_PRINT_DISABLE);
	return(1);
}


int CMILSystem::ExitMIL()
{
	if(milApplication && milSystem)
	{
		//Mapp_UnInit(milApplication,milSystem);
		MappFreeDefault(milApplication, milSystem, NULL, M_NULL, M_NULL);
	}
	milApplication = M_NULL;
	milSystem = M_NULL;

	return 1;
}