#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "AI/CAM_Base.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/StdGame.h"
#include "HIE/HIE_types.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "AI/AI_globals.h"
#include "MEC/DNMMth.h"
#include "SCT/SectExt.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/CollSet.h"
#include "AI/CAM_Vis.h"
#include "AI/CAM_Tool.h"
#include "MEC/DNMRepor.h"

/* 0x004EFEF0 */
char CAM_fn_cIsSectorInCollisionList(HIE_tdxHandleToSuperObject	_hFirstSector, HIE_tdxHandleToSuperObject _hTestSector)
{

	int												i;
	SECT_tdxHandleOfElementLstCollisionInteraction	hList;

	SECT_M_ForEachCollisionNodeInCollisionInteractionList(_hFirstSector, hList, i)
	{
		if(SECT_GetSectorInCollisionList(hList) == _hTestSector)
			return 1;
	}
	return 0;
}

struct tdstInternalStructurCineinfo_		gst_Ideal;

/* 0x004F1A40 */
void CAM_fn_vComputeCineinfoWorkForAPosition(CAM_tdstUpdateCamera *_p_stStruct, MTH3D_tdstVector *_p_stPosition)
{

	MTH3D_tdstVector				stDir;
	MTH3D_tdstVector				stCamTargetVector;
	MTH_tdxReal						xAlphaAngle, xThetaAngle;
	MTH_tdxReal						xNorm;

	CAM_fn_vComputeRefAxis(_p_stStruct, &stDir);

	MTH3D_M_vSubVector(&stCamTargetVector, _p_stPosition, &_p_stStruct->stTargetedPersoPos);
	xNorm = MTH3D_M_xNormVector(&stCamTargetVector);

	CAM_fn_vComputeAnglesBetweenTwoVectors
	(
		_p_stStruct->hCineinfoWork,
		&stDir,
		&stCamTargetVector,
		&xAlphaAngle,
		&xThetaAngle,
		&_p_stStruct->stCptPos.stRefAxisZ
	);

	_p_stStruct->hCineinfoWork->xDistMin = xNorm;
	_p_stStruct->hCineinfoWork->xDistMax = xNorm;
	_p_stStruct->hCineinfoWork->xAngleAlpha = xAlphaAngle;
	_p_stStruct->hCineinfoWork->xAngleTheta = xThetaAngle;
}

