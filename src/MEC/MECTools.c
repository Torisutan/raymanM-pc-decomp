#include "acp_base.h"
#include "MEC.h"
#include "POS.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "MEC/MecBase.h"
#include "MEC/MECTools.h"
#include "MEC/Specif/PC_MECTools.h"
#include "GMT/GmtFunct.h"

#define MEC_M_hGetMechanicsMaterial(_hGameMat) \
    GMT_fn_hGetMechanicsMaterial((GMT_tdxHandleToGameMaterial)(_hGameMat))

#include "MEC/MECDef.h"
#include "HIE/HieSpObj.h"

extern void MAT_fn_vNormalize(MAT_tdstTransformation* _hTransform);
extern void MAT_fn_vSetScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale);

extern unsigned char GAM_fn_bIsMovedOne(HIE_tdstSuperObject* _hSpo, MTH3D_tdstVector* _p_stMove);

#include "GAM/Actions/StdGame.h"

#include "GAM.h"
#include "GAM/PlayAnim.h"

extern void MAT_fn_vTranslate(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stTranslation);

#include <string.h>

#include "MEC/dnmdynam.h"

#include "MEC/mbase.h"
#include "MEC/dnmdynam.h"

#include "HDL/HDL.h"

/* 0x0052DA00 */
ACP_tdxBool __cdecl MEC_fn_bWallNormal (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stNormal)
{
	MTH_tdxReal xDotProduct;
	MTH3D_tdstVector stVerticalVector;

	MTH3D_M_vSetVectorElements (&stVerticalVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	xDotProduct = MTH3D_M_xDotProductVector ( p_stNormal, &stVerticalVector );
	if ( (xDotProduct > MEC_fn_xWallLimit(p_stDynamic)) && (xDotProduct < MEC_fn_xGroundLimit(p_stDynamic)) )
		return (ACP_tdxBool)1;
	else
		return (ACP_tdxBool)0;
}

/* 0x0052DA60 */
ACP_tdxBool __cdecl MEC_fn_bGroundNormal (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stNormal)
{
	MTH_tdxReal xDotProduct;
	MTH3D_tdstVector stVerticalVector;

	MTH3D_M_vSetVectorElements (&stVerticalVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	xDotProduct = MTH3D_M_xDotProductVector ( p_stNormal, &stVerticalVector );
	if (xDotProduct >= MEC_fn_xGroundLimit(p_stDynamic))
		return (ACP_tdxBool)1;
	else
		return (ACP_tdxBool)0;
}

/* 0x0052DA90 */
ACP_tdxBool __cdecl MEC_fn_bCeilObstacle (DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *p_stObstacle)
{
	MTH_tdxReal xDotProduct;
	MTH3D_tdstVector stVerticalVector;
	MTH3D_tdstVector *p_stNormalVector;

	MTH3D_M_vSetVectorElements (&stVerticalVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	p_stNormalVector = DNM_M_p_stObstacleGetNorm (p_stObstacle);

	xDotProduct = MTH3D_M_xDotProductVector ( p_stNormalVector, &stVerticalVector );

	if (xDotProduct < MEC_fn_xWallLimit(p_stDynamic))
		return (ACP_tdxBool)1;
	else
		return (ACP_tdxBool)0;
}

ACP_tdxBool MEC_fn_bCanCrashActor (DNM_tdstMecObstacle* p_stCollideObstacle)
{
	HIE_tdxHandleToSuperObject hSupObj;

	hSupObj = DNM_M_p_stObstacleGetObject (p_stCollideObstacle);
	if (!HIE_fn_bIsSuperObjectValid(hSupObj))
		return FALSE;
	hSupObj = MEC_fn_hGetFatherActor (hSupObj);
	return (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_NO_CRASH_CUSTOM_BIT) != C_ulDNM_NO_CRASH_CUSTOM_BIT;
}

extern unsigned char MAT_fn_bAreEquivalent(POS_tdstCompletePosition *hMatrix1, POS_tdstCompletePosition *hMatrix2);
int MEC_fn_bDynamicsNeedCollide(DNM_tdstDynamics *p_stDynamic)
{
    return !MAT_fn_bAreEquivalent(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix);
}

/* 0x0052DB30 */
float MEC_fn_xGetSlide(DNM_tdstDynamics* p_stDynamic, DNM_tdstMecObstacle* p_stObstacle)
{
    float xSlide;

    if (p_stObstacle == NULL)
        return 0.0f;

    xSlide = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x80) ? 1 : 0)
        xSlide = p_stDynamic->m_tdstDynamicsBaseBlock.m_xSlide;
    return xSlide;
}

/* 0x0052DB60 */
float MEC_fn_xGetRebound(DNM_tdstDynamics* p_stDynamic, DNM_tdstMecObstacle* p_stObstacle)
{
    float xRebound;

    if (p_stObstacle == NULL)
        return 0.0f;

    xRebound = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x80) ? 1 : 0)
        xRebound = p_stDynamic->m_tdstDynamicsBaseBlock.m_xRebound;
    return xRebound;
}

