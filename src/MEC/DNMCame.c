#include "PCS/PCS_Prt.h"
#include <stddef.h>

#include "MEC/MecBase.h"
#include "MEC/MECTools.h"
#include "Safe.h"
#include "MEC.h"
#include "SPO.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH_fx19.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"

#include "MEC/MECCol.h"
#include "GAM/Collisio.h"

#include "MEC/DNMMth.h"
#include "GAM.h"

#include "MEC/dnmcame.h"

#include "MEC/DNMSurSt.h"

#include "MEC/macdpid.h"
#include "MEC/ParsData.h"
#include "MEC/DNMRepor.h"
#include "MEC/dnmdynam.h"

#define	MYH_C_PiMinusPiBy6		   MTH_M_xSub(MTH_C_Pi, MTH_C_PiBy6)

#define CAM_C_MaxDNMNormals 5

/* 0x0052A1A0 */
MTH_tdxReal CAM_fn_xComputeHorizontalAngle(
	MTH3D_tdstVector	*_p_stOrgVector,
	MTH3D_tdstVector	*_p_stDestVector,
	MTH3D_tdstVector	*_p_stAxisZ)
{

	MTH3D_tdstVector	stVect1, stVect2, stAxisZ;
	MTH_tdstRotation	stRotation;
	MTH_tdxReal			xAngle;

	MTH3D_M_vCopyVector(&stVect1,_p_stOrgVector);
	MTH3D_M_vCopyVector(&stVect2,_p_stDestVector);
	MTH3D_M_vCopyVector(&stAxisZ,_p_stAxisZ);

	MTH_fn_vVectorPlaneProjection(&stVect1, &stVect1, &stAxisZ, &stAxisZ);

	if (!MEC_fn_bIsNullVector(&stVect1))
	{
		MTH3D_M_vNormalizeVector(&stVect1, &stVect1);
	}
	else
	{
		return(MTH_C_ZERO);
	}

	MTH_fn_vVectorPlaneProjection(&stVect2, &stVect2, &stAxisZ, &stAxisZ);

	if (!MEC_fn_bIsNullVector(&stVect2))
	{
		MTH3D_M_vNormalizeVector(&stVect2, &stVect2);
	}
	else
	{
		return(MTH_C_ZERO);
	}

	MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stVect1, &stVect2);

	xAngle = MTH_M_xRotationGetAngle(&stRotation);

	if(MTH_M_bLessZero(MTH3D_M_xDotProductVector(MTH_M_p_stRotationGetAxis(&stRotation), &stAxisZ)))
		xAngle = MTH_M_xNeg(xAngle);

	return (xAngle);
}

/* 0x0052A410 */
MTH_tdxReal CAM_fn_xComputeVerticalAngle(
	MTH3D_tdstVector	*_p_stOrgVector,
	MTH3D_tdstVector	*_p_stDestVector,
	MTH3D_tdstVector	*_p_stAxisZ)
{

	MTH3D_tdstVector	stVector, stAxisZ, stProj;
	MTH_tdxReal			xOrgAngle, xDestAngle;
	MTH_tdstRotation	stRotation;
	MTH_tdxReal			xAngle;

	MTH3D_M_vCopyVector(&stAxisZ,_p_stAxisZ);

	MTH3D_M_vCopyVector(&stVector, _p_stOrgVector);

	if(MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&stVector, &stAxisZ), MTH_M_xConstFloatToReal(0.001f)))
		xOrgAngle = MTH_C_ZERO;
	else
	{
		MTH_fn_vVectorPlaneProjection(&stProj, &stVector, &stAxisZ, &stAxisZ);

		if (!MEC_fn_bIsNullVector(&stProj))
		{
			MTH3D_M_vNormalizeVector(&stVector, &stVector);

			MTH3D_M_vNormalizeVector(&stProj, &stProj);

			MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stVector, &stProj);
			xOrgAngle = MTH_M_xRotationGetAngle(&stRotation);

			MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stVector, &stAxisZ);
			xAngle = MTH_M_xRotationGetAngle(&stRotation);
			if (MTH_M_bGreater(xAngle, MTH_C_PiBy2))
				xOrgAngle = MTH_M_xNeg(xOrgAngle);
		}
		else
		{
			xOrgAngle = MTH_C_ZERO;
		}
	}

	MTH3D_M_vCopyVector(&stVector,_p_stDestVector);

	if(MTH_M_bEqualZero(MTH3D_M_xDotProductVector(&stVector, &stAxisZ)))
		xDestAngle = MTH_C_ZERO;
	else
	{
		MTH_fn_vVectorPlaneProjection(&stProj, &stVector, &stAxisZ, &stAxisZ);

		if (!MEC_fn_bIsNullVector(&stProj))
		{
			MTH3D_M_vNormalizeVector(&stVector, &stVector);

			MTH3D_M_vNormalizeVector(&stProj, &stProj);

			MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stVector, &stProj);
			xDestAngle = MTH_M_xRotationGetAngle(&stRotation);

			MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stVector, &stAxisZ);
			xAngle = MTH_M_xRotationGetAngle(&stRotation);
			if (MTH_M_bGreater(xAngle, MTH_C_PiBy2))
				xDestAngle = MTH_M_xNeg(xDestAngle);
		}
		else
		{
			xDestAngle = MTH_C_ZERO;
		}
	}

	xAngle = MTH_M_xSub(xDestAngle, xOrgAngle);
	return (xAngle);
}