/* 0x004F0A10 */
MTH_tdxReal	CAM_fnx_ComputePosPound(CAM_tdstUpdateCamera *_pst_Struct, MTH3D_tdstVector *_pst_Dir)
{

	MTH_tdxReal								x_Pound, x_Angle, x_Angle1;
	MTH_tdxReal								x_P1, x_P2, x_P3;
	MTH3D_tdstVector						st_TempVector;
	struct tdstInternalStructurCineinfo_	*pst_Memo;
	struct tdstInternalStructurCineinfo_	st_Temp;

	MTH3D_M_vAddVector(&st_TempVector, &_pst_Struct->stTargetedPersoPos, _pst_Dir);

	pst_Memo = _pst_Struct->hCineinfoWork;

	st_Temp.hSuperObjectTargeted = _pst_Struct->hCineinfoWork->hSuperObjectTargeted;
	st_Temp.hSecondSuperObjectTargeted = _pst_Struct->hCineinfoWork->hSecondSuperObjectTargeted;
	st_Temp.cChannel = _pst_Struct->hCineinfoWork->cChannel;

	_pst_Struct->hCineinfoWork = &st_Temp;
	CAM_fn_vComputeCineinfoWorkForAPosition(_pst_Struct, &st_TempVector);
	_pst_Struct->hCineinfoWork = pst_Memo;

	x_Angle = MTH_M_bGreater(gst_Ideal.xAngleAlpha, MTH_C_Pi) ? MTH_M_xSub(MTH_C_2Pi, gst_Ideal.xAngleAlpha) : gst_Ideal.xAngleAlpha;
	x_Angle1 = MTH_M_bGreater(st_Temp.xAngleAlpha, MTH_C_Pi) ? MTH_M_xSub(MTH_C_2Pi, st_Temp.xAngleAlpha) : st_Temp.xAngleAlpha;
	x_P1 = MTH_M_xAbs(MTH_M_xSub(x_Angle, x_Angle1));

	x_P1 = MTH_M_xLongToReal(MTH_M_xRealToLongRound(MTH_M_xMul(x_P1, MTH_M_xLongToReal(100))));
	x_P1 = MTH_M_xMul(x_P1, MTH_M_xConstFloatToReal(0.01f));

	x_Angle = MTH_M_bGreater(gst_Ideal.xAngleTheta, MTH_C_Pi) ? MTH_M_xSub(MTH_C_2Pi, gst_Ideal.xAngleTheta) : gst_Ideal.xAngleTheta;
	x_Angle1 = MTH_M_bGreater(st_Temp.xAngleTheta, MTH_C_Pi) ? MTH_M_xSub(st_Temp.xAngleTheta, MTH_C_2Pi) : st_Temp.xAngleTheta;
	x_P2 = MTH_M_xAbs(MTH_M_xSub(x_Angle, x_Angle1));

	x_P2 = MTH_M_xLongToReal(MTH_M_xRealToLongRound(MTH_M_xMul(x_P2, MTH_M_xLongToReal(100))));

	x_P2 = MTH_M_xMul(x_P2, MTH_M_xConstFloatToReal(0.10f));

	x_P3 = MTH_M_xAbs(MTH_M_xSub(gst_Ideal.xDistMin, st_Temp.xDistMin));

	x_P3 = MTH_M_xLongToReal(MTH_M_xRealToLongRound(MTH_M_xMul(x_P3, MTH_M_xLongToReal(100))));
	x_P3 = MTH_M_xMul(x_P3, MTH_M_xConstFloatToReal(0.01f));

	x_Pound = MTH_M_xAdd(x_P1, x_P2);
	x_Pound = MTH_M_xAdd(x_Pound, MTH_M_xMul(x_P3, MTH_M_xConstFloatToReal(0.1f)));

	return x_Pound;
}

/* 0x004F0C30 */
char CAM_fnc_IsDirectionCorrect
(
	CAM_tdstUpdateCamera	*_p_stStruct,
	MTH3D_tdstVector		*_pst_Dir,
	MTH_tdxReal				_x_Pound,
	MTH_tdxReal				_x_PoundRef,
	char					_c_Mode
)
{

	MTH3D_tdstVector	stTempVector;

	MTH3D_M_vAddVector(&stTempVector, _pst_Dir, &_p_stStruct->stTargetedPersoRealPos);

	if(_c_Mode & C_mode_MORE_CORRECT)
	{

		if(MTH_M_bGreaterEqual(_x_Pound, _x_PoundRef))
			return 0;

		_x_PoundRef = MTH_M_xSub(_x_PoundRef, _x_Pound);
		if(MTH_M_bLess(_x_PoundRef, MTH_M_xConstFloatToReal(0.05f)))
			return 0;

		if(!CAM_fn_cCanResetConstraintMoveVisFailure(_p_stStruct, &stTempVector))
			return 0;
	}

	if(MTH_M_bLess(MTH3D_M_xNormVector(_pst_Dir), CAM_C_xMinDistPersoToComputePos))
		return 0;

	if
	(
		(!(_c_Mode & C_mode_FAILURE))
	&&	CAM_fn_bEqualVectorWithEpsilon
		(
			&stTempVector,
			&_p_stStruct->stWantedCameraPos,
			CAM_C_xEpsilonForEqualVectors
		)
	)
		return 0;

	if
	(
		((!(_c_Mode & C_mode_FAILURE)) || (_c_Mode & C_mode_MORE_CORRECT))
	&&	CAM_fn_bEqualVectorWithEpsilon
		(
			&stTempVector,
			&_p_stStruct->stCurrentCameraPos,
			CAM_C_xEpsilonForEqualVectors
		)
	)
		return 0;

	return 1;
}

