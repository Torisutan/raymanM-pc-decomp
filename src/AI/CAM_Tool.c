#include "AI/CAM_Tool.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ChanList.h"
#include "GAM/GAM_types.h"
#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include "DNM/DNM_types.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH_xNeg.h"
#include "AI/CAM_Base.h"
#include <string.h>
#include "AI/AI_globals.h"
#include "AI/AITools.h"
#include "MEC/DNMRepor.h"
#include "MEC/ParsData.h"
#include "GAM/Actions/SectInfo.h"
#include "MEC/macdpid.h"
#include "MEC/dnmdynam.h"
#include "MEC/DNMSurSt.h"
#include "GAM/PlayAnim.h"
#include "AI/CAM_Vis.h"
#include "MEC/dnmcame.h"

/* 0x004DA0B0 */
void CAM_fn_vSetResetInternalFlag(
	MS_tdxHandleToCineinfo	_hCineInfo,
	unsigned short			*_p_uwCurrentValue,
	unsigned short			*_p_uwVisibilityValue,
	unsigned short			*_p_uwWorkValue,
	long					_lTypeOfChange,
	long					_lChangingMode,
	unsigned short			_uwFlag)
{
	if (_lTypeOfChange == 1)
	{
		CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
		if (_lChangingMode)
			*_p_uwWorkValue |= _uwFlag;
		else
			*_p_uwWorkValue &= ~_uwFlag;
	}
	else
	{
		if (_lChangingMode)
		{
			*_p_uwCurrentValue |= _uwFlag;
			*_p_uwVisibilityValue |= _uwFlag;
			*_p_uwWorkValue |= _uwFlag;
		}
		else
		{
			*_p_uwCurrentValue &= ~_uwFlag;
			*_p_uwVisibilityValue &= ~_uwFlag;
			*_p_uwWorkValue &= ~_uwFlag;
		}
	}
}

/* 0x004DA290 */
ACP_tdxBool CAM_fn_bPersoIsMoving(CAM_tdstUpdateCamera *_p_stStruct, MTH3D_tdstVector *_p_stMove)
{

	MTH3D_tdstVector	stMove;

	CAM_fn_vAverageSpeed(_p_stStruct->hCineinfo, CAM_C_xAverageForComputeLinearSpeed, &stMove);
	if(MTH_M_bGreater(MTH3D_M_xNormVector(&stMove), CAM_C_xMinLinearSpeedTgtPerso))
	{
		if(_p_stMove)
		{
			MTH3D_M_vCopyVector(_p_stMove, &stMove);
		}
		return TRUE;
	}

	if(_p_stMove)
		MTH3D_M_vNullVector(_p_stMove);

	return FALSE;
}

/* 0x004DA410 */
void CAM_fn_vComputeProjection(
	MTH3D_tdstVector	*_p_sDestVector,
	MTH3D_tdstVector	*_p_sSrcVector,
	MTH3D_tdstVector	*_p_sNormVector)
{

	MTH_tdxReal			xScalar;
	MTH3D_tdstVector	stNormPart;

	xScalar = MTH3D_M_xDotProductVector(_p_sSrcVector, _p_sNormVector);

	if (!MTH_M_bEqualZero(xScalar))
	{
		MTH3D_M_vMulScalarVector(&stNormPart, xScalar, _p_sNormVector);

		MTH3D_M_vSubVector(_p_sDestVector, _p_sSrcVector, &stNormPart);
	}
	else
	{
		MTH3D_M_vCopyVector(_p_sDestVector, _p_sSrcVector);
	}
}

