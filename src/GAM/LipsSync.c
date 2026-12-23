#include "CPA_std.h"
#include "GAM/Options/Options.h"
#include "GAM/Macros.h"
#include "GAM/STRUCTUR/MemGame.h"
#include "GAM/ErrGame.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/STRUCTUR/StdObjSt.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/Basic.h"
#include "GAM/GameEng.h"
#include "GAM/Objinit.h"
#include "GAM/ZeMem.h"
#include "GAM/Micros.h"
#include "GAM/ObjsTbls.h"
#include "GAM/LipsSync.h"
#include "GAM/PlayAnim.h"
#include "SND/SND.h"

void fn_vSetSoundHandle(tdxHandleOfLipsSynchroTable hLSTable,long handle)
{
	hLSTable->lSoundHandle=handle;
}

long fn_lGetSoundHandle(tdxHandleOfLipsSynchroTable hLSTable)
{
	return hLSTable->lSoundHandle;
}

extern SndReal SND_fn_rGetPosSound(long handle);

void fn_vStartLipsSynchro(HIE_tdxHandleToSuperObject hSOM,tdxHandleOfLipsSynchroTable hLipsTable)
{ long lSoundHandle;
	SND_tduRefEvt pEvt;

	fn_v3dDataSetLipsTable(M_GetMSHandle(hSOM,3dData),hLipsTable);
	fn_v3dDataSetStartSynchroFrame(M_GetMSHandle(hSOM,3dData),0);
	fn_v3dDataSetCurrentSynchroFrame(M_GetMSHandle(hSOM,3dData),0);

	pEvt.pstPtr=hLipsTable->p_stSndEvent;
	lSoundHandle=SND_fn_s32SendRequestSound((long)hSOM,-1,g_lSoundObjectTypeLipsSynchro,pEvt,0,NULL);
	fn_vSetSoundHandle(hLipsTable,lSoundHandle);

	hLipsTable->iIndex=-1;
}

extern long fn_lGetSoundHandle(tdxHandleOfLipsSynchroTable hLSTable);
extern SndReal SND_fn_rGetPosSound(long handle);

long fn_lLSGetSpeed(tdxHandleOfLipsSynchroTable hLSTable)
{
	return hLSTable->lSpeed;
}

long fn_lLSGetNumberOfFrame(tdxHandleOfLipsSynchroTable hLSTable)
{
	return hLSTable->lNumberOfFrames;
}

BOOL fn_bIsDiscussionOver(HIE_tdxHandleToSuperObject hSOM)
{
	return (fn_x3dDataGetLipsTable(M_GetMSHandle(hSOM,3dData))==NULL);
}