/* 0x004F14F0 */
void CAM_fn_vComputeFailureVisibility(CAM_tdstUpdateCamera *_p_stStruct)
{
	if(_p_stStruct->hCineinfo->eState == CAM_e_State_FailureVisibility)
	{

		CAM_fn_vForceCameraPos(_p_stStruct->hSuperObjCamera, &_p_stStruct->hCineinfo->stLastFailedWanted);
		CAM_fn_vForceCameraTgt(_p_stStruct->hSuperObjCamera, &_p_stStruct->stCptPos.stTarget, &_p_stStruct->stCptPos.stRefAxisZ);
		MTH3D_M_vCopyVector(&_p_stStruct->stCurrentCameraPos, &_p_stStruct->hCineinfo->stLastFailedWanted);

		CAM_fn_vMakeAsNewIdealPosition(_p_stStruct, &_p_stStruct->hCineinfo->stLastFailedWanted);
	}
}

/* 0x004F1B10 */
void CAM_fn_vComputeCineinfoCurrentForAPosition(CAM_tdstUpdateCamera *_p_stStruct, MTH3D_tdstVector *_p_stPosition)
{

	struct tdstInternalStructurCineinfo_	*p_stMemo;

	p_stMemo = _p_stStruct->hCineinfoWork;
	_p_stStruct->hCineinfoWork = _p_stStruct->hCineinfoCurrent;
	CAM_fn_vComputeCineinfoWorkForAPosition(_p_stStruct, _p_stPosition);
	_p_stStruct->hCineinfoWork = p_stMemo;
}

/* 0x004F1D10 */
void CAM_fn_vRestoreNormalState(CAM_tdstUpdateCamera *_p_stStruct)
{

	_p_stStruct->hCineinfo->eState = CAM_e_State_GoToOptimal;

	CAM_fn_vSetCineinfoCurrentFromVisibility(_p_stStruct->hCineinfo);
	CAM_fn_vSetCineinfoWorkFromVisibility(_p_stStruct->hCineinfo);

	_p_stStruct->hCineinfo->ucPerIAFlags |= C_PerIAFlags_NoShift;
	_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;

	CAM_fn_vComputeMovePosWithDynTheta(_p_stStruct);
}

char CAM_fn_cCanResetConstraintMoveVisFailure(CAM_tdstUpdateCamera *_p_stStruct, MTH3D_tdstVector *_p_stWanted)
{

	MTH3D_tdstVector	stTempVector, stTempVector1;
	MTH_tdxReal			xNorm, xNorm1;

	if(_p_stStruct->hCineinfo->eState == CAM_e_State_GoToOptimal)
		return 1;

	if(MTH_M_bGreaterEqual(_p_stStruct->hCineinfo->xCounter4,CAM_C_xTickTimeFindBetterPosIfNoMove))
		return 1;

	if(!(_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_ConstraintMoveVisFailure))
		return 1;

	MTH3D_M_vSubVector
	(
		&stTempVector,
		_p_stWanted,
		&_p_stStruct->hCineinfo->stLastFailedOrigin
	);
	xNorm = MTH3D_M_xNormVector(&stTempVector);

	MTH3D_M_vSubVector
	(
		&stTempVector1,
		&_p_stStruct->hCineinfo->stLastFailedWanted,
		&_p_stStruct->hCineinfo->stLastFailedOrigin
	);
	xNorm1 = MTH3D_M_xNormVector(&stTempVector1);

	if(MTH_M_bLessEqual(xNorm, MTH_M_xAdd(xNorm1, MTH_C_Inv2)))
		return 0;

	return 1;
}