/* 0x004DA4C0 */
MTH_tdxReal CAM_fn_xComputeRotation(
	MTH3D_tdstVector	*_p_stDestVector,
	MTH3D_tdstVector	*_p_stSrcVector,
	MTH3D_tdstVector	*_p_stAxisVector)
{
#if defined(USE_20_BIT_FRACTIONS)

    MTH_tdxReal			xCos;

	if( MTH3D_M_bIsNullVector(_p_stSrcVector) || MTH3D_M_bIsNullVector(_p_stDestVector) )
		return MTH_C_ZERO;

	if(_p_stAxisVector)
	{
		MTH3D_M_vCrossProductVector(_p_stAxisVector, _p_stSrcVector, _p_stDestVector);
		if (!MTH3D_M_bIsNullVector(_p_stAxisVector))
		{
			MTH3D_M_vNormalizeVector(_p_stAxisVector, _p_stAxisVector);
		}
	}

	xCos = (_p_stSrcVector->xX * _p_stDestVector->xX + _p_stSrcVector->xY * _p_stDestVector->xY +
			_p_stSrcVector->xZ * _p_stDestVector->xZ + 8) >> 4;
	xCos = (MTH_M_xACos20(xCos) + 128) >> 8;

	return xCos;
#else

    MTH_tdxReal			xCos;
	MTH_tdxReal			xDenom, xNumer;

	if( MTH3D_M_bIsNullVector(_p_stSrcVector) || MTH3D_M_bIsNullVector(_p_stDestVector) )
		return MTH_C_ZERO;

	xDenom = MTH_M_xMul( MTH3D_M_xSqrVector( _p_stSrcVector ), MTH3D_M_xSqrVector( _p_stDestVector ) );
	xNumer = MTH3D_M_xDotProductVector( _p_stSrcVector, _p_stDestVector );
	xCos   = MTH_M_xDiv( xNumer, MTH_M_xSqrt( xDenom ) );

	if(_p_stAxisVector)
	{
		MTH3D_M_vCrossProductVector(_p_stAxisVector, _p_stSrcVector, _p_stDestVector);
		if(!MTH3D_M_bIsNullVector(_p_stAxisVector))
		{
			MTH3D_M_vNormalizeVector(_p_stAxisVector, _p_stAxisVector);
		}
	}

	if (MTH_M_bLess(xCos,MTH_C_MinusONE))
        xCos = MTH_C_MinusONE;
    else if (MTH_M_bGreater(xCos,MTH_C_ONE))
        xCos =MTH_C_ONE;

	return (MTH_M_xACos(xCos));
#endif
}

/* 0x004DA720 */
ACP_tdxBool __cdecl CAM_fn_bEqualVectorWithEpsilon(MTH3D_tdstVector *_p_stVector1,
                                                   MTH3D_tdstVector *_p_stVector2,
                                                   MTH_tdxReal _xEpsilon)
{
    MTH3D_tdstVector stDiffVector;
    MTH_tdxReal      xDist;

    MTH3D_M_vSubVector(&stDiffVector, _p_stVector1, _p_stVector2);
    xDist = MTH3D_M_xSqrVector(&stDiffVector);

    if (MTH_M_bGreater(xDist, MTH_M_xSqr(_xEpsilon)))
        return 0;
    return 1;
}

/* 0x004DA790 */
void CAM_fn_vCheckValidityOfComputedAngles(
	MS_tdxHandleToInternalCineinfo	_hIntCineInfo,
	MTH_tdxReal						*_p_xHorizontalAngle,
	MTH_tdxReal						*_p_xVerticalAngle)
{

	MTH_tdxReal		xAbsHorizontalAngle, xAbsVerticalAngle;

	xAbsHorizontalAngle =  MTH_M_xAbs(*_p_xHorizontalAngle);

	xAbsVerticalAngle = MTH_M_xAbs(*_p_xVerticalAngle);

	if(MTH_M_bGreater(xAbsVerticalAngle, MTH_C_PiBy2))
	{
		if (MTH_M_bGreater(*_p_xVerticalAngle, MTH_C_ZERO))
			*_p_xVerticalAngle = MTH_M_xSub(MTH_C_Pi, *_p_xVerticalAngle);
		else
			*_p_xVerticalAngle = MTH_M_xSub(MTH_M_xNeg(MTH_C_Pi), *_p_xVerticalAngle);
	}

	*_p_xHorizontalAngle = CAM_fn_xSetAngleInInterval02Pi(*_p_xHorizontalAngle);
	*_p_xVerticalAngle = CAM_fn_xSetAngleInInterval02Pi(*_p_xVerticalAngle);
}

