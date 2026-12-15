#include "GAM/GAM_types.h"
#include "GAM/cineinfo.h"
#include "GAM/ToolCam.h"
#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH_fx19.h"
#include "GAM/GAM_globals.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/InitEnum.h"
#include "GAM/ZeMem.h"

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

/* 0x00443070 */
void CAM_fn_vCineinfoDesinit(struct tdstEngineObject_ *_p_stObject, int _eObjectInit)
{
	if (_p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);
	if (_p_stObject->h_Cineinfo==NULL)
		M_GameFatalError(E_uwGameMiniStructNull);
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

/* 0x004432A0 */
void fn_vCineinfoSetSightAxis(MS_tdxHandleToCineinfo _hCineinfo,MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.SightAxis), p_stVector);
}

/* 0x004432E0 */
void fn_vCineinfoSetFirstComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo,MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.FirstComplementaryAxis), p_stVector);
}

/* 0x00443320 */
void fn_vCineinfoSetSecondComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo,MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.SecondComplementaryAxis), p_stVector);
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

/* 0x00443200 */
void CAM_fn_vSetCineinfoWorkFromVisibility(MS_tdxHandleToCineinfo _hCineinfo)
{
	*_hCineinfo->hWork = *_hCineinfo->hVisibility;
}

/* 0x00443290 */
MTH3D_tdstVector *fn_p_CineinfoGetSightAxis(MS_tdxHandleToCineinfo _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.SightAxis));
}

/* 0x004432D0 */
MTH3D_tdstVector *fn_p_CineinfoGetFirstComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.FirstComplementaryAxis));
}

/* 0x00443310 */
MTH3D_tdstVector *fn_p_CineinfoGetSecondComplementaryAxis(MS_tdxHandleToCineinfo _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.SecondComplementaryAxis));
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