/* 0x0052DB90 */
void __cdecl MEC_fn_vComputeCollisionTranslation ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, MTH3D_tdstVector *p_stMove )
{
	long lCounter;
	MTH_tdxReal xRate;
	DNM_tdstMecObstacle *p_stTmpObstacle;
	MTH3D_tdstVector stVector;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			xRate = DNM_M_xObstacleGetRate(p_stTmpObstacle);
			if (MTH_M_bGreater(xRate, MTH_C_ONE))
			{
				DNM_M_xObstacleSetRate (p_stTmpObstacle, MTH_C_ONE);

				MTH3D_M_vNormalizeVector (&stVector, DNM_M_pObstacleGetZoneMove(p_stTmpObstacle));
				MTH3D_M_vMulScalarVector (&stVector, DNM_M_xObstacleGetZoneRadius(p_stTmpObstacle), &stVector);
				MTH3D_M_vAddVector (&stVector, &stVector, DNM_M_pObstacleGetZonePosition(p_stTmpObstacle));
				DNM_M_ObstacleSetContact (p_stTmpObstacle, &stVector);
			}
			else if (MTH_M_bGreaterEqual(xRate, MTH_C_ZERO))

				{
					DNM_M_xObstacleGetTranslation (p_stTmpObstacle)->xX = MTH_M_xMul(p_stMove->xX, MTH_M_xSub(MTH_C_ONE,DNM_M_xObstacleGetRate(p_stTmpObstacle)));
					DNM_M_xObstacleGetTranslation (p_stTmpObstacle)->xY = MTH_M_xMul(p_stMove->xY, MTH_M_xSub(MTH_C_ONE,DNM_M_xObstacleGetRate(p_stTmpObstacle)));
					DNM_M_xObstacleGetTranslation (p_stTmpObstacle)->xZ = MTH_M_xMul(p_stMove->xZ, MTH_M_xSub(MTH_C_ONE,DNM_M_xObstacleGetRate(p_stTmpObstacle)));
				}
		}
	}
}

/* 0x0052DCE0 */
void __cdecl MEC_fn_vDeleteWallEdge ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic )
{
	long lCounter;
	long lCounter1;
	DNM_tdstMecObstacle *p_stTmpObstacle;
	DNM_tdstMecObstacle *p_stTmpObstacle1;
	MTH3D_tdstVector stVector;
	ACP_tdxBool bRemoveEdge = TRUE;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
			{
				if ( (DNM_M_xObstacleGetCollidedEntity(p_stTmpObstacle)==COL_C_xLowEdgeEntity) )
				{
					if (!MEC_fn_bIsDoubleEdge(p_stTmpObstacle))
					{
						for (lCounter1=0; lCounter1<lObstacle; lCounter1++)
						{
							if (lCounter1!=lCounter)
							{
								p_stTmpObstacle1 = p_stObstacle + lCounter1;
								if (MEC_fn_bIsObstacleValid(p_stTmpObstacle1))
								{
									if (MEC_fn_bIsEdge(p_stTmpObstacle1) && MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle1))
									{
										MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stTmpObstacle),DNM_M_p_stObstacleGetContact(p_stTmpObstacle1));
										if (MEC_fn_bIsNullVector(&stVector))
											bRemoveEdge = FALSE;
									}
								}
							}
						}
						if (bRemoveEdge)
							MEC_fn_vInvalidateObstacle (p_stTmpObstacle);
					}
				}
			}
		}
	}
}

