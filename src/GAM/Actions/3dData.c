







#include "GAM.h"
#include "GAM/PlayAnim.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Family.h"
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "RND/RND.h"



typedef char GAM_PC_ct_3dData_lDrawMask[(offsetof(tdst3dData, lDrawMask) == 0xF0) ? 1 : -1];
typedef char GAM_PC_ct_3dData_xSHWHeight[(offsetof(tdst3dData, xSHWHeight) == 0x130) ? 1 : -1];
typedef char GAM_PC_ct_3dData_sizeof[(sizeof(tdst3dData) == 0x158) ? 1 : -1];
#include <string.h>
#include "TMP/Tmp_Ext.h"
#include "GAM/InitEnum.h"



#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "HIE/HieSpObj.h"



#define C3D_M_h3dData(p) ((MS_tdxHandleTo3dData)(p)->h_3dData)






#include "GAM/ChanList.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/Actions/CollSet.h"

float g_fGlobalAccelerationFactorForAnims = 1.0f;

/* 0x00435D70 */
void __cdecl fn_v3dDataAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_3dData = fn_h_3dDataRealAlloc();
    fn_v3dDataInitValueSAI(p_stObject->h_3dData);
}



unsigned long __cdecl fn_ul3dDataSizeOf(void)
{
	return(sizeof(struct tdst3dData_));
}


void __cdecl fn_v3dDataInitValueSAI(MS_tdxHandleTo3dData h_3dData)
{
    SAI_fn_bInsertArrayInTable((void *)&h_3dData->stGLIObjectMatrix,
                               sizeof(POS_tdstCompletePosition), M_3dData_SAIFlags);
}


void __cdecl fn_v3dDataFreeInitValueSAI(MS_tdxHandleTo3dData h_3dData)
{
    SAI_fn_bRemoveValueFromTable((void *)&h_3dData->stGLIObjectMatrix, M_3dData_SAIFlags);
}


MS_tdxHandleTo3dData __cdecl fn_h_3dDataRealAlloc(void)
{
    MS_tdxHandleTo3dData h_3dData;

    h_3dData = (MS_tdxHandleTo3dData)M_p_GameMallocInHLM(fn_ul3dDataSizeOf());
    MAT_fn_vSetIdentity(&h_3dData->stGLIObjectMatrix);
    h_3dData->ucFlagEndState = 0;
    h_3dData->ucFlagEndOfAnim = 0;
    h_3dData->ucFlagModifState = 0;
    h_3dData->uwForcedFrame = 0;
    h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
    h_3dData->wSizeOfArrayOfElts3d = 0;
    h_3dData->hMorphChannelList = NULL;
    h_3dData->h_StateInLastFrame = NULL;
    h_3dData->h_WantedState = NULL;
    h_3dData->h_CurrentState = NULL;
    h_3dData->h_CurrentObjectsTable = NULL;
    h_3dData->h_InitialObjectsTable = NULL;
    h_3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    h_3dData->bSkipCurrentFrame = FALSE;
    h_3dData->ulTimeDelay = 0;
    h_3dData->sLastFrame = -1;
    h_3dData->bStateJustModified = FALSE;
    h_3dData->uwNbEngineFrameSinceLastMechEvent = 0xFFFF;
    h_3dData->ucFrameRate = 0;
    h_3dData->lDrawMask = -1;
    h_3dData->lDrawMaskInit = -1;
    h_3dData->hLipsTable = NULL;
    h_3dData->xShadowScaleX = MTH_C_ONE;
    h_3dData->xShadowScaleY = MTH_C_ONE;
    h_3dData->xShadowQuality = 2;
    h_3dData->ucIsShadowClosed = 0;
    h_3dData->stLightDirForDynamicShadow.xX = MTH_C_ZERO;
    h_3dData->stLightDirForDynamicShadow.xY = MTH_C_ZERO;
    h_3dData->stLightDirForDynamicShadow.xZ = MTH_C_MinusONE;
    h_3dData->ucShadowRecLevel = 5;
    h_3dData->p_stShadowTexture = NULL;
    h_3dData->p_stShadowMaterial = NULL;
    h_3dData->stSHWDeformationVector.xX = MTH_C_ZERO;
    h_3dData->stSHWDeformationVector.xY = MTH_C_ZERO;
    h_3dData->stSHWDeformationVector.xZ = MTH_C_ZERO;
    h_3dData->xSHWHeight = 0.2f;
    fn_v3dDataSetBrainComputationFrequency(h_3dData, 1);
    h_3dData->cBrainCounter = -1;
    h_3dData->uwBrainMainCounter = (unsigned short)RND_fn_lGetLongRandomValue(0, 1, 0x11);
    fn_v3dDataSetLightComputationFrequency(h_3dData, 1);
    h_3dData->cLightCounter = -1;
    h_3dData->ucTransparency = 255;
    h_3dData->bDiscreetSpeed = FALSE;
    h_3dData->xDistNoInterpol = 30.0f;
    h_3dData->xDistNoDEnv = 50.0f;
    h_3dData->xDistNoMorphing = 10.0f;
    LST2_M_DynamicInitAnchor(&h_3dData->hForSubAnimInUseArray);
    h_3dData->hSkinMaterial = NULL;
    h_3dData->xSkinIndex = 0;
    return h_3dData;
}


