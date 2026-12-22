#ifndef _MEC_MECTOOLS_H_
#define _MEC_MECTOOLS_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "POS.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "SPO.h"
#include "MEC/MECDef.h"
#include "COL/CollGOCo.h"

void __cdecl MEC_fn_vComputeSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT);

void __cdecl MEC_fn_vInitMatrix (DNM_tdstDynamics *p_stDynamic);
void __cdecl MEC_fn_vCorrectMatrix (DNM_tdstDynamics *p_stDynamic, POS_tdxHandleToPosition hMatrix);
void __cdecl MEC_fn_vTranslateMatrixOn (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stMatrixTranslation);
ACP_tdxBool __cdecl MEC_fn_bIsEqualMatrix (POS_tdxHandleToPosition hMatrix1, POS_tdxHandleToPosition hMatrix2);
ACP_tdxBool __cdecl MEC_fn_bIsEqualTransformMatrix (POS_tdxHandleToPosition hMatrix1, POS_tdxHandleToPosition hMatrix2);

void __cdecl MEC_fn_vComputeStream (MTH3D_tdstVector *p_stStream, DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, ACP_tdxBool bSlide);
void __cdecl MEC_fn_vComputeInertiaTranslation (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT);

void __cdecl MEC_fn_vAdjustScaleVector (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector);

MTH_tdxReal __cdecl MEC_fn_vRoundReal (MTH_tdxReal xReal, MTH_tdxReal xEpsilon);
void        __cdecl MEC_fn_vRoundVector (MTH3D_tdstVector *p_stVector, MTH_tdxReal xEpsilon);

static __inline ACP_tdxBool MEC_fn_bIsScale (DNM_tdstDynamics *p_stDynamic)
{
	return (ACP_tdxBool)(!MTH_M_bEqualWithEpsilon (DNM_M_p_stDynamicsGetScaleX(p_stDynamic), MTH_C_ONE, C_xDNM_MTH_EPSILON)
		|| !MTH_M_bEqualWithEpsilon (DNM_M_p_stDynamicsGetScaleY(p_stDynamic), MTH_C_ONE, C_xDNM_MTH_EPSILON)
		|| !MTH_M_bEqualWithEpsilon (DNM_M_p_stDynamicsGetScaleZ(p_stDynamic), MTH_C_ONE, C_xDNM_MTH_EPSILON));
}

#include "MEC/dnmdynam.h"

static __inline
void MEC_fn_vComputeSlopeLimit (struct DNM_stDynamics *p_stDynamic)
{
	register MTH_tdxReal xSlopeLimit = MTH_M_xSqrt (MTH_M_xDiv (MTH_C_ONE,MTH_M_xAdd(MTH_C_ONE,MTH_M_xSqr(DNM_M_xDynamicsGetSlopeLimit(p_stDynamic)))));
	DNM_M_vDynamicsSetCosSlope ( p_stDynamic, xSlopeLimit );
}

static __inline
void MEC_fn_vRegisterCollisionTranslation (struct DNM_stDynamics *p_stDynamic, POS_tdxHandleToPosition hMatrix)
{
	DNM_M_vDynamicsSetCollisionTranslation ( p_stDynamic, POS_fn_p_stGetTranslationVector ( hMatrix ) );
}

static __inline ACP_tdxBool MEC_fn_bTypeOfGameMaterial(GMT_tdxHandleToGameMaterial hGameMat, GMT_tdxMask xTestMask)
{
    register GMT_tdxHandleToCollideMaterial hCollMat;
    return (ACP_tdxBool)( ((hCollMat=hGameMat->hCollideMaterial)!=(GMT_tdxHandleToCollideMaterial)GMT_C_InvalidCollideMaterial) && (hCollMat->xIdentifier&xTestMask)==xTestMask );
}

static __inline ACP_tdxBool MEC_fn_bIsNullVector (MTH3D_tdstVector *p_stVector)
{
    return (ACP_tdxBool)(
           MTH_M_bEqualWithEpsilon(MTH3D_M_xGetXofVector(p_stVector), MTH_C_ZERO, (MTH_tdxReal)1.0e-3)
        && MTH_M_bEqualWithEpsilon(MTH3D_M_xGetYofVector(p_stVector), MTH_C_ZERO, (MTH_tdxReal)1.0e-3)
        && MTH_M_bEqualWithEpsilon(MTH3D_M_xGetZofVector(p_stVector), MTH_C_ZERO, (MTH_tdxReal)1.0e-3));
}

