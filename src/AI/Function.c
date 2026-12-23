#include "AI/ConvCst.h"
#include "AI/ConvAct.h"
#include "AI/ConvFild.h"

#include <stddef.h>
#include <string.h>
#include "GAM/GameEng.h"
#include <malloc.h>
#include <math.h>
#include <stdlib.h>

#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM.h"
#include "GAM/ZdxStuff.h"
#include "MEC.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/MSSound.h"
#include "MTH/MTH3D.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "AI.h"
#include "AI/Specif/PC_Function.h"
#include "AI/Function.h"
#include "AI/ProtFunc.h"
#include "IPT/IPT_Main.h"
#include "SCT/SectExt.h"
#include "IPT/IPT_Hdl.h"
#include "AI/EnumType.h"
#include "FON/fontext.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Init_Gli.h"
#include "AI/DataRay2.h"
#include "MTH/MTH_flt.h"
#include "MEC/DNMSurSt.h"
#include "GAM/Actions/StdGame.h"

extern unsigned long g_xMask;

MTH3D_tdstVector     g_stCollideParameterPoint;
MTH3D_tdstVector     g_stCollideParameterVector;
MTH3D_tdstVector     g_stCollideResultPoint;
MTH3D_tdstVector     g_stCollideResultVector;
HIE_tdxHandleToSuperObject g_hSuperObjectHit;
unsigned long g_ulMode=0xFFFFFFFF;

unsigned long g_ulOverRideRayTraceSpoMask = HIE_C_Flag_ulNotHitByRayTrace;

char                 AI_PC_szSlotScoreBuf[16];
char                 AI_PC_szSlotDateBuf[16];
char                 AI_PC_szSlotNameBuf[8];

#include "GAM/TextFrmt.h"

#include <math.h>
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "POS.h"
#include "GLI/Camera.h"
#include "GAM/Actions/MSWay.h"
#include "GEO.h"
#include "GAM/PlayAnim.h"

#include "SPO/HieDef.h"

extern void MAT_fn_vRotateVector(MTH3D_tdstVector* _p_stDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stSource);
extern void MAT_fn_vInvertRotation(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hSource);
extern void MAT_fn_vApplyOnVector(MTH3D_tdstVector* _p_stDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stSource);

extern unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void);
extern unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void);
extern unsigned char GAM_MultiVP_fn_vGetViewPortFromPlayer(HIE_tdstSuperObject* hCameraTargetSO);
extern unsigned char IPO_fn_ucGetRLITableIndex(char* _szRLITableName);
extern void IPT_fn_vGetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector);
extern short IPT_fn_vGetHAxisForPadNumber(unsigned char ucPadNumber);
extern short IPT_fn_wGetVAxisForPadNumber(unsigned char ucPadNumber);
extern float IPT_fn_xGetAnalogForceForPadNumber(unsigned char ucPadNumber);
extern float IPT_fn_xGetTrueAnalogForceForPadNumber(unsigned char ucPadNumber);
extern float IPT_fn_xGetRotationAngleForPadNumber(unsigned char ucPadNumber);
extern int IPT_fn_xGetSectorForPadNumber(unsigned char ucPadNumber);

HIE_tdstSuperObject *fn_hGetNearestActorInSectorWithAnyCustombit(
    HIE_tdstSuperObject *_hMe,
    HIE_tdstSuperObject *_hSector,
    unsigned long _ulFilterCustomBits);

static __inline unsigned long HIE_fn_ulGetSuperObjectType(struct HIE_tdstSuperObject_ *_hSprObj);

#define AI_FR2_xNormOne     (1.0f)
#define AI_FR2_xNormEpsilon (1.0e-9f)

#include "AI/GSParam.h"
#include "TMR/Specif/counter.h"
#include "AI/StrIntel.h"

struct WP_tdstGraph_;
struct WP_tdstWayPoint_;

#include "HIE/HieSpObj.h"

#include "AI/WPgraphe.h"

#include <string.h>
#include <math.h>
#include "acp_opfi.h"
#include "MMG/Specif/PC_Stub.h"
#include "AI/StrIntel.h"
#include "AI/AITools.h"

unsigned long g_ulCollideTimeCounter=0;

#include "RND/RND_Main.h"

#include "AI/AI_Proto.h"
#include "SPO/HieExt.h"

void __cdecl fn_vReinitActors(HIE_tdxHandleToSuperObject hSuperObj);

#include "SCT/Sector.h"

#include "COL/Inters.h"

#include "GAM/ia_dnm.h"

#define C_ucPlanxOy 0
#define C_ucPlanyOz 1
#define C_ucPlanzOx 2

#include "GEO/GeoObj.h"
#include "GEO/Element.h"

#include "GAM/ZdxStuff.h"

#define AI_VPAX_xEpsilon  (1.0e-4f)

#include "AI/GSParam.h"
#include "AI/StrIntel.h"

#include "GAM/Actions/3dData.h"

#include "GAM/STRUCTUR/Engmode.h"

#include "SND/SND.h"
#include "GAM/Micros.h"
#include "GAM/Basic.h"

#include "AI/AITools.h"

#define AI_C_WOT_ulNoObstacle  0x00000000UL
#define AI_C_WOT_ulGround      0x00000001UL
#define AI_C_WOT_ulWall        0x00000004UL
#define AI_C_WOT_ulCeiling     0x00000010UL
#define AI_C_WOT_ulWater       0x00000040UL
#define AI_C_WOT_ulMobile      0x00010000UL

#define AI_M_AddObstacleNorm(_acc, _p_stObstacle)                                        \
    do {                                                                                 \
        const MTH3D_tdstVector *_p_stN = DNM_M_p_stObstacleGetNorm(_p_stObstacle);       \
        (_acc).xX += _p_stN->xX;                                                         \
        (_acc).xY += _p_stN->xY;                                                         \
        (_acc).xZ += _p_stN->xZ;                                                         \
    } while (0)

extern unsigned short __cdecl fn_xMaskOfObstacle(void *_p_stObstacle);

#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"

#define AI_C_xDegToRad_f1   0.017453292f

#define AI_DNM_OBS_xRate            0x00
#define AI_DNM_OBS_stContact        0x10
#define AI_DNM_OBS_hCollidedMat     0x20

#include "AI/DsgMem.h"
#define AI_GBA_C_VALID_GET  1

#include "IPT/IPT.h"

#include "GAM/Specif/PC_SaveSlot.h"

#define _WP_D_WAYPOINT_FRIEND_
#include "AI/WPWayPt.h"

#include "GAM/Actions/SectInfo.h"

#include "GAM/ia_dnm.h"

#include "GEO/Element.h"
#include "COL/CollObj.h"
#include "GEO/GeoObj.h"

#include "GAM/ZdxStuff.h"

#include "HIE/HieSpObj.h"

#include "POS/PosProto.h"
#include "PO/POProto.h"
#include "PCS/PCS_Prt.h"

#define AI_FR2_xDegToRad     (0.017453292f)
#define AI_FR2_xHalf         (0.5f)
#define AI_FR2_xPiBy2        (1.5707964f)
#define AI_FR2_dColinearEps  (0.002)
#define AI_FR2_xInfinitPlus  (3.4028220e38f)
#define AI_FR2_xInfinitMinus (-1.70141102e38f)
#define AI_FR2_xBigNeg       (-3.40282205e38f)

#include "SCT/SectExt.h"

#define AI_FR2_vCross(r, a, b) do {                  \
    float _cx = (a)[1] * (b)[2] - (a)[2] * (b)[1];   \
    float _cy = (a)[2] * (b)[0] - (a)[0] * (b)[2];   \
    float _cz = (a)[0] * (b)[1] - (a)[1] * (b)[0];   \
    (r)[0] = _cx; (r)[1] = _cy; (r)[2] = _cz;        \
} while (0)

extern char		TEXT_gc_ViewportFixed;

#include "GLD/GLD_Pub.h"

#define AI_TA_xInv640  (0.0015625f)
#define AI_TA_xInv480  (0.0020833334f)
#define AI_TA_xInv1000 (0.001f)
#define AI_TA_xHalf    (0.5f)

#include "GAM/TextFrmt.h"
#include "GAM/Always.h"
#include "GAM/Macros.h"
#include "MEC/MecBase.h"

void fn_vInternGetZDxCenter( HIE_tdstSuperObject *_hCharacter, GMT_tdxMask _xMask, unsigned char _ucZoneType, ACP_tdxBool _bInGlobalCoordinates, MTH3D_tdstVector *_p_stReturnVector );

ACP_tdxBool __cdecl fn_vGetZoneCenter(COL_tdstCollideObject *_hGeoObj, MTH3D_tdstVector *_hZoneCenter);

#define _WP_D_WAYPOINT_FRIEND_
#include "AI/WPWayPt.h"

#define AI_FUNC_ulInfinitPlus   (0x7F7FFFF8u)

#include "GAM/HitPts.h"

#include "HIE/HieSpObj.h"
#include "AI/List.h"

long __cdecl fn_lAddColor(long color1, long color2);

tdstNodeInterpret *__cdecl fn_p_stEvalRedOrGreenOrBlueOrAlpha( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *lValue);