/* 0x0052DE80 */
void __cdecl MEC_fn_vDeleteUnderGroundWall ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *p_stGroundObstacle )
{
	long lCounter;
	DNM_tdstMecObstacle *p_stTmpObstacle, *p_stGroundEdge;
	MTH3D_tdstVector *p_stNormal;
	MTH3D_tdstVector stContact, stVector;
	MTH_tdxReal xDotProd;

	if (!p_stGroundObstacle) return;

	p_stGroundEdge = NULL;
	for (lCounter=0; lCounter<lObstacle && !p_stGroundEdge; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if
			(
				MEC_fn_bGroundObstacle (p_stDynamic,p_stTmpObstacle)
			&&	MEC_fn_bIsEdge (p_stTmpObstacle)
			&&	MTH_M_bLessEqual(MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle)),MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stGroundObstacle)))
			)
			p_stGroundEdge = p_stTmpObstacle;
		}
	}

	p_stNormal = DNM_M_p_stObstacleGetNorm (p_stGroundObstacle);
	MTH3D_M_vCopyVector ( &stContact,DNM_M_p_stObstacleGetContact (p_stGroundEdge ? p_stGroundEdge : p_stGroundObstacle) );

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{

			if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
			{
				MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), &stContact);
				xDotProd = MTH3D_M_xDotProductVector (&stVector,p_stNormal);

				if ( MTH_M_bLessEqualZero ( xDotProd ) )
					MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
			}
		}
	}
}

DNM_tdstMecObstacle * __cdecl MEC_fn_pSelectGround (
	DNM_tdstDynamics    *p_stDynamic,
	long                 lObstacle,
	DNM_tdstMecObstacle *p_stObstacle,
	MTH3D_tdstVector    *p_stMove,
	ACP_tdxBool         *bFirstGround )
{
	long lCounter;
	DNM_tdstMecObstacle *p_stTmpObstacle;
	MTH3D_tdstVector stVector;
	DNM_tdstMecObstacle *p_stGroundObstacle = NULL;
	MTH_tdxReal xGroundDeltaRate = 0.0f, xDeltaRate;

	*bFirstGround = TRUE;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid (p_stTmpObstacle))
		{
			if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
			{
				if (!p_stGroundObstacle)
				{
					p_stGroundObstacle = p_stTmpObstacle;
					if (DNM_M_bDynamicsIsMechanicChange(p_stDynamic) && !MEC_fn_bIsCollide(p_stGroundObstacle))
						return p_stGroundObstacle;
					xGroundDeltaRate = MTH_M_xAbs ( MTH_M_xSub ( DNM_M_xObstacleGetRate(p_stGroundObstacle), MTH_M_xConstFloatToReal(0.5f) ) );
				}
				else
				{
					MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stGroundObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
					if (MTH_M_bGreater(MTH3D_M_xGetZofVector(&stVector),C_xDNM_ON_GROUND_STEP) &&
					    MTH_M_bLess(MTH3D_M_xDotProductVector(DNM_M_p_stObstacleGetNorm(p_stTmpObstacle), p_stMove), MTH_M_xConstFloatToReal(0.001f)))
					{
						MTH_tdxReal xMoveNorm, xStep, xHyp;

						xMoveNorm = MTH3D_M_xNormVector (p_stMove);
						xStep = MTH_M_xAbs (MTH3D_M_xGetZofVector(&stVector));
						xHyp = MTH_M_xSqrt (MTH_M_xAdd (MTH_M_xMul (xMoveNorm, xMoveNorm), MTH_M_xMul (xStep, xStep)));
						if (MTH_M_bGreater (MTH3D_M_xDotProductVector (DNM_M_p_stObstacleGetNorm (p_stGroundObstacle), DNM_M_p_stObstacleGetNorm (p_stTmpObstacle)),
						                    MTH_M_bIsNull (xHyp) ? MTH_C_ONE : MTH_M_xDiv (xMoveNorm, xHyp)))
						{
							xDeltaRate = MTH_M_xAbs ( MTH_M_xSub ( DNM_M_xObstacleGetRate(p_stTmpObstacle), MTH_M_xConstFloatToReal(0.5f) ) );
							if (MTH_M_bLess (xDeltaRate, xGroundDeltaRate))
							{
								p_stGroundObstacle = p_stTmpObstacle;
								xGroundDeltaRate = xDeltaRate;
								*bFirstGround = FALSE;
							}
						}
					}
				}
			}
		}
	}

	return p_stGroundObstacle;
}