/* 0x004DA860 */
MTH_tdxReal CAM_fn_xSetAngleInIntervalPiPi(MTH_tdxReal _xAngle)
{
	if (MTH_M_bGreater(_xAngle, MTH_C_Pi))
		return (MTH_M_xSub(_xAngle, MTH_C_2Pi));
	else if(MTH_M_bLessEqual(_xAngle, MTH_M_xNeg(MTH_C_Pi)))
		return (MTH_M_xAdd(_xAngle, MTH_C_2Pi));
	else
		return (_xAngle);
}

/* 0x004DA8C0 */
MTH_tdxReal CAM_fn_xSetAngleInInterval02Pi(MTH_tdxReal _xAngle)
{
	if (MTH_M_bLess(_xAngle, MTH_C_ZERO))
		return(MTH_M_xAdd(_xAngle, MTH_C_2Pi));
	else if (MTH_M_bGreaterEqual(_xAngle, MTH_C_2Pi))
		return(MTH_M_xSub(_xAngle, MTH_C_2Pi));
	else
		return (_xAngle);
}

/* 0x004DA900 */
void CAM_fn_vGetPersoSightAxis(CAM_tdstUpdateCamera *_p_stStruct, MTH3D_tdstVector *_p_stAxis,  MTH3D_tdstVector *_p_stAxisZ)
{
	MTH3D_tdstVector			stFirstComplementaryAxis;
	MTH3D_tdstVector			stSecondComplementaryAxis;
	POS_tdstCompletePosition	*p_stPersoGlobalMatrix;
	MTH3D_tdstVector			stTmpVector1, stTmpVector2;
	unsigned char						ucChannel;
	HIE_tdstSuperObject			*hPerso;
	MS_tdxHandleTo3dData		h3dData;
	CHN_tdxHandleToChannelArray	hChannelList;

	hPerso = _p_stStruct->hCineinfoWork->hSuperObjectTargeted;

	fn_vGetPersoSightAxisSystem
	(
		_p_stStruct->hCineinfo,
		_p_stAxis,
		&stFirstComplementaryAxis,
		&stSecondComplementaryAxis
	);

	if ((ucChannel = _p_stStruct->hCineinfoWork->cChannel) != C_ucUnknownChannel)
	{

		h3dData = M_GetMSHandle(hPerso, 3dData);
		hChannelList = h3dData->hArrayOfChannels;
		hPerso = hChannelList ? hChannelList[(unsigned int)(short)ucChannel].hSupObject : NULL;
	}
	p_stPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hPerso);

	POS_fn_vGetRotationMatrix(p_stPersoGlobalMatrix, &stTmpVector1, _p_stAxis, &stTmpVector2);
	if (_p_stAxisZ)
		MTH3D_M_vCopyVector(_p_stAxisZ, &stTmpVector2);
	MTH3D_M_vNegVector(_p_stAxis, _p_stAxis);
}

/* 0x004DA810 */
void CAM_fn_vComputeAnglesBetweenTwoVectors(
	MS_tdxHandleToInternalCineinfo	_hIntCineInfo,
	MTH3D_tdstVector				*_p_stSourceVector,
	MTH3D_tdstVector				*_p_stTargetVector,
	MTH_tdxReal						*_p_xHorizontalAngle,
	MTH_tdxReal						*_p_xVerticalAngle,
	MTH3D_tdstVector				*_p_stRefAxisZ)
{
	*_p_xHorizontalAngle = CAM_fn_xComputeHorizontalAngle(_p_stSourceVector, _p_stTargetVector, _p_stRefAxisZ);
	*_p_xVerticalAngle = CAM_fn_xComputeVerticalAngle(_p_stSourceVector, _p_stTargetVector, _p_stRefAxisZ);

	CAM_fn_vCheckValidityOfComputedAngles(_hIntCineInfo, _p_xHorizontalAngle, _p_xVerticalAngle);
}