void __cdecl MEC_fn_vTranslateMatrixOff (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stMatrixTranslation);

void __cdecl MEC_fn_vUpdateMatrix(DNM_tdstDynamics *p_stDynamic,
                                  POS_tdxHandleToPosition _hMatrix);
void __cdecl MEC_fn_vAdjustSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT);

static __inline ACP_tdxBool MEC_fn_bTestMaskGameMaterial(GMT_tdxHandleToGameMaterial hGameMat, GMT_tdxMask xTestMask)
{
    GMT_tdxHandleToCollideMaterial hCollMat;
    return (ACP_tdxBool)( ((hCollMat=hGameMat->hCollideMaterial)!=(GMT_tdxHandleToCollideMaterial)GMT_C_InvalidCollideMaterial) && (hCollMat->xIdentifier&xTestMask)!=MTH_C_ZERO );
}

static __inline ACP_tdxBool MEC_fn_bIsWater (DNM_tdstMecObstacle *o)
{
    return (ACP_tdxBool)(
           MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(o), C_xDNM_WATER_TYPE_GAME_MATERIAL)
        && MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(o), C_xDNM_WATER_TYPE_GAME_MATERIAL));
}

static __inline MTH_tdxReal MEC_fn_xGroundLimit (DNM_tdstDynamics *p_stDynamic)
{ return DNM_M_xDynamicsGetCosSlope(p_stDynamic); }
static __inline MTH_tdxReal MEC_fn_xWallLimit (DNM_tdstDynamics *p_stDynamic)
{ return MTH_M_xNeg(DNM_M_xDynamicsGetCosSlope(p_stDynamic)); }

static __inline unsigned char MEC_fn_bIsPlatform(DNM_tdstDynamics *p_stDynamic)
{
    return (unsigned char)(DNM_M_hDynamicsGetPlatformSO(p_stDynamic) != NULL);
}

static __inline MTH_tdxReal MEC_fn_xMaxSlope (DNM_tdstDynamics *p_stDynamic)
{ return DNM_M_xDynamicsGetSlopeLimit(p_stDynamic); }

static __inline MTH_tdxReal MEC_fn_xMinSlope (DNM_tdstDynamics *p_stDynamic)
{ return MTH_M_xNeg(DNM_M_xDynamicsGetSlopeLimit(p_stDynamic)); }

static __inline ACP_tdxBool MEC_fn_bIsBaseMechanic (DNM_tdstDynamics *p_stDynamic)
{
	void *hIdCard = DNM_M_pDynamicsGetCurrentIdCard (p_stDynamic);
	return (ACP_tdxBool)((hIdCard != 0) && (DNM_fn_eIdentityCardGetType(hIdCard) == DNM_eBase));
}

ACP_tdxBool __cdecl MEC_fn_bWallNormal (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stNormal);
ACP_tdxBool __cdecl MEC_fn_bGroundNormal (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stNormal);
ACP_tdxBool __cdecl MEC_fn_bCeilObstacle (DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *p_stObstacle);
void __cdecl MEC_fn_vDeleteNoCollidedGroundFace (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic);
void __cdecl MEC_fn_vComputeCollisionTranslation (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, MTH3D_tdstVector *p_stMove);
void __cdecl MEC_fn_vDeleteHangingObstacle (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic);
void __cdecl MEC_fn_vDeleteClimbBackFace (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector);
void __cdecl MEC_fn_vDeleteNullTranslationObstacle (long lObstacle, DNM_tdstMecObstacle *a_stObstacle);
void __cdecl MEC_fn_vDeleteUnderGroundWall (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *p_stGroundObstacle);
void __cdecl MEC_fn_vDeleteOnGroundBackFace (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector, DNM_tdstMecObstacle *p_stGroundObstacle);

void __cdecl MEC_fn_vDeleteGiBackFace (long lObstacle, DNM_tdstMecObstacle *p_stObstacle,
                                       DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector);
void __cdecl MEC_fn_vDeleteWallEdge (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic);
ACP_tdxBool __cdecl MEC_fn_bDetectStep (DNM_tdstDynamics *p_stDynamic, long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstMecObstacle *p_stGroundObstacle, MTH3D_tdstVector *p_stMoveDirection);