/* 0x0052E200 */
ACP_tdxBool __cdecl MEC_fn_bDetectStep ( DNM_tdstDynamics *p_stDynamic, long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstMecObstacle *p_stGroundObstacle, MTH3D_tdstVector *p_stMoveDirection )
{
	long lCounter;
	ACP_tdxBool bStep = FALSE;
	ACP_tdxBool bStepCandidate = FALSE;
	ACP_tdxBool bFindGround = FALSE;
	MTH_tdxReal xDotProd;
	MTH3D_tdstVector stVector;
	DNM_tdstMecObstacle *p_stTmpObstacle;

	if (!MEC_fn_bIsEdge(p_stGroundObstacle))
		return FALSE;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid (p_stTmpObstacle))
		{
			if (p_stTmpObstacle==p_stGroundObstacle)
				bFindGround = TRUE;

			else if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
			{
				MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stGroundObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
				if (MTH3D_M_bIsNullVector(&stVector))
				{
					xDotProd = MTH3D_M_xDotProductVector (DNM_M_p_stObstacleGetNorm(p_stTmpObstacle),p_stMoveDirection);
					if (MTH_M_bLessZero(xDotProd))
						bStepCandidate=TRUE;
				}
			}
			else if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
			{
				MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stGroundObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
				if (MTH_M_bLess(MTH3D_M_xGetZofVector(&stVector),C_xDNM_ON_GROUND_STEP) && !MTH3D_M_bIsNullVector(&stVector))
				{
					if (bStepCandidate && bFindGround)
					{
						bStep = TRUE;
						bStepCandidate = FALSE;
					}
				}
			}
		}
	}
	return bStep;
}

/* 0x0052E440 */
void __cdecl MEC_fn_vComputeSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT)
{
	MTH3D_tdstVector stSpeed;

	POS_tdxHandleToPosition hPreviousMatrix, hCurrentMatrix;
	MTH3D_tdstVector *p_stCurrentTranslation, *p_stPreviousTranslation;

	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );

	MTH3D_M_vSubVector (&stSpeed,p_stCurrentTranslation,p_stPreviousTranslation);

	MTH3D_M_vDivScalarVector (&stSpeed, &stSpeed, xDT);

	DNM_M_vDynamicsSetPreviousSpeed (p_stDynamic, &stSpeed);
}

/* 0x0052E4D0 */
void __cdecl MEC_fn_vInitMatrix (DNM_tdstDynamics *p_stDynamic)
{
	POS_tdxHandleToPosition hCurrentMatrix, hPreviousMatrix, hAbsolutePreviousMatrix;
	POS_tdxHandleToPosition hPrevPreviousMatrix;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
	{
		hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix (p_stDynamic);
		hPrevPreviousMatrix	= DNM_M_p_stDynamicsGetPrevPreviousMatrix (p_stDynamic);
		POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hPreviousMatrix );
		POS_fn_vCopyMatrix ( hAbsolutePreviousMatrix, hCurrentMatrix );
	}

	POS_fn_vCopyMatrix ( hPreviousMatrix, hCurrentMatrix );
}

/* 0x0052E520 */
void MEC_fn_vCorrectMatrix(DNM_tdstDynamics* p_stDynamic, MAT_tdstTransformation* hMatrix)
{
    MAT_fn_vNormalize(hMatrix);
    MAT_fn_vSetScale(hMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stScale);
}

void __cdecl MEC_fn_vTranslateMatrixOn (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stMatrixTranslation)
{
	POS_tdxHandleToPosition hCurrentMatrix, hPreviousMatrix;
	MTH3D_tdstVector *p_stCurrentVector, *p_stPreviousVector;
	MTH3D_tdstVector stVector;
	long lx, ly, lz;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	p_stCurrentVector = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousVector = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );

	lx = MTH_M_xRealToLong(MTH3D_M_xGetXofVector(p_stPreviousVector));
	ly = MTH_M_xRealToLong(MTH3D_M_xGetYofVector(p_stPreviousVector));
	lz = MTH_M_xRealToLong(MTH3D_M_xGetZofVector(p_stPreviousVector));

	MTH3D_M_vSetXofVector ( p_stMatrixTranslation, MTH_M_xLongToReal(lx) );
	MTH3D_M_vSetYofVector ( p_stMatrixTranslation, MTH_M_xLongToReal(ly) );
	MTH3D_M_vSetZofVector ( p_stMatrixTranslation, MTH_M_xLongToReal(lz) );

	MTH3D_M_vSubVector ( &stVector, p_stCurrentVector, p_stMatrixTranslation );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
	MTH3D_M_vSubVector ( &stVector, p_stPreviousVector, p_stMatrixTranslation );
	POS_fn_vSetTranslationVector ( hPreviousMatrix, &stVector );
}

/* 0x0052E660 */
void __cdecl MEC_fn_vAdjustScaleVector (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector)
{
	MTH3D_M_vSetXofVector ( p_stVector, MTH_M_xMul(MTH3D_M_xGetXofVector (p_stVector),DNM_M_p_stDynamicsGetScaleX(p_stDynamic)) );
	MTH3D_M_vSetYofVector ( p_stVector, MTH_M_xMul(MTH3D_M_xGetYofVector (p_stVector),DNM_M_p_stDynamicsGetScaleY(p_stDynamic)) );
	MTH3D_M_vSetZofVector ( p_stVector, MTH_M_xMul(MTH3D_M_xGetZofVector (p_stVector),DNM_M_p_stDynamicsGetScaleZ(p_stDynamic)) );
}