void __cdecl fn_v3dDataCopyClone(struct tdstEngineObject_ *_p_stObjectDest,
                                 struct tdstEngineObject_ *_p_stObjectSrc)
{
    void *pv_tmp1 = _p_stObjectDest->h_3dData->hArrayOfChannels;
    void *pv_tmp2 = _p_stObjectDest->h_3dData->stFrame3d.p_stArrayOfElts3d;
    void *pv_tmp3 = _p_stObjectDest->h_3dData->hFirstActiveChannel;
    void *pv_tmp4 = _p_stObjectDest->h_3dData->hMorphChannelList;
    unsigned short wSize = _p_stObjectDest->h_3dData->wSizeOfArrayOfElts3d;

    memcpy(_p_stObjectDest->h_3dData, _p_stObjectSrc->h_3dData, fn_ul3dDataSizeOf());


    _p_stObjectDest->h_3dData->hArrayOfChannels = pv_tmp1;
    _p_stObjectDest->h_3dData->stFrame3d.p_stArrayOfElts3d = pv_tmp2;
    _p_stObjectDest->h_3dData->hFirstActiveChannel = pv_tmp3;
    _p_stObjectDest->h_3dData->hMorphChannelList = pv_tmp4;
    _p_stObjectDest->h_3dData->wSizeOfArrayOfElts3d = wSize;
}


void __cdecl fn_v3dDataFree(struct tdstEngineObject_ *p_stObject)
{
    tdxHandleToSubAnimInUse hThisSubAnim, hNextSubAnim;
    long i;

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_v3dDataFreeInitValueSAI(p_stObject->h_3dData);

    PLA_fn_vDesInitAllChildOfCharacter(NULL, p_stObject);
    fn_vFreeMorphList((void *)&(p_stObject->h_3dData->hMorphChannelList));

    LST2_M_DynamicForEachMovingElementOf(&p_stObject->h_3dData->hForSubAnimInUseArray, hThisSubAnim, hNextSubAnim, i)
    {
        LST2_M_DynamicIsolate(hThisSubAnim);
        M_GameFreeInTempHLM(hThisSubAnim);
    }
}


void __cdecl fn_v3dDataDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    tdxHandleToSubAnimInUse hThisSubAnim, hNextSubAnim;
    long i;

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_MapLoaded:
        PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject), p_stObject);
        fn_vFreeMorphList((void *)&(p_stObject->h_3dData->hMorphChannelList));
        break;
    }

    LST2_M_DynamicForEachMovingElementOf(&p_stObject->h_3dData->hForSubAnimInUseArray, hThisSubAnim, hNextSubAnim, i)
    {
        LST2_M_DynamicIsolate(hThisSubAnim);
        M_GameFreeInTempHLM(hThisSubAnim);
    }
}




