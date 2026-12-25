













#include "GAM.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "SPO.h"
#include "POS.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH_fx19.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/InitEnum.h"
#include "GAM/ZeMem.h"
#include "GAM/MainChar.h"


extern HIE_tdxHandleToSuperObject	g_hOldTargetedPerso;




CAM_tdstCameraConstants CAM_g_stCameraConstants;
CAM_tdstCameraConstants CAM_g_stCopyCameraConstants;


/* 0x00442940 */
void CAM_fn_vLoadCameraConstants(void)
{
	CAM_g_stCameraConstants.xRayCameraSphereToGo1 = MTH_M_xConstFloatToReal(0.35f);
	CAM_g_stCameraConstants.xRayCameraSphereToGo2 = MTH_M_xConstFloatToReal(0.35f);
	CAM_g_stCameraConstants.xRayCameraSphereToSee1 = MTH_M_xConstFloatToReal(0.10f);
	CAM_g_stCameraConstants.xRayCameraSphereToSee2 = MTH_M_xConstFloatToReal(0.10f);

	CAM_g_stCameraConstants.xBaseAngleComputePosNormal = MTH_C_PiBy4;
	CAM_g_stCameraConstants.xBaseAngleComputePosFailure = MTH_C_PiBy4;
	CAM_g_stCameraConstants.xBaseCutAngle = MTH_C_PiBy8;

	CAM_g_stCameraConstants.xAverageForComputePos = MTH_M_xConstFloatToReal(0.40f);
	CAM_g_stCameraConstants.xAverageForComputeLinearSpeed = MTH_M_xConstFloatToReal(0.40f);

	CAM_g_stCameraConstants.xMinLinearSpeedCamera = MTH_M_xConstFloatToReal(0.005f);
	CAM_g_stCameraConstants.xMinLinearSpeedTgtPerso = MTH_M_xConstFloatToReal(0.01f);
	CAM_g_stCameraConstants.xMinAngularSpeedTgtPerso = MTH_M_xConstFloatToReal(0.01f);

	CAM_g_stCameraConstants.xEpsilonDynTgtAngle = MTH_C_PiBy4;
	CAM_g_stCameraConstants.xEpsilonDynTgtFocalAngle = MTH_C_PiBy16;
	CAM_g_stCameraConstants.xEpsilonForEqualVectors = MTH_M_xConstFloatToReal(0.5f);

	CAM_g_stCameraConstants.xOffsetMinDistPerso = MTH_M_xConstFloatToReal(0.05f);
	CAM_g_stCameraConstants.xDistanceForNoCut = MTH_C_5;

	CAM_g_stCameraConstants.xNumRayCameraCanGo = 3;
	CAM_g_stCameraConstants.xNumRayCameraCanSee = 1;

	CAM_g_stCameraConstants.xTickTestVisibility = 4;
	CAM_g_stCameraConstants.xTickFindBetterPos = 20;
	CAM_g_stCameraConstants.xTickFindBetterPosIfNoMove = 60;
	CAM_g_stCameraConstants.xTickFailureCantSee = 60;

	CAM_g_stCameraConstants.xDynSpeed_LinearFactNorm = MTH_C_3;
	CAM_g_stCameraConstants.xDynSpeed_LinearMax = MTH_M_xLongToReal(10);
	CAM_g_stCameraConstants.xDynSpeed_LinearMulPerso = MTH_M_xConstFloatToReal(1.5f);
	CAM_g_stCameraConstants.xDynSpeed_AngularFactNorm = MTH_C_3;
	CAM_g_stCameraConstants.xDynSpeed_AngularMax = MTH_C_3;
	CAM_g_stCameraConstants.xDynSpeed_AngularMulPerso = MTH_C_ZERO;
	CAM_g_stCameraConstants.xDynSpeed_TargetFactNorm = MTH_C_4;
	CAM_g_stCameraConstants.xDynSpeed_TargetMax = MTH_M_xLongToReal(10);
	CAM_g_stCameraConstants.xDynSpeed_TargetMulPerso = MTH_C_ONE;

	CAM_g_stCameraConstants.xCutAngleFactorPos = MTH_C_ONE;
	CAM_g_stCameraConstants.xCutAngleFactorTgt = MTH_C_ONE;

	CAM_g_stCameraConstants.wFlags = 0;
}