tdstNodeInterpret *__cdecl fn_p_stEvalRGB( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalAlpha( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

#include "GMT/GmtFunct.h"
#include "GLI/Material.h"
#include "MTH/MTH2D.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"

#include "GAM/Always.h"

#include "HIE/HieSpObj.h"
#include "GAM/Macros.h"

#include "GAM/GamSave.h"

#include "GAM/Specif/PC_SaveSlot.h"

#include "GAM/GamOpt.h"

#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"

#define AI_GMT_C_ulInvalidHandle        ((unsigned long)0xCDCDCDCD)
#define AI_GMT_C_InvalidCollideMaterial ((unsigned long)0xFFFFFFFF)
#include "AI/GSParam.h"

#include "GAM/STRUCTUR/Engmode.h"

#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "AI/EnumType.h"

typedef unsigned long (__cdecl *AI_tdpfnPcExecVar)(unsigned char *p_ucData, unsigned long *p_ulTable);

unsigned long AI_PC_g_pvExecVarResume;
unsigned long AI_PC_g_pvExecVarExit;

tdstNodeInterpret *__cdecl fn_p_stEvalRGBA( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalRed( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalGreen( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalBlue( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

extern unsigned long g_ulSpoMask;

/* 0x004DB970 */
tdstNodeInterpret *__cdecl fn_p_stCode4VitessePadAnalogique(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    switch (eFuncId)
    {
    case eFunc_VitessePadAnalogique:
        {
            long                  lSpeedFromIA;
            MTH_tdxReal           xXvalue, xYvalue, xSpeedX, xSpeedY;
            MTH3D_tdstVector      stSpeedVector;

            M_EvalNextParameter(p_stValue);
            xYvalue = MTH_M_xNeg( M_ReturnParam_xValue(p_stValue) );

            M_EvalNextParameter(p_stValue);
            xXvalue = MTH_M_xNeg( M_ReturnParam_xValue(p_stValue) );

            M_EvalNextParameter(p_stValue);
            lSpeedFromIA = M_ReturnParam_lValue(p_stValue);

            xSpeedX = MTH_M_xMul( lSpeedFromIA, MTH_M_xDiv( xXvalue, 100 ) );

            xSpeedY = MTH_M_xMul( lSpeedFromIA, MTH_M_xDiv( xYvalue, 100 ) );

            MTH3D_M_vNullVector( &stSpeedVector );
            MTH3D_M_vSetXofVector( &stSpeedVector, xSpeedX );
            MTH3D_M_vSetZofVector( &stSpeedVector, xSpeedY );
            MTH3D_M_vNormalizeVector( &stSpeedVector, &stSpeedVector );
            MTH3D_M_vMulScalarVector( &stSpeedVector, lSpeedFromIA, &stSpeedVector );

            M_Full_GetSetParam_p_stVertex( p_stValue, &stSpeedVector );
        }
        return p_stTree;

    default:
        break;
    }
    return(p_stTree);
}

/* 0x004DBE70 */
tdstNodeInterpret *__cdecl fn_p_stCode4LitAxeZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hPerso;
    COL_tdstCollideObject *hGeoObj;
    long                  lZoneNumber,
                          lLocalGlobal;
    MTH_tdxReal           fMinX,
                          fMinY,
                          fMinZ,
                          fMaxX,
                          fMaxY,
                          fMaxZ;
    MTH3D_tdstVector      stVectorMin,
                          stVectorMax,
                          stAxisVector;
    ACP_tdxIndex          xMaxPoint,
                          xMinPoint;

    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    M_EvalNextParameter( &stParam );
    lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );

    M_EvalNextParameter(p_stValue);
    lLocalGlobal = M_GetSetParam_lValue(p_stValue);

    switch( eFuncId )
    {
    case eFunc_LitAxeZDM:

          hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdm, (unsigned short)(lZoneNumber-1), hPerso );
          break;

    case eFunc_LitAxeZDE:

          hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZde, (unsigned short)(lZoneNumber-1), hPerso );
          break;

    case eFunc_LitAxeZDD:

          hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdd, (unsigned short)(lZoneNumber-1), hPerso );
          break;

    default:
        {

          M_AIFatalError(E_uwAIFatalNotValidFunction);
          return(p_stTree);
          break;
        }
    }

    MTH3D_M_vNullVector( &stAxisVector );

    if( hGeoObj )
    {
        switch( *hGeoObj->d_xListOfElementsTypes )
        {
          case GEO_C_xElementAlignedBoxes:
              {

                COL_vGetMinMaxPointOfIndexedAlignedBox( hGeoObj, 0, 0, &xMinPoint, &xMaxPoint );

                COL_vGetPointOfObject( hGeoObj, &stVectorMin, xMinPoint );
                COL_vGetPointOfObject( hGeoObj, &stVectorMax, xMaxPoint );

                MTH3D_M_vGetVectorElements(&fMinX,&fMinY,&fMinZ,&stVectorMin);
                MTH3D_M_vGetVectorElements(&fMaxX,&fMaxY,&fMaxZ,&stVectorMax);

                fMaxX -= fMinX;
                fMaxY -= fMinY;
                fMaxZ -= fMinZ;

                if ( fMaxX>fMaxY && fMaxX>fMaxZ )
                {
                    MTH3D_M_vSetXofVector( &stAxisVector, MTH_C_ONE );
                }

                if ( fMaxY>fMaxX && fMaxY>fMaxZ )
                {
                    MTH3D_M_vSetYofVector( &stAxisVector, MTH_C_ONE );
                }

                if ( fMaxZ>fMaxX && fMaxZ>fMaxY )
                {
                    MTH3D_M_vSetZofVector( &stAxisVector, MTH_C_ONE );
                }
              }
              break;

          default:
              {

                MTH3D_M_vNullVector( &stVectorMin );
              }
              break;
        }
    }
    else
    {

      MTH3D_M_vNullVector( &stVectorMin );
    }

    if ( lLocalGlobal == TRUE )
    {
      GEO_tdxHandleToMatrix hMatrix;

      hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso);

      POS_fn_vRotateVector(&stAxisVector,hMatrix, &stAxisVector);
    }

    M_Full_GetSetParam_p_stVertex( p_stValue, &stAxisVector );

    return(p_stTree);
}

/* 0x004DC060 */
tdstNodeInterpret *__cdecl fn_p_stCode4VecteurPointAxe(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    tdstGetSetParam    stParam1, stParam2, stParam3;
    MTH3D_tdstVector      stvVector, stdVector, stOMVector, *p_stMVector, *p_stOVector, *p_stuVector;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);

    M_EvalNextParameter( &stParam1 );
    p_stMVector = &M_GetSetParam_stVectorValue( &stParam1 );

    M_EvalNextParameter( &stParam2 );
    p_stOVector = &M_GetSetParam_stVectorValue( &stParam2 );

    M_EvalNextParameter( &stParam3 );
    p_stuVector = &M_GetSetParam_stVectorValue( &stParam3 );

    switch( eFuncId )
    {
    case eFunc_VecteurPointSegment:
        {
            MTH_tdxReal xNormOP, xNormV;
            MTH3D_tdstVector stPVector = *p_stuVector;

            MTH3D_M_vSubVector( &stOMVector, p_stMVector, p_stOVector );

            MTH3D_M_vSubVector(p_stuVector, p_stuVector, p_stOVector);
            if
            (

                MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(p_stuVector), AI_VPAX_xEpsilon)
            )
            {

                MTH3D_M_vNegVector(&stdVector, &stOMVector);
            }
            else
            {

                xNormOP = MTH3D_M_xNormVector(p_stuVector);
                MTH3D_M_vNormalizeVector(p_stuVector, p_stuVector);

                xNormV = MTH3D_M_xDotProductVector(&stOMVector, p_stuVector);

                if ( MTH_M_bLessZero(xNormV) )
                {

                    MTH3D_M_vNegVector(&stdVector, &stOMVector);
                }
                else
                {

                    MTH3D_M_vMulScalarVector(&stvVector, xNormV, p_stuVector);

                    if ( MTH_M_bGreater(xNormV, xNormOP))
                    {

                        MTH3D_M_vSubVector( &stdVector, &stPVector, p_stMVector);
                    }
                    else
                    {

                        MTH3D_M_vSubVector( &stdVector, &stvVector, &stOMVector);
                    }
                }
            }
        }
        break;

    case eFunc_VecteurPointAxe:
        {

            MTH3D_M_vSubVector( &stOMVector, p_stMVector, p_stOVector );

            if
            (

                MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(p_stuVector), AI_VPAX_xEpsilon)
            )
            {

                MTH3D_M_vNullVector(&stdVector);
            }
            else
            {
                MTH_tdxReal xTmp;
                MTH3D_M_vNormalizeVector(p_stuVector, p_stuVector);
                xTmp = MTH3D_M_xDotProductVector(&stOMVector, p_stuVector);
                MTH3D_M_vMulScalarVector(&stvVector, xTmp, p_stuVector);

                MTH3D_M_vSubVector( &stdVector, &stvVector, &stOMVector);
            }
        }
        break;

    default:
        {

            M_AIFatalError(E_uwAIFatalNotValidFunction);
            return(p_stTree);
            break;
        }
    }

    M_Full_GetSetParam_p_stVertex( p_stValue, &stdVector );

    return(p_stTree);
}

/* 0x004DC630 */
tdstNodeInterpret *__cdecl fn_p_stCode4VitesseHorizontaleDuPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hNewSuperObjPerso;
    DNM_tdstReport      *p_stDynamReport;
    MTH_tdxReal          xValue = 0;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    if ((p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso)) == NULL)
        return p_stTree;

    switch (eFuncId)
    {
    case eFunc_VitesseHorizontaleDuPerso:
        M_Full_GetSetParam_Float(p_stValue, xValue);
        return p_stTree;

    case eFunc_VitesseVerticaleDuPerso:
        M_Full_GetSetParam_Float(p_stValue, xValue);
        return p_stTree;

    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return p_stTree;
    }
}

extern int		TEXT_gai_IntParameters[10];

extern float	TEXT_gaf_FloatParameters[10];