short fn_vGetLipsSynchObject(HIE_tdxHandleToSuperObject hSOM,short wChannelNumber)
{
  MS_tdxHandleTo3dData hCurrent3dData=M_GetMSHandle(hSOM,3dData);
  tdxHandleOfLipsSynchroTable hLipsTable=fn_x3dDataGetLipsTable(hCurrent3dData);
  unsigned char ucAnimSpeed;
  unsigned char ucLipsSpeed;
  unsigned short uwLipsFrame;
  unsigned short uwStartSynchroFrame,uwCurrentSynchroFrame;
  tdstObjectsTablesList * hObjTable;
  short i;
  short wObject2=0,wObject1=0,wObject=0,wDistance,wDistance1;
  BOOL bFound=FALSE;
  HIE_tdxHandleToSuperObject hChild;
  short a_wObjectSelected[255],wNbOS=0,a_wObjectSelected2[255],wNbOS2=0;
  SndReal xSndTime;
  float fTimeInSeconds;

	if (!hLipsTable)
		return NO_LIPS;

	for (i=0;i<hLipsTable->ucNumberOfChannelAffected;i++)
		if (hLipsTable->ucChannelAffected[i]==wChannelNumber)
			bFound=TRUE;

	if (!bFound)

		return NO_LIPS;

	ucAnimSpeed=fn_uc3dDataGetFrameRate(hCurrent3dData);
	ucLipsSpeed=(unsigned char)fn_lLSGetSpeed(hLipsTable);
	uwStartSynchroFrame=fn_uw3dDataGetStartSynchroFrame(hCurrent3dData);
	uwCurrentSynchroFrame=fn_uw3dDataGetCurrentSynchroFrame(hCurrent3dData);

	xSndTime=SND_fn_rGetPosSound(fn_lGetSoundHandle(hLipsTable));
	fTimeInSeconds=(float)M_RealToDoubleSnd(xSndTime);
	uwLipsFrame=(unsigned short)((fTimeInSeconds-uwStartSynchroFrame)*ucLipsSpeed);

	if ((uwLipsFrame>fn_lLSGetNumberOfFrame(hLipsTable))||(xSndTime==SND_C_POS_ENDED)||(xSndTime==SND_C_POS_UNKNOWN))
	{
		SND_fn_vKillObjectSound2((long)hSOM,g_lSoundObjectTypeLipsSynchro);
		for (hChild=hSOM->hFirstElementDyn;hChild!=NULL;hChild=hChild->hNextBrotherDyn)
			SND_fn_vKillObjectSound2((long)hChild,g_lSoundObjectTypeLipsSynchro);

		hLipsTable->iIndex=-1;
		fn_v3dDataSetLipsTable(M_GetMSHandle(hSOM,3dData),NULL);
		return NO_LIPS;
	}

	hObjTable=fn_h3dDataGetCurrentObjectsTable(hCurrent3dData);

	if (hLipsTable->p_stTable[uwLipsFrame].ucPhoneme==NO_PHONEME)
		return NO_LIPS;

	wDistance1=(short)LARGE_NUMBER;
	for (i=0;i<hObjTable->wNumberOfElement;i++)
	{
		if (hObjTable->d_stObjectsTable[i].wTypeOfTarget!=C_wTdO_PhysicalObject)
			continue;
		wDistance=(short)abs(hObjTable->d_stObjectsTable[i].ucPhoneme-hLipsTable->p_stTable[uwLipsFrame].ucPhoneme);

		if (wDistance==wDistance1)
		{	a_wObjectSelected[wNbOS++]=i;
		}

		if (wDistance<wDistance1)
		{	wDistance1=wDistance;
			wObject=i;
			wNbOS=0;
			a_wObjectSelected[wNbOS++]=i;
		}
	}

	wDistance1=(short)LARGE_NUMBER;
	for (i=0;i<wNbOS;i++)
	{
		if (hObjTable->d_stObjectsTable[a_wObjectSelected[i]].wTypeOfTarget!=C_wTdO_PhysicalObject)
			continue;
		if (hObjTable->d_stObjectsTable[a_wObjectSelected[i]].ucPhoneme!=hObjTable->d_stObjectsTable[wObject].ucPhoneme)
			continue;
		wDistance=(short)abs(hObjTable->d_stObjectsTable[a_wObjectSelected[i]].ucIntensity-hLipsTable->p_stTable[uwLipsFrame].ucIntensity);

		if (wDistance==wDistance1)
		{	a_wObjectSelected2[wNbOS2++]=a_wObjectSelected[i];
		}

		if (wDistance<wDistance1)
		{	wDistance1=wDistance;
			wObject1=a_wObjectSelected[i];
			wNbOS2=0;
			a_wObjectSelected2[wNbOS2++]=a_wObjectSelected[i];
		}
	}

	wDistance1=(short)LARGE_NUMBER;
	for (i=0;i<wNbOS2;i++)
	{
		if (hObjTable->d_stObjectsTable[a_wObjectSelected2[i]].wTypeOfTarget!=C_wTdO_PhysicalObject)
			continue;
		if ((hObjTable->d_stObjectsTable[a_wObjectSelected2[i]].ucPhoneme!=hObjTable->d_stObjectsTable[wObject].ucPhoneme)||
			(hObjTable->d_stObjectsTable[a_wObjectSelected2[i]].ucIntensity!=hObjTable->d_stObjectsTable[wObject1].ucIntensity))
			continue;
		wDistance=(short)abs(hObjTable->d_stObjectsTable[a_wObjectSelected2[i]].ucExpression-hLipsTable->p_stTable[uwLipsFrame].ucExpression);
		if (wDistance<wDistance1)
		{	wDistance1=wDistance;
			wObject2=a_wObjectSelected2[i];
		}
	}

	return wObject2;
}

void fn_vStopLipsSynchro(HIE_tdxHandleToSuperObject hSOM)
{ tdxHandleOfLipsSynchroTable hLipsTable;

	hLipsTable=fn_x3dDataGetLipsTable(M_GetMSHandle(hSOM,3dData));
	if (hLipsTable)
	{

		SND_fn_vKillObjectSound2((long)hSOM,g_lSoundObjectTypeLipsSynchro);
	}
	fn_v3dDataSetLipsTable(M_GetMSHandle(hSOM,3dData),NULL);
}