/* 0x00442AA0 */
unsigned int CAM_fn_ulCineinfoSizeOf(void)
{
    return 0x258;
}


extern void FUN_00443790(MS_tdxHandleToCineinfo _hCineinfo);
void CAM_fn_vCineinfoAlloc(struct tdstEngineObject_ *_p_stObject)
{
	if (_p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (_p_stObject->h_Cineinfo!=NULL)
		M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);


	_p_stObject->h_Cineinfo = CAM_fn_hCineinfoRealAlloc();
	_p_stObject->h_Cineinfo->hInit = CAM_fn_hCineinfoInternalRealAlloc();
	_p_stObject->h_Cineinfo->hCurrent = CAM_fn_hCineinfoInternalRealAlloc();
	_p_stObject->h_Cineinfo->hVisibility = CAM_fn_hCineinfoInternalRealAlloc();
	_p_stObject->h_Cineinfo->hWork = CAM_fn_hCineinfoInternalRealAlloc();


	MTH3D_M_vNullVector(&_p_stObject->h_Cineinfo->hInit->stShiftTarget);
	MTH3D_M_vNullVector(&_p_stObject->h_Cineinfo->hInit->stShiftPos);

	_p_stObject->h_Cineinfo->hInit->xDistMin = (MTH_tdxReal)6.0f;
	_p_stObject->h_Cineinfo->hInit->xDistMax = (MTH_tdxReal)6.0f;
	_p_stObject->h_Cineinfo->hInit->xBoundDistMin = (MTH_tdxReal)2.0f;
	_p_stObject->h_Cineinfo->hInit->xBoundDistMax = (MTH_tdxReal)10.0f;

	_p_stObject->h_Cineinfo->hInit->xAngleAlpha = MTH_C_ZERO;
	_p_stObject->h_Cineinfo->hInit->xAngleShiftAlpha = MTH_C_ZERO;
	_p_stObject->h_Cineinfo->hInit->xAngleTheta = MTH_C_ZERO;
	_p_stObject->h_Cineinfo->hInit->xAngleShiftTheta = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xLinearSpeed = (MTH_tdxReal)200.0f;
	_p_stObject->h_Cineinfo->hInit->xLinearIncreaseSpeed = (MTH_tdxReal)1.0f;
	_p_stObject->h_Cineinfo->hInit->xLinearDecreaseSpeed = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xAngularSpeed = (MTH_tdxReal)3.14f;
	_p_stObject->h_Cineinfo->hInit->xAngularIncreaseSpeed = (MTH_tdxReal)1.0f;
	_p_stObject->h_Cineinfo->hInit->xAngularDecreaseSpeed = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xTargetSpeed = (MTH_tdxReal)200.0f;
	_p_stObject->h_Cineinfo->hInit->xTargetIncreaseSpeed = (MTH_tdxReal)1.0f;
	_p_stObject->h_Cineinfo->hInit->xTargetDecreaseSpeed = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xFocal = (MTH_tdxReal)1.5f;

	_p_stObject->h_Cineinfo->hInit->xZMin = MTH_C_InfinitMinus;
	_p_stObject->h_Cineinfo->hInit->xZMax = MTH_C_InfinitPlus;

	_p_stObject->h_Cineinfo->hInit->hSuperObjectTargeted = NULL;
	_p_stObject->h_Cineinfo->hInit->hSecondSuperObjectTargeted = NULL;

	_p_stObject->h_Cineinfo->hInit->uwDNMFlags = 0;
	_p_stObject->h_Cineinfo->hInit->uwIAFlags = 0;

	_p_stObject->h_Cineinfo->hInit->eTypeOfViewport = CAM_e_NoViewport;
	_p_stObject->h_Cineinfo->hInit->cChannel = -1;
	_p_stObject->h_Cineinfo->hInit->bIsActive = 0;

	FUN_00443790(_p_stObject->h_Cineinfo);
	_p_stObject->h_Cineinfo->fTransparency = 128.0f;
	_p_stObject->h_Cineinfo->fTransparencySpeed = 1.0f;
	_p_stObject->h_Cineinfo->bLightComputation = 0;
}