/* 0x004DD230 */
tdstNodeInterpret *__cdecl fn_p_stCode4PointsDeMagie(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
  long lValue=0,
	   lNumberOfMagicPoints;
  tdstGetSetParam stParam		;
  enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);

    switch (eFuncId)
    {
    case eFunc_LitPointsDeMagie:
        lValue = stExtendDatas4Ray.iMagicPoints4Ray;
        break;

    case eFunc_LitPointsDeMagieMax:
        lValue = stExtendDatas4Ray.iMagicPointsMax4Ray;
        break;

    case eFunc_AjouteEtLitPointsDeMagie:
        {

            M_EvalNextParameter( &stParam );

            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );

            stExtendDatas4Ray.iMagicPoints4Ray += lNumberOfMagicPoints;

            if (stExtendDatas4Ray.iMagicPoints4Ray > stExtendDatas4Ray.iMagicPointsMax4Ray)
                stExtendDatas4Ray.iMagicPoints4Ray = stExtendDatas4Ray.iMagicPointsMax4Ray;

            lValue = stExtendDatas4Ray.iMagicPoints4Ray;
        }
        break;

    case eFunc_AjouteEtLitPointsDeMagieMax:
        {
            M_EvalNextParameter( &stParam );
            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );
            stExtendDatas4Ray.iMagicPointsMax4Ray += lNumberOfMagicPoints;

            lValue = stExtendDatas4Ray.iMagicPointsMax4Ray;
        }
        break;

    case eFunc_EnleveEtLitPointsDeMagie:
        {
            M_EvalNextParameter( &stParam );
            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );

            stExtendDatas4Ray.iMagicPoints4Ray -= lNumberOfMagicPoints;

            if (stExtendDatas4Ray.iMagicPoints4Ray < 0)
                stExtendDatas4Ray.iMagicPoints4Ray = 0;
            lValue = stExtendDatas4Ray.iMagicPoints4Ray;
        }
        break;

    case eFunc_EnleveEtLitPointsDeMagieMax:
        {
            M_EvalNextParameter( &stParam );
            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );
            stExtendDatas4Ray.iMagicPointsMax4Ray -= lNumberOfMagicPoints;

            if (stExtendDatas4Ray.iMagicPointsMax4Ray < 0)
                stExtendDatas4Ray.iMagicPointsMax4Ray = 0;
            lValue = stExtendDatas4Ray.iMagicPointsMax4Ray;
        }
        break;

		default:
			  return(p_stTree);
		  break;
  }

  M_Full_GetSetParam_Integer(p_stValue, lValue );
  return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stCode4PersoLePlusProche(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hCurrentSectorPerso, *hGraphicSectorSO, *hCloserSO = NULL;
    SECT_tdxHandleOfElementLstGraphicInteraction hGraphicElement;
    MTH3D_tdstVector      stMyVector;
    POS_tdstCompletePosition stGlobToPerso;
    float                 xBestDist   = AI_FR2_xInfinitPlus;
    unsigned long         ulCustomBitValue;
    float                 xXWeight = 0.0f, x2DWeight = 0.0f, x3DWeight = 0.0f;
    float                 xPrevWeight = AI_FR2_xInfinitMinus;
    MTH3D_tdstVector     *p_stActorSighting, stDirection;
    MTH3D_tdstVector     *p_stTmpVector1, *p_stTmpVector2;
    unsigned long         xMask = 0;
    float                 xCosXoY = 0.8944f, xSinYoZ = 0.4473f;
    tdeFuncId             eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    int                   i;
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    ulCustomBitValue = M_ReturnParam_lValue(&stParam);

    switch (eFuncId)
    {
    case eFunc_CibleLaPlusProcheAvecAngles:
    case eFunc_CibleLaPlusProche:

        M_EvalNextParameter(&stParam);
        xXWeight = M_ReturnParam_xValue(&stParam);

        M_EvalNextParameter(&stParam);
        x2DWeight = M_ReturnParam_xValue(&stParam);

        M_EvalNextParameter(&stParam);
        x3DWeight = M_ReturnParam_xValue(&stParam);

        M_EvalNextParameter(&stParam);
        stDirection = M_GetSetParam_stVectorValue(&stParam);
        xMask = (unsigned long) 0x0001;

        if (eFunc_CibleLaPlusProcheAvecAngles == eFuncId)
        {
            M_EvalNextParameter(&stParam);
            xCosXoY = M_ReturnParam_xValue(&stParam);
            xCosXoY = MTH_M_xCos(MTH_M_xDegToRad(xCosXoY));

            M_EvalNextParameter(&stParam);
            xSinYoZ = M_ReturnParam_xValue(&stParam);
            xSinYoZ = MTH_M_xSin(MTH_M_xDegToRad(xSinYoZ));
        }

    case eFunc_PersoLePlusProche:
    case eFunc_NearerActorInFieldOfVision:
        {

            hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso,SectInfo));

            if (eFuncId == eFunc_PersoLePlusProche)
            {

                POS_fn_vGetTranslationVector( HIE_fn_hGetSuperObjectGlobalMatrix( hNewSuperObjPerso), &stMyVector );
            }

            else if (eFuncId == eFunc_NearerActorInFieldOfVision)
            {
                POS_tdxHandleToPosition hActorMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
                POS_fn_vGetTranslationVector( hActorMatrix, &stMyVector );
                POS_fn_vGetRotationVector ( hActorMatrix, &p_stTmpVector1, &p_stActorSighting, &p_stTmpVector2 );
            }

            else
            {
                MTH3D_tdstVector vI,vJ,vK;
                POS_tdstCompletePosition stGlobPerso;

                POS_fn_vCopyMatrix(&stGlobPerso, HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso));

                if (!MTH3D_M_bIsNullVector(&stDirection)) {
                    POS_fn_vGetRotationMatrix(&stGlobPerso,&vI,&vJ,&vK);

                    MTH3D_M_vNegVector(&stDirection, &stDirection);
                    MTH3D_M_vNormalizeVector(&vJ, &stDirection);

                    if (MTH_M_bEqualWithEpsilon(MTH3D_M_xDotProductVector(&vJ, &vK), MTH_C_ONE, AI_FR2_dColinearEps)) {

                        MTH3D_M_vCrossProductVectorWithoutBuffer(&vK, &vI, &vJ);

                        MTH3D_M_vCrossProductVectorWithoutBuffer(&vI, &vJ, &vK);
                    }

                    else {

                        MTH3D_M_vCrossProductVectorWithoutBuffer(&vI, &vJ, &vK);

                        MTH3D_M_vCrossProductVectorWithoutBuffer(&vK, &vI, &vJ);
                    }

                    POS_fn_vSetRotationMatrix(&stGlobPerso,&vI,&vJ,&vK);
                }

                POS_fn_vInvertIsoMatrix(&stGlobToPerso,&stGlobPerso);
            }

            hCloserSO = fn_hGetClosestPersoInSector(
                hCloserSO, &xBestDist, &xPrevWeight, hNewSuperObjPerso, &stMyVector,
                p_stActorSighting, &stGlobToPerso, hCurrentSectorPerso, ulCustomBitValue,
                xXWeight, x2DWeight, x3DWeight, xMask, xCosXoY, xSinYoZ, eFuncId);

            SECT_M_ForEachGraphicNodeInGraphicInteractionList(hCurrentSectorPerso, hGraphicElement, i)
            {
                hGraphicSectorSO = SECT_GetSectorInGraphicList( hGraphicElement );

                hCloserSO = fn_hGetClosestPersoInSector(
                    hCloserSO, &xBestDist, &xPrevWeight, hNewSuperObjPerso, &stMyVector,
                    p_stActorSighting, &stGlobToPerso, hGraphicSectorSO, ulCustomBitValue,
                    xXWeight, x2DWeight, x3DWeight, xMask, xCosXoY, xSinYoZ, eFuncId);
            }
        }

        M_Full_GetSetParam_Perso(p_stValue, hCloserSO);
        return(p_stTree);

    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stWayFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
  enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
  MS_tdxHandleToMSWay h_MSWay;
  long lValue, lIndex;
  long lWeight;
  unsigned long ulNewCaps;

  HIE_tdxHandleToSuperObject hNewSuperObjPerso;
  fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

  h_MSWay = M_GetMSHandle(hNewSuperObjPerso, MSWay);

  if ( h_MSWay == NULL) {
    switch(eFuncId)
    {
      case eFunc_ReseauLitWPAIndex :
        M_Full_GetSetParam_WayPoint(p_stValue, NULL );
        break;
      case eFunc_ReseauLitCapaciteLiaisonAIndex :
        M_Full_GetSetParam_Caps(p_stValue, (unsigned long)0);
			default : break;
    }
    M_Full_GetSetParam_Integer(p_stValue, -1 );
    return(p_stTree);
  }

  switch(eFuncId)
  {
  case eFunc_ReseauLitIndexCourant:
    {

      lValue = MSWay_fn_lGetCurrentIndexInPath (h_MSWay) ;

      M_Full_GetSetParam_Integer(p_stValue, lValue );
      return(p_stTree);
	  break;

    }

  case eFunc_ReseauForceIndexCourant:
    {
      M_EvalNextParameter( p_stValue );
      lValue = MSWay_fn_lSetCurrentIndexInPath(h_MSWay, M_GetSetParam_lValue(p_stValue) );

      M_Full_GetSetParam_Integer(p_stValue, lValue );
      return(p_stTree);
	  break;
    }

  case eFunc_ReseauLitPremierIndex:
    {
      lValue = MSWay_fn_lGetFirstIndexInPath ( h_MSWay ) ;

      M_Full_GetSetParam_Integer(p_stValue, lValue );
      return(p_stTree);
	  break;
    }

  case eFunc_ReseauLitDernierIndex:
    {
      lValue = MSWay_fn_lGetLastIndexInPath ( h_MSWay ) ;

      M_Full_GetSetParam_Integer(p_stValue, lValue );
      return(p_stTree);
	  break;
    }
		case eFunc_ReseauIncrementIndex :
      {

        M_EvalNextParameter( p_stValue );
        lValue=MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, M_GetSetParam_lValue(p_stValue) );

        M_Full_GetSetParam_Integer(p_stValue, lValue );
        return(p_stTree);
		break;
      }
    case eFunc_ReseauDecrementIndex :
      {

        M_EvalNextParameter( p_stValue );
        lValue=MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, -(M_GetSetParam_lValue(p_stValue)) );

        M_Full_GetSetParam_Integer(p_stValue, lValue );
        return(p_stTree);
		break;
      }
    case eFunc_ReseauLitWPAIndex :
      {
        WP_tdhWayPoint hWayPoint ;

        M_EvalNextParameter( p_stValue );
        hWayPoint=MSWay_fn_hGetWayPointOfPath(h_MSWay, M_GetSetParam_lValue(p_stValue) );

        M_Full_GetSetParam_WayPoint(p_stValue, hWayPoint );
        return(p_stTree);
		break;
      }
    case eFunc_ReseauLitCapaciteLiaisonAIndex :
      {

        M_EvalNextParameter( p_stValue );
        lIndex = M_GetSetParam_lValue(p_stValue) ;

        ulNewCaps = MSWay_fn_ulGetCapsForNextWayPointOfPath (h_MSWay, lIndex) ;

        M_Full_GetSetParam_Caps(p_stValue, ulNewCaps);
        return(p_stTree);
		break;
      }

    case eFunc_ReseauChangeCapaciteLiaisonAIndex :
      {

        M_EvalNextParameter( p_stValue );
        lIndex = M_GetSetParam_lValue(p_stValue) ;
        M_EvalNextParameter( p_stValue );
        ulNewCaps = M_GetSetParam_CapsValue( p_stValue);
        M_EvalNextParameter( p_stValue );
        lValue = M_GetSetParam_lValue(p_stValue) ;

        lValue = MSWay_fn_lChangeCapsForNextWayPointOfPath (h_MSWay, lIndex, ulNewCaps, lValue) ;

        M_Full_GetSetParam_Integer(p_stValue, lValue);
        return(p_stTree);
		break;
      }
    case eFunc_ReseauLitPoidsLiaisonAIndex :
      {

        M_EvalNextParameter( p_stValue );
        lIndex = M_GetSetParam_lValue(p_stValue) ;

        lWeight = MSWay_fn_lGetWeightForNextWayPointOfPath (h_MSWay, lIndex) ;

        M_Full_GetSetParam_Integer(p_stValue, lWeight);
        return(p_stTree);
		break;
      }
    case eFunc_ReseauChangePoidsLiaisonAIndex :
      {

        M_EvalNextParameter( p_stValue );
        lIndex = M_GetSetParam_lValue(p_stValue) ;
        M_EvalNextParameter( p_stValue );
        lWeight = M_GetSetParam_lValue(p_stValue) ;

        lValue = MSWay_fn_lChangeWeightForNextWayPointOfPath (h_MSWay, lIndex, lWeight) ;

        M_Full_GetSetParam_Integer(p_stValue, lValue);
        return(p_stTree);
		break;
      }

    case eFunc_NetworkGetIndexOfWPInMSWay:
      {

        WP_tdhWayPoint hWayPoint;
        M_EvalNextParameter( p_stValue );
        hWayPoint = M_GetSetParam_WayPointValue(p_stValue);

        lValue = MSWay_fn_lLookForWPInMSWay(h_MSWay, hWayPoint);

        M_Full_GetSetParam_Integer(p_stValue, lValue );
        return(p_stTree);
		break;
      }

    case eFunc_NetworkForceWPToCurrent:
      {
        long lIndex;

        WP_tdhWayPoint hWayPoint;
        M_EvalNextParameter( p_stValue );
        hWayPoint = M_GetSetParam_WayPointValue(p_stValue) ;

        lIndex = MSWay_fn_lLookForWPInMSWay(h_MSWay, hWayPoint);
        if (lIndex != -1)
          lValue = MSWay_fn_lSetCurrentIndexInPath(h_MSWay, lIndex );
        else
          lValue = -1;

        M_Full_GetSetParam_Integer(p_stValue, lValue );
        return(p_stTree);
		break;
      }

	default:
		break;
  }

  M_AIFatalError(E_uwAIFatalNotValidFunction);
    return p_stTree;
}