DNM_tdstMecObstacle * __cdecl MEC_fn_pSelectGround (DNM_tdstDynamics *p_stDynamic, long lObstacle, DNM_tdstMecObstacle *p_stObstacle, MTH3D_tdstVector *p_stMove, ACP_tdxBool *bFirstGround);
ACP_tdxBool __cdecl MEC_fn_bIsEqualRotationMatrix (POS_tdxHandleToPosition hMatrix1, POS_tdxHandleToPosition hMatrix2);

static __inline ACP_tdxBool MEC_fn_bIsEdge (DNM_tdstMecObstacle *o)
{ return (ACP_tdxBool)((DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xHighEdgeEntity) || (DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xLowEdgeEntity)); }
static __inline ACP_tdxBool MEC_fn_bIsHighEdge (DNM_tdstMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xHighEdgeEntity); }
static __inline ACP_tdxBool MEC_fn_bIsLowEdge (DNM_tdstMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xLowEdgeEntity); }
static __inline ACP_tdxBool MEC_fn_bIsCollide (DNM_tdstMecObstacle *o)
{ return (ACP_tdxBool)MTH_M_bLess(DNM_M_xObstacleGetRate(o), MTH_C_ZERO); }
static __inline ACP_tdxBool MEC_fn_bIsDoubleEdge (DNM_tdstMecObstacle *o)
{ return (ACP_tdxBool)((DNM_M_eObstacleGetType(o) & DNM_ObsType_DoubleEdge) == DNM_ObsType_DoubleEdge); }
static __inline void MEC_fn_vInvalidateObstacle (DNM_tdstMecObstacle *o)
{ DNM_M_xObstacleSetCollidedEntity(o, COL_C_xNoEntity); }
static __inline ACP_tdxBool MEC_fn_bIsObstacleValid (DNM_tdstMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o) != COL_C_xNoEntity); }
static __inline ACP_tdxBool MEC_fn_bWallObstacle (DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *o)
{ return MEC_fn_bWallNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }
static __inline ACP_tdxBool MEC_fn_bGroundObstacle (DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *o)
{ return MEC_fn_bGroundNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }

static __inline void MEC_fn_vGetCollisionTranslation (DNM_tdstDynamics *p_stDynamic, POS_tdxHandleToPosition hMatrix)
{ POS_fn_vSetTranslationVector (hMatrix, DNM_M_pDynamicsGetCollisionTranslation(p_stDynamic)); }

HIE_tdstSuperObject *__cdecl MEC_fn_hGetFatherActor (HIE_tdstSuperObject *hSupObj);
ACP_tdxBool __cdecl MEC_fn_bMainActor (HIE_tdstSuperObject *hSupObj);
ACP_tdxBool __cdecl MEC_fn_bCanCrashActor (DNM_tdstMecObstacle *p_stCollideObstacle);

MTH_tdxReal MEC_fn_xConvertScale(MTH_tdxReal xValue, ACP_tdxBool _bFrameComp);

void __cdecl MEC_fn_vDeleteBaseBackFace (long lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic);

ACP_tdxBool __cdecl MEC_fn_bDynamicsNeedCollide (DNM_tdstDynamics *p_stDynamic);
MTH_tdxReal __cdecl MEC_fn_xGetSlide (DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *p_stObstacle);
MTH_tdxReal __cdecl MEC_fn_xGetRebound (DNM_tdstDynamics *p_stDynamic, DNM_tdstMecObstacle *p_stObstacle);

ACP_tdxBool __cdecl MEC_fn_bNoMove (DNM_tdstDynamics *p_stDynamic);

void __cdecl MEC_fn_vRepeatMove (DNM_tdstDynamics *p_stDynamic);

void __cdecl MEC_fn_vSetInitialFrameTranslation (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stVector);

void __cdecl MEC_fn_vSlowMode (DNM_tdstDynamics *p_stDynamic, long lMode);
void __cdecl MEC_fn_vNormalMode (DNM_tdstDynamics *p_stDynamic, long lMode);

static __inline void MEC_fn_vInvertMatrix (DNM_tdstDynamics *p_stDynamic,
                                           POS_tdxHandleToPosition hInvMatrix,
                                           POS_tdxHandleToPosition hMatrix)
{
    if (DNM_M_bDynamicsIsComputeInvertMatrix(p_stDynamic))
    {
        POS_fn_vInvertMatrix ( hInvMatrix, hMatrix );
        DNM_M_vDynamicsSetComputeInvertMatrix ( p_stDynamic, FALSE );
    }
}

#endif