/* 0x004DA320 */
ACP_tdxBool CAM_fn_bPersoIsTurning(HIE_tdstSuperObject *_h_SuperObjPerso, MTH_tdxReal *_p_xAngularSpeed)
{

	MS_tdxHandleToDynam		h_Dynam;
	DNM_tdstDynamics		*p_stDynamics;
	DNM_tdstReport			*p_stReport;

	MTH_tdxReal				xAngle;

	if(_p_xAngularSpeed)
		*_p_xAngularSpeed = MTH_C_ZERO;

    h_Dynam = M_GetMSHandle(_h_SuperObjPerso, Dynam);
	if(h_Dynam == NULL)
		return FALSE;
	p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
    if(p_stDynamics == NULL)
		return FALSE;
	p_stReport = DNM_M_p_stDynamicsGetReport(p_stDynamics);
	if(p_stReport == NULL)
		return FALSE;

	xAngle = MTH_M_xRotationGetAngle(MTH_M_p_stMoveGetAngular(DNM_M_p_stReportGetAbsoluteCurrSpeed(p_stReport)));

	if(MTH_M_bGreater(xAngle, CAM_C_xMinAngularSpeedTgtPerso))
	{
		if(_p_xAngularSpeed)
			*_p_xAngularSpeed = xAngle;
		return TRUE;
	}

	return FALSE;
}

/* 0x004DA380 */
ACP_tdxBool CAM_fn_bPersoOnFace(HIE_tdstSuperObject *_h_SuperObjPerso, MTH3D_tdstVector *_p_stNormal)
{

	MS_tdxHandleToDynam		h_Dynam;
	DNM_tdstDynamics		*p_stDynamics;
	DNM_tdstReport			*p_stReport;

    h_Dynam = M_GetMSHandle(_h_SuperObjPerso, Dynam);
	if(h_Dynam == NULL)
		return FALSE;
	p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
    if(p_stDynamics == NULL)
		return FALSE;
	p_stReport = DNM_M_p_stDynamicsGetReport(p_stDynamics);
	if(p_stReport == NULL)
		return FALSE;

	if(!(p_stReport->m_ulCurrSurfaceState & C_WOT_ulGround))
		return FALSE;

	MTH3D_M_vCopyVector(_p_stNormal, &p_stReport->m_stGround.m_stNorm);
	return TRUE;
}

/* 0x004DA3D0 */
HIE_tdstSuperObject *CAM_fn_hGetFather(HIE_tdstSuperObject *_h_SuperObjPerso)
{
	MS_tdxHandleToDynam			h_Dynam;
	DNM_tdstDynamics			*p_stDynamics;

	if(_h_SuperObjPerso == NULL)
		return NULL;
	h_Dynam = M_GetMSHandle(_h_SuperObjPerso, Dynam);
	if(h_Dynam == NULL)
		return NULL;
	p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
	if(p_stDynamics == NULL)
		return NULL;

	if (!DNM_M_bDynamicsIsComplexSize(p_stDynamics))
		return NULL;

	return DNM_M_hDynamicsGetPlatformSO(p_stDynamics);
}