/* 0x004DFAA0 */
tdstNodeInterpret *__cdecl fn_p_stMiscFuncOnTypeOfWP(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	long                       lTypeOfWP, lIndex;
	WP_tdHandleOfGraph         hGraph;
	WP_tdhWayPoint		         hWayPoint;
	WP_tdhGraphNode            hCurrentNode, hTheNode;

	M_EvalNextParameter(p_stValue);
  hGraph = (WP_tdHandleOfGraph)M_GetSetParam_GraphValue(p_stValue) ;

	M_EvalNextParameter( p_stValue );
	hWayPoint = (WP_tdhWayPoint)M_GetSetParam_WayPointValue(p_stValue) ;

	lIndex = -1;
	hTheNode = (WP_tdhGraphNode)NULL;

	LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
		if ( hCurrentNode->m_hWayPoint == hWayPoint ) {
      hTheNode = hCurrentNode;
			break ;
		}
	}

  lTypeOfWP = 0L;

	if ( hTheNode )
		lTypeOfWP = hTheNode->m_lTypeOfWP;

  M_Full_GetSetParam_Caps(p_stValue, lTypeOfWP);

	return(p_stTree);
}

/* 0x004DFC90 */
tdstNodeInterpret *__cdecl fn_p_stPersoCapabilityFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
  unsigned long ubf32Capabilities = 0;

  struct tdstEngineObject_ * hEngineObj;

  HIE_tdxHandleToSuperObject hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

  hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

  ubf32Capabilities = fn_ulGetCapabilities(hEngineObj);

  M_Full_GetSetParam_Caps(p_stValue, ubf32Capabilities);

	return(p_stTree);
}

/* 0x004DFCE0 */
tdstNodeInterpret *__cdecl fn_p_stCapabilityFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    unsigned char ucBitNumber;
    unsigned long ubf32Capabilities;

    ubf32Capabilities = 0;

    M_EvalNextParameter( p_stValue );
    ucBitNumber = (unsigned char) M_GetSetParam_lValue(p_stValue);
    if (ucBitNumber >= 32)
    {
        ubf32Capabilities = 0;
    }

    ubf32Capabilities = 1<<ucBitNumber;

    M_Full_GetSetParam_Caps(p_stValue, ubf32Capabilities);

    return(p_stTree);
}

/* 0x004DFE40 */
tdstNodeInterpret *__cdecl fn_p_stGetNbFrame(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);

	HIE_tdxHandleToSuperObject hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

	if (eFuncId==eFunc_GetNbFrame) {

		M_Full_GetSetParam_Integer(p_stValue,PLA_fn_uwGetNbFrameInCurrAnim(hNewSuperObjPerso));
		return (p_stTree);
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return(p_stTree);
}

/* 0x004DFEB0 */
tdstNodeInterpret *__cdecl fn_p_stVectorOperations(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	MTH3D_tdstVector *p_stV = &M_GetSetParam_stVertexValue(p_stValue);

	M_EvalNextParameter(p_stValue);

	switch ( eFuncId )
	{

	case eFunc_CrossProduct:
		{
			MTH3D_tdstVector stV1 = *p_stV, stV2;

			M_EvalNextParameter(p_stValue);
			stV2 = M_GetSetParam_stVectorValue(p_stValue);

			MTH3D_M_vCrossProductVectorWithoutBuffer(p_stV,&stV1,&stV2);

		}
		return p_stTree;
		break;

	case eFunc_Normalize:
        if ( !(	MTH_M_bEqualWithEpsilon ( MTH3D_M_xGetXofVector(p_stV), MTH_C_ZERO, AI_FR2_xNormEpsilon   )
				&&	MTH_M_bEqualWithEpsilon ( MTH3D_M_xGetYofVector(p_stV), MTH_C_ZERO, AI_FR2_xNormEpsilon )
				&&	MTH_M_bEqualWithEpsilon ( MTH3D_M_xGetZofVector(p_stV), MTH_C_ZERO, AI_FR2_xNormEpsilon )
			  )
		   )
        {

            MTH3D_M_vNormalizeVector(p_stV, p_stV);

        }
		return (p_stTree);
		break;

	default:
		break;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004E0140 */
tdstNodeInterpret *__cdecl fn_p_stGetNbActivePerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    if (eFuncId == eFunc_GetNbActivePerso)
    {
        M_Full_GetSetParam_Integer(p_stValue, GAM_fn_lGetNbPersoActive());
        return (p_stTree);
    }
    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

/* 0x004E0210 */
tdstNodeInterpret *__cdecl fn_p_stTractionFactorFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
  unsigned char ucTractionFactor = 0;

  struct tdstEngineObject_ * hEngineObj;

  HIE_tdxHandleToSuperObject hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

  hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

  switch(eFuncId)
	{
	  case eFunc_GetTractionFactor :
      ucTractionFactor = fn_ucStandardGameGetTractionFactor(hEngineObj->h_StandardGame);
			break;

    default:
			break;
  }

  M_GetSetParam_ucValue(p_stValue) = ucTractionFactor;
  M_GetSetParam_Type(p_stValue) = E_vt_0To255;

	return(p_stTree);
}

/* 0x004E0270 */
tdstNodeInterpret *__cdecl fn_p_stGetZDxCenter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	HIE_tdxHandleToSuperObject hCharacter;
	GMT_tdxMask xMask;
	MTH3D_tdstVector *p_stCenter = &M_GetSetParam_stVertexValue(p_stValue);
	unsigned char ucZoneType;

	M_EvalNextParameter(p_stValue);
	hCharacter=M_GetSetParam_p_stSupObjValue(p_stValue);

	M_EvalNextParameter(p_stValue);
	xMask=(GMT_tdxMask) M_GetSetParam_xMaskValue(p_stValue);

	MTH3D_M_vNullVector(p_stCenter);

	switch(eFuncId)
	{
	case eFunc_GetCenterZDEType :
		ucZoneType = C_ucTypeZde;
		break;

	case eFunc_GetCenterZDMType :
		ucZoneType = C_ucTypeZdm;
		break;

	case eFunc_GetCenterZDRType :
		ucZoneType = C_ucTypeZdr;
		break;

	case eFunc_GetCenterZDDType :
		ucZoneType = C_ucTypeZdd;
		break;

	default :
		ucZoneType = 0xff;
		break;
	}

	M_GetSetParam_Type(p_stValue) = E_vt_Vector;
	fn_vInternGetZDxCenter(hCharacter, xMask, ucZoneType, FALSE, p_stCenter);
	return(p_stTree);
}

/* 0x004E0530 */
tdstNodeInterpret *__cdecl fn_p_stDotProduct(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	MTH3D_tdstVector	stV1, *p_stV2;
	MTH_tdxReal			xReturnValue;

	p_stV2 = &M_GetSetParam_stVectorValue(p_stValue);

	M_EvalNextParameter(p_stValue);
	stV1 = *p_stV2;

	M_EvalNextParameter(p_stValue);

	xReturnValue = MTH3D_M_xDotProductVector (&stV1,p_stV2);

	M_Full_GetSetParam_Float(p_stValue, xReturnValue );
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stGetCPUCounter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	unsigned long		ulValue;

	ulValue = TMR_fn_ulFastGetInternalCounter();

	M_Full_GetSetParam_Integer(p_stValue, ulValue);
    return(p_stTree);
}

/* 0x004E0B30 */
tdstNodeInterpret *__cdecl fn_p_stGetDTFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    M_Full_GetSetParam_Float(p_stValue, MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime));
    return (p_stTree);
}

/* 0x004E1940 */
unsigned short __cdecl fn_xMaskOfObstacle(DNM_tdstObstacle *_p_stObstacle)
{
    if (_p_stObstacle != (void *)0)
    {
        GMT_tdxHandleToGameMaterial hGameMaterial = DNM_M_hObstacleGetCollidedMaterial(_p_stObstacle);
        if (GMT_fn_b_ulIsValid(hGameMaterial))
        {
            GMT_tdxHandleToCollideMaterial hMaterialCollide = GMT_fn_hGetCollideMaterial(hGameMaterial);
            if (hMaterialCollide != 0 && hMaterialCollide != (GMT_tdxHandleToCollideMaterial)-1)
                return GMT_fn_hGetCollideMaterialIdentifier(hMaterialCollide);
        }
    }
    return 0;
}

/* 0x004E1EF0 */
tdstNodeInterpret *__cdecl fn_p_stGetLastCollisionActor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *p_SuperObjPersoTreated = NULL;
    HIE_tdstSuperObject *p_SuperObjCollidedActor = NULL;
    tdstGetSetParam   stParam;

    if (eFuncId == eFunc_GetLastCollisionActor)
    {

        M_EvalNextParameter(&stParam);
        p_SuperObjPersoTreated = M_GetSetParam_p_stSupObjValue(&stParam);

        p_SuperObjCollidedActor = fn_hSuperObjectGetLastCollidedCharacter(p_SuperObjPersoTreated);

        M_Full_GetSetParam_Perso(p_stValue,p_SuperObjCollidedActor);

        return (p_stTree);
    }
    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

/* 0x004E2640 */
tdstNodeInterpret *__cdecl fn_p_stComputeRebondVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    MTH3D_tdstVector stNormalVector;
    MTH3D_tdstVector stInitVector;
    MTH_tdxReal      xCoefAbsorption;
    MTH_tdxReal      xReactionNorm;
    MTH3D_tdstVector stReactionVector;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stInitVector = M_GetSetParam_stVectorValue(p_stValue);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stNormalVector = M_GetSetParam_stVectorValue(p_stValue);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xCoefAbsorption = M_ReturnParam_xValue(p_stValue);

    xReactionNorm = MTH_M_xMul(-2.0f, MTH3D_M_xDotProductVector(&stInitVector, &stNormalVector));

    MTH3D_M_vMulScalarVector(&stReactionVector, xReactionNorm, &stNormalVector);

    MTH3D_M_vAddVector(&stReactionVector, &stReactionVector, &stInitVector);

    MTH3D_M_vMulScalarVector(&stReactionVector, xCoefAbsorption, &stReactionVector);

    M_GetSetParam_Type(p_stValue) = E_vt_Vector;
    M_GetSetParam_stVectorValue(p_stValue) = stReactionVector;
    return p_stTree;
}