MS_tdxHandleToCineinfo CAM_fn_hCineinfoRealAlloc(void)
{
	return((MS_tdxHandleToCineinfo)M_p_GameMallocInHLM(sizeof(struct tdstCineinfo_)));
}


MS_tdxHandleToInternalCineinfo CAM_fn_hCineinfoInternalRealAlloc(void)
{
	return((MS_tdxHandleToInternalCineinfo)M_p_GameMallocInHLM(sizeof(struct tdstInternalStructurCineinfo_)));
}

/* 0x00442CD0 */
void CAM_fn_vCineinfoFree(struct tdstEngineObject_ *_p_stObject)
{
	if (_p_stObject == NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (_p_stObject->h_Cineinfo == NULL)
		M_GameFatalError(E_uwGameMiniStructNull);

	if (_p_stObject->h_Cineinfo->hInit == NULL)
		M_GameFatalError(E_uwGameMiniStructNull);
	M_GameFreeInHLM(_p_stObject->h_Cineinfo->hInit);

	if (_p_stObject->h_Cineinfo->hCurrent == NULL)
		M_GameFatalError(E_uwGameMiniStructNull);
	M_GameFreeInHLM(_p_stObject->h_Cineinfo->hCurrent);

	if (_p_stObject->h_Cineinfo->hVisibility == NULL)
		M_GameFatalError(E_uwGameMiniStructNull);
	M_GameFreeInHLM(_p_stObject->h_Cineinfo->hVisibility);

	if (_p_stObject->h_Cineinfo->hWork == NULL)
		M_GameFatalError(E_uwGameMiniStructNull);
	M_GameFreeInHLM(_p_stObject->h_Cineinfo->hWork);

	M_GameFreeInHLM(_p_stObject->h_Cineinfo);
}



extern void FUN_00443790(MS_tdxHandleToCineinfo _hCineinfo);
void __cdecl CAM_fn_vInitCompleteCineinfo(struct tdstCineinfo_ *hCineinfo)
{
    if (g_ucIsEdInGhostMode)
        return;

    MTH3D_M_vNullVector(&hCineinfo->stLastFailedOrigin);
    MTH3D_M_vNullVector(&hCineinfo->stLastFailedWanted);

    MTH3D_M_vNullVector(&hCineinfo->stForceTarget);
    MTH3D_M_vNullVector(&hCineinfo->stForcePosition);
    MTH3D_M_vNullVector(&hCineinfo->stForceRefAxisY);
    MTH3D_M_vNullVector(&hCineinfo->stForceRefAxisZ);

    hCineinfo->xApexRatio = MTH_C_ZERO;
    hCineinfo->xLastDeltaCut = MTH_C_ZERO;

    hCineinfo->eState = CAM_e_State_GoToOptimal;

    hCineinfo->xCounter1 = MTH_C_ZERO;
    hCineinfo->xCounter2 = MTH_C_ZERO;
    hCineinfo->xCounter3 = MTH_C_ZERO;
    hCineinfo->xCounter4 = MTH_C_ZERO;

    hCineinfo->ucVolIAFlags = 0;
    hCineinfo->ucPerIAFlags = 0;

    hCineinfo->cLastCutAngleSens = 0;

    hCineinfo->bCanDoBestPos = TRUE;

    CAM_fn_vUpdateTargetPosition(hCineinfo);
    g_hOldTargetedPerso = NULL;

    FUN_00443790(hCineinfo);


    CAM_fn_vSetCineinfoCurrentFromInit(hCineinfo);
}

/* 0x00442ED0 */
void __cdecl CAM_fn_vUpdateTargetPosition(struct tdstCineinfo_ *hCineinfo)
{
    struct HIE_tdstSuperObject_ *hSuperObj;
    MTH3D_tdstVector Axis;

    hSuperObj = hCineinfo->hWork->hSuperObjectTargeted;
    if (hSuperObj != NULL)
    {


        memset( hCineinfo->AveragePosition.a_CheckedSpeed , 0 , C_ucNbOfCheckedSpeeds * sizeof(MTH3D_tdstVector) );
        memset( hCineinfo->AveragePosition.a_CheckedPos   , 0 , C_ucNbOfCheckedSpeeds * sizeof(MTH3D_tdstVector) );
        memset( hCineinfo->AveragePosition.a_CheckedTime  , 0 , C_ucNbOfCheckedSpeeds * sizeof(MTH_tdxReal) );

        MTH3D_M_vSetVectorElements( &Axis, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
        fn_vCineinfoSetSightAxis(hCineinfo,&Axis);
        MTH3D_M_vSetVectorElements( &Axis, MTH_C_MinusONE, MTH_C_ZERO, MTH_C_ZERO);
        fn_vCineinfoSetFirstComplementaryAxis(hCineinfo,&Axis);
        MTH3D_M_vSetVectorElements( &Axis, MTH_C_ZERO,MTH_C_ZERO,MTH_C_MinusONE);
        fn_vCineinfoSetSecondComplementaryAxis(hCineinfo,&Axis);
    }
}

void CAM_fn_vSetCameraInList(struct HIE_tdstSuperObject_ *_hSupObjectCamera);


/* 0x00443070 */
void CAM_fn_vCineinfoDesinit(struct tdstEngineObject_ *_p_stObject, int _eObjectInit)
{
	if (_p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);
	if (_p_stObject->h_Cineinfo==NULL)
		M_GameFatalError(E_uwGameMiniStructNull);
}


/* 0x004430E0 */
void __cdecl CAM_fn_vCineinfoCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_Cineinfo->hInit,
           _p_stObjectSrc->h_Cineinfo->hInit,
           sizeof(struct tdstInternalStructurCineinfo_));
}