void __cdecl MEC_fn_vAdjustSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT)
{
	POS_tdxHandleToPosition hPreviousMatrix, hCurrentMatrix;
	MTH3D_tdstVector *p_stPreviousPosition, *p_stCurrentPosition;
	MTH3D_tdstVector stTranslation, stNewPosition;
	MTH_tdxReal xDotProd;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stTranslation, p_stCurrentPosition, p_stPreviousPosition);

	if (!MEC_fn_bIsNullVector(&stTranslation))
	{	MTH3D_M_vNormalizeVector (&stTranslation, &stTranslation);	}
	else
		MTH3D_M_vNullVector (&stTranslation);

	xDotProd = MTH3D_M_xDotProductVector (&stTranslation, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
	MTH3D_M_vMulScalarVector (&stTranslation, MTH_M_xMul(xDotProd, xDT), &stTranslation);

	MTH3D_M_vAddVector (&stNewPosition, p_stPreviousPosition, &stTranslation);
	POS_fn_vSetTranslationVector (hCurrentMatrix, &stNewPosition);
}

/* 0x0052E850 */
MTH_tdxReal __cdecl MEC_fn_vRoundReal (MTH_tdxReal xReal, MTH_tdxReal xEpsilon)
{
	long lValue;
	MTH_tdxReal xValue;

	xValue = MTH_M_xDiv (xReal, xEpsilon);
	lValue = MTH_M_xRealToLong (xValue);
	xReal = MTH_M_xLongToReal (lValue);
	return MTH_M_xMul (xReal, xEpsilon);
}

/* 0x0052E870 */
void __cdecl MEC_fn_vRoundVector (MTH3D_tdstVector *p_stVector, MTH_tdxReal xEpsilon)
{
	MTH3D_M_vSetXofVector ( p_stVector, MEC_fn_vRoundReal ( MTH3D_M_xGetXofVector(p_stVector), xEpsilon ) );
	MTH3D_M_vSetYofVector ( p_stVector, MEC_fn_vRoundReal ( MTH3D_M_xGetYofVector(p_stVector), xEpsilon ) );
	MTH3D_M_vSetZofVector ( p_stVector, MEC_fn_vRoundReal ( MTH3D_M_xGetZofVector(p_stVector), xEpsilon ) );
}

MTH_tdxReal MEC_fn_xConvertScale ( MTH_tdxReal xValue, ACP_tdxBool _bFrameComp )
{

    MTH_tdxReal xTmpValue;

    if (xValue >= MTH_C_ONE)
        xTmpValue = xValue;
    else if (xValue > MTH_C_ZERO)
    {
        xTmpValue = MTH_M_xSub ( MTH_C_ONE, xValue );
        xTmpValue = MTH_M_xMul ( xTmpValue, xTmpValue );
        xTmpValue = MTH_M_xMul ( xTmpValue, xTmpValue );
        xTmpValue = MTH_M_xSub ( MTH_C_ONE, xTmpValue );
    }
    else
        xTmpValue = MTH_C_ZERO;

    if (!_bFrameComp)
        return xTmpValue;

    if (MTH_M_xAbs(MTH_M_xSub(g_stEngineStructure.stEngineTimer.xFrameLength, MEC_C_xFrameNominal)) > MEC_C_xFrameEpsilon)
        xTmpValue = (float)pow(xTmpValue, g_stEngineStructure.stEngineTimer.xFrameLength * 60.0f);

    return xTmpValue;
}

/* 0x0052E950 */
void __cdecl MEC_fn_vDeleteOnGroundBackFace ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector, DNM_tdstMecObstacle *p_stGroundObstacle )
{
	MTH3D_tdstVector stVector, stAdjustVector;
	long lCounter;
	MTH_tdxReal xDotProd;
	DNM_tdstMecObstacle *p_stCurrentObstacle;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			if (MEC_fn_bWallObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),p_stVector );
				if ( MTH_M_bLessEqual(xDotProd,MTH_C_ZERO))
				{
					MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stCurrentObstacle),POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic)));
					MTH3D_M_vMulScalarVector ( &stAdjustVector, DNM_M_xObstacleGetZoneRadius(p_stCurrentObstacle), DNM_M_pDynamicsGetGroundNormal(p_stDynamic) );
					MTH3D_M_vSubVector ( &stVector, &stVector, &stAdjustVector );

					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),&stVector );

					if ( MTH_M_bGreater(xDotProd,MTH_C_ZERO) )
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
				else MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else if (!MEC_fn_bGroundObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				if (p_stGroundObstacle)
				{
					MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stCurrentObstacle),DNM_M_p_stObstacleGetContact(p_stGroundObstacle));
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stGroundObstacle),&stVector );
					if (MTH_M_bLess(xDotProd,C_ulDNM_RAYMAN_ZDM_RADIUS))
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
			}
		}
	}
}