/* 0x004E2780 */
tdstNodeInterpret *__cdecl fn_p_stVectorAndAngle(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	unsigned char		ucPlan;
	ACP_tdxBool bASourceVectorIsNull = FALSE;

	MTH3D_tdstVector	stVectorU, stVectorV;
	MTH3D_tdstVector	stOrthVector;
	MTH_tdxReal xSin;
	MTH_tdxReal			xCos,xAngle,xTmp;

#define VectorNul(v) ( MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(&v), 1.0e-5f) && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(&v), 1.0e-5f) && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(&v), 1.0e-5f) )

	M_EvalNextParameter(p_stValue);
	stVectorU = M_GetSetParam_stVectorValue(p_stValue);

	M_EvalNextParameter(p_stValue);
	stVectorV = M_GetSetParam_stVectorValue(p_stValue);

	if (VectorNul(stVectorU))
		bASourceVectorIsNull = TRUE;
	else
		MTH3D_M_vQuickNormalizeVector(&stVectorU, &stVectorU);
	if (VectorNul(stVectorV))
		bASourceVectorIsNull = TRUE;
	else
		MTH3D_M_vQuickNormalizeVector(&stVectorV, &stVectorV);

	switch (eFuncId)
	{
	case eFunc_VectorAngle :
		if ( bASourceVectorIsNull )
		{

			p_stTree = fn_p_stSkipThisArgument(p_stTree);

			xAngle = MTH_C_ZERO;
		}
		else
		{

			M_EvalNextParameter(p_stValue);
			ucPlan = M_GetSetParam_ucValue(p_stValue);

			xCos = MTH3D_M_xDotProductVector(&stVectorU,&stVectorV);
			if ( MTH_M_bGreater(xCos,MTH_C_ONE) )
				xCos = MTH_C_ONE;
			else if ( MTH_M_bLess(xCos,MTH_C_MinusONE) )
				xCos = MTH_C_MinusONE;
			xAngle = MTH_M_xACos(xCos);

			switch ( ucPlan )
			{
			case C_ucPlanxOy :
				xTmp = MTH_M_xSub(MTH_M_xMul(stVectorU.xX,stVectorV.xY), MTH_M_xMul(stVectorU.xY,stVectorV.xX));
				if ( MTH_M_bLessZero(xTmp) )
					xAngle = MTH_M_xNeg(xAngle);
				break;

			case C_ucPlanyOz :
				xTmp = MTH_M_xSub(MTH_M_xMul(stVectorU.xY,stVectorV.xZ), MTH_M_xMul(stVectorU.xZ,stVectorV.xY)) ;
				if ( MTH_M_bLessZero(xTmp) )
					xAngle = MTH_M_xNeg(xAngle);
				break;

			case C_ucPlanzOx :
				xTmp = MTH_M_xSub(MTH_M_xMul(stVectorU.xZ,stVectorV.xX), MTH_M_xMul(stVectorU.xX,stVectorV.xZ)) ;
				if ( MTH_M_bLessZero(xTmp) )
					xAngle = MTH_M_xNeg(xAngle);
			}
			xAngle = MTH_M_xRadToDeg(xAngle);
		}
		M_Full_GetSetParam_Float(p_stValue, xAngle);
		break;

	case eFunc_VectorCos :
		if ( bASourceVectorIsNull )
		{

			xCos = MTH_C_ONE;
		}
		else
		{

			xCos = MTH3D_M_xDotProductVector(&stVectorU,&stVectorV);

			if ( MTH_M_bGreater(xCos,MTH_C_ONE) )
				xCos = MTH_C_ONE;
			else if ( MTH_M_bLess(xCos,MTH_C_MinusONE) )
				xCos = MTH_C_MinusONE;
		}
		M_Full_GetSetParam_Float(p_stValue,xCos);
		break;

	case eFunc_VectorSin :
		if ( bASourceVectorIsNull )
		{

			p_stTree = fn_p_stSkipThisArgument(p_stTree);

			xSin = MTH_C_ZERO;
		}
		else
		{

			M_EvalNextParameter(p_stValue);
			ucPlan = M_GetSetParam_ucValue(p_stValue);

			MTH3D_M_vCrossProductVectorWithoutBuffer(&stOrthVector,&stVectorU,&stVectorV);
			xSin = MTH3D_M_xQuickNormVector(&stOrthVector);

			switch (ucPlan)
			{
			case C_ucPlanxOy :
				if ( MTH_M_bLessZero(MTH3D_M_xGetZofVector(&stOrthVector)) )
					xSin = MTH_M_xNeg(xSin);
				break;

			case C_ucPlanyOz :
				if ( MTH_M_bLessZero(MTH3D_M_xGetXofVector(&stOrthVector)) )
					xSin = MTH_M_xNeg(xSin);
				break;

			case C_ucPlanzOx :
				if ( MTH_M_bLessZero(MTH3D_M_xGetYofVector(&stOrthVector)) )
					xSin = MTH_M_xNeg(xSin);

			default :
				break;
			}

			if ( MTH_M_bGreater(xSin,MTH_C_ONE) )
				xSin = MTH_C_ONE;
			else if ( MTH_M_bLess(xSin,MTH_C_MinusONE) )
				xSin = MTH_C_MinusONE;
		}
		M_Full_GetSetParam_Float(p_stValue,xSin);

	default :
		break;
	}
	return p_stTree;
	#undef VectorNul
}

/* 0x004E3130 */
tdstNodeInterpret *__cdecl fn_p_GetHierarchyLink(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    DNM_tdstDynamics     *pstDynamic;
    MS_tdxHandleToDynam   h_Dynam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    HIE_tdstSuperObject  *hFather;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if (!h_Dynam)
    {
        return (p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eFuncId)
    {
    case eFunc_HierGetFather:

        hFather = hNewSuperObjPerso;
        do
        {
            hFather = HIE_fn_hGetSuperObjectFather (hFather);
        }
        while (HIE_fn_bIsSuperObjectValid (hFather) && HIE_fn_ulGetSuperObjectType(hFather)!=HIE_C_ulActor);

        M_Full_GetSetParam_Perso(p_stValue,hFather);
        return (p_stTree);
        break;

    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

/* 0x004E3780 */
tdstNodeInterpret *__cdecl fn_p_GetBooleanInArray(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_             eFuncId = M_eFuncIdInterpret(p_stTree-1);
    AI_tdstMind *               p_stMind;
    unsigned char               ucArrayId;
    unsigned long               ulFirstIndex;
    unsigned long               ulIndexFirstLong;
    unsigned long               ulIndexFirstBit;

    M_vEvalNextVarId(p_stMind, ucArrayId);

    M_EvalNextParameter(p_stValue);
    ulFirstIndex = M_GetSetParam_lValue(p_stValue);

    ulFirstIndex--;

    ulIndexFirstLong = (ulFirstIndex >> 5);
    ulIndexFirstBit	 = (ulFirstIndex & 31);

    M_Full_GetSetParam_Integer(p_stValue, 0);

    switch (eFuncId)
    {
    case eFunc_GetBooleanInArray:
        {
            if (fn_ucGetDsgVar(ucArrayId, (unsigned char)ulIndexFirstLong, p_stMind, p_stValue)
                == AI_GBA_C_VALID_GET)
            {
                unsigned long ulValue = M_GetSetParam_lValue(p_stValue);

                M_Full_GetSetParam_Integer(p_stValue, (ulValue & (1 << ulIndexFirstBit)) ? 1 : 0);
            }
            break;
        }
    case eFunc_GetNumberOfBooleanInArray:
        {
            unsigned long ulLastIndex;
            unsigned long ulIndexLastLong;
            unsigned long ulIndexLastBit;
            unsigned long ulNumberOfBits;
            unsigned long ulIndexLong;

            M_EvalNextParameter(p_stValue);
            ulLastIndex = M_GetSetParam_lValue(p_stValue);
            ulLastIndex--;

            ulIndexLastLong = (ulLastIndex >> 5);
            ulIndexLastBit  = (ulLastIndex & 31);

            ulNumberOfBits = 0;
            for (ulIndexLong = ulIndexFirstLong; ulIndexLong <= ulIndexLastLong; ulIndexLong++)
            {
                if (fn_ucGetDsgVar(ucArrayId, (unsigned char)ulIndexLong, p_stMind, p_stValue)
                    == AI_GBA_C_VALID_GET)
                {
                    unsigned long ulValue     = M_GetSetParam_lValue(p_stValue);
                    unsigned long ulFirstBit  = (ulIndexLong == ulIndexFirstLong ? ulIndexFirstBit : 0);
                    unsigned long ulLastBit   = (ulIndexLong == ulIndexLastLong  ? ulIndexLastBit  : 31);
                    unsigned long ulIndexBit;

                    for (ulIndexBit = ulFirstBit; ulIndexBit <= ulLastBit; ulIndexBit++)
                    {
                        if (ulValue & (1 << ulIndexBit))      ulNumberOfBits++;
                    }
                }
            }
            M_Full_GetSetParam_Integer(p_stValue, ulNumberOfBits);
            break;
        }

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return (p_stTree);
        break;
    }
    return (p_stTree);
}

/* 0x004E3910 */
tdstNodeInterpret *__cdecl fn_p_stGetButtonName(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	IPT_tdxHandleToEntryElement IPT_xHandle;
	M_EvalNextParameter(&stParam);

    IPT_xHandle = (IPT_tdxHandleToEntryElement) M_GetSetParam_lValue(&stParam);

	M_Full_GetSetParam_String(p_stValue, IPT_fn_szGetStringOf(IPT_xHandle));
	return(p_stTree);
}

/* 0x004E3970 */
tdstNodeInterpret *__cdecl fn_p_stGetCurrentLanguageId(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue,(long)g_stEngineStructure.ucCurrentLanguage);
    return(p_stTree);
}

/* 0x004E39B0 */
tdstNodeInterpret *__cdecl fn_p_stGetLanguageText(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam stParam;

    M_EvalNextParameter(&stParam);

    M_Full_GetSetParam_String(p_stValue,((tdstLanguageStructure *)g_stEngineStructure.p_stLanguageTable)[M_GetSetParam_lValue(&stParam)].szLanguageText);
    return(p_stTree);
}

/* 0x004E39F0 */
tdstNodeInterpret *__cdecl fn_p_stTextToInt(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam stParam;
    char *pszString;

    M_EvalNextParameter(&stParam);
    pszString = (char *)fn_szGetStringFromTextOrStringParam(&stParam);

    M_Full_GetSetParam_Integer(p_stValue, atoi(pszString));

    return(p_stTree);
}

/* 0x004E3A40 */
tdstNodeInterpret *__cdecl fn_p_stGetNbAvailableResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, GLI_fn_lGetNumberOfDisplayModes());

    return(p_stTree);
}

/* 0x004E3A80 */
tdstNodeInterpret *__cdecl fn_p_stIsDisplayModeAvailable(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_EvalNextParameter(p_stValue);
    M_Full_GetSetParam_Integer(p_stValue, GLI_lIsDisplayModeAvailable(M_GetSetParam_lValue(p_stValue)));

    return(p_stTree);
}

/* 0x004E3AC0 */
tdstNodeInterpret *__cdecl fn_p_stGetNameResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	long	lValue;
	static char	szName[60];

    M_EvalNextParameter(p_stValue);
    lValue = M_GetSetParam_lValue(p_stValue);

    GLI_fn_lGetDisplayModeDescription(lValue, szName);
    M_Full_GetSetParam_String(p_stValue, szName);

    return(p_stTree);
}

/* 0x004E3B00 */
tdstNodeInterpret *__cdecl fn_p_stGetBrightness(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, GLI_fn_lGetBrightness());
    return(p_stTree);
}