/* 0x0052A7F0 */
void __cdecl DNM_fn_vDynamicsTakeCareOfLastMove (MTH3D_tdstVector *_p_stShiftingResult, MTH3D_tdstVector *_p_stLastShifting, MTH_tdxReal _xCutAngleFactor)
{
	MTH3D_tdstVector stTempVector, stTempVector1;
	MTH_tdstRotation stRotation;
	MTH_tdxReal xNormShiftingResult, xNormLastShiftingResult;
	static MTH_tdxReal xOneOverTen = MTH_M_xConstFloatToReal(0.1f);

	if(_xCutAngleFactor == MTH_C_ONE)
		return;

	xNormShiftingResult = MTH3D_M_xNormVector(_p_stShiftingResult);
	xNormLastShiftingResult = MTH3D_M_xNormVector(_p_stLastShifting);

	if ((MTH_M_bGreater(xNormShiftingResult, xOneOverTen)) &&
	    (MTH_M_bGreater(xNormLastShiftingResult, xOneOverTen)))
	{

		MTH3D_M_vDivScalarVector(&stTempVector, _p_stShiftingResult, xNormShiftingResult);
		MTH3D_M_vDivScalarVector(&stTempVector1, _p_stLastShifting, xNormLastShiftingResult);

		MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stTempVector1, &stTempVector);

		stRotation.m_xAngle = MTH_M_xDiv(stRotation.m_xAngle, _xCutAngleFactor);
		MTH_p_stRotationMulVector(&stRotation, &stTempVector1, &stTempVector);
		MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);

		MTH3D_M_vMulScalarVector(_p_stShiftingResult, xNormShiftingResult, &stTempVector);
	}
}

