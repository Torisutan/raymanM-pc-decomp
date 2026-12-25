#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "SPO.h"
#include "SPO/HieExt.h"
#include "HIE/HieSpObj.h"
#include "MEC/MECTools.h"
#include "MEC/MecBase.h"
#include "MEC/MECPfm.h"

#include "MEC/DNMSurSt.h"

#include "GAM/Actions/StdGame.h"

#include "GAM/GameEng.h"

/* 0x0052CF80 */
void __cdecl MEC_fn_vUpdatePlatform (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, POS_tdxHandleToPosition hPreviousReferenceMatrix, POS_tdxHandleToPosition hInvPreviousReferenceMatrix )
{
	POS_tdxHandleToPosition hCurrentMatrix;
	HIE_tdstSuperObject *hChild;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	for (hChild = hSupObj->hFirstElementDyn; hChild != (HIE_tdstSuperObject *)0; hChild = hChild->hNextBrotherDyn)
	{
		DNM_tdstDynamics* p_stChildDynamic;

		if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
		{

			p_stChildDynamic = fn_p_stDynamGetDynamicsSO (hChild);
			if (p_stChildDynamic)
			{
				void *hIdCard = DNM_M_pDynamicsGetCurrentIdCard (p_stChildDynamic);

				if (hIdCard)
				{
					if (DNM_fn_eIdentityCardGetType(hIdCard)==DNM_eBase)
						MEC_fn_vDynamicComputeAbsoluteMatrix (p_stChildDynamic,hChild,hPreviousReferenceMatrix,hInvPreviousReferenceMatrix,hCurrentMatrix);
				}
			}
		}
	}
}

/* 0x0052CFF0 */
ACP_tdxBool __cdecl MEC_fn_vBasePlatformManagement ( DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj )
{
	DNM_tdstMecObstacle* p_stObstacle;
	HIE_tdstSuperObject *hGeomSuperObject;
	HIE_tdstSuperObject *hObstacleSuperObject;

	if (!MEC_fn_bIsBaseMechanic(p_stDynamic)) return FALSE;

	if ( DNM_M_ulReportGetSurfaceState (&g_stReport) & C_WOT_ulMobile )
	{
		p_stObstacle = DNM_M_p_stReportGetCharacter (&g_stReport);

		hGeomSuperObject = DNM_M_p_stObstacleGetObject (p_stObstacle);

		if (DNM_M_bDynamicsIsGi(p_stDynamic))
		{
			if (!MEC_fn_bCeilObstacle(p_stDynamic,p_stObstacle)) return FALSE;
		}
		else if (DNM_M_bDynamicsIsClimb(p_stDynamic))
		{
			if (!MEC_fn_bWallObstacle(p_stDynamic,p_stObstacle) ) return FALSE;
		}
		else if (!MEC_fn_bGroundObstacle (p_stDynamic,p_stObstacle)) return FALSE;

		if (HIE_fn_bIsSuperObjectValid(hGeomSuperObject))
		{

			hObstacleSuperObject = MEC_fn_hGetFatherActor (hGeomSuperObject);

			if (HIE_fn_bIsSuperObjectValid(hObstacleSuperObject))
			{
				if (fn_bStandardGameIsAPlatform(hObstacleSuperObject))
				{
					if (fn_bStandardGameIsAPlatform(hSupObj)) return FALSE;
					if (MEC_fn_bIsPlatform(p_stDynamic))
					{
						if (DNM_M_hDynamicsGetPlatformSO(p_stDynamic)==hObstacleSuperObject) return FALSE;
						MEC_fn_vCutPlatformLink (p_stDynamic,hSupObj);
						MEC_fn_vSetPlatformLink (p_stDynamic,hSupObj,hObstacleSuperObject);
						return TRUE;
					}
					MEC_fn_vSetPlatformLink (p_stDynamic,hSupObj,hObstacleSuperObject);
					return TRUE;
				}
			}
		}
	}
	if (MEC_fn_bIsPlatform(p_stDynamic))
	{
		MEC_fn_vCutPlatformLink (p_stDynamic,hSupObj);
		return TRUE;
	}
	return FALSE;
}

/* 0x0052D0F0 */
void __cdecl MEC_fn_vSetPlatformLink (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, HIE_tdstSuperObject *hFatherSupObj)
{
	if (DNM_M_bDynamicsIsLockPlatform (p_stDynamic)) return;
	DNM_M_vDynamicsSetPlatformSO (p_stDynamic, hFatherSupObj);
	HIE_M_vIsolate(hSupObj);
	HIE_fn_vSuperObjectAddTail(hFatherSupObj, hSupObj);
}

/* 0x0052D1A0 */
void __cdecl MEC_fn_vCutPlatformLink (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj)
{
	if (DNM_M_bDynamicsIsLockPlatform (p_stDynamic)) return;
	HIE_fn_vInvalidateSuperObject (&DNM_M_hDynamicsGetPlatformSO (p_stDynamic));
	fn_vReputCharacterSuperObjectAtTheWorld (hSupObj);
}