/* 0x004E3B40 */
tdstNodeInterpret *__cdecl fn_p_stGetMSSoundValues(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    HIE_tdstSuperObject  *hPerso;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    MS_tdxHandleToMSSound hMSSound;
    unsigned long         ulValue = 0;
    long                  xSndValue;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    hMSSound = M_GetMSHandle(hPerso, MSSound);

    if (hMSSound)
    {
        switch (eFuncId)
        {
        case eFunc_GetSaturationDistance:
            xSndValue = fn_xMSSoundGetSaturationDistance(hMSSound);
            ulValue = M_RealToIntSnd(xSndValue);
            break;
        case eFunc_GetBackgroundDistance:
            xSndValue = fn_xMSSoundGetBackGroundDistance(hMSSound);
            ulValue = M_RealToIntSnd(xSndValue);
            break;
        default:
            M_AIFatalError(E_uwAIFatalNotValidFunction);
            break;
        }
    }

    M_Full_GetSetParam_Integer(p_stValue, ulValue);

    return(p_stTree);
}

/* 0x004E3BD0 */
tdstNodeInterpret *__cdecl fn_p_stGetStdGameLimit(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hNewSuperObjPerso;
    MS_tdxHandleToStandardGame hStdGame;
    unsigned long        ulValue = 0;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    hStdGame = M_GetMSHandle(hNewSuperObjPerso, StandardGame);
    if (hStdGame)
    {
        switch (eFuncId)
        {
        case eFunc_GetTooFarLimit:
            ulValue = fn_ucStandardGameGetTooFarLimit(hStdGame);
            break;
        case eFunc_GetTransparencyZoneMin:
            ulValue = fn_ucStandardGameGetTransparencyZoneMin(hStdGame);
            break;
        case eFunc_GetTransparencyZoneMax:
            ulValue = fn_ucStandardGameGetTransparencyZoneMax(hStdGame);
            break;
        default:
            M_AIFatalError(E_uwAIFatalNotValidFunction);
            break;
        }
    }
    M_Full_GetSetParam_Integer(p_stValue, ulValue);
    return p_stTree;
}

#include "MMG/Specif/PC_SNAReloc.h"
#include "AI/Specif/PC_Procedur.h"

/* 0x004E41A0 */
tdstNodeInterpret *__cdecl fn_p_stDistanceToPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId=M_eFuncIdInterpret(p_stTree-1);
    MTH3D_tdstVector      stVect;
    HIE_tdstSuperObject  *p_SuperObjTarget;
    MTH3D_tdstVector     *p_stTargetPos, *p_stPersoPos;

    HIE_tdstSuperObject  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(p_stValue);

    if (M_GetSetParam_xValue(p_stValue)==0)
    {

        M_Full_GetSetParam_Float(p_stValue, MTH_C_InfinitPlus);
        return(p_stTree);
    }

    p_SuperObjTarget=M_GetSetParam_p_stSupObjValue(p_stValue);

    p_stTargetPos=POS_fn_vGetTranslationVectorReadOnly(p_SuperObjTarget->hGlobalMatrix);
    p_stPersoPos=POS_fn_vGetTranslationVectorReadOnly(hNewSuperObjPerso->hGlobalMatrix);
    MTH3D_M_vSubVector(&stVect, p_stTargetPos, p_stPersoPos);
    M_Full_GetSetParam_Float(p_stValue, MTH3D_M_xQuickNormVector(&stVect));
    return(p_stTree);
}

/* 0x004E42C0 */
tdstNodeInterpret *__cdecl fn_p_stGetPersoAbsolutePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree-1);
    HIE_tdstSuperObject *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_Full_GetSetParam_p_stVertex(p_stValue, POS_fn_vGetTranslationVectorReadOnly(hNewSuperObjPerso->hGlobalMatrix));
    return(p_stTree);
}

/* 0x004E4320 */
tdstNodeInterpret *__cdecl fn_p_stGetMyAbsolutePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    M_Full_GetSetParam_p_stVertex(p_stValue, POS_fn_vGetTranslationVectorReadOnly(p_SuperObjPerso->hGlobalMatrix));
    return(p_stTree);
}

tdstNodeInterpret* fn_p_stGetRadiusWP(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    float xReal;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xReal = WP_fnx_WayPoint_GetRadius(p_stValue->uParam.m_hWayPoint);
    p_stValue->uParam.xValue = xReal;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

/* 0x004E5420 */
tdstNodeInterpret *__cdecl fn_p_stGetWpAbsolutePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	WP_tdhWayPoint		hWP;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hWP = M_GetSetParam_WayPointValue(p_stValue);

	if ( hWP != WP_C_hWayPointInvalid )
	{
		if (hWP->m_hSuperObject)
		{

			WP_fnv_WayPoint_ComputeLocation(hWP, &M_GetSetParam_stVertexValue(p_stValue));

			M_GetSetParam_Type(p_stValue) = E_vt_Vector;
		}
		else

		{
			M_Full_GetSetParam_p_stVertex(p_stValue,&(hWP->m_stVertex));
		}
	}
	else
	{
		MTH3D_M_vNullVector(&M_GetSetParam_stVertexValue(p_stValue))
		M_GetSetParam_Type(p_stValue) = E_vt_Vector;
	}
	return p_stTree;
}

/* 0x004E5750 */
tdstNodeInterpret *__cdecl fn_p_stMathTernarReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	MTH_tdxReal		x1, x2, xRet;
  ACP_tdxBool bTestResult;

	M_EvalNextParameter(p_stValue);

  if ( eFuncId == eFunc_TernOp )
  {
	  bTestResult = M_GetSetParam_lValue(p_stValue);
  }
  else
  {
  	x1 = M_ReturnParam_xValue(p_stValue);
	  M_EvalNextParameter(p_stValue);
	  x2 = M_ReturnParam_xValue(p_stValue);

	  switch ( eFuncId )
	  {
	  case eFunc_TernInf:
		  bTestResult = MTH_M_bLess(x1, x2);
		  break;

	  case eFunc_TernSup:
		  bTestResult = MTH_M_bGreater(x1, x2);
		  break;

	  case eFunc_TernInfEq:
		  bTestResult = MTH_M_bLessEqual(x1, x2);
		  break;

	  case eFunc_TernSupEq:
		  bTestResult = MTH_M_bGreaterEqual(x1, x2);
		  break;

	  case eFunc_TernEq:
		  bTestResult = MTH_M_bEqual(x1, x2);
		  break;

	  default:
      bTestResult = FALSE;
  	  break;
	  }
  }

  if ( bTestResult )
  {

  	M_EvalNextParameter(p_stValue);
    xRet = M_ReturnParam_xValue(p_stValue);

    p_stTree = fn_p_stSkipThisArgument(p_stTree);
  }
  else
  {

    p_stTree = fn_p_stSkipThisArgument(p_stTree);

  	M_EvalNextParameter(p_stValue);
    xRet = M_ReturnParam_xValue(p_stValue);
  }

  M_Full_GetSetParam_Float(p_stValue,xRet);
	return(p_stTree);
}

/* 0x004E58C0 */
tdstNodeInterpret *__cdecl fn_p_stMathFunctionInt(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	long			lFirstValue=0;

	M_EvalNextParameter(p_stValue);
	lFirstValue=M_ReturnParam_lValue(p_stValue);

	switch(eFuncId)
	{
	case eFunc_Int:
		break;

	case eFunc_RandomInt:
		{
			long lMax;
			M_EvalNextParameter(p_stValue);
			lMax=M_ReturnParam_lValue(p_stValue);

			lFirstValue=RND_fn_lGetLongRandomValue(0,lFirstValue,lMax);
		}
		break;
	default:
		M_Full_GetSetParam_Integer(p_stValue,lFirstValue);
		return(p_stTree);
		break;
	}
	M_Full_GetSetParam_Integer(p_stValue,lFirstValue);
	return(p_stTree);
}

/* 0x004E5950 */
tdstNodeInterpret *__cdecl fn_p_stMathAbsoluteValue(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    MTH_tdxReal xAbs;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xAbs = M_ReturnParam_xValue(p_stValue);
    M_Full_GetSetParam_Float(p_stValue, MTH_M_xAbs(xAbs));
    return p_stTree;
}

/* 0x004E59A0 */
tdstNodeInterpret *__cdecl fn_p_stMathFunctionReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
    MTH_tdxReal xFirstReal;

    M_EvalNextParameter(p_stValue);
    xFirstReal = M_ReturnParam_xValue(p_stValue);

    switch (eFuncId)
    {
    case eFunc_Real:
        break;

    case eFunc_Sinus:
        xFirstReal = MTH_M_xSin(MTH_M_xDegToRad(xFirstReal));
        break;

    case eFunc_Cosinus:
        xFirstReal = MTH_M_xCos(MTH_M_xDegToRad(xFirstReal));
        break;

    case eFunc_Square:
        xFirstReal = MTH_M_xSqr(xFirstReal);
        break;

    case eFunc_SquareRoot:
        xFirstReal = MTH_M_xQuickSqrt(xFirstReal);
        break;

    case eFunc_RandomReal:
        {
            MTH_tdxReal xMax;

            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);

            xFirstReal = RND_fn_xGetRealRandomValue(0, xFirstReal, xMax);
        }
        break;

    case eFunc_Sign:
        xFirstReal = MTH_M_bLessZero(xFirstReal)
            ? MTH_C_MinusONE
            : (MTH_M_bGreaterZero(xFirstReal) ? MTH_C_ONE : MTH_C_ZERO);
        break;

    case eFunc_Cube:
        xFirstReal = MTH_M_xMul(MTH_M_xSqr(xFirstReal), xFirstReal);
        break;

    case eFunc_Modulo:
        {
            MTH_tdxReal xMin, xMax, xModulo;

            M_EvalNextParameter(p_stValue);
            xMin = M_ReturnParam_xValue(p_stValue);
            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);

            xModulo = MTH_M_xSub(xMax, xMin);

            while (MTH_M_bGreaterEqual(xFirstReal, xMax))
                xFirstReal = MTH_M_xSub(xFirstReal, xModulo);
            while (MTH_M_bLess(xFirstReal, xMin))
                xFirstReal = MTH_M_xAdd(xFirstReal, xModulo);
        }
        break;

    case eFunc_MinimumReal:
        {
            MTH_tdxReal xMax;

            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);

            xFirstReal = MTH_M_xMin(xFirstReal, xMax);
        }
        break;

    case eFunc_MaximumReal:
        {
            MTH_tdxReal xMax;

            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);
            xFirstReal = MTH_M_xMax(xFirstReal, xMax);
        }
        break;

    case eFunc_DegreeToRadian:
        xFirstReal = MTH_M_xDegToRad(xFirstReal);
        break;

    case eFunc_RadianToDegree:
        xFirstReal = MTH_M_xRadToDeg(xFirstReal);
        break;

    case eFunc_LimitRealInRange:
        {
            MTH_tdxReal xMin, xMax;

            M_EvalNextParameter(p_stValue);
            xMin = M_ReturnParam_xValue(p_stValue);
            if (MTH_M_bLess(xFirstReal, xMin))
            {
                xFirstReal = xMin;

                p_stTree = fn_p_stSkipThisArgument(p_stTree);
            }
            else
            {
                M_EvalNextParameter(p_stValue);
                xMax = M_ReturnParam_xValue(p_stValue);

                if (MTH_M_bGreater(xFirstReal, xMax))
                    xFirstReal = xMax;
            }
        }
        break;

    default:
        M_Full_GetSetParam_Float(p_stValue, xFirstReal);
        return (p_stTree);
        break;
    }
    M_Full_GetSetParam_Float(p_stValue, xFirstReal);
    return (p_stTree);
}