/* 0x0052A970 */
void __cdecl DNM_fn_vDynamicsCameraPositionParsing (
	MTH_tdxReal _xSpeed, MTH_tdxReal _xIncSpeed, MTH_tdxReal _xDecSpeed, MTH_tdxReal _xLastNorm,
	char _cIgnoreParsing, char _cIgnoreInertia,
	MTH3D_tdstVector *_p_stActualPos, MTH3D_tdstVector *_p_stShiftingSrc,
	MTH3D_tdstVector *_p_stDestPos, MTH3D_tdstVector *_p_stShiftingResult)
{
	MTH_tdxReal xNorm, xNormSrc, xTmpNorm;
	MTH_tdxReal xFactAccel, xInt;
	MTH_tdxReal xNormWanted;
	ACP_tdxBool bNormWantedIsModified = FALSE;
	MTH_tdxReal xScale;

	xNormWanted = xNormSrc = MTH3D_M_xNormVector(_p_stShiftingSrc);

	if((_cIgnoreParsing) || (MTH_M_bLessEqual(xNormSrc, MTH_M_xConstFloatToReal(0.001f))))
	{
		MTH3D_M_vAddVector(_p_stDestPos, _p_stActualPos, _p_stShiftingSrc);
		MTH3D_M_vCopyVector(_p_stShiftingResult, _p_stShiftingSrc);
		return;
	}

	if (MTH_M_bEqualZero(_xSpeed))
	{
		MTH3D_M_vCopyVector(_p_stDestPos, _p_stActualPos);
		MTH3D_M_vNullVector(_p_stShiftingSrc);
		return;
	}

	MTH3D_M_vCopyVector(_p_stShiftingResult, _p_stShiftingSrc);

	if (MTH_M_bGreater(xNormSrc, _xSpeed))
	{
		xNormWanted = _xSpeed;
		bNormWantedIsModified = TRUE;
	}

	if (!_cIgnoreInertia)
	{

		xNorm = xNormSrc;
		if (!MTH_M_bIsNull(_xDecSpeed))
		{
			xInt = MTH_M_xMul(_xSpeed, _xDecSpeed);
			if (MTH_M_bLess(xNorm, xInt))
			{
				xNorm = MTH_M_xDiv(xNorm, _xDecSpeed);
				if (MTH_M_bGreater(xNorm, MTH_M_xConstFloatToReal(0.001f)) && MTH_M_bLess(xNorm, xNormWanted))
				{
					bNormWantedIsModified = TRUE;
					xNormWanted = xNorm;
				}
			}
		}

		if (!MTH_M_bIsNull(_xIncSpeed))
		{
			xFactAccel = MTH_M_xDiv(_xSpeed, _xIncSpeed);
			if (MTH_M_bGreater(xNormWanted, (xTmpNorm = MTH_M_xAdd(_xLastNorm, xFactAccel))))
			{
				bNormWantedIsModified = TRUE;
				xNormWanted = xTmpNorm;
			}
		}
	}

	if (bNormWantedIsModified)
	{

		xScale = MTH_M_xDiv(xNormWanted, xNormSrc);
		MTH3D_M_vMulScalarVector(_p_stShiftingResult, xScale, _p_stShiftingResult);
	}

	MTH3D_M_vAddVector(_p_stDestPos, _p_stActualPos, _p_stShiftingResult);
}

/* 0x0052AB80 */
MTH_tdxReal __cdecl DNM_fn_xDynamicsCameraAngleParsing (
	MTH_tdxReal _xSpeed, MTH_tdxReal _xIncSpeed, MTH_tdxReal _xDecSpeed,
	MTH_tdxReal _xRequestAngle, MTH_tdxReal _xLastAngle,
	char _cIgnoreParsing, char _cIgnoreInertia)
{
	MTH_tdxReal xRetAngle, xInt, xAngle, xFactAccel;

	if (_cIgnoreParsing || MTH_M_bLess(_xRequestAngle, MTH_M_xConstFloatToReal(0.001f)))
		return _xRequestAngle;

	xRetAngle = _xRequestAngle;
	if (MTH_M_bGreater(xRetAngle, _xSpeed))
		xRetAngle = _xSpeed;

	if (!_cIgnoreInertia)
	{
		xAngle = _xRequestAngle;
		xInt = MTH_M_xMul(_xSpeed, _xDecSpeed);
		if (MTH_M_bLess(xAngle, xInt))
		{
			xAngle = MTH_M_xDiv(xAngle, _xDecSpeed);
			if (MTH_M_bGreater(xRetAngle, xAngle))
				xRetAngle = xAngle;
		}

		xFactAccel = MTH_M_xDiv(_xSpeed, _xIncSpeed);
		if (MTH_M_bGreater(xRetAngle, MTH_M_xAdd(_xLastAngle, xFactAccel)))
			xRetAngle = MTH_M_xAdd(_xLastAngle, xFactAccel);
	}

	return xRetAngle;
}

/* 0x0052B4D0 */
ACP_tdxBool __cdecl CAM_fn_bVectorIsNull (MTH3D_tdstVector *_p_stVector, MTH_tdxReal _xEpsilon)
{
	MTH_tdxReal xX, xY, xZ, xVal;

	xX = MTH_M_xAbs(MTH3D_M_xGetXofVector(_p_stVector));
	xY = MTH_M_xAbs(MTH3D_M_xGetYofVector(_p_stVector));
	xZ = MTH_M_xAbs(MTH3D_M_xGetZofVector(_p_stVector));

	xVal = MTH_M_xAdd(xX, MTH_M_xAdd(xY, xZ));

	return (MTH_M_bIsNullWithEpsilon(xVal, _xEpsilon));
}