/* 0x00443100 */
struct HIE_tdstSuperObject_ *__cdecl CAM_fn_hCineInfoGetSuperObjectTargeted(
    struct tdstInternalStructurCineinfo_ *_hIntCineinfo)
{
    return _hIntCineinfo->hSuperObjectTargeted;
}





/* 0x00443110 */
unsigned char __cdecl CAM_fn_cCineInfoGetChannel(MS_tdxHandleToInternalCineinfo _hIntCineinfo)
{
	return (_hIntCineinfo -> cChannel);
}


/* 0x00443120 */
unsigned char CAM_fn_bCineInfoGetIsDebugCamera(struct tdstInternalStructurCineinfo_* _hIntCineinfo)
{
    return _hIntCineinfo->bDebugCamera;
}


#include <string.h>
void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_ *, struct HIE_tdstSuperObject_ *);
void CAM_fn_vSetCineinfoCurrentFromInit(MS_tdxHandleToCineinfo _hCineinfo)
{
	struct HIE_tdstSuperObject_ *hSave = NULL;

	if (g_ucIsEdInGhostMode)
		hSave = CAM_fn_hCineInfoGetSuperObjectTargeted(_hCineinfo->hCurrent);

	memcpy(_hCineinfo->hCurrent, _hCineinfo->hInit, sizeof(struct tdstInternalStructurCineinfo_));
	_hCineinfo->ucVolIAFlags |= 2;

	if (g_ucIsEdInGhostMode)
		CAM_fn_vCineInfoSetSuperObjectTargeted(_hCineinfo->hCurrent, hSave);
}

/* 0x00443180 */
void CAM_fn_vSetCineinfoWorkFromCurrent(MS_tdxHandleToCineinfo _hCineinfo)
{
	if (!(_hCineinfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork))
	{
		_hCineinfo->ucVolIAFlags |= C_VolIAFlags_CurrentAlreadyCopiedInWork;
		*_hCineinfo->hWork = *_hCineinfo->hCurrent;
	}
}