/* 0x004DB350 */
void CAM_fn_vSendParametersToParsing(CAM_tdstUpdateCamera *_p_stStruct)
{

	tdstMACDPID				*p_stMACDPID;
	DNM_tdstDynamics		*p_stDynamics;
	MS_tdxHandleToDynam		h_Dynam;

	if((h_Dynam = M_GetMSHandle(_p_stStruct->hSuperObjCamera, Dynam)) == NULL )
	  return;
	if((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
	  return;
	p_stMACDPID = DNM_M_p_stDynamicsGetExternalDatas(p_stDynamics);

	M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = CAM_C_xCutAngleFactorPos;
	M_xMACDPIDGetCutAngleFactorTgt(p_stMACDPID) = CAM_C_xCutAngleFactorTgt;

	M_xMACDPIDSetTheta(p_stMACDPID, _p_stStruct->hCineinfoWork->xAngleTheta);

	MTH3D_M_vCopyVector(M_p_stMACDPIDGetTarget(p_stMACDPID), &_p_stStruct->stCptPos.stTarget);
	MTH3D_M_vCopyVector(M_p_stMACDPIDGetMovePos(p_stMACDPID), &_p_stStruct->stCptPos.stMovePos);

	M_xMACDPIDGetLinearSpeed(p_stMACDPID) = _p_stStruct->stCptPos.xLinearSpeed;
	if(MTH_M_bEqual(_p_stStruct->hCineinfoWork->xLinearIncreaseSpeed, MTH_C_ZERO))
		_p_stStruct->hCineinfoWork->xLinearIncreaseSpeed = MTH_M_xConstFloatToReal(0.001f);
	M_xMACDPIDGetLinearIncreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xLinearIncreaseSpeed;
	M_xMACDPIDGetLinearDecreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xLinearDecreaseSpeed;

	M_xMACDPIDGetAngularSpeed(p_stMACDPID) = _p_stStruct->stCptPos.xAngularSpeed;
	if(MTH_M_bEqual(_p_stStruct->hCineinfoWork->xAngularIncreaseSpeed, MTH_C_ZERO))

		_p_stStruct->hCineinfoWork->xLinearIncreaseSpeed = MTH_M_xConstFloatToReal(0.001f);
	M_xMACDPIDGetAngularIncreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xAngularIncreaseSpeed;
	M_xMACDPIDGetAngularDecreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xAngularDecreaseSpeed;

	M_xMACDPIDGetTargetSpeed(p_stMACDPID) = _p_stStruct->stCptPos.xTargetSpeed;

	if(MTH_M_bEqual(_p_stStruct->hCineinfoWork->xAngularIncreaseSpeed, MTH_C_ZERO))
		_p_stStruct->hCineinfoWork->xTargetIncreaseSpeed = MTH_M_xConstFloatToReal(0.001f);
	M_xMACDPIDGetTargetIncreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xTargetIncreaseSpeed;
	M_xMACDPIDGetTargetDecreaseSpeed(p_stMACDPID) = _p_stStruct->hCineinfoWork->xTargetDecreaseSpeed;

	MTH3D_M_vCopyVector(M_p_stMACDPIDGetPosReferencePoint(p_stMACDPID), &_p_stStruct->stTargetedPersoPos);

	MTH3D_M_vCopyVector(M_p_stMACDPIDGetRefAxisZ(p_stMACDPID), &_p_stStruct->stCptPos.stRefAxisZ);

	if(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoLinearParsing;
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoAngularParsing;
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoTargetParsing;
	}

	if(_p_stStruct->hCineinfoWork->hSuperObjectTargeted == NULL)
	{
		MTH3D_M_vNullVector(M_p_stMACDPIDGetPosReferencePoint(p_stMACDPID));
	}

	if(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoAngularParsing;
		MTH3D_M_vNullVector(M_p_stMACDPIDGetPosReferencePoint(p_stMACDPID));
	}

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_FixedOrientation)
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoTargetParsing;

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoLinearParsing)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoLinearInertia;
		M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = MTH_C_ONE;
	}

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoAngularParsing)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoAngularInertia;
		M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = MTH_C_ONE;
	}

	if(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoTargetParsing)
	{
		_p_stStruct->hCineinfoWork->uwDNMFlags |= DNM_CAM_C_NoTargetInertia;
		M_xMACDPIDGetCutAngleFactorTgt(p_stMACDPID) = MTH_C_ONE;
	}

	M_uwMACDPIDGetFlags(p_stMACDPID) = _p_stStruct->hCineinfoWork->uwDNMFlags;

	if((_p_stStruct->hCineinfoWork->hSuperObjectTargeted) && (_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoObstacle))
	{

		fn_vSectInfoSetCurrentSector(M_GetMSHandle(_p_stStruct->hSuperObjCamera,SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_p_stStruct->hCineinfoWork->hSuperObjectTargeted,SectInfo)));

	}

	if(!(_p_stStruct->cTgtPersoIsMovingAbsolute))
	{
		M_xMACDPIDGetCutAngleFactorPos(p_stMACDPID) = M_xMACDPIDGetCutAngleFactorTgt(p_stMACDPID) = MTH_C_ONE;
	}
}