/* 0x0052B550 */
char __cdecl MTH_bCompareVectors (MTH3D_tdstVector *_p_stFirst, MTH3D_tdstVector *_p_stSecond, MTH_tdxReal _xEpsilon)
{
	MTH3D_tdstVector stTempPoint;

	MTH3D_M_vCopyVector(&stTempPoint, _p_stFirst);
	MTH3D_M_vSubVector(&stTempPoint, &stTempPoint, _p_stSecond);
	return CAM_fn_bVectorIsNull(&stTempPoint, _xEpsilon);
}

/* 0x0052B5C0 */
char __cdecl CAM_fn_cNormalHere (MTH3D_tdstVector *_p_stArray, MTH3D_tdstVector *_p_stVector, unsigned int uiNum)
{
	unsigned int uiIndex;

	for(uiIndex = 0; uiIndex < uiNum; uiIndex++)
	{
		if(MTH3D_M_bEqualVector(_p_stArray + uiIndex, _p_stVector))
			return 1;
	}
	return 0;
}

DNM_tdstDynamics * __cdecl DNM_p_stDynamicsCameraParsing ( DNM_tdstDynamics *_p_stDynamics, HIE_tdxHandleToSuperObject _h_SupObj, DNM_tdstParsingDatas *_p_stExternData, DNM_tdxHandleToMecIdentityCard _h_MecIdCard, MTH_tdxReal _xDT);

DNM_tdstMecObstacle * __cdecl DNM_p_stObstacleCameraObstacle ( DNM_tdstMecObstacle *_p_stObstacle, DNM_tdstDynamics *_p_stDynamics, DNM_tdstParsingDatas *_p_stExternData, HIE_tdstSuperObject *_hSupObj, MTH3D_tdstVector *_p_stWantedPosition, MTH3D_tdstVector *_p_stNewPosition, MTH_tdxReal _xDT);

DNM_tdstDynamics * __cdecl DNM_p_stDynamicsCameraUpdate ( DNM_tdstDynamics *_p_stDynamics, DNM_tdstParsingDatas *_p_stExternData, HIE_tdstSuperObject *_h_SupObj, DNM_tdstMecObstacle *_p_stObstacle, MTH3D_tdstVector *_p_stNewPosition, MTH3D_tdstVector *_p_stNewTarget);

/* 0x0052CAC0 */
DNM_tdstDynamics * __cdecl DNM_p_stDynamicsCameraMechanics(
    DNM_tdstDynamics *_p_stDynamics,
    HIE_tdstSuperObject *_hSupObj,
    DNM_tdstParsingDatas *_p_stParsingDatas,
    void *_h_MecIdCard,
    MTH_tdxReal _xDT)
{
	DNM_tdstMecObstacle		stObstacle;
	MTH3D_tdstVector		stPosition, stTarget, stPosition1;

	DNM_p_stDynamicsCameraParsing(
		_p_stDynamics,
		_hSupObj,
		_p_stParsingDatas,
		_h_MecIdCard,
		_xDT
	);

	MTH3D_M_vCopyVector(&stPosition1, DNM_M_p_stCPDGetPosition(_p_stParsingDatas));
	if (DNM_p_stObstacleCameraObstacle(
			&stObstacle,
			_p_stDynamics,
			_p_stParsingDatas,
			_hSupObj,
			&stPosition1,
			&stPosition,
			_xDT
			) == NULL)
		return NULL;

	MTH3D_M_vCopyVector(DNM_M_p_stCPDGetPosition(_p_stParsingDatas), &stPosition1);

	MTH3D_M_vCopyVector(&stTarget, DNM_M_p_stCPDGetTarget(_p_stParsingDatas));
	if (DNM_p_stDynamicsCameraUpdate(
			_p_stDynamics,
			_p_stParsingDatas,
			_hSupObj,
			&stObstacle,
			&stPosition,
			&stTarget
		) == NULL)
		return NULL;

	MTH3D_M_vCopyVector(DNM_M_p_stCPDGetTarget(_p_stParsingDatas), &stTarget);

	return _p_stDynamics;
}