void __cdecl fn_v3dDataInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    tdxHandleToObjectsTablesList hOTLE;
    tdxHandleToSubAnimInUse hThisSubAnim, hNextSubAnim;
    long i;

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);


    if ((eObjectInit == OTI_LoadSavedGame) || (eObjectInit == OTI_PlayerDead))
    {
        HIE_tdstSuperObject *hFather;
        HIE_tdstSuperObject *hCharacter;


        fn_v3dDataSetMatrix(p_stObject->h_3dData, fn_p_st3dDataGetMatrixInit(p_stObject->h_3dData));

        hCharacter = M_GetSuperObject(p_stObject);


        if (hCharacter && (hFather = HIE_fn_hGetSuperObjectFather(hCharacter)) != NULL)
        {

            MAT_fn_vCompose(
                fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData),
                HIE_fn_hGetSuperObjectGlobalMatrix(hFather),
                fn_p_st3dDataGetMatrix(p_stObject->h_3dData));
        }
    }


    {
        HIE_tdstSuperObject *h_SupObject;

        h_SupObject = M_GetSuperObject(p_stObject);
        if (h_SupObject)
        {
            h_SupObject->fTransparenceLevel = MTH_M_xLongToReal(C3D_M_h3dData(p_stObject)->ucTransparency);
        }
    }

    fn_vCorrectAllActivationLists(p_stObject);

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
        break;
    case OTI_MapLoaded:
        fn_v3dDataInitValueSAI(p_stObject->h_3dData);
        fn_v3dDataSavedValueSAI(p_stObject->h_3dData);
        C3D_M_h3dData(p_stObject)->hArrayOfChannels = NULL;
        C3D_M_h3dData(p_stObject)->ulNumberOfChannels = ((tdstFamily *)C3D_M_h3dData(p_stObject)->h_Family)->ulNumberOfChannels;

    case OTI_LoadSavedGame:
    case OTI_PlayerDead:
    case OTI_ReinitTheMap:
        C3D_M_h3dData(p_stObject)->bAnimMatrixChanged = TRUE;
        fn_vTakeControlOfChannel(p_stObject, (unsigned short)-1, FALSE);
        fn_v3dDataSetStartTime(C3D_M_h3dData(p_stObject), 0);
        fn_v3dDataSetTimeDelay(C3D_M_h3dData(p_stObject), 0);
        fn_v3dDataSetTimePreviousFrame(C3D_M_h3dData(p_stObject), 0);

        PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject), p_stObject);

        memset(&C3D_M_h3dData(p_stObject)->stFrame3d, 0, sizeof(tdstFrame3d));

        fn_v3dDataSetCurrentHieCouples(C3D_M_h3dData(p_stObject), NULL);
        fn_v3dDataSetCurrentHieNbCouples(C3D_M_h3dData(p_stObject), 0);
        fn_v3dDataSetSizeOfArrayOfElts3d(C3D_M_h3dData(p_stObject), 0);

        C3D_M_h3dData(p_stObject)->lLastComputeFrame = 0;

        C3D_M_h3dData(p_stObject)->bStateJustModified = FALSE;
        fn_v3dDataSetFrameRate(C3D_M_h3dData(p_stObject), 0);

        C3D_M_h3dData(p_stObject)->hLipsTable = NULL;

        fn_v3dDataSetCurrentState(C3D_M_h3dData(p_stObject), NULL);

        C3D_M_h3dData(p_stObject)->stFrame3d.p_stArrayOfElts3d = NULL;
        C3D_M_h3dData(p_stObject)->stFrame3d.p_stAnim = NULL;

        C3D_M_h3dData(p_stObject)->lDrawMask = C3D_M_h3dData(p_stObject)->lDrawMaskInit;
        C3D_M_h3dData(p_stObject)->cBrainCounter = -1;
        C3D_M_h3dData(p_stObject)->bSkipCurrentFrame = FALSE;
        C3D_M_h3dData(p_stObject)->cLightCounter = -1;

    case OTI_AlwaysCreated:
        fn_vInitMorphList((CHN_tdxHandleToMorphList *)&C3D_M_h3dData(p_stObject)->hMorphChannelList);

        hOTLE = fn_h3dDataGetInitialObjectsTable(C3D_M_h3dData(p_stObject));
        if (hOTLE != NULL && fn_d_hGetInitObjectsTable(hOTLE) != NULL)
            fn_vReInitObjectTable(hOTLE);

        C3D_M_h3dData(p_stObject)->uwBrainMainCounter = (unsigned short)RND_fn_lGetLongRandomValue(0, 1, 0x11);

        fn_v3dDataSetBrainComputationFrequency(C3D_M_h3dData(p_stObject), 1);
        break;
    }

    if (M_GetSuperObject(p_stObject) != NULL)
    {
        PLA_fn_vInitNewState(M_GetSuperObject(p_stObject), fn_h3dDataGetInitialState(C3D_M_h3dData(p_stObject)));
        HIE_fn_vSetSuperObjectDrawMask(M_GetSuperObject(p_stObject), C3D_M_h3dData(p_stObject)->lDrawMask);
    }

    LST2_M_DynamicForEachMovingElementOf(&p_stObject->h_3dData->hForSubAnimInUseArray, hThisSubAnim, hNextSubAnim, i)
    {
        LST2_M_DynamicIsolate(hThisSubAnim);
        M_GameFreeInTempHLM(hThisSubAnim);
    }
    p_stObject->h_3dData->h_CurrentCineActor = NULL;
}