/* 0x0052EB20 */
void __cdecl MEC_fn_vDeleteGiBackFace ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector )
{
	long lCounter;
	MTH_tdxReal xDotProd;
	MTH3D_tdstVector stVerticalVector;

	MTH3D_M_vSetBaseKVector (&stVerticalVector);

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		DNM_tdstMecObstacle *p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			if ( MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_GI_TYPE_GAME_MATERIAL) && !MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)  )
			{
				xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),&stVerticalVector );

				if ( MTH_M_bGreater(xDotProd,MTH_C_ZERO) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else if (MEC_fn_bCeilObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else if (MEC_fn_bWallObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), p_stVector );
				if ( MTH_M_bGreater(xDotProd,MTH_C_ZERO) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
		}
	}
}

void __cdecl MEC_fn_vDeleteClimbBackFace ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector )
{
	long lCounter;
	MTH_tdxReal xDotProd;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		DNM_tdstMecObstacle *p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			POS_tdxHandleToPosition hCurrentMatrix;
			MTH3D_tdstVector stY;

			hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
			MAT_fn_vGetRotationVectorBaseJ ( hCurrentMatrix, &stY );

			xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), &stY );

			if ( MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_CLIMB_TYPE_GAME_MATERIAL) && !MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL) )
			{
				if ( MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(-0.707f)) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else
			{
				if ( MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(-0.95f)) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				else
				{
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),p_stVector );

					if ( MTH_M_bGreater(xDotProd,C_xDNM_MTH_EPSILON) )
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
			}

		}
	}
}

void __cdecl MEC_fn_vDeleteBaseBackFace ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic )
{
    MTH3D_tdstVector  stVector, stTmp;
    long lCounter;
    MTH_tdxReal xDotProd1, xDotProd2;

    for (lCounter = 0; lCounter < lObstacle; lCounter++)
    {
        DNM_tdstMecObstacle *p_stCurrentObstacle = p_stObstacle + lCounter;

        if ( MEC_fn_bIsObstacleValid(p_stCurrentObstacle) && !MEC_fn_bIsWater(p_stCurrentObstacle) )
        {
            if (GAM_fn_bIsMovedOne(p_stCurrentObstacle->mp_stSupObj, &stTmp))
            {
                if ((p_stCurrentObstacle->m_stNorm.xZ >= 0.95f) || (p_stCurrentObstacle->m_stNorm.xZ <= -0.95f))
                    continue;
            }
            if (!MEC_fn_bIsNullVector(DNM_M_pObstacleGetZoneMove(p_stCurrentObstacle)))
                {	MTH3D_M_vNormalizeVector (&stVector, DNM_M_pObstacleGetZoneMove(p_stCurrentObstacle));	}
            else
                MTH3D_M_vNullVector (&stVector);

            xDotProd2 = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), &stVector );

            if ( MTH_M_bGreater(xDotProd2, MTH_M_xConstFloatToReal(0.707f)) )
            MEC_fn_vInvalidateObstacle (p_stCurrentObstacle);
            else if (!DNM_M_bDynamicsIsHanging(p_stDynamic))
            {
                if (MTH_M_bEqualZero(DNM_M_xObstacleGetZoneRadius(p_stCurrentObstacle)))
                    MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
                else
                {
                    MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stCurrentObstacle), DNM_M_pObstacleGetZonePosition(p_stCurrentObstacle) );
                    MTH3D_M_vAddVector ( &stVector, &stVector, DNM_M_pObstacleGetZoneMove(p_stCurrentObstacle) );
                    xDotProd1 = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),&stVector );

                    if (MTH_M_bGreater(xDotProd1, MTH_C_ZERO))
                        MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
                }
            }
        }
    }
}

/* 0x0052EF80 */
void __cdecl MEC_fn_vDeleteNoCollidedGroundFace ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic )
{
	long lCounter;
	DNM_tdstMecObstacle *p_stCurrentObstacle;

	for (lCounter = 0; lCounter < lObstacle; lCounter++)
	{
		p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			if (MEC_fn_bGroundObstacle(p_stDynamic, p_stCurrentObstacle))
			{
				if (MEC_fn_bTypeOfGameMaterial((GMT_tdxHandleToGameMaterial)DNM_M_hObstacleGetMyMaterial(p_stCurrentObstacle), C_xDNM_NO_COLLISION_WITH_GROUND))
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
		}
	}
}