/* 0x0052D1D0 */
void __cdecl MEC_fn_vForcePlatformLink (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, HIE_tdstSuperObject *hFatherSupObj)
{
	MEC_fn_vSetPlatformLink ( p_stDynamic, hSupObj, hFatherSupObj);
	DNM_M_bDynamicsSetLockPlatform (p_stDynamic, TRUE);
}

void __cdecl MEC_fn_vFreePlatformLink (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj)
{
	DNM_M_bDynamicsSetLockPlatform (p_stDynamic, FALSE);
	MEC_fn_vCutPlatformLink ( p_stDynamic, hSupObj );
}

extern void MAT_fn_vCompose(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hA, MAT_tdstTransformation* _hB);
extern unsigned char MAT_fn_bAreRotationEquivalent(MAT_tdstTransformation* _hTransform1, MAT_tdstTransformation* _hTransform2);
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK);
extern void MAT_fn_vInitTransformationAndType(MAT_tdstTransformation* _hTransform, MAT_tdeTranformationType _eType, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK, MTH3D_tdstVector* _p_stTranslation);
extern void MAT_fn_vSetScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale);

/* 0x0052D220 */
void __cdecl MEC_fn_vDynamicComputeAbsoluteMatrix (
	DNM_tdstDynamics *p_stDynamic,
	HIE_tdxHandleToSuperObject hSupObj,
	POS_tdxHandleToPosition hPreviousMatrix,
	POS_tdxHandleToPosition hInvPreviousMatrix,
	POS_tdxHandleToPosition hCurrentMatrix )
{
	POS_tdstCompletePosition stMatrix;
	POS_tdxHandleToPosition hMatrix;
	POS_tdxHandleToPosition hPreviousDynamicMatrix, hCurrentDynamicMatrix;
	MTH3D_tdstVector stVector;
	MTH3D_tdstVector stI, stJ, stK;
	MTH3D_tdstVector *p_stContact;

	hPreviousDynamicMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	hCurrentDynamicMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	hMatrix = &stMatrix;
	MAT_fn_vCompose ( hMatrix, hCurrentMatrix, hInvPreviousMatrix );

	p_stContact = DNM_M_pDynamicsGetContact (p_stDynamic);
	MTH3D_M_vCopyVector ( &stVector, POS_fn_p_stGetTranslationVector(hCurrentDynamicMatrix) );
	MTH3D_M_vSubVector ( &stVector, &stVector, p_stContact );
	MTH3D_M_vSetXofVector ( &stVector, MTH_C_ZERO );
	MTH3D_M_vSetYofVector ( &stVector, MTH_C_ZERO );

	MAT_fn_vCompose ( hPreviousDynamicMatrix, hMatrix, hPreviousDynamicMatrix );
	MAT_fn_vCompose ( hCurrentDynamicMatrix, hMatrix, hCurrentDynamicMatrix );

	if (!DNM_M_bDynamicsIsStickOnPlatform(p_stDynamic) && !MAT_fn_bAreRotationEquivalent (hPreviousMatrix,hCurrentMatrix) )
	{
		MAT_fn_vGetRotationVectors ( hPreviousDynamicMatrix, &stI, &stJ, &stK );
		MTH3D_M_vSetZofVector ( &stJ, MTH_C_ZERO );
		MTH3D_M_vNormalizeVector ( &stJ, &stJ );
		MTH3D_M_vSetBaseKVector( &stK );
		MTH3D_M_vCrossProductVectorWithoutBuffer ( &stI, &stJ, &stK );
		MTH3D_M_vNormalizeVector ( &stI, &stI );
		MAT_fn_vInitTransformationAndType ( hPreviousDynamicMatrix, 5, &stI, &stJ, &stK, POS_fn_p_stGetTranslationVector(hPreviousDynamicMatrix) );
		MAT_fn_vSetScale ( hPreviousDynamicMatrix, &DNM_M_pstGetBaseBlock(p_stDynamic)->m_stScale );

		MAT_fn_vGetRotationVectors ( hCurrentDynamicMatrix, &stI, &stJ, &stK );
		MTH3D_M_vSetZofVector ( &stJ, MTH_C_ZERO );
		MTH3D_M_vNormalizeVector ( &stJ, &stJ );
		MTH3D_M_vSetBaseKVector( &stK );
		MTH3D_M_vCrossProductVectorWithoutBuffer ( &stI, &stJ, &stK );
		MTH3D_M_vNormalizeVector ( &stI, &stI );
		MAT_fn_vInitTransformationAndType ( hCurrentDynamicMatrix, 5, &stI, &stJ, &stK, POS_fn_p_stGetTranslationVector(hCurrentDynamicMatrix) );
		MAT_fn_vSetScale ( hCurrentDynamicMatrix, &DNM_M_pstGetBaseBlock(p_stDynamic)->m_stScale );
	}

	POS_fn_vCopyMatrix ( HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj), hCurrentDynamicMatrix );
	HIE_fn_vComputeNewRelativeMatrix (hSupObj);
}