/* 0x00436610 */
void fn_v3dDataSetFrameRate(tdst3dData* h_3dData, unsigned char ucFrameRate)
{
    unsigned char ucFrameRate2;
    ucFrameRate2 = ucFrameRate * g_fGlobalAccelerationFactorForAnims;
    if (ucFrameRate > 1) {
        h_3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount -
            (h_3dData->ucFrameRate * (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_3dData->ulStartTime)) / ucFrameRate2;
    }
    h_3dData->ucFrameRate = ucFrameRate2;
}

/* 0x00436690 */
void __cdecl fn_v3dDataFactorFrameRate(MS_tdxHandleTo3dData _h3dData, unsigned long _ulFactor100)
{
    unsigned long ulNbFrames;
    unsigned char ucFrameRate =
        (unsigned char)(fn_scGetSpeedInState(fn_h3dDataGetCurrentState(_h3dData)) * _ulFactor100 / 100L);

    if (ucFrameRate > 1)
    {
        ulNbFrames = (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - _h3dData->ulStartTime) * _h3dData->ucFrameRate;
        _h3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - ulNbFrames / ucFrameRate;
        _h3dData->ucFrameRate = ucFrameRate;
    }
}



void fn_v3dDataSetGlobalAccelerationFactor(MTH_tdxReal xFactor)
{
    g_fGlobalAccelerationFactorForAnims = xFactor;
}

/* 0x00436710 */
void fn_v3dDataSetBrainComputationFrequency(tdst3dData* h_3dData, unsigned char _ucFrequency)
{
    h_3dData->ucBrainComputationFrequency = _ucFrequency;
    if (h_3dData->cBrainCounter >= h_3dData->ucBrainComputationFrequency)
        h_3dData->cBrainCounter = 0;
}

/* 0x00436740 */
void fn_v3dDataUpdateBrainCounter(HIE_tdstSuperObject* _hCharacter)
{
    tdst3dData* h_3dData;

    if (_hCharacter)
    {
        h_3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
        if (h_3dData)
        {
            h_3dData->cBrainCounter++;
            if (h_3dData->cBrainCounter >= h_3dData->ucBrainComputationFrequency)
                h_3dData->cBrainCounter = 0;
        }
    }
}


ACP_tdxBool __cdecl fn_b3dDataCanComputeBrain(HIE_tdstSuperObject *_hCharacter)
{
    if (_hCharacter && M_GetMSHandle(_hCharacter, 3dData))
    {
        MS_tdxHandleTo3dData h_3dData = M_GetMSHandle(_hCharacter, 3dData);

        return (ACP_tdxBool)(h_3dData->cBrainCounter == 0);
    }
    return TRUE;
}

/* 0x004367A0 */
void __cdecl fn_v3dDataSetLightComputationFrequency(MS_tdxHandleTo3dData h_3dData, unsigned char _ucFrequency)
{
    h_3dData->ucLightComputationFrequency = _ucFrequency;
    if (h_3dData->cLightCounter >= h_3dData->ucLightComputationFrequency)
        h_3dData->cLightCounter = 0;
}