/* 0x0052EFD0 */
void __cdecl MEC_fn_vDeleteHangingObstacle ( long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic )
{
	long lCounter;
	MTH3D_tdstVector  stVector;
	DNM_tdstMecObstacle *p_stTmpObstacle;
	DNM_tdstMecObstacle *p_stGroundObstacle = NULL;
	MTH_tdxReal xZ = MTH_C_InfinitPlus;
	MTH_tdxReal xHandZPosition;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle)&&MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
		{
			if ( MTH_M_bLess ( MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle)), xZ ) )
			{
				p_stGroundObstacle = p_stTmpObstacle;
				xZ = MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
			}
		}
	}

	if (MEC_fn_bIsPlatform(p_stDynamic))
		xHandZPosition = MTH_M_xAdd ( DNM_M_xDynamicsGetHangingLimit(p_stDynamic), MTH3D_M_xGetZofVector(POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(DNM_M_hDynamicsGetPlatformSO(p_stDynamic)))) );
	else
		xHandZPosition = DNM_M_xDynamicsGetHangingLimit(p_stDynamic);

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if ( !MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle) && MTH_M_bLessEqual(DNM_M_xObstacleGetRate(p_stTmpObstacle),MTH_C_ONE) && !MEC_fn_bIsEdge(p_stTmpObstacle) )
			{
				if (p_stGroundObstacle)
				{
					MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), DNM_M_p_stObstacleGetContact(p_stGroundObstacle) );
					if (MTH_M_bLess ( MTH3D_M_xDotProductVector(DNM_M_p_stObstacleGetNorm(p_stGroundObstacle),&stVector), MTH_M_xConstFloatToReal(0.005f) ))
						MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
				}
				else
				{
					if (MTH_M_bLessEqual(MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle)), xHandZPosition ))
						MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
				}
			}
			else
				MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
		}
	}
}

/* 0x0052F130 */
void __cdecl MEC_fn_vDeleteNullTranslationObstacle ( long lObstacle, DNM_tdstMecObstacle *a_stObstacle )
{
	long lCounter;
	DNM_tdstMecObstacle *p_stTmpObstacle;

	for (lCounter = 0; lCounter < lObstacle; lCounter++)
	{
		p_stTmpObstacle = a_stObstacle + lCounter;
		if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) && MEC_fn_bIsNullVector(DNM_M_xObstacleGetTranslation(p_stTmpObstacle)) )
			MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
	}
}

/* 0x0052F1D0 */
HIE_tdstSuperObject *__cdecl MEC_fn_hGetFatherActor (HIE_tdstSuperObject *hSupObj)
{
	HIE_tdstSuperObject *hActor = hSupObj;

	while (hActor->ulTypeOfLinkedObject != HIE_C_ulActor)
	{
		hActor = HIE_fn_hGetSuperObjectFather (hActor);
		if (hActor == NULL)
			return hActor;
	}
	return hActor;
}

extern void MAT_fn_vTranslate(POS_tdstCompletePosition *hMatrix, MTH3D_tdstVector *p_stVector);
void __cdecl MEC_fn_vSetInitialFrameTranslation(DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector)
{
    MAT_fn_vTranslate(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, p_stVector);
}

/* 0x0052F210 */
void __cdecl MEC_fn_vComputeStream ( MTH3D_tdstVector *p_stStream, DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, ACP_tdxBool bSlide)
{
	MTH_tdxReal xMultFactor;

	xMultFactor = MTH_M_xMul (xDT,DNM_M_xDynamicsGetStreamFactor(p_stDynamic));
	MTH3D_M_vMulScalarVector ( p_stStream, xMultFactor, DNM_M_pDynamicsGetStreamSpeed ( p_stDynamic ) );
	if (bSlide)
		MTH3D_M_vMulScalarVector ( p_stStream, DNM_M_xDynamicsGetPreviousSlide(p_stDynamic), p_stStream );
}

/* 0x0052F270 */
void __cdecl MEC_fn_vComputeInertiaTranslation ( DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT )
{
	MTH3D_tdstVector stVector;
	ACP_tdxBool bSlide;

	bSlide = (DNM_M_xDynamicsGetStreamPriority(p_stDynamic) != MTH_C_ONE);
	MEC_fn_vComputeStream ( &stVector, p_stDynamic, xDT, bSlide);

	MTH3D_M_vAddVector ( &stVector, &stVector, DNM_M_pDynamicsGetAddTranslation (p_stDynamic) );

	DNM_M_vDynamicsSetInertiaTranslation ( p_stDynamic, &stVector );
}