/* 0x004431B0 */
void CAM_fn_vSetCineinfoVisibilityFromCurrent(MS_tdxHandleToCineinfo _hCineinfo)
{
	if(!(_hCineinfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied))
	{
		*_hCineinfo->hVisibility = *_hCineinfo->hCurrent;
		_hCineinfo->ucPerIAFlags |= C_PerIAFlags_VisibilityCopied;
	}
}

/* 0x004431E0 */
void CAM_fn_vSetCineinfoCurrentFromVisibility(MS_tdxHandleToCineinfo _hCineinfo)
{
	*_hCineinfo->hCurrent = *_hCineinfo->hVisibility;
	_hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_VisibilityCopied;
}

/* 0x00443200 */
void CAM_fn_vSetCineinfoWorkFromVisibility(MS_tdxHandleToCineinfo _hCineinfo)
{
	*_hCineinfo->hWork = *_hCineinfo->hVisibility;
}


/* 0x00443220 */
void CAM_fn_vSetCameraInList(struct HIE_tdstSuperObject_ *_hSupObjectCamera)
{
	tdstNodeCamera	*p_stTempNodeCamera;


	p_stTempNodeCamera=(tdstNodeCamera *)M_p_GameMallocInHLM(sizeof(tdstNodeCamera));
	p_stTempNodeCamera->p_stSuperObjectCamera = _hSupObjectCamera;
	LST2_M_DynamicInitElement(p_stTempNodeCamera);
	LST2_M_DynamicAddTail(&g_stEngineStructure.hCameraList,p_stTempNodeCamera);
}







/* 0x00443290 */
MTH3D_tdstVector *fn_p_CineinfoGetSightAxis(MS_tdxHandleToCineinfo _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.SightAxis));
}

/* 0x004432A0 */
void fn_vCineinfoSetSightAxis(MS_tdxHandleToCineinfo _hCineinfo,MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.SightAxis), p_stVector);
}

/* 0x004432D0 */
MTH3D_tdstVector *fn_p_CineinfoGetFirstComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.FirstComplementaryAxis));
}

/* 0x004432E0 */
void fn_vCineinfoSetFirstComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo,MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.FirstComplementaryAxis), p_stVector);
}

/* 0x00443310 */
MTH3D_tdstVector *fn_p_CineinfoGetSecondComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.SecondComplementaryAxis));
}

/* 0x00443320 */
void fn_vCineinfoSetSecondComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo,MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.SecondComplementaryAxis), p_stVector);
}

/* 0x00443350 */
void fn_vGetPersoSightAxisSystem
(
	MS_tdxHandleToCineinfo		_hCineinfo,
	MTH3D_tdstVector			*_p_stSightAxis,
	MTH3D_tdstVector			*_p_stFirstComplementaryAxis,
	MTH3D_tdstVector			*_p_stSecondComplementaryAxis
)
{
	MTH3D_M_vCopyVector(_p_stSightAxis , fn_p_CineinfoGetSightAxis(_hCineinfo));
	MTH3D_M_vCopyVector(_p_stFirstComplementaryAxis , fn_p_CineinfoGetFirstComplementaryAxis(_hCineinfo));
	MTH3D_M_vCopyVector(_p_stSecondComplementaryAxis , fn_p_CineinfoGetSecondComplementaryAxis(_hCineinfo));
}

/* 0x004433B0 */
void fn_vInitAveragePositionDatasIfNecessary(MS_tdxHandleToCineinfo	_hCineinfo)
{
	unsigned long			ulIndex;
    MTH_tdxReal             xBaseTime;
    MTH3D_tdstVector        *p_stVectorPos;

	for ( ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex ++ )
        if(_hCineinfo ->AveragePosition.a_CheckedTime[ulIndex])
            break;


    if(ulIndex < C_ucNbOfCheckedSpeeds)
		return;


    p_stVectorPos = POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(_hCineinfo->hWork->hSuperObjectTargeted));
    xBaseTime     = (MTH_tdxReal)0.03f;

	for ( ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex ++ )
    {
		_hCineinfo->AveragePosition.a_CheckedTime[ulIndex] = xBaseTime;
        MTH3D_M_vNullVector(&(_hCineinfo ->AveragePosition.a_CheckedSpeed[ulIndex]));
        MTH3D_M_vCopyVector(&(_hCineinfo ->AveragePosition.a_CheckedPos[ulIndex]),p_stVectorPos);
    }
}