/* 0x004367D0 */
void fn_v3dDataUpdateLightCounter(HIE_tdxHandleToSuperObject hSprObj)
{
    MS_tdxHandleTo3dData h_3dData;

    if (hSprObj != NULL) {
        h_3dData = M_GetMSHandle(hSprObj, 3dData);
        if (h_3dData != NULL) {
            if (++h_3dData->cLightCounter == h_3dData->ucLightComputationFrequency) {
                h_3dData->cLightCounter = 0;
            }
        }
    }
}


/* 0x00436810 */
BOOL fn_b3dDataGetUserEventFlag(MS_tdxHandleTo3dData h_3dData, unsigned char _ucFlagIndex, MTH3D_tdstVector *_p_stPosition  )
{
    unsigned char ucMask = (unsigned char) (1 << _ucFlagIndex);
    if ( _p_stPosition )
        *_p_stPosition = h_3dData->stLastEventGlobalPosition;
    return (h_3dData->ucUserEventFlags & ucMask);
}


/* 0x00436860 */
void fn_v3dDataSetUserEventFlag( MS_tdxHandleTo3dData h_3dData,unsigned char _ucFlagIndex, BOOL _bSet, MTH3D_tdstVector *_p_stPosition )
{
    unsigned char ucMask = (unsigned char) (1 << _ucFlagIndex);
    if (_bSet)
        h_3dData->ucUserEventFlags |= ucMask;
    else
        h_3dData->ucUserEventFlags &= ~ucMask;
    if ( _p_stPosition )
        h_3dData->stLastEventGlobalPosition = *_p_stPosition;
}


/* 0x004368B0 */
void fn_vAllocArrayOfElts3d(MS_tdxHandleTo3dData h_3dData, unsigned short _wNumberOfElts3d)
{
    unsigned short wCurrentSize = fn_w3dDataGetSizeOfArrayOfElts3d(h_3dData);

    if (_wNumberOfElts3d > wCurrentSize)
    {
        if (fn_p_st3dDataGetCurrentFrame(h_3dData)->p_stArrayOfElts3d)
        {
            TMP_M_Free(fn_p_st3dDataGetCurrentFrame(h_3dData)->p_stArrayOfElts3d);
        }
        fn_p_st3dDataGetCurrentFrame(h_3dData)->p_stArrayOfElts3d =
            (struct tdstElement3d_ *)TMP_M_p_Malloc(sizeof(struct tdstElement3d_) * _wNumberOfElts3d);
        fn_v3dDataSetSizeOfArrayOfElts3d(h_3dData, _wNumberOfElts3d);
    }
}



/* 0x00436910 */
void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData)
{
    struct tdstElement3d_* p_stElts3d;

    p_stElts3d = h_3dData->stFrame3d.p_stArrayOfElts3d;
    if (p_stElts3d)
    {
        HMU_fn_vFree((void**)&p_stElts3d, 1);
    }
    h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
    h_3dData->wSizeOfArrayOfElts3d = 0;
}


void fn_vRemoveSubAnimation(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim)
{
	MS_tdxHandleTo3dData h3dData = M_GetMSHandle(_hCharacter, 3dData);
	tdxHandleToSubAnim hSubAnimInFamily;
	tdxHandleToSubAnimInUse hSubAnimInUse, hNextSubAnimInUse;
	long i;

	LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
	LST2_M_DynamicForEachMovingElementOf(&h3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnimInUse, i)
	{
		if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
		{
			LST2_M_DynamicIsolate(hSubAnimInUse);
			fn_vDesInitAllSubEvents(_hCharacter, hSubAnimInUse);
			M_GameFreeInTempHLM(hSubAnimInUse);
			break;
		}
	}
}


long fn_bTestCustomBitSubAnim(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim, unsigned long ulBitNumber)
{
	MS_tdxHandleTo3dData h3dData = M_GetMSHandle(_hCharacter, 3dData);
	tdxHandleToSubAnim hSubAnimInFamily;
	tdxHandleToSubAnimInUse hSubAnimInUse, hNextSubAnimInUse;
	long i;

	LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
	LST2_M_DynamicForEachMovingElementOf(&h3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnimInUse, i)
	{
		if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
			return (hSubAnimInUse->ulCustombit & (1 << ulBitNumber)) != 0;
	}
	return FALSE;
}