tdstNodeInterpret * fn_p_stLocalToGlobal(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree, tdstGetSetParam * p_stValue)
{
    HIE_tdstSuperObject * hNewSuperObjPerso;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    MAT_fn_vRotateVector(&p_stValue->uParam.stVectorValue, hNewSuperObjPerso->hGlobalMatrix, &p_stValue->uParam.stVectorValue);
    return p_stTree;
}

tdstNodeInterpret * fn_p_stGlobalToLocal(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree, tdstGetSetParam * p_stValue)
{
    MAT_tdstTransformation stInvertRotation;
    HIE_tdstSuperObject * hNewSuperObjPerso;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    MAT_fn_vInvertRotation(&stInvertRotation, hNewSuperObjPerso->hGlobalMatrix);
    MAT_fn_vApplyOnVector(&p_stValue->uParam.stVectorValue, &stInvertRotation, &p_stValue->uParam.stVectorValue);
    return p_stTree;
}

/* 0x004E63F0 */
tdstNodeInterpret *__cdecl fn_p_stRealFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	MTH_tdxReal xValue1, xValue2, xCoeff, xResult, xTmp;
	int iNbFrames;

	M_EvalNextParameter(p_stValue);
	xValue1 = M_ReturnParam_xValue (p_stValue);

	M_EvalNextParameter(p_stValue);
	xCoeff = M_ReturnParam_xValue (p_stValue);

	M_EvalNextParameter(p_stValue);
	xValue2 = M_ReturnParam_xValue (p_stValue);

	iNbFrames = MTH_M_xRealToLong(
		MTH_M_xAdd(
			MTH_M_xDiv(
				MTH_M_xLongToReal(M_ulGetUsefulDeltaTimeInMilliSeconds(g_stEngineStructure.stEngineTimer)),
				MTH_M_xMul(M_xGetFrameLength(g_stEngineStructure.stEngineTimer), MTH_M_xLongToReal(1000))
		),
			MTH_C_Inv2
		)
	);

	switch ( iNbFrames )
	{
	case 1:
		xResult = xCoeff;
		break;

	case 2:
		xResult = MTH_M_xMul(xCoeff, xCoeff);
		break;

	case 3:
		xResult = MTH_M_xMul(MTH_M_xMul(xCoeff, xCoeff), xCoeff);
		break;

	case 4:
		xTmp = MTH_M_xMul(xCoeff, xCoeff);
		xResult = MTH_M_xMul(xTmp, xTmp);
		break;

	case 5:
		xTmp = MTH_M_xMul(xCoeff, xCoeff);
		xResult = MTH_M_xMul(MTH_M_xMul(xTmp, xTmp), xCoeff);
		break;

	default:
		xTmp = MTH_M_xMul(MTH_M_xMul(xCoeff, xCoeff), xCoeff);
		xResult = MTH_M_xMul(xTmp, xTmp);
	}

	xValue1 = MTH_M_xSub ( xValue1, xValue2 );
	xResult = MTH_M_xMul ( xValue1,xResult );
	xResult = MTH_M_xAdd ( xResult, xValue2 );
	M_Full_GetSetParam_Float ( p_stValue, xResult );
	return p_stTree;
}

/* 0x004E6520 */
tdstNodeInterpret *__cdecl fn_p_stHitPointsAndHitPointsMaxFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    void *p_stObject;
    long lValue = 0;

    M_EvalNextParameter(p_stValue);
    p_stObject = M_GetSetParam_p_stEngineObjValue(p_stValue);

    switch (eFuncId)
    {
    case eFunc_GetHitPoints:
        lValue = (long)fn_ucGetHitPoints(p_stObject);
        break;

    case eFunc_AddAndGetHitPoints:
        M_EvalNextParameter(p_stValue);
        fn_vAddHitPoints(p_stObject, (unsigned char)M_ReturnParam_lValue(p_stValue));
        lValue = (long)fn_ucGetHitPoints(p_stObject);
        break;

    case eFunc_SubAndGetHitPoints:
        M_EvalNextParameter(p_stValue);
        lValue = (long)fn_ucSubHitPoints(p_stObject, (unsigned char)M_ReturnParam_lValue(p_stValue));
        break;

    case eFunc_GetHitPointsMax:
        lValue = (long)fn_ucGetHitPointsMax(p_stObject);
        break;

    case eFunc_AddAndGetHitPointsMax:
        M_EvalNextParameter(p_stValue);
        fn_vAddHitPointsMax(p_stObject, (unsigned char)M_ReturnParam_lValue(p_stValue));
        lValue = (long)fn_ucGetHitPointsMax(p_stObject);
        break;

    case eFunc_SubAndGetHitPointsMax:
        M_EvalNextParameter(p_stValue);
        lValue = (long)fn_ucSubHitPointsMax(p_stObject, (unsigned char)M_ReturnParam_lValue(p_stValue));
        break;

    default:
        lValue = 0;
        break;
    }
    M_Full_GetSetParam_Integer(p_stValue, lValue);
    return (p_stTree);
}

/* 0x004E6710 */
tdstNodeInterpret *__cdecl fn_p_stTimeFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
    unsigned long ulCurrentTime=g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;

	switch(eFuncId)
	{
	case eFunc_GetTime:
		break;

	case eFunc_GetElapsedTime:
		{
			unsigned long ulSavedTime;

			M_EvalNextParameter(p_stValue);
			ulSavedTime=M_GetSetParam_ulTimeValue(p_stValue);
			if (ulCurrentTime>=ulSavedTime)
			{
				ulCurrentTime-=ulSavedTime;
			}
			else
			{
				ulCurrentTime = (unsigned long)(-(long)(ulCurrentTime-ulSavedTime));
			}
		}
		break;
	default:
		break;
	}
	M_Full_GetSetParam_Time(p_stValue, ulCurrentTime );
	return(p_stTree);
}

/* 0x004E6760 */
tdstNodeInterpret *__cdecl fn_p_stListFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstList *p_stList;
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

    M_EvalNextParameter(p_stValue);
    p_stList = (tdstList *) M_GetSetParam_Dsg_List(p_stValue);

    switch (eFuncId)
    {
    case eFunc_GivePersoInList:
        M_EvalNextParameter(p_stValue);
        M_Full_GetSetParam_Perso(p_stValue, fn_p_stGetPersoInList(p_stList, (unsigned char) M_GetSetParam_lValue(p_stValue)));
        return(p_stTree);

    case eFunc_ListSize:
        M_Full_GetSetParam_Integer(p_stValue, (long)M_ucNbEltInList(p_stList));
        return(p_stTree);

    default:
        break;
    }
    return(p_stTree);
}

tdstNodeInterpret* fn_p_stGameMaterialFunction(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    unsigned short xMask;
    GMT_tdstCollideMaterial* hMaterialCollide;
    struct tdstBrain_* hBrain;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    DNM_tdstReport* p_stDynamReport;
    GMT_tdstGameMaterial* hGameMaterial;
    tdeFuncId eFuncId;

    hGameMaterial = (GMT_tdstGameMaterial*)0xcdcdcdcd;
    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eFuncId)
    {
    case eFunc_GetLastTraversedMaterialType:
    case eFunc_GetLastTraversedMaterial:
        hBrain = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Brain; if (hBrain)
        {
            hGameMaterial = hBrain->hLastCollidedGoThroughMaterial;
            if (GMT_fn_b_ulIsValid(hGameMaterial))
            {
                if (eFuncId == eFunc_GetLastTraversedMaterialType)
                {
                    hMaterialCollide = GMT_fn_hGetCollideMaterial(hGameMaterial);
                    xMask = 0;
                    if ((int)hMaterialCollide != -1)
                        xMask = GMT_fn_hGetCollideMaterialIdentifier(hMaterialCollide);
                    p_stValue->uParam.ulValue = xMask; p_stValue->eType = E_vt_Mask;
                }
            }
            else
            {
                p_stValue->uParam.lValue = 0;
            }
            p_stValue->eType = E_vt_Mask;
        }
        return p_stTree;
    case eFunc_GetCurrentCollidedGMT:
        p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso); if (p_stDynamReport)
            hGameMaterial = p_stDynamReport->m_stGround.hCollidedMaterial;
        break;
    default:
        break;
    }
    p_stValue->uParam.lValue = (int)hGameMaterial;
    p_stValue->eType = E_vt_GameMaterial;
    return p_stTree;
}

/* 0x004E7020 */
tdstNodeInterpret *__cdecl fn_p_stColorFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	long lValue=0;
	long color1=0,color2=0;
	RGBAStruct rgba;

	RGBA_Color(rgba)=0;

	switch(eFuncId)
	{
	case eFunc_ColorRedGreenBlueAlpha:
		M_GetSetParam_lValue(p_stValue)=0;
		return(fn_p_stEvalRGBA(p_SuperObjPerso,p_stTree,p_stValue));
		break;

	case eFunc_ColorRedGreenBlue:
		M_GetSetParam_lValue(p_stValue)=0;
		return(fn_p_stEvalRGB(p_SuperObjPerso,p_stTree,p_stValue));
		break;

	case eFunc_AddColor:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);	color2=M_GetSetParam_ColorValue(p_stValue);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddRed:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Red(rgba)=M_ReturnParam_lValue(p_stValue);	color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddGreen:
		M_EvalNextParameter(p_stValue); color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Green(rgba)=M_ReturnParam_lValue(p_stValue); color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddBlue:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Blue(rgba)=M_ReturnParam_lValue(p_stValue); color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddAlpha:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Alpha(rgba)=M_ReturnParam_lValue(p_stValue); color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_ColorRed:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_RedValue(p_stValue);
		break;

	case eFunc_ColorGreen:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_GreenValue(p_stValue);
		break;

	case eFunc_ColorBlue:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_BlueValue(p_stValue);
		break;

	case eFunc_ColorAlpha:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_AlphaValue(p_stValue);
		break;

	default:
		break;
	}

	if (lValue<0) lValue=0; else if (lValue>100) lValue=100;
	M_Full_GetSetParam_Integer(p_stValue,lValue);
	return(p_stTree);
}