/* 0x00443430 */
void CAM_fn_vRemindSpeed(MS_tdxHandleToCineinfo	_hCineinfo,MTH_tdstMove *_p_Speed)
{

    memcpy (_hCineinfo->AveragePosition.a_CheckedSpeed, &_hCineinfo -> AveragePosition.a_CheckedSpeed[1], (C_ucNbOfCheckedSpeeds - 1) * sizeof (MTH3D_tdstVector) );

    MTH3D_M_vCopyVector (&_hCineinfo->AveragePosition.a_CheckedSpeed[C_ucNbOfCheckedSpeeds - 1], MTH_M_p_stMoveGetLinear(_p_Speed));
}


/* 0x00443470 */
void CAM_fn_vRemindPos(MS_tdxHandleToCineinfo _hCineinfo,MTH_tdstMove *_p_Pos)
{

    memcpy (_hCineinfo->AveragePosition.a_CheckedPos, &_hCineinfo->AveragePosition.a_CheckedPos[1], (C_ucNbOfCheckedSpeeds - 1) * sizeof (MTH3D_tdstVector) );

    MTH3D_M_vCopyVector (&_hCineinfo->AveragePosition.a_CheckedPos[C_ucNbOfCheckedSpeeds - 1], MTH_M_p_stMoveGetLinear (_p_Pos));
}


/* 0x004434B0 */
void CAM_fn_vRemindTime(MS_tdxHandleToCineinfo _hCineinfo,MTH_tdxReal _dt)
{

    memcpy (_hCineinfo->AveragePosition.a_CheckedTime, &_hCineinfo->AveragePosition.a_CheckedTime[1] , (C_ucNbOfCheckedSpeeds - 1) * sizeof (MTH_tdxReal));

    _hCineinfo->AveragePosition.a_CheckedTime[C_ucNbOfCheckedSpeeds - 1] = _dt;
}


/* 0x004434E0 */
void CAM_fn_vAverageSpeed(MS_tdxHandleToCineinfo _hCineinfo,MTH_tdxReal xTimeWindow,MTH3D_tdstVector *p_result)
{
	MTH_tdxReal				xCurrentTime,tmpTime;
	unsigned long			ulIndex;
	MTH3D_tdstVector		*p_stTmp;

	fn_vInitAveragePositionDatasIfNecessary(_hCineinfo);

	xCurrentTime = 0;
	MTH3D_M_vNullVector(p_result);

	for ( ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex ++ )
	{
		tmpTime = _hCineinfo ->AveragePosition.a_CheckedTime[ulIndex];

		p_stTmp = &(_hCineinfo ->AveragePosition.a_CheckedSpeed[ulIndex]);

		if(tmpTime && !MTH3D_M_bIsNullVector(p_stTmp))
		{
			xCurrentTime += tmpTime;
			MTH3D_M_vMulAddVector( p_result, tmpTime , p_stTmp , p_result );

			if(xCurrentTime >= xTimeWindow)
				break;
		}
	}
	if ( xCurrentTime )
		MTH3D_M_vDivScalarVector( p_result , p_result , xCurrentTime);
}