ACP_tdxBool MEC_fn_bMainActor (HIE_tdxHandleToSuperObject hSupObj)
{

	return (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_RAYMAN_CUSTOM_BIT) == C_ulDNM_RAYMAN_CUSTOM_BIT;
}

/* 0x0052F330 */
ACP_tdxBool __cdecl MEC_fn_bNoMove (DNM_tdstDynamics *p_stDynamic)
{
	if ( !MTH3D_M_bIsNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)) ) return FALSE;
	if ( DNM_M_bDynamicsIsGravity(p_stDynamic) ) return FALSE;
	if ( DNM_M_bDynamicsIsAnimation(p_stDynamic) ) return FALSE;
	if ( DNM_M_bDynamicsIsImposeSpeed(p_stDynamic) ) return FALSE;
	if ( DNM_M_bDynamicsIsImposeRotation(p_stDynamic) ) return FALSE;
	if ( DNM_M_bDynamicsIsProposeSpeed(p_stDynamic) ) return FALSE;

	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		if ( DNM_M_bDynamicsIsInertia(p_stDynamic) ) return FALSE;
		if ( DNM_M_bDynamicsIsImposeRotation(p_stDynamic) ) return FALSE;
		if ( DNM_M_bDynamicsIsStream(p_stDynamic) ) return FALSE;
		if ( DNM_M_bDynamicsIsAddSpeed(p_stDynamic) ) return FALSE;
	}

	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
	{
		if ( MEC_fn_bIsPlatform(p_stDynamic) ) return FALSE;
	}

	return TRUE;
}

void __cdecl MEC_fn_vSlowMode (DNM_tdstDynamics *p_stDynamic, long lMode)
{
	POS_tdxHandleToPosition hPreviousMatrix, hCurrentMatrix;
	MTH3D_tdstVector *p_stPreviousPosition, *p_stCurrentPosition;
	MTH3D_tdstVector *p_stSpeed;
	MTH3D_tdstVector stVector, stNewPosition;
	MTH_tdxReal xInvMode;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	xInvMode = MTH_M_xInv (MTH_M_xDoubleToReal(lMode));

	MTH3D_M_vSubVector ( &stVector, p_stCurrentPosition, p_stPreviousPosition );
	MTH3D_M_vMulScalarVector ( &stVector, xInvMode , &stVector );
	MTH3D_M_vAddVector ( &stNewPosition, p_stPreviousPosition, &stVector );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stNewPosition );

	p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
	MTH3D_M_vMulScalarVector ( p_stSpeed, xInvMode , p_stSpeed );
}

void __cdecl MEC_fn_vNormalMode (DNM_tdstDynamics *p_stDynamic, long lMode)
{
	POS_tdxHandleToPosition hPreviousMatrix, hCurrentMatrix;
	MTH3D_tdstVector *p_stPreviousPosition, *p_stCurrentPosition;
	MTH3D_tdstVector *p_stSpeed;
	MTH3D_tdstVector stVector, stNewPosition;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stVector, p_stCurrentPosition, p_stPreviousPosition );
	MTH3D_M_vMulScalarVector ( &stVector, MTH_M_xDoubleToReal(lMode) , &stVector );
	MTH3D_M_vSubVector ( &stNewPosition, p_stCurrentPosition, &stVector );
	POS_fn_vSetTranslationVector ( hPreviousMatrix, &stNewPosition );

	p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
	MTH3D_M_vMulScalarVector ( p_stSpeed, MTH_M_xDoubleToReal(lMode) , p_stSpeed );
}

void __cdecl MEC_fn_vRepeatMove (DNM_tdstDynamics *p_stDynamic)
{
	POS_tdxHandleToPosition hPreviousMatrix, hCurrentMatrix;
	MTH3D_tdstVector *p_stPreviousPosition, *p_stCurrentPosition;
	MTH3D_tdstVector stVector;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stVector, p_stCurrentPosition, p_stPreviousPosition );
	POS_fn_vSetTranslationVector ( hPreviousMatrix, p_stCurrentPosition );
	MAT_fn_vTranslate ( hCurrentMatrix, &stVector );
}

void __cdecl MEC_fn_vTranslateMatrixOff(DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stMatrixTranslation)
{
    MAT_fn_vTranslate(DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic), p_stMatrixTranslation);
}