/* 0x004EFF20 */
char CAM_fn_cSendSegmentInDynamicWorld
(
	MTH3D_tdstVector			*_p_stSource,
	MTH3D_tdstVector			*_p_stDest,
	HIE_tdxHandleToSuperObject  _hSector,
	HIE_tdxHandleToSuperObject  _hCamera
)
{

	long								j;
	SECT_tdxHandleOfElementLstCharacter hCharacterList;
	HIE_tdxHandleToSuperObject			hTreatCharacter;
	unsigned char						ucCameraPriority;
	MTH3D_tdstVector					stTempVector;
	MS_tdxHandleToCollSet				hCollset;
	MS_tdxHandleToStandardGame			hStdGame;

	ucCameraPriority = CS_fn_ucGetCharacterPriority(M_GetMSHandle(_hCamera, CollSet));
	MTH3D_M_vSubVector(&stTempVector, _p_stDest, _p_stSource);
	SECT_M_ForEachCharListInSector(_hSector, hCharacterList, j)
	{
		hTreatCharacter = SECT_GetCharacterInList(hCharacterList);
		hCollset = M_GetMSHandle(hTreatCharacter, CollSet);
		hStdGame = M_GetMSHandle(hTreatCharacter, StandardGame);

		if ( (hCollset && (CS_fn_ucGetCharacterPriority(hCollset) == ucCameraPriority)) ||
			 (hStdGame && (fn_ulStandardGameGetCustomBits(hStdGame) & GAM_C_CustBitCameraHit)) )

		{

			{

				if(HIE_M_lGetNumberOfChildren(hTreatCharacter))
				{
					if
					(
						HIE_bDetectIntersectSegmentWithSuperObject
						(
							_p_stSource,

							&stTempVector,
							hTreatCharacter
						)
					)
						return 1;
				}
			}
		}
	}
	return 0;
}

/* 0x004F0990 */
char CAM_fn_cFindCorrectPosWithDir
(
	CAM_tdstUpdateCamera	*_p_stStruct,
	MTH3D_tdstVector		*_p_stDir,
	MTH3D_tdstVector		*_p_stCompute,
	char					_cMode
)
{

	MTH3D_tdstVector	stTestedPos;

	MTH3D_M_vAddVector(&stTestedPos, _p_stDir, &_p_stStruct->stTargetedPersoPos);

	if(CAM_fn_cIsWantedPosIncorrect(_p_stStruct, &stTestedPos, _cMode))
		return 0;

	else
	{
		MTH3D_M_vCopyVector(_p_stCompute, &stTestedPos);
		return 1;
	}
}

/* 0x004F1450 */
void CAM_fn_vForceFailureVisibility(CAM_tdstUpdateCamera *_p_stStruct)
{

	MTH3D_tdstVector	stComputeVector, stTempVector;
	char				cMode;

	cMode = C_mode_MUSTSEE|C_mode_FAILURE;
	if(CONSTANT_FORCEBESTPOS)
		cMode |= C_mode_MORE_CORRECT;

	if(!CAM_fn_cFindNewGoodIdealPos(_p_stStruct, &stComputeVector, cMode))
		return;

	MTH3D_M_vSubVector(&stTempVector, &stComputeVector, &_p_stStruct->stCurrentCameraPos);
	_p_stStruct->hCineinfo->eState = CAM_e_State_FailureVisibility;

	MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedWanted, &stComputeVector);
}

/* 0x004F1B40 */
void CAM_fn_vMakeAsNewIdealPosition(CAM_tdstUpdateCamera *_p_stStruct, MTH3D_tdstVector *_p_stPosition)
{

	_p_stStruct->hCineinfo->cLastCutAngleSens = 0;

	CAM_fn_vSetCineinfoVisibilityFromCurrent(_p_stStruct->hCineinfo);

	CAM_fn_vComputeCineinfoCurrentForAPosition(_p_stStruct, _p_stPosition);

	_p_stStruct->hCineinfo->eState = CAM_e_State_GoToComputedOptimal;

	_p_stStruct->hCineinfo->ucPerIAFlags |= C_PerIAFlags_NoShift;

	_p_stStruct->hCineinfoWork->xAngleAlpha = _p_stStruct->hCineinfoCurrent->xAngleAlpha;
	_p_stStruct->hCineinfoWork->xAngleTheta = _p_stStruct->hCineinfoCurrent->xAngleTheta;
	_p_stStruct->hCineinfoWork->xDistMin = _p_stStruct->hCineinfoCurrent->xDistMin;
	_p_stStruct->hCineinfoWork->xDistMax = _p_stStruct->hCineinfoCurrent->xDistMax;

	CAM_fn_vComputeMovePos(_p_stStruct);

	MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedOrigin, &_p_stStruct->stCurrentCameraPos);
	MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedWanted, _p_stPosition);
}