/* 0x00443630 */
void CAM_fn_vAveragePosition(MS_tdxHandleToCineinfo _hCineinfo,MTH_tdxReal xTimeWindow,MTH3D_tdstVector *p_result)
{
	MTH_tdxReal				xCurrentTime,tmpTime;
	unsigned long			ulIndex;
	MTH3D_tdstVector		*p_stTmp;

	fn_vInitAveragePositionDatasIfNecessary(_hCineinfo);

	xCurrentTime = 0;
    MTH3D_M_vNullVector(p_result);

	for ( ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex ++ )
	{
		tmpTime = _hCineinfo ->AveragePosition.a_CheckedTime[ulIndex];
			p_stTmp = &(_hCineinfo ->AveragePosition.a_CheckedPos[ulIndex]);

			if(tmpTime && !MTH3D_M_bIsNullVector(p_stTmp))
			{
				xCurrentTime += tmpTime;



				MTH3D_M_vMulAddVector( p_result, tmpTime , p_stTmp , p_result );

				if(xCurrentTime >= xTimeWindow)
					break;
			}
	}
	if(xCurrentTime)
        MTH3D_M_vDivScalarVector( p_result, p_result, xCurrentTime);
}



#include "acp_base.h"
#ifdef ACP_PC_RETAIL_LAYOUT
typedef char CAM_ct_assert_constants_size[(sizeof(CAM_tdstCameraConstants) == 0x80) ? 1 : -1];
#endif


void CAM_fn_vCineinfoInit(struct tdstEngineObject_ *_p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{

	MS_tdxHandleToCineinfo		hCineinfo;
	HIE_tdxHandleToSuperObject	hTarget;
	HIE_tdxHandleToSuperObject	hSupObjectCamera;


	if (_p_stObject == NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	hCineinfo = _p_stObject->h_Cineinfo;

	if (_p_stObject->h_Cineinfo == NULL)
		M_GameFatalError(E_uwGameMiniStructNull);

	switch(eObjectInit)
	{
		case OTI_AlwaysCreated:
		case OTI_PlayerDead:
		case OTI_ReinitTheMap:

		case OTI_LoadSavedGame:




			hTarget = MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode());
			hCineinfo->hInit->hSuperObjectTargeted = hTarget;
			CAM_fn_vInitCompleteCineinfo(hCineinfo);
			break;


		case OTI_WhenGameStart:
			break;

		case OTI_MapLoaded:

		    hSupObjectCamera = M_GetSuperObject(_p_stObject);
		 	if (hSupObjectCamera==NULL)
			   M_GameFatalError(E_uwGameCineInfoSuperObjectNull);

	 		CAM_fn_vSetCameraInList(hSupObjectCamera);




			hTarget = MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode());
			hCineinfo->hInit->hSuperObjectTargeted = hTarget;
			CAM_fn_vInitCompleteCineinfo(hCineinfo);
			break;
	}
}

/* 0x00443780 */
void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* _hIntCineinfo, HIE_tdstSuperObject* _hSuperObject)
{
    _hIntCineinfo->hSuperObjectTargeted = _hSuperObject;
}



void FUN_00443790(MS_tdxHandleToCineinfo _hCineinfo)
{
	tdstTransparentSuperObjectForCamera *p_stElement, *p_stEnd;

	p_stElement = _hCineinfo->a10_stTransparentSuperObjectForCamera;
	p_stEnd = p_stElement + 10;
	for (; p_stElement < p_stEnd; p_stElement++)
	{
		p_stElement->hSuperObject = NULL;
		p_stElement->lInitialDrawMask = 0;
		p_stElement->fInitialTransparenceLevel = 0.0f;
		p_stElement->fCurrentTransparencyLevel = 255.0f;
		p_stElement->bIncrease = FALSE;
	}
	_hCineinfo->xNumberOfTransparentSuperObjectForCamera = 0;
}

/* 0x004437E0 */
void CAM_fn_vResetArrayOfTransparentSuperObject(struct tdstCineinfo_* _hCineinfo)
{
    tdstTransparentSuperObjectForCamera* p_stTransparentSuperObjectForCamera;
    tdstTransparentSuperObjectForCamera* p_stFirst;
    p_stFirst = _hCineinfo->a10_stTransparentSuperObjectForCamera;
    p_stTransparentSuperObjectForCamera = p_stFirst + _hCineinfo->xNumberOfTransparentSuperObjectForCamera;
    if (p_stFirst < p_stTransparentSuperObjectForCamera) {
        do {
            p_stFirst->bIncrease = 0;
            p_stFirst++;
        } while (p_stFirst < p_stTransparentSuperObjectForCamera);
    }
}