long fn_bTestSubAnim(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim)
{
	MS_tdxHandleTo3dData h3dData = M_GetMSHandle(_hCharacter, 3dData);
	tdxHandleToSubAnim hSubAnimInFamily;
	tdxHandleToSubAnimInUse hSubAnimInUse;
	long i;

	LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
	LST2_M_DynamicForEachElementOf(&h3dData->hForSubAnimInUseArray, hSubAnimInUse, i)
	{
		if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
			return TRUE;
	}
	return FALSE;
}


void fn_vStopSubAnimationAtEnd(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim)
{
	MS_tdxHandleTo3dData h3dData = M_GetMSHandle(_hCharacter, 3dData);
	tdxHandleToSubAnim hSubAnimInFamily;
	tdxHandleToSubAnimInUse hSubAnimInUse;
	long i;

	LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
	LST2_M_DynamicForEachElementOf(&h3dData->hForSubAnimInUseArray, hSubAnimInUse, i)
	{
		if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
		{
			hSubAnimInUse->ulLoop = 1;
			break;
		}
	}
}


long fn_bSubAnimRunning(HIE_tdstSuperObject *_hCharacter)
{
	return LST2_M_DynamicGetNumberOfElements(&M_GetMSHandle(_hCharacter, 3dData)->hForSubAnimInUseArray) > 0;
}


void fn_vAddSubAnimation(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim, unsigned char bStop, unsigned long ulLoop)
{
	MS_tdxHandleTo3dData h3dData = M_GetMSHandle(_hCharacter, 3dData);
	tdxHandleToSubAnim hSubAnimInFamily;
	tdxHandleToSubAnimInUse hSubAnimInUse, hNewSubAnimInUse;
	long i;

	if (fn_bTestSubAnim(_hCharacter, ulNumberOfSubAnim) == TRUE)
	{
		LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
		LST2_M_DynamicForEachElementOf(&h3dData->hForSubAnimInUseArray, hSubAnimInUse, i)
		{
			if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
			{
				hSubAnimInUse->xFrameNumber = MTH_C_ZERO;
				hSubAnimInUse->bStop = bStop;
				hSubAnimInUse->ulLoop = ulLoop;
				hSubAnimInUse->ulStartFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
				fn_vInitAllSubEvents(_hCharacter, hSubAnimInUse);
				break;
			}
		}
	}
	else
	{
		LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
		if (hSubAnimInFamily)
		{
			hNewSubAnimInUse = (tdxHandleToSubAnimInUse)M_p_GameMallocInTempHLM(sizeof(tdstSubAnimInUse));
			hNewSubAnimInUse->p_stTheSubAnim = hSubAnimInFamily;
			hNewSubAnimInUse->ulCustombit = 0;
			hNewSubAnimInUse->xFrameNumber = MTH_C_ZERO;
			hNewSubAnimInUse->bStop = bStop;
			hNewSubAnimInUse->ulLoop = ulLoop;
			hNewSubAnimInUse->ulStartFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
			fn_vInitAllSubEvents(_hCharacter, hNewSubAnimInUse);
			LST2_M_DynamicInitElement(hNewSubAnimInUse);
			LST2_M_DynamicAddTail(&h3dData->hForSubAnimInUseArray, hNewSubAnimInUse);
		}
	}
}


void fn_vSetCustombitSubAnim(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim, unsigned long ulBitNumber, long bValue)
{
	MS_tdxHandleTo3dData h3dData = M_GetMSHandle(_hCharacter, 3dData);
	tdxHandleToSubAnim hSubAnimInFamily;
	tdxHandleToSubAnimInUse hSubAnimInUse, hNextSubAnimInUse;
	long i;

	LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForSubAnimArray, hSubAnimInFamily, (long)ulNumberOfSubAnim, i);
	LST2_M_DynamicForEachMovingElementOf(&h3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnimInUse, i)
	{
		if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
		{
			if (!bValue)
				hSubAnimInUse->ulCustombit &= ~(1 << ulBitNumber);
			else
				hSubAnimInUse->ulCustombit |= 1 << ulBitNumber;
		}
	}
}


ACP_tdxBool fn_b3dDataCanComputeLight(HIE_tdxHandleToSuperObject _hCharacter)
{
    return TRUE;
}


void fn_v3dDataSavedValueSAI(MS_tdxHandleTo3dData h_3dData)
{
}