/* 0x004E72B0 */
tdstNodeInterpret *__cdecl fn_p_stEvalRGB(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_GetSetParam_AlphaValue(p_stValue)=0;

    p_stTree = fn_p_stEvalRed(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalGreen(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalBlue(p_SuperObjPerso, p_stTree, p_stValue);

    M_GetSetParam_Type(p_stValue)=E_vt_Color;
    return p_stTree;
}

/* 0x004E72F0 */
tdstNodeInterpret *__cdecl fn_p_stEvalRed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_RedValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E7320 */
tdstNodeInterpret *__cdecl fn_p_stEvalRedOrGreenOrBlueOrAlpha(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *lValue)
{
    tdstGetSetParam stParam;

    M_EvalNextParameter(&stParam);
    *lValue  = M_ReturnParam_lValue(&stParam);
    if (*lValue > 100)
        *lValue = 100;
    else if (*lValue < 0)
        *lValue = 0;
    return p_stTree;
}

/* 0x004E7380 */
tdstNodeInterpret *__cdecl fn_p_stEvalGreen(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_GreenValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E73B0 */
tdstNodeInterpret *__cdecl fn_p_stEvalBlue(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_BlueValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E73E0 */
tdstNodeInterpret *__cdecl fn_p_stEvalRGBA(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    p_stTree = fn_p_stEvalRGB(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalAlpha(p_SuperObjPerso, p_stTree, p_stValue);
    return p_stTree;
}

/* 0x004E7410 */
tdstNodeInterpret *__cdecl fn_p_stEvalAlpha(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_AlphaValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E7440 */
long __cdecl fn_lAddColor(long color1, long color2)
{
    RGBAStruct c1;
    RGBAStruct c2;
    RGBAStruct c3;
    long r, g, b, a;

    RGBA_Color(c1) = color1;
    RGBA_Color(c2) = color2;

    r = RGBA_Red(c1)   + RGBA_Red(c2);
    g = RGBA_Green(c1) + RGBA_Blue(c2);
    b = RGBA_Blue(c1)  + RGBA_Green(c2);
    a = RGBA_Alpha(c1) + RGBA_Alpha(c2);

    if (r < 0) r = 0; else if (r > 100) r = 100;
    if (g < 0) g = 0; else if (g > 100) g = 100;
    if (b < 0) b = 0; else if (b > 100) b = 100;
    if (a < 0) a = 0; else if (a > 100) a = 100;

    RGBA_Red(c3)   = r;
    RGBA_Green(c3) = g;
    RGBA_Blue(c3)  = b;
    RGBA_Alpha(c3) = a;

    return (RGBA_Color(c3));
}

/* 0x004E7510 */
tdstNodeInterpret *__cdecl fn_p_st_SPO_GetDrawFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hSpo;
    long                  lBit;
    long                  lReturn = -1;

    M_EvalNextParameter(&stParam);
    hSpo=M_GetSetParam_SuperObjectValue(&stParam);
    M_EvalNextParameter(&stParam);
    lBit = M_GetSetParam_lValue(&stParam);

    if ( (hSpo != NULL) && (lBit >= 0) && (lBit <= 31 ) )
    {
        lReturn = (HIE_fn_lGetSuperObjectDrawMask( hSpo ) & (1 << lBit) ) ? 1 : 0;
    }

    M_Full_GetSetParam_Integer(p_stValue,lReturn );
    return(p_stTree);
}

/* 0x004E7580 */
tdstNodeInterpret *__cdecl fn_p_stGetFrameLength(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_Full_GetSetParam_Float(p_stValue, g_stEngineStructure.stEngineTimer.xFrameLength);
    return (p_stTree);
}

unsigned long g_bReInitAllDynamicActors = 0;

/* 0x004E75A0 */
void __cdecl fn_vReInitAllDynamicActors(void)
{
    fn_vReinitActors(gp_stDynamicWorld);
    fn_vReinitActors(gp_stInactiveDynamicWorld);
}

/* 0x004E75C0 */
void __cdecl fn_vReinitActors(HIE_tdxHandleToSuperObject hSuperObj)
{
    struct tdstEngineObject_ *p_stEngineObject;
    HIE_tdxHandleToSuperObject hChild, hNextChild;
    long i;

    if( (HIE_fn_ulGetSuperObjectType(hSuperObj) == HIE_C_ulActor) )
    {
        p_stEngineObject = (tdstEngineObject *)M_GetEngineObject(hSuperObj);
        if(p_stEngineObject->h_Brain)
            fn_vReinitAIWithFlags(M_pstGetMindOfBrain(p_stEngineObject->h_Brain),OTI_WhenGameStart);
    }
    else
        HIE_M_ForEachMovingChildOf( hSuperObj, hChild, hNextChild, i )
            fn_vReinitActors(hChild);
}

tdstNodeInterpret *fn_p_GetPriviligedActivationZdx(HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam					stParam;
	HIE_tdxHandleToSuperObject		hPerso;
	long							lZoneNumber;
	tdeCollSetPrivilegedActivation	ePrivilege;
	enum tdeFuncId_					eFuncId = M_eFuncIdInterpret(p_stTree-1);
	MS_tdxHandleToCollSet hCollSet;

  fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hPerso);

	hCollSet = M_GetMSHandle(hPerso,CollSet);

	M_EvalNextParameter( &stParam );
	lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );
	lZoneNumber--;

	switch( eFuncId )
	{
	case eFunc_GetActivationZDD:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZdd, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;

	case eFunc_GetActivationZDM:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZdm, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;
	case eFunc_GetActivationZDE:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZde, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;
	case eFunc_GetActivationZDR:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZdr, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;

	default:

		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return(p_stTree);
		break;
	}

	return(p_stTree);
}

/* 0x004E32D0 */
tdstNodeInterpret *__cdecl fn_p_GetComputationFrequency(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    HIE_tdstSuperObject *hPerso;
    unsigned char        ucFrequency;
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    switch( eFuncId )
    {
    case eFunc_GetBrainFrequency:
        ucFrequency = fn_uc3dDataGetBrainComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetCollisionFrequency:
        ucFrequency = fn_ucCollSetGetCollComputeFrequency( M_GetMSHandle(hPerso,CollSet) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetLightFrequency:
        ucFrequency = fn_uc3dDataGetLightComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return(p_stTree);
        break;
    }

    return(p_stTree);
}

tdstNodeInterpret* fn_p_st_MultiPlayerFunction(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdstGetSetParam stParam;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;

    switch (eFuncId)
    {
    case eFunc_MP_GetNumberOfPlayers:
        p_stValue->uParam.ulValue = GAM_MultiVP_fn_ucGetNumberOfPlayers();
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_MP_GetMaxNumberOfPlayers:
        p_stValue->uParam.ulValue = GAM_MultiVP_fn_ucGetMaxNumberOfPlayers();
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_MP_GetViewportNumberOfPlayer:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stValue->uParam.ulValue = GAM_MultiVP_fn_vGetViewPortFromPlayer(fn_h_StandardGameGetSuperObject(stParam.uParam.p_stEngObjValue->h_StandardGame));
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

tdstNodeInterpret* fn_p_st_RLIFunction(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    char* pszString;
    tdstGetSetParam stParam;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;

    switch (eFuncId)
    {
    case eFunc_GetRLITableIndex:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pszString = fn_szGetStringFromTextOrStringParam(&stParam);
        p_stValue->uParam.ulValue = IPO_fn_ucGetRLITableIndex(pszString);
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

tdstNodeInterpret* fn_p_st_PAD2_Function(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    MTH3D_tdstVector stVector;
    unsigned char ucPadNumber;
    tdstGetSetParam stParam;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = stParam.uParam.ucValue;
    if (ucPadNumber > 15)
        ucPadNumber = 0;

    switch (eFuncId)
    {
    case eFunc_PAD2_GetGlobalVector:
        IPT_fn_vGetGlobalVectorForPadNumber(ucPadNumber, &stVector);
        MTH3D_M_vCopyVector(&p_stValue->uParam.stVectorValue, &stVector);
        p_stValue->eType = E_vt_Vector;
        break;
    case eFunc_PAD2_GetHorizontalAxis:
        p_stValue->uParam.lValue = IPT_fn_vGetHAxisForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_PAD2_GetVerticalAxis:
        p_stValue->uParam.lValue = IPT_fn_wGetVAxisForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_PAD2_GetAnalogForce:
        p_stValue->uParam.xValue = IPT_fn_xGetAnalogForceForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_PAD2_GetTrueAnalogForce:
        p_stValue->uParam.xValue = IPT_fn_xGetTrueAnalogForceForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_PAD2_GetRotationAngle:
        p_stValue->uParam.xValue = IPT_fn_xGetRotationAngleForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_PAD2_GetPadSector:
        p_stValue->uParam.lValue = IPT_fn_xGetSectorForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

tdstNodeInterpret* fn_p_st_TXT_Function(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    char* pszString;
    long lNumberOfLines;
    char* pszTempString;
    tdstGetSetParam stParam;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    lNumberOfLines = 0;

    switch (eFuncId)
    {
    case eFunc_TXT_GetNumberOfLines:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pszString = fn_szGetStringFromTextOrStringParam(&stParam);
        pszTempString = pszString;
        while (pszTempString != NULL)
        {
            pszTempString = strstr(pszTempString, "\\l");
            if (pszTempString != NULL)
            {
                lNumberOfLines++;
                pszTempString += strlen("\\l");
                if ((unsigned int)(pszTempString - pszString) >= strlen(pszString))
                    pszTempString = NULL;
            }
        }
        p_stValue->uParam.lValue = lNumberOfLines + 1;
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

extern float acosf(float x);
extern unsigned int IPT_fn_ulGetUniqueValueForHandle(IPT_tdstEntryElement* _hElement);
extern void IPT_fn_vGetJoystickAxesForPadNumber2(unsigned char ucPadNumber, IPT_tdstEntryElement** p_hJoyAxeX, IPT_tdstEntryElement** p_hJoyAxeY);
extern float IPT_fn_xGetAnalogicValue(IPT_tdstEntryElement* _hEntryElement);
extern void IPT_fn_vGetJoystickAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement** p_hJoyAxeX, IPT_tdstEntryElement** p_hJoyAxeY);
extern unsigned char IPT_fn_ucGetFirstValidJoystick(void);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation* _hMatrix);
extern void MAT_M_vSetTranslation(MTH4D_tdstVector* p_stDest, MTH3D_tdstVector* p_stSrc);
extern int fn_iGetActiveMainActors(HIE_tdstSuperObject** pp_SuperObjArray);
extern void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam);
extern void SAV2_fn_vDeletePipelineElement(char* p_szElementName);
extern void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
extern unsigned char SAV2_fn_ucGetNumberOfExistingSave(void);
extern signed char IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
extern signed char IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
extern signed char IPT_fn_cStopFFBEffectWithFade(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime);
extern short fn_wBbDeclareVariable2Monitor(void* p_pvVar, int lType, char* szName, int lFlag);

tdstNodeInterpret* fn_p_stMonitoringSetVariable(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    HIE_tdstSuperObject* p_stResultOwnerPerso;
    long lChannel;
    char* szVarName;
    tdstGetSetParam stValue;
    AI_tdstMind* p_stMind;
    unsigned char ucVarId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    szVarName = fn_szGetStringFromTextOrStringParam(&stValue);
    if (p_stTree->eType == 2)
    {
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &p_stResultOwnerPerso);
    }
    else
    {
        p_stResultOwnerPerso = p_SuperObjPerso;
    }
    p_stMind = p_stResultOwnerPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uParam.ucValue;
    lChannel = fn_wBbDeclareVariable2Monitor((void*)(p_stMind->p_stDsgMem->p_cDsgMemBuffer + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem), 4, szVarName, 1);
    p_stValue->uParam.lValue = lChannel;
    p_stValue->eType = (tdeVariableType)6;
    return p_stTree + 1;
}