#define MAXF(a, b) ((a) > (b) ? (a) : (b))
#define MINF(a, b) ((a) < (b) ? (a) : (b))
/* 0x00443810 */
void CAM_fn_vApplyTransparencyOnSuperObject(MS_tdxHandleToCineinfo _hCineinfo)
{
    float fDelta;
    tdstTransparentSuperObjectForCamera *p_stFirst;
    tdstTransparentSuperObjectForCamera *p_stEnd;

    p_stFirst = _hCineinfo->a10_stTransparentSuperObjectForCamera;
    p_stEnd = p_stFirst + _hCineinfo->xNumberOfTransparentSuperObjectForCamera;
    fDelta = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    fDelta *= _hCineinfo->fTransparencySpeed;

    while (p_stFirst < p_stEnd)
    {
        if (p_stFirst->hSuperObject)
        {
            if (p_stFirst->bIncrease)
                p_stFirst->fCurrentTransparencyLevel = MAXF(p_stFirst->fCurrentTransparencyLevel - fDelta, _hCineinfo->fTransparency);
            else
            {
                p_stFirst->fCurrentTransparencyLevel = MINF(p_stFirst->fCurrentTransparencyLevel + fDelta, 255.0f);
                if (p_stFirst->fCurrentTransparencyLevel >= 255.0)
                {
                    p_stFirst->hSuperObject = NULL;
                    break;
                }
            }
            p_stFirst->lInitialDrawMask = p_stFirst->hSuperObject->lDrawModeMask;
            p_stFirst->fInitialTransparenceLevel = HIE_fn_fGetSuperObjectTransparenceLevel(p_stFirst->hSuperObject);
            p_stFirst->hSuperObject->lDrawModeMask &= ~8;
            HIE_fn_vSetSuperObjectTransparenceLevel(p_stFirst->hSuperObject, p_stFirst->fCurrentTransparencyLevel);
        }
        p_stFirst++;
    }
}


void CAM_fn_vRestoreTransparencyOnSuperObject(MS_tdxHandleToCineinfo _hCineinfo)
{
    tdstTransparentSuperObjectForCamera *p_stFirst;
    tdstTransparentSuperObjectForCamera *p_stEnd;

    p_stFirst = _hCineinfo->a10_stTransparentSuperObjectForCamera;
    p_stEnd = p_stFirst + _hCineinfo->xNumberOfTransparentSuperObjectForCamera;
    while (p_stFirst < p_stEnd)
    {
        if (p_stFirst->hSuperObject)
        {
            p_stFirst->hSuperObject->lDrawModeMask = p_stFirst->lInitialDrawMask;
            HIE_fn_vSetSuperObjectTransparenceLevel(p_stFirst->hSuperObject, p_stFirst->fInitialTransparenceLevel);
        }
        p_stFirst++;
    }
}

/* 0x00443930 */
void CAM_fn_vSetTransparencyFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _ucValue)
{
    _hCineinfo->ucTransparencyFlag = _ucValue;
}

/* 0x00443940 */
unsigned char CAM_fn_ucGetTransparencyFlag(struct tdstCineinfo_* _hCineinfo)
{
    return _hCineinfo->ucTransparencyFlag;
}

/* 0x00443950 */
void CAM_fn_vSetMirrorFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _bFlag)
{
    _hCineinfo->bCameraIsMirrored = _bFlag;
}

/* 0x00443960 */
unsigned char CAM_fn_bGetMirrorFlag(struct tdstCineinfo_* _hCineinfo)
{
    return _hCineinfo->bCameraIsMirrored;
}

/* 0x00443970 */
unsigned char CAM_fn_bGetLightComputation(struct tdstCineinfo_* _hCineinfo)
{
    return _hCineinfo->bLightComputation;
}

/* 0x00443980 */
void CAM_fn_vSetLightComputation(struct tdstCineinfo_* _hCineinfo, unsigned char _bLightComputation)
{
    _hCineinfo->bLightComputation = _bLightComputation;
}
