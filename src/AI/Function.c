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

extern char g_szCdRomExePath[];
unsigned long g_ulTypeMode = 0;
static __inline void POS_fn_vGetTranslationVectorInlined(POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_stTrs)
{
	MTH3D_tdstVector *p_stTrans = (MTH3D_tdstVector *)&_hMatrix->stTransformMatrix.stCol_3;
	MTH3D_M_vCopyVector(_p_stTrs, p_stTrans);
}
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stI, MTH3D_tdstVector *_p_stJ, MTH3D_tdstVector *_p_stK);
extern void MAT_fn_vGetRotationVectorBaseI(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stVector);
extern void MAT_fn_vGetRotationVectorBaseJ(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stVector);
extern void MAT_fn_vGetScale(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stScale);
extern void HIE_fn_vUpdateGlobalMatrix(HIE_tdstSuperObject *hSO);

extern MTH3D_tdstVector* GMT_fn_p_stGetCollideMaterialDirectionHandle(GMT_tdxHandleToCollideMaterial hCollideMaterial);
extern MTH_tdxReal GMT_fn_xGetCollideMaterialCoeff(GMT_tdxHandleToCollideMaterial hCollideMaterial);
extern unsigned short GMT_fn_wGetCollideMaterialTypeForAi(GMT_tdxHandleToCollideMaterial hCollideMaterial);

extern HIE_tdstSuperObject *fn_stCollSetGetColliderActor(MS_tdxHandleToCollSet _hCollSet, short _wIndex);

extern void fn_vGetScrollSpeedMatCollided(HIE_tdstSuperObject *p_stSuperObj, MTH3D_tdstVector *p_stVector, unsigned long ulObstacleType, long lMultiTextureIndex);
long WPG_fn_lNumberOfWaypointOfGraph(WP_tdHandleOfGraph hGraph);

extern HIE_tdstSuperObject *fn_hGetNearestActorInSectorWithAnyCustombit(HIE_tdstSuperObject *hMySuperObject, HIE_tdstSuperObject *hSector, unsigned long ulCustomBits, long lFuncId);
extern long FUN_004dd420(HIE_tdstSuperObject *hCharacter);
extern MTH_tdxReal FUN_004dc6e0(void);
extern MTH_tdxReal FUN_004dc6f0(void);

static __inline void MTH4D_vMulMatrix3DVectorWithoutBuffer(MTH3D_tdstVector *VectDest, MTH4D_tdstMatrix *MatA, MTH3D_tdstVector *VectA)
{
    VectDest->xX = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xX,VectA->xX),MTH_M_xMul(MatA->stCol_1.xX,VectA->xY),MTH_M_xMul(MatA->stCol_2.xX,VectA->xZ));
    VectDest->xY = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xY,VectA->xX),MTH_M_xMul(MatA->stCol_1.xY,VectA->xY),MTH_M_xMul(MatA->stCol_2.xY,VectA->xZ));
    VectDest->xZ = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xZ,VectA->xX),MTH_M_xMul(MatA->stCol_1.xZ,VectA->xY),MTH_M_xMul(MatA->stCol_2.xZ,VectA->xZ));
}

static __inline void MTH4D_fn_vMulMatrixVector(MTH3D_tdstVector *VectDest, MTH4D_tdstMatrix *MatA, MTH3D_tdstVector *VectA)
{
    MTH3D_tdstVector VectTmp;

    if (VectA == VectDest)
    {
        MTH3D_M_vCopyVector(&VectTmp, VectA);
        MTH4D_vMulMatrix3DVectorWithoutBuffer(VectDest, MatA, &VectTmp);
    }
    else
    {
        MTH4D_vMulMatrix3DVectorWithoutBuffer(VectDest, MatA, VectA);
    }
}

extern void MAT_fn_vQuatToMatrix(MTH4D_tdstMatrix *p_stMatrix, MTH_tdxReal xX, MTH_tdxReal xY, MTH_tdxReal xZ, MTH_tdxReal xW);
HIE_tdstSuperObject *g_hCharacterMaskedForResearch;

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

GMT_tdxHandleToGameMaterial g_hColMatHit;
extern unsigned long g_ulSpoMask;
extern ACP_tdxBool HIE_bIntersectSegmentWithFirstSuperObject(MTH3D_tdstVector *_p_stVertexA, MTH3D_tdstVector *_p_stVectAB, HIE_tdstSuperObject *hSprObj, MTH3D_tdstVector *_p_stHit, MTH3D_tdstVector *_p_stNormal, HIE_tdstSuperObject **_p_hSprObjHit, struct GMT_tdstCollideMaterial_ **_p_hColMat);

/* 0x004DB6A0 */
void fn_vComputeCollideResult(HIE_tdstSuperObject *hSender)
{
    HIE_tdstSuperObject *hSuperObjectHit;
    SECT_tdxHandleOfElementLstCharacter hCharacterList;
    HIE_tdstSuperObject *hSector1;
    SECT_tdxHandleOfElementLstGraphicInteraction hList;
    HIE_tdstSuperObject *hSector;
    long i;
    struct GMT_tdstCollideMaterial_ *hColMatHit = NULL;
    SECT_tdxHandleOfElementLstActivityInteraction hInterList;
    HIE_tdstSuperObject *hCurrentPerso;

    MTH3D_M_vNullVector(&g_stCollideResultPoint);
    MTH3D_M_vNullVector(&g_stCollideResultVector);
    g_hSuperObjectHit = NULL;
    g_hColMatHit = NULL;
    hSuperObjectHit = NULL;
    hSector = SECT_fn_hResearchInWhatSectorIAm(SECT_hFatherSector, &g_stCollideParameterPoint);
    if (g_ulMode != 1)
    {
        g_ulSpoMask = g_ulOverRideRayTraceSpoMask;
        if (hSector == NULL)
            HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, SECT_hFatherSector, &g_stCollideResultPoint, &g_stCollideResultVector, &g_hSuperObjectHit, &hColMatHit);
        else
        {
            HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hSector, &g_stCollideResultPoint, &g_stCollideResultVector, &g_hSuperObjectHit, &hColMatHit);
            for (i = LST2_M_StaticGetNumberOfElements(&hSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction), hList = LST2_M_StaticGetFirstElement(&hSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction); i > 0; i--, hList = LST2_M_StaticGetNextElement(hList))
            {
                if (hList->cDisplayMode == C_SECT_ModeLookOnly)
                    break;
                hSector1 = hList->hPointerOfSectorSO;
                if (!SECT_fn_bIsThisSectorVirtual(hSector1))
                    HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hSector1, &g_stCollideResultPoint, &g_stCollideResultVector, &g_hSuperObjectHit, &hColMatHit);
            }
        }
        if (g_ulMode == 0)
        {
            g_hColMatHit = hColMatHit;
            return;
        }
    }
    g_ulSpoMask = 0;
    for (hCharacterList = LST2_M_DynamicGetFirstElement(&hSector->hLinkedObject.p_stSector->stListOfCharacters); hCharacterList != NULL; hCharacterList = LST2_M_DynamicGetNextElement(hCharacterList))
    {
        hCurrentPerso = hCharacterList->hPointerOfCharacter;
        if (hCurrentPerso != hSender)
        {
            if ((fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & 0x10) && fn_bf1StandardGameGetIsActive(hCurrentPerso->hLinkedObject.p_stCharacter->h_StandardGame))
            {
                if (HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hCurrentPerso, &g_stCollideResultPoint, &g_stCollideResultVector, &hSuperObjectHit, &hColMatHit))
                {
                    while (hSuperObjectHit != NULL && hSuperObjectHit->ulTypeOfLinkedObject != 2)
                        hSuperObjectHit = HIE_fn_hGetSuperObjectFather(hSuperObjectHit);
                    if (hSuperObjectHit != NULL)
                        g_hSuperObjectHit = hSuperObjectHit;
                }
            }
        }
    }
    for (i = LST2_M_StaticGetNumberOfElements(&hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction), hInterList = LST2_M_StaticGetFirstElement(&hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction); i > 0; i--, hInterList = LST2_M_StaticGetNextElement(hInterList))
    {
        MTH3D_tdstVector stMin, stMax;
        SECT_tdstSector *hSectorObject;

        hSector1 = hInterList->hPointerOfSectorSO;
        hSectorObject = hSector1->hLinkedObject.p_stSector;
        SECT_fn_vGetMinPointInBorder(hSectorObject, &stMin);
        SECT_fn_vGetMaxPointInBorder(hSectorObject, &stMax);
        if (INT_fn_bDetectIntersectSegmentWithBox(&g_stCollideParameterPoint, &g_stCollideParameterVector, &stMin, &stMax, NULL))
        {
            for (hCharacterList = LST2_M_DynamicGetFirstElement(&hSector1->hLinkedObject.p_stSector->stListOfCharacters); hCharacterList != NULL; hCharacterList = LST2_M_DynamicGetNextElement(hCharacterList))
            {
                hCurrentPerso = hCharacterList->hPointerOfCharacter;
                if (hCurrentPerso != hSender)
                {
                    if ((fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & 0x10) && fn_bf1StandardGameGetIsActive(hCurrentPerso->hLinkedObject.p_stCharacter->h_StandardGame))
                    {
                        if (HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hCurrentPerso, &g_stCollideResultPoint, &g_stCollideResultVector, &hSuperObjectHit, &hColMatHit))
                        {
                            while (hSuperObjectHit != NULL && hSuperObjectHit->ulTypeOfLinkedObject != 2)
                                hSuperObjectHit = HIE_fn_hGetSuperObjectFather(hSuperObjectHit);
                            if (hSuperObjectHit != NULL)
                                g_hSuperObjectHit = hSuperObjectHit;
                        }
                    }
                }
            }
        }
    }
    g_hColMatHit = hColMatHit;
}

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

extern int		TEXT_gai_IntParameters[10];

extern float	TEXT_gaf_FloatParameters[10];

#include "MMG/Specif/PC_SNAReloc.h"
#include "AI/Specif/PC_Procedur.h"

unsigned long g_bReInitAllDynamicActors = 0;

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

tdstNodeInterpret *__cdecl fn_p_stCode4LitCentreZDx(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hPerso;
    COL_tdstCollideObject *hGeoObj;
    long                  lZoneNumber;
    MTH3D_tdstVector      stVectorMin,
    stVectorMax;
    ACP_tdxIndex          xMaxPoint,
    xMinPoint;

    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    M_EvalNextParameter( &stParam );
    lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );

    switch( eFuncId )
    {
    case eFunc_LitCentreZDM:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdm, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    case eFunc_LitCentreZDE:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZde, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    case eFunc_LitCentreZDD:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdd, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return(p_stTree);
        break;
    }

    if( hGeoObj )
    {
        switch( *hGeoObj->d_xListOfElementsTypes )
        {
            case GEO_C_xElementSpheres:
            {

                M_Full_GetSetParam_p_stVertex( p_stValue, &hGeoObj->d_stListOfPoints[0] );
            }
            break;

            case GEO_C_xElementAlignedBoxes:
            {

                COL_vGetMinMaxPointOfIndexedAlignedBox( hGeoObj, 0, 0, &xMinPoint, &xMaxPoint );

                COL_vGetPointOfObject( hGeoObj, &stVectorMin, xMinPoint );
                COL_vGetPointOfObject( hGeoObj, &stVectorMax, xMaxPoint );

                MTH3D_M_vMiddleVector( &stVectorMin, &stVectorMin, &stVectorMax );

                M_Full_GetSetParam_p_stVertex( p_stValue, &stVectorMin );
            }
            break;

        default:
            {

                MTH3D_M_vNullVector( &stVectorMin );
                M_Full_GetSetParam_p_stVertex( p_stValue, &stVectorMin );
            }
            break;
        }
    }
    else
    {

        MTH3D_M_vNullVector( &stVectorMin );
        M_Full_GetSetParam_p_stVertex( p_stValue, &stVectorMin );
    }

    return(p_stTree);

}

tdstNodeInterpret *__cdecl fn_p_stCode4LitDimensionZDx(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hPerso;
    COL_tdstCollideObject *hGeoObj;
    long                  lZoneNumber;
    MTH3D_tdstVector      stVectorMin,
    stVectorMax;
    ACP_tdxIndex          xMaxPoint,
    xMinPoint;

    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    M_EvalNextParameter( &stParam );
    lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );

    switch( eFuncId )
    {
    case eFunc_LitDimensionZDM:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdm, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    case eFunc_LitDimensionZDE:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZde, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    case eFunc_LitDimensionZDD:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdd, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    default:
        {

            M_AIFatalError(E_uwAIFatalNotValidFunction);
            return(p_stTree);
            break;
        }
    }

    if( hGeoObj )
    {
        switch( *hGeoObj->d_xListOfElementsTypes )
        {
            case GEO_C_xElementSpheres:
            {
                MTH_tdxReal xRadius;
                COL_fn_vGetInfoFromGeometricSphere(&stVectorMin, &xRadius, hGeoObj);
                MTH3D_M_vSetVectorElements(&stVectorMin, xRadius, xRadius, xRadius);
            }
            break;

            case GEO_C_xElementAlignedBoxes:
            {

                COL_vGetMinMaxPointOfIndexedAlignedBox( hGeoObj, 0, 0, &xMinPoint, &xMaxPoint );

                COL_vGetPointOfObject( hGeoObj, &stVectorMin, xMinPoint );
                COL_vGetPointOfObject( hGeoObj, &stVectorMax, xMaxPoint );

                MTH3D_M_vSetVectorElements(&stVectorMin,
                MTH_M_xAbs(MTH_M_xSub(stVectorMin.xX,stVectorMax.xX)),
                MTH_M_xAbs(MTH_M_xSub(stVectorMin.xY,stVectorMax.xY)),
                MTH_M_xAbs(MTH_M_xSub(stVectorMin.xZ,stVectorMax.xZ)));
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

    M_Full_GetSetParam_p_stVertex( p_stValue, &stVectorMin );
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

tdstNodeInterpret *__cdecl fn_p_stCode4LitPositionZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hPerso;
    COL_tdstCollideObject *hGeoObj;
    long                  lZoneNumber;
    MTH3D_tdstVector      stVectorMin;
    ACP_tdxIndex          xMaxPoint,
                          xMinPoint;

    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    M_EvalNextParameter( &stParam );
    lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );

    switch( eFuncId )
    {
    case eFunc_LitPositionZDM:

          hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdm, (unsigned short)(lZoneNumber-1), hPerso );
          break;

    case eFunc_LitPositionZDE:

          hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZde, (unsigned short)(lZoneNumber-1), hPerso );
          break;

    case eFunc_LitPositionZDD:

          hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdd, (unsigned short)(lZoneNumber-1), hPerso );
          break;

    default:
        {

          M_AIFatalError(E_uwAIFatalNotValidFunction);
          return(p_stTree);
          break;
        }
    }

    if( hGeoObj )
    {
        switch( *hGeoObj->d_xListOfElementsTypes )
        {
        case GEO_C_xElementSpheres:
            M_Full_GetSetParam_p_stVertex( p_stValue, &hGeoObj->d_stListOfPoints[0] );
            return(p_stTree);
            break;

        case GEO_C_xElementAlignedBoxes:

            COL_vGetMinMaxPointOfIndexedAlignedBox ( hGeoObj, 0, 0, &xMinPoint, &xMaxPoint );

            COL_vGetPointOfObject( hGeoObj, &stVectorMin, xMinPoint );

            M_Full_GetSetParam_p_stVertex( p_stValue, &stVectorMin );
            return(p_stTree);
            break;
        }
    }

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

extern void MAT_fn_vSetScale(MAT_tdstTransformation *hMatrix, MTH3D_tdstVector *p_stScale);

/* 0x004DC700 */
tdstNodeInterpret *__cdecl fn_p_stCode4TextAffiche(
    HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam    stParam;
    long ulEvent = 0 ;
    tdstEngineObject              *p_stEngineObject        = NULL ;
    HIE_tdxHandleToSuperObject    p_SuperObjPersoGenerated = NULL ,
    p_SuperObjPersoTreated   = NULL;
    MS_tdxHandleToDynam           h_Dynam                  = NULL ;
    POS_tdstCompletePosition *hPersoGlobalMatrix = NULL;
    tdstTfmtStatus        stStatus;
    MTH3D_tdstVector      stVertex;
    MTH_tdxReal           xPosX = MTH_C_ZERO, xPosY = MTH_C_ZERO, xPosZ = MTH_C_ZERO;
    long                  lPosX, lPosY, lPosZ;
    long                  lStart = 0, lEnd = -1;
    MTH_tdxReal           xxPosX, xxPosY, xxPosZ;
    unsigned long         ulTimer = 0, ulDeltaTimer = 0;
    unsigned long         ulDelay;
    char                 *p_szString = NULL, szCopy[600];
    unsigned char         ucPersoId, ucNumberOfCurrentTextAffiche = 0, ucDelayId;
    short                 wPositionInString = 0;
    ACP_tdxBool bFirstTime  = TRUE ;
    unsigned char ucDestinationViewport = 0xFF;
    unsigned char ucViewPortIndex = 4;

    if (M_eFuncIdInterpret(p_stTree-1) == eFunc_MJTextAffiche)
    {
        M_EvalNextParameter(&stParam);
        ucDestinationViewport = M_GetSetParam_ucValue(&stParam);
        if (ucDestinationViewport == 0)
        {
            ucDestinationViewport = 0xFF;
            ucViewPortIndex = 4;
        }
        else
        {
            ucDestinationViewport--;
            if (ucDestinationViewport >= 4)
            {
                ucDestinationViewport = 3;
                ucViewPortIndex = ucDestinationViewport;
            }
            else
                ucViewPortIndex = ucDestinationViewport;
        }
    }

    ucPersoId = (unsigned char) M_ucVarIdInterpret(p_stTree);
    M_EvalNextParameter(&stParam);
    p_SuperObjPersoTreated = M_GetSetParam_p_stEngineObjValue(&stParam) ? M_GetSetParam_p_stSupObjValue(&stParam) : NULL;

    M_EvalNextParameter(&stParam);
    p_stEngineObject = M_GetSetParam_p_stEngineObjValue(&stParam);

    M_EvalNextParameter(&stParam);
    MTH3D_M_vGetVectorElements( &xxPosX, &xxPosY, &xxPosZ, &M_GetSetParam_stVectorValue(&stParam));
    lPosX = (long)xxPosX;
    lPosY = (long)xxPosY;
    lPosZ = (long)xxPosZ;

    M_EvalNextParameter(&stParam);
    p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
    if (p_szString == NULL)
        p_szString = "No Text";

    if ( *p_szString == '/' && *(p_szString+1) == '-' )
    {
        char *szCur ;
        long i ;

        i = 0 ;
        szCur = p_szString + 2 ;
        switch ( *szCur )
        {
        case 'W' :
        case 'w' :
            TFMT_vUpdateSpacingTable(szCur+1);
            break ;

        case 'Z' :
        case 'z' :
            TFMT_vUpdateScaleTable(szCur+1);
            break ;
        }
        M_Full_GetSetParam_Integer(p_stValue, ulEvent );
        return fn_p_stSkipThisArgument(p_stTree) ;
    }

    strcpy(szCopy, p_szString);

    {
        char	*psz_Temp, *psz_Copy;
        int		i_Num;
        char	asz_Num[20];

        psz_Copy = szCopy;
        psz_Temp = p_szString;
        while(*psz_Temp)
        {
            if(psz_Temp[0] == '/')
            {
                if(psz_Temp[1] == '%')
                {
                    switch(psz_Temp[2])
                    {
                    case 'i':
                    case 'I':
                        i_Num = atoi(psz_Temp + 3);
                        _itoa(TEXT_gai_IntParameters[i_Num], asz_Num, 10);
                        strcpy(psz_Copy, asz_Num);
                        psz_Copy += strlen(asz_Num);
                        while(*psz_Temp != ':')
                            psz_Temp++;
                        psz_Temp++;
                        continue;
                        break;

                    case 'f':
                    case 'F':
                        i_Num = atoi(psz_Temp + 3);
                        sprintf(asz_Num, "%.3f", TEXT_gaf_FloatParameters[i_Num]);
                        strcpy(psz_Copy, asz_Num);
                        psz_Copy += strlen(asz_Num);
                        while(*psz_Temp != ':')
                            psz_Temp++;
                        psz_Temp++;
                        continue;
                        break;
                    }
                }
            }
            *psz_Copy++ = *psz_Temp++;
        }
        *psz_Copy = 0;
        p_szString = szCopy ;
    }

    ucDelayId = (unsigned char) M_ucVarIdInterpret(p_stTree);
    M_EvalNextParameter(&stParam);
    ulDelay = M_GetSetParam_ulValue(&stParam);

    if ( p_SuperObjPersoTreated != NULL )
    {
        ucNumberOfCurrentTextAffiche = TFMT_ucNumberOfCurrentTextAffiche( p_SuperObjPersoTreated );

        wPositionInString = g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].wCurrentLetterInString;

        bFirstTime = g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].bFirstInit;
        ulEvent = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulEvent;

        if ( wPositionInString >= (short)strlen(p_szString) )
        {
            M_Full_GetSetParam_Integer(p_stValue, ulEvent );
            return(p_stTree);
        }
    }

    if (p_SuperObjPersoTreated==NULL)
    {
        MTH3D_M_vFillVector( &stVertex, MTH_C_ONE );

        if (p_stEngineObject!= NULL)
        {
            if (fn_ucIsAnAlwaysModel(p_stEngineObject))
            {
                POS_tdstCompletePosition stMatrix;
                int otObjectModelType = M_ObjectGetModelType(p_stEngineObject);

                POS_fn_vSetIdentityMatrix(&stMatrix);
                POS_fn_vSetTranslationVector(&stMatrix, &stVertex);

                p_SuperObjPersoGenerated = fn_p_stAllocateAlways(otObjectModelType, gp_stDynamicWorld, p_SuperObjPerso, 0, &stMatrix);

                if ( p_SuperObjPersoGenerated != NULL )
                {
                    register unsigned long ulTmpDelay = ulDelay;

                    p_SuperObjPersoGenerated->ucSuperImposedOnWhichViewport = ucDestinationViewport;
                    fn_v3dDataSetFlagEndState(M_GetMSHandle(p_SuperObjPersoGenerated,3dData),TRUE);

                    ucNumberOfCurrentTextAffiche = TFMT_ucSetNumber4CurrentTextAffiche();

                    ulTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
                    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].ulTimer = ulTimer;

                    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].ulCurrentDelay = ulDelay;

                    gp_SuperObjPersoGenerated[ucNumberOfCurrentTextAffiche] = p_SuperObjPersoGenerated;

                    M_Full_GetSetParam_Perso(&stParam, p_SuperObjPersoGenerated);
                    ucPersoId = fn_ucSetDsgVar(ucPersoId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);

                    if ( !ulDelay )
                    {
                        wPositionInString = -1;
                        ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                        wPositionInString = strlen(p_szString);
                    }
                    else
                    {
                        ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                    }

                    if( ulDelay != ulTmpDelay )
                    {
                        if((int) ulDelay < 0)
                            ulDelay = -((int)ulDelay);
                        else
                            g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay = ulDelay;
                    }

                    TEXT_vComputeLengthOgString(p_szString,&stStatus);

                    h_Dynam = M_GetMSHandle(p_SuperObjPersoGenerated,Dynam);

                    hPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPersoGenerated);

                    if(TEXT_gc_ViewportFixed)
                    {
                        MTH3D_tdstVector stScale;

                        stScale.xX = g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex].dwWidth / 640.0f;
                        stScale.xY = 1.0f;
                        stScale.xZ = g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex].dwHeight / 480.0f;

                        HIE_fn_SO_vSetSuperimposedFlag(p_SuperObjPersoGenerated);
                        xPosY = MTH_M_xDiv( lPosY, MTH_M_xConstFloatToReal(1000.0f)) ;
                        xPosZ = MTH_M_xDiv( lPosZ, MTH_M_xConstFloatToReal(1000.0f) );
                        if ( stStatus.cJustificationMode == 'c' )
                        {
                            xPosX = MTH_M_xDiv( MTH_M_xConstFloatToReal(500.0f), MTH_M_xConstFloatToReal(1000.0f) );
                            GLI_vGet3DVertexFromScreenPos( &g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex], &stVertex, xPosX, xPosY, xPosZ);
                            stVertex.xX = (stVertex.xX - stStatus.xScreenWidth * 0.5f) * stScale.xX;
                        }
                        else
                        {
                            xPosX = MTH_M_xDiv( lPosX, MTH_M_xConstFloatToReal(1000.0f) ) ;
                            GLI_vGet3DVertexFromScreenPos( &g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex], &stVertex, xPosX, xPosY, xPosZ);
                        }
                        MAT_fn_vSetScale(hPersoGlobalMatrix, &stScale);
                    }
                    else
                    {
                        HIE_fn_SO_vClearSuperimposedFlag(p_SuperObjPersoGenerated);
                        stVertex.xX = xxPosX;
                        stVertex.xY = xxPosY;
                        stVertex.xZ = xxPosZ;
                    }

                    POS_fn_vSetTranslationVector(hPersoGlobalMatrix, &stVertex);
                    if ( h_Dynam )
                    {
                        DNM_tdstDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
                        MEC_vInitTranslation( p_stDynamics, p_SuperObjPersoGenerated, &stVertex );
                    }

                    HIE_fn_vComputeNewRelativeMatrix(p_SuperObjPersoGenerated);

                    PLA_fn_vRefreshGlobalMatrixUnderCharacter(p_SuperObjPersoGenerated);

                }
            }
        }
    }
    else
    {
        {
            ulTimer      = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulTimer;
            ulDeltaTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount-ulTimer;

            p_SuperObjPersoGenerated = p_SuperObjPersoTreated;
            bFirstTime               = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].bFirstInit;

            if ( ulDeltaTimer>=ulDelay)
            {
                unsigned long ulTmpDelay = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay;
                ulDelay = ulTmpDelay;

                if (!ulDelay)
                {
                    while( (wPositionInString<(short)strlen(p_szString)) && (!ulDelay) )
                    {
                        ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                    }
                }
                else
                {
                    ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                }
                g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;

                if( ulDelay != ulTmpDelay )
                {
                    if((int) ulDelay < 0)
                        ulDelay = -((int)ulDelay);
                    else
                        g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay = ulDelay;
                }
                g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            }
            else
            {
                if (ulEvent)
                {
                    register unsigned long  ulTmpDelay = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay;
                    unsigned long  ulCptDelay = ulTmpDelay;

                    ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulCptDelay);
                    if( ulCptDelay != ulTmpDelay )
                    {
                        if((int) ulCptDelay < 0)
                            ulCptDelay = -((int)ulCptDelay);
                        else
                            g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay = ulCptDelay;
                        ulDelay = ulCptDelay;
                    }
                }
            }
        }
    }

    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].bFirstInit             = bFirstTime;
    g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulEvent                = ulEvent;
    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].wCurrentLetterInString = wPositionInString;

    M_Full_GetSetParam_Integer( &stParam, ulDelay );
    ucDelayId = fn_ucSetDsgVar(ucDelayId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);

    M_Full_GetSetParam_Integer(p_stValue, ulEvent);
    return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stCode4PointsDair(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	MTH_tdxReal		xValue = MTH_C_ZERO;
	MTH_tdxReal     xNumberOfAirPoints;
	MTH_tdxReal     xSign = MTH_C_ONE;
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

    switch (eFuncId)
    {
    case eFunc_LitPointsDair:
        xValue = stExtendDatas4Ray.xAirPoints4Ray;
        break;

    case eFunc_LitPointsDairMax:
        xValue = stExtendDatas4Ray.xAirPointsMax4Ray;
        break;

    case eFunc_EnleveEtLitPointsDair:
        xSign = MTH_C_MinusONE;

    case eFunc_AjouteEtLitPointsDair:
        {

            M_EvalNextParameter( &stParam );
            xNumberOfAirPoints = MTH_M_xMul(xSign, M_ReturnParam_xValue( &stParam ));

            xValue = MTH_M_xAdd(stExtendDatas4Ray.xAirPoints4Ray, xNumberOfAirPoints);

            if (MTH_M_bGreater(xValue, stExtendDatas4Ray.xAirPointsMax4Ray))
                xValue = stExtendDatas4Ray.xAirPointsMax4Ray;
            else if (MTH_M_bLessZero(xValue))
                xValue = MTH_C_ZERO;

            stExtendDatas4Ray.xAirPoints4Ray = xValue;
        }
        break;

    case eFunc_EnleveEtLitPointsDairMax:
        xSign = MTH_C_MinusONE;

    case eFunc_AjouteEtLitPointsDairMax:
        {

            M_EvalNextParameter( &stParam );
            xNumberOfAirPoints = MTH_M_xMul(xSign, M_ReturnParam_xValue( &stParam ));

            xValue = MTH_M_xAdd(stExtendDatas4Ray.xAirPointsMax4Ray, xNumberOfAirPoints);

            if (MTH_M_bLessZero(xValue))
                xValue = MTH_C_ZERO;
            if (MTH_M_bLess(xValue, stExtendDatas4Ray.xAirPoints4Ray))
                stExtendDatas4Ray.xAirPoints4Ray = xValue;

            stExtendDatas4Ray.xAirPointsMax4Ray = xValue;
        }
        break;

		default:
			  return(p_stTree);
		  break;
  }

  M_Full_GetSetParam_Float(p_stValue, xValue );
  return(p_stTree);
}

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

void fn_vInternGetZDxCenter(
    HIE_tdstSuperObject *_hCharacter,
    GMT_tdxMask _xMask,
    unsigned char _ucZoneType,
    ACP_tdxBool _bInGlobalCoordinates,
    MTH3D_tdstVector *_p_stReturnVector
)
{
    long lI, lMax;
    ACP_tdxHandleOfObject hGeoObj;
    ACP_tdxBool bFoundOne = 0;

    lMax = fn_lGetZdxListNumberOfElements(_ucZoneType, _hCharacter);
    for ( lI = 0; lI < lMax; lI ++ )
    {
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(_ucZoneType, (unsigned short)lI, _hCharacter);
        if ( hGeoObj && fn_hIsTypeExistsInGeoObj(hGeoObj, _xMask) && fn_hIsThisZoneActive(_hCharacter, _ucZoneType, (unsigned char) lI) )
        {
            if ( (bFoundOne = fn_vGetZoneCenter(hGeoObj, _p_stReturnVector)) != 0 )
            {
                if ( _bInGlobalCoordinates )
                {
                    MAT_fn_vApplyOnVertex(_p_stReturnVector,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter),_p_stReturnVector);
                }
                else
                {
                    MTH3D_tdstVector stScale;
                    POS_tdstCompletePosition *hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter);

                    if ( MAT_M_bTransformHasScale(hGlobalMatrix) )
                    {
                        MAT_fn_vGetScale(hGlobalMatrix, &stScale);
                        MTH3D_M_vMulVectorASM(_p_stReturnVector, &stScale, _p_stReturnVector);
                    }
                }
                break;
            }
        }
    }

    if ( !bFoundOne )
    {
		PCS_tdxHandleToPhysicalCollSet hPhysicalCollideSet;
        CHN_tdxHandleToChannel hChannel;

        HIE_tdstSuperObject *hModule;

        hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(_hCharacter,3dData));
        while (hChannel)
        {
            hModule = hChannel->hSupObject;
            if
            (
                hModule
                && ( (HIE_fn_ulGetSuperObjectType(hModule) & (HIE_C_ulPO | HIE_C_ulPO_Mirror)) )

                && ( ! ( HIE_M_xGetSuperObjectMember(hModule, ulFlags) & HIE_C_Flag_ulHidden ) )
            )
            {
				hPhysicalCollideSet = PO_fn_hGetCollideSet( (PO_tdxHandleToPhysicalObject)HIE_fn_hGetSuperObjectObject(hModule) );
                switch ( _ucZoneType )
                {
                case C_ucTypeZde:
                    hGeoObj = PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdd:
                    hGeoObj = PCS_fn_hGetZddGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdr:
                    hGeoObj = PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdm:
                    hGeoObj = PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                default:
                    hGeoObj = NULL;
                    break;
                }
                if ( hGeoObj && fn_hIsTypeExistsInGeoObj(hGeoObj, _xMask) && ( (bFoundOne = fn_vGetZoneCenter(hGeoObj, _p_stReturnVector)) != 0) )
                {
                    POS_tdstCompletePosition stGlobToPerso;

                    MAT_fn_vApplyOnVertex(_p_stReturnVector,HIE_fn_hGetSuperObjectGlobalMatrix(hModule),_p_stReturnVector);
                    if ( !_bInGlobalCoordinates )
                    {
                        MAT_fn_vInvert(&stGlobToPerso,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter));
                        MAT_fn_vApplyOnVertex(_p_stReturnVector,&stGlobToPerso,_p_stReturnVector);
                    }

                    break;
                }
            }
            hChannel = hChannel->p_stNextActiveChannel;
        }
    }
}

ACP_tdxBool __cdecl fn_vGetZoneCenter(COL_tdstCollideObject *_hGeoObj, MTH3D_tdstVector *_hZoneCenter)
{
    ACP_tdxBool bZoneIsValid;
    ACP_tdxIndex *p_xListOfTypes = _hGeoObj->d_xListOfElementsTypes;

    switch (*p_xListOfTypes)
    {

    case GEO_C_xElementSpheres:
        {
            MTH_tdxReal xRadius;

            COL_fn_vGetInfoFromGeometricSphere(_hZoneCenter, &xRadius, _hGeoObj);
            bZoneIsValid = 1;
        }
        break;

    case GEO_C_xElementAlignedBoxes:
        {
            ACP_tdxIndex xMin, xMax;
            MTH3D_tdstVector stMin, stMax;

            COL_vGetMinMaxPointOfIndexedAlignedBox(_hGeoObj, 0, 0, &xMin, &xMax);
            COL_vGetPointOfObject(_hGeoObj, &stMin, xMin);
            COL_vGetPointOfObject(_hGeoObj, &stMax, xMax);

            MTH3D_M_vAddVector(_hZoneCenter, &stMin, &stMax);
            MTH3D_M_vMulScalarVector(_hZoneCenter, MTH_C_Inv2, _hZoneCenter);
            bZoneIsValid = 1;
        }
        break;

    default:
        bZoneIsValid = 0;
        break;
    }
    return bZoneIsValid;
}

tdstNodeInterpret *__cdecl fn_p_stGraphFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    WP_tdHandleOfGraph    hGraph;
    long                  lValue;
    long                  lWeight;
    unsigned long         ulNewCaps;
    WP_tdhWayPoint        hWayPoint1, hWayPoint2;

    p_stTree   = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph     = M_GetSetParam_GraphValue(p_stValue);
    p_stTree   = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
    p_stTree   = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);

    if (hGraph == NULL)
    {
        if (eFuncId == eFunc_ReseauLitCapaciteLiaisonDansGraph)
        {
            M_Full_GetSetParam_Caps(p_stValue, (unsigned long)0);
        }
        else
        {
            M_Full_GetSetParam_Integer(p_stValue, -1);
        }
        return(p_stTree);
    }

    switch (eFuncId)
    {
    case eFunc_ReseauLitCapaciteLiaisonDansGraph:
        if (WPG_fn_lGetLinkCapabilities(hGraph, hWayPoint1, hWayPoint2, &ulNewCaps) == -1)
        {
            M_Full_GetSetParam_Caps(p_stValue, (unsigned long)0);
        }
        else
        {
            M_Full_GetSetParam_Caps(p_stValue, ulNewCaps);
        }
        return(p_stTree);

    case eFunc_ReseauChangeCapaciteLiaisonDansGraph:
        p_stTree  = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        ulNewCaps = M_GetSetParam_CapsValue(p_stValue);
        p_stTree  = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lValue    = M_GetSetParam_lValue(p_stValue);
        lValue    = WPG_fn_lChangeLinkCapabilities(hGraph, hWayPoint1, hWayPoint2, ulNewCaps, lValue);
        M_Full_GetSetParam_Integer(p_stValue, lValue);
        return(p_stTree);

    case eFunc_ReseauLitPoidsLiaisonDansGraph:
        if (WPG_fn_lGetLinkWeight(hGraph, hWayPoint1, hWayPoint2, &lWeight) == -1)
        {
            M_Full_GetSetParam_Integer(p_stValue, -1);
        }
        else
        {
            M_Full_GetSetParam_Integer(p_stValue, lWeight);
        }
        return(p_stTree);

    case eFunc_ReseauChangePoidsLiaisonDansGraph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lWeight  = M_GetSetParam_lValue(p_stValue);
        lValue   = WPG_fn_lChangeLinkWeight(hGraph, hWayPoint1, hWayPoint2, lWeight);
        M_Full_GetSetParam_Integer(p_stValue, lValue);
        return(p_stTree);

    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stGraphToWayFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_           eFuncId;
    void                     *h_MSWay;
    WP_tdHandleOfGraph        hGraph;
    long                      lValue;
    struct tdstEngineObject_ *hEngineObj;
    char                      bIsCircular;
    WP_tdHandleOfGraph        hPath;
    WP_tdhWayPoint            hWayPoint1, hWayPoint2;
    WP_tdhGraphNode           hCurrentNode;
    unsigned long             ulPersoCapability;
    HIE_tdstSuperObject      *hNewSuperObjPerso;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_MSWay = M_GetMSHandle(hNewSuperObjPerso, MSWay);

    M_EvalNextParameter(p_stValue);
    hGraph = M_GetSetParam_GraphValue(p_stValue);

    bIsCircular = 0;

    switch (eFuncId)
    {
    case eFunc_ReseauCheminLePlusCourt:
        M_EvalNextParameter(p_stValue);
        hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
        M_EvalNextParameter(p_stValue);
        hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);

        if (h_MSWay == NULL || hGraph == NULL)
        {
            M_Full_GetSetParam_Integer(p_stValue, 0L);
            return(p_stTree);
        }

        hEngineObj        = M_GetEngineObject(hNewSuperObjPerso);
        ulPersoCapability = fn_ulGetCapabilities(hEngineObj);
        hPath             = WPG_fn_lShortestPath(hGraph, hWayPoint1, hWayPoint2, ulPersoCapability);

        if (hPath != NULL)
        {
            MSWay_fn_vSetPath(h_MSWay, hPath, 0);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        }
        else
        {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }

        M_Full_GetSetParam_Integer(p_stValue, lValue);
        return(p_stTree);

    case eFunc_NetworkBuildOrderedPathCircular:
        bIsCircular = 1;
    case eFunc_NetworkBuildOrderedPath:
        {
            M_EvalNextParameter(p_stValue);
            hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);

            if (h_MSWay == NULL || hGraph == NULL)
            {
                M_Full_GetSetParam_Integer(p_stValue, 0L);
                return(p_stTree);
            }

            hPath = WPG_fn_lBuildOrderedPath(hGraph, hWayPoint1, bIsCircular, 0);

            if (hPath != NULL)
            {
                MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
                lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
            }
            else
            {
                MSWay_fn_vDesinitPath(h_MSWay);
                lValue = 0;
            }

            M_Full_GetSetParam_Integer(p_stValue, lValue);
            return(p_stTree);
        }

    case eFunc_NetworkBuildRandomCircularPath:
        bIsCircular = 1;
    case eFunc_NetworkBuildRandomPath:
        {
            M_EvalNextParameter(p_stValue);
            hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);

            if (h_MSWay == NULL || hGraph == NULL)
            {
                M_Full_GetSetParam_Integer(p_stValue, 0L);
                return(p_stTree);
            }

            hPath = WPG_fn_lBuildRandomPath(hGraph, hWayPoint1, bIsCircular);

            if (hPath != NULL)
            {
                MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
                lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
            }
            else
            {
                MSWay_fn_vDesinitPath(h_MSWay);
                lValue = 0;
            }
            M_Full_GetSetParam_Integer(p_stValue, lValue);
            return(p_stTree);
        }

    case eFunc_NetworkAllocateGraphToMSWayCircular:
        bIsCircular = 1;
    case eFunc_NetworkAllocateGraphToMSWay:
        {
            if (h_MSWay == NULL || hGraph == NULL)
            {
                M_Full_GetSetParam_Integer(p_stValue, 0);
                return(p_stTree);
            }

            hCurrentNode = LST2_M_DynamicGetFirstElement(&hGraph->m_hListOfNode);

            hPath = WPG_fn_lBuildOrderedPath(hGraph, hCurrentNode->m_hWayPoint, bIsCircular, 0);

            if (hPath != NULL)
            {
                MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
                lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
            }
            else
            {
                MSWay_fn_vDesinitPath(h_MSWay);
                lValue = 0;
            }

            M_Full_GetSetParam_Integer(p_stValue, lValue);
            return(p_stTree);
        }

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

tdstNodeInterpret *__cdecl fn_p_stGetSituationOnRail(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_				eFuncId=M_eFuncIdInterpret(p_stTree-1);
    HIE_tdxHandleToSuperObject	hNewPerso;
    tdstGetSetParam			stParam;
    MTH_tdxReal					xDist;
    MS_tdxHandleToMSWay			h_MSWay;
    long						lCurrentIndex;
    long						lNbWp;
    WP_tdhWayPoint				hWayPoint;
    long						lValue=0;
    MTH3D_tdstVector			stWpPosition;
    MTH3D_tdstVector			stPersoPosition;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewPerso);

    M_EvalNextParameter(&stParam);
    xDist = M_GetSetParam_xValue(&stParam);

    h_MSWay = M_GetMSHandle(hNewPerso, MSWay);
    if ( h_MSWay == NULL)
    {
        M_Full_GetSetParam_Integer(p_stValue, -1 );
        return (p_stTree);
    }

    lNbWp = MSWay_fn_lGetNumberWayPointInPath(h_MSWay);

    lCurrentIndex = MSWay_fn_lGetCurrentIndexInPath(h_MSWay);

    if (lCurrentIndex == 1)
    {
        lValue = 1;

        hWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,0);
    }
    else
    {
        if (lCurrentIndex == (lNbWp -1))
        {
            lValue = 2;

            hWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex);
        }
        else
        {
            M_Full_GetSetParam_Integer(p_stValue, 0 );
            return (p_stTree);
        }

    }

    if (MTH_M_bEqualZero(xDist))
        xDist = WP_fnx_WayPoint_GetRadius(hWayPoint);

    POS_fn_vGetTranslationVectorInlined(HIE_fn_hGetSuperObjectMatrix(hNewPerso), &stPersoPosition);

    WP_fnv_WayPoint_GetVertex(hWayPoint, &stWpPosition);

    if (
    (!MTH3D_M_bEqualVector(&stWpPosition, &stPersoPosition))
    &&
    MTH_M_bLess(MTH3D_M_xVectorGap(&stWpPosition, &stPersoPosition), xDist)
    )
    {
        M_Full_GetSetParam_Integer(p_stValue, lValue);
    }
    else
    {
        M_Full_GetSetParam_Integer(p_stValue, 0 );
    }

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

tdstNodeInterpret *fn_p_stGetScrollSpeed(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	MTH3D_tdstVector stVector;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	if (eFuncId == eFunc_GetScrollSpeed)
	{
		M_EvalNextParameter(&stParam);
		fn_vGetScrollSpeedMatCollided(hNewSuperObjPerso, &stVector, M_GetSetParam_ulValue(&stParam), -1);
		M_Full_GetSetParam_p_stVertex(p_stValue, &stVector);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

tdstNodeInterpret *fn_p_stMTGetScrollSpeed(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	unsigned long ulObstacleType;
	MTH3D_tdstVector stVector;
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_MTGetScrollSpeed)
	{
		M_EvalNextParameter(&stParam);
		ulObstacleType = M_GetSetParam_ulValue(&stParam);
		M_EvalNextParameter(&stParam);
		fn_vGetScrollSpeedMatCollided(p_SuperObjPerso, &stVector, ulObstacleType, M_GetSetParam_lValue(&stParam));
		M_Full_GetSetParam_p_stVertex(p_stValue, &stVector);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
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

HIE_tdstSuperObject *fn_hGetNearestActorInSectorWithAnyCustombit(
  HIE_tdstSuperObject *_hMe,
  HIE_tdstSuperObject *_hSector,
  unsigned long _ulFilterCustomBits,
  long _lFuncId
)
{
	SECT_tdxHandleOfElementLstCharacter hCharacterElement;
	HIE_tdstSuperObject			*hCharacterSO=NULL;
	HIE_tdstSuperObject			*hCloserSO=NULL;
	MTH_tdxReal							xBestDist= 3.4028220466e38f;
	int									i;
	MTH_tdxReal							xTmp;
	MTH3D_tdstVector					stMyPosition,stActorsPosition;

	POS_fn_vGetTranslationVector( HIE_fn_hGetSuperObjectGlobalMatrix( _hMe), &stMyPosition );

	SECT_M_ForEachCharListInSector(_hSector, hCharacterElement, i)
	{
		hCharacterSO = SECT_GetCharacterInList( hCharacterElement );

		if ( hCharacterSO != _hMe && !FUN_004dd420(hCharacterSO) )
		{
			unsigned long ulCustomBits;

			switch ( _lFuncId )
			{
			case 0x8f:
				ulCustomBits = fn_ulStandardGameGetAICustomBits(M_GetMSHandle(hCharacterSO,StandardGame));
				break;
			default:
				ulCustomBits = fn_ulStandardGameGetCustomBits(M_GetMSHandle(hCharacterSO,StandardGame));
				break;
			}

			if ( (ulCustomBits & _ulFilterCustomBits) != 0 )
			{

				POS_fn_vGetTranslationVector( HIE_fn_hGetSuperObjectGlobalMatrix( hCharacterSO ), &stActorsPosition );

				xTmp = MTH3D_M_xVectorGapSqr(&stActorsPosition, &stMyPosition);
				if ( MTH_M_bLess(xTmp, xBestDist)
					&& (MTH_M_bGreater(xTmp, FUN_004dc6e0()) || MTH_M_bLess(MTH_M_xAbs(FUN_004dc6e0()), MTH_M_xConstFloatToReal(0.001f)))
					&& (MTH_M_bLess(xTmp, FUN_004dc6f0()) || MTH_M_bLess(MTH_M_xAbs(FUN_004dc6f0()), MTH_M_xConstFloatToReal(0.001f))) )
				{
					xBestDist = xTmp;
					hCloserSO = hCharacterSO;
				}
			}
		}
	}
  return hCloserSO;
}

tdstNodeInterpret *__cdecl fn_p_stGetNearestActorInCurrentSector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    tdstGetSetParam    stParam;
    unsigned long         ulCustomBitValue;
    HIE_tdstSuperObject  *hCurrentSectorPerso;
    HIE_tdstSuperObject  *hCloserSO = NULL;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter( &stParam );

    ulCustomBitValue = M_ReturnParam_lValue(&stParam);

    hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector( M_GetMSHandle( hNewSuperObjPerso, SectInfo ) );

    hCloserSO = fn_hGetNearestActorInSectorWithAnyCustombit(
                hNewSuperObjPerso,
                hCurrentSectorPerso,
                ulCustomBitValue,
                eFuncId
                );

    M_Full_GetSetParam_Perso(p_stValue, hCloserSO);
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

/* 0x004E05C0 */
tdstNodeInterpret* fn_p_stFunctTurnToPosition(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	HIE_tdstSuperObject* hNewSuperObjPerso;
	MAT_tdstTransformation* hMatrix;
	MAT_tdstTransformation stInvMatrix;
	MS_tdxHandleToDynam hDynam;
	MTH3D_tdstVector stVect, stPosition, stTemp;
	MTH3D_tdstVector stDir;
	MTH3D_tdstVector stXvect, stYvect, stZvect;
	MTH_tdxReal xValue, xAngle, xCos, xSin;
	unsigned long ulCurrentBits;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
	hMatrix = hNewSuperObjPerso->hGlobalMatrix;
	MAT_fn_vInvertRotation(&stInvMatrix, hMatrix);
	hDynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	stVect = M_GetSetParam_stVectorValue(&stParam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	xValue = MTH_M_xDegToRad(M_GetSetParam_xValue(&stParam));
	MTH3D_M_vSetBaseKVector(&stZvect);
	MTH3D_M_vSetVectorElements(&stDir, 0.0f, -1.0f, 0.0f);
	POS_fn_vGetTranslationVector(hMatrix, &stPosition);
	MTH3D_M_vSubVector(&stTemp, &stVect, &stPosition);
	MAT_fn_vApplyOnVector(&stTemp, &stInvMatrix, &stTemp);
	stTemp.xZ = 0.0f;
	MTH3D_M_vQuickNormalizeVector(&stTemp, &stTemp);
	xCos = MTH3D_M_xDotProductVector(&stTemp, &stDir);
	if (xCos > 1.0f)
		xCos = 1.0f;
	else if (xCos < -1.0f)
		xCos = -1.0f;
	xAngle = (float)acos(xCos);
	if (MTH_M_bLessZero(MTH_M_xMulSubMul(stDir.xX, stTemp.xY, stDir.xY, stTemp.xX)))
		xAngle = MTH_M_xNeg(xAngle);
	if (xAngle > xValue)
	{
		xAngle = xValue;
		xCos = MTH_M_xCos(xAngle);
	}
	else if (MTH_M_xNeg(xValue) > xAngle)
	{
		xAngle = MTH_M_xNeg(xValue);
		xCos = MTH_M_xCos(xAngle);
	}
	xSin = MTH_M_xSin(xAngle);
	MTH3D_M_vSetVectorElements(&stXvect, xCos, xSin, 0.0f);
	MTH3D_M_vSetVectorElements(&stYvect, -xSin, xCos, 0.0f);
	MAT_fn_vRotateVector(&stXvect, hMatrix, &stXvect);
	MAT_fn_vRotateVector(&stYvect, hMatrix, &stYvect);
	MAT_fn_vRotateVector(&stZvect, hMatrix, &stZvect);
	MAT_fn_vSetRotationVectors(hMatrix, &stXvect, &stYvect, &stZvect);
	HIE_fn_vValidateGlobalMatrix(hNewSuperObjPerso);
	HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
	if (hNewSuperObjPerso->ulTypeOfLinkedObject != 2 || (((ulCurrentBits = fn_ulStandardGameGetCustomBitsSO(hNewSuperObjPerso)) & GAM_C_CustBitNeedModuleMatrices) && (!hDynam || (ulCurrentBits & GAM_C_CustBitNoMechanic))))
		HIE_fn_vRefreshHierarchy(hNewSuperObjPerso);
	if (hDynam)
		MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hMatrix);
	M_Full_GetSetParam_Float(p_stValue, xAngle * 57.29578f);
	return p_stTree;
}

/* 0x004E0B30 */
tdstNodeInterpret *__cdecl fn_p_stGetDTFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    M_Full_GetSetParam_Float(p_stValue, MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime));
    return (p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stGetNormalCollideVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    MTH3D_tdstVector     stNormalVector;
    DNM_tdstReport      *p_stDynamReport;
    DNM_tdstObstacle    *p_stObstacle = NULL;
    HIE_tdstSuperObject *hNewSuperObjPerso;
    tdstGetSetParam      stParam;
    unsigned char        ucVarId;
    AI_tdstMind         *p_stMind;
    MTH_tdxReal          xTmp;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MTH3D_M_vNullVector(&stNormalVector);

    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);

    switch ( eFuncId )
    {
    case eFunc_GetNormalCollideVector2:
        {
            long lWhichObstacle;
            M_EvalNextParameter(p_stValue);
            lWhichObstacle = M_GetSetParam_lValue(p_stValue);
            switch ( lWhichObstacle )
            {
            default:
                M_Full_GetSetParam_p_stVertex(p_stValue, &stNormalVector);
                return p_stTree;
                break;

            case 0:
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                break;

            case 1:
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                break;

            case 2:
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                break;

            case 3:
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                break;

            case 4:
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                break;

            case 5:
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                break;
            }
            M_Full_GetSetParam_p_stVertex(p_stValue, DNM_M_p_stObstacleGetNorm(p_stObstacle));
        }
        return p_stTree;
        break;

    case eFunc_GetNormalCollideVector:
    case eFunc_GetNormalSlopeVector:
    case eFunc_GetNormalSlopeVectorAndAngle:
        {
            unsigned long ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);
            if ( (ulSurfState & AI_C_WOT_ulMobile) == AI_C_WOT_ulMobile )
            {
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & AI_C_WOT_ulGround) == AI_C_WOT_ulGround )
            {
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & AI_C_WOT_ulWall) == AI_C_WOT_ulWall )
            {
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & AI_C_WOT_ulWater) == AI_C_WOT_ulWater )
            {
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & AI_C_WOT_ulCeiling) == AI_C_WOT_ulCeiling )
            {
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( ulSurfState == AI_C_WOT_ulNoObstacle )
            {
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( !MTH3D_M_bIsNullVector(&stNormalVector) )
            {
                MTH3D_M_vNormalizeVector(&stNormalVector, &stNormalVector);
            }
            if ( eFuncId == eFunc_GetNormalSlopeVector || eFuncId == eFunc_GetNormalSlopeVectorAndAngle )
            {
                MTH3D_tdstVector stVertical = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE };

                if ( eFuncId == eFunc_GetNormalSlopeVector )
                {
                    M_EvalNextParameter(p_stValue);
                }

                M_vEvalNextVarId(p_stMind, ucVarId);

                xTmp = MTH_M_xMul(MTH_M_xACos(MTH3D_M_xDotProductVector(&stVertical, &stNormalVector)), 57.29578f);

                MTH3D_M_vCrossProductVector(&stVertical, &stNormalVector, &stVertical);
                MTH3D_M_vCrossProductVector(&stNormalVector, &stVertical, &stNormalVector);

                if ( !MTH3D_M_bIsNullVector(&stNormalVector) )
                {
                    MTH3D_M_vNormalizeVector(&stNormalVector, &stNormalVector);
                }

                M_Full_GetSetParam_Float(&stParam, xTmp);
                fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
            }

            M_Full_GetSetParam_p_stVertex(p_stValue, &stNormalVector);
        }
        return p_stTree;
        break;

    default:
        break;
    }
    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stCollideCommunicationFunc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
  enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	short wIndex = 0;
	MS_tdxHandleToCollSet _hCollSet;

	HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

	_hCollSet = M_GetMSHandle(hNewSuperObjPerso,CollSet);

	switch ( eFuncId )
	{
	case eFunc_GetColliderType:
		if ( _hCollSet )
			wIndex = fn_ucCollSetGetColliderType(_hCollSet);
		M_Full_GetSetParam_Integer(p_stValue, wIndex);
		break;

	case eFunc_GetColliderActor:
		M_EvalNextParameter(p_stValue);
		wIndex = M_GetSetParam_wValue(p_stValue);
		if ( _hCollSet )
		{
			M_Full_GetSetParam_Perso(p_stValue, fn_stCollSetGetColliderActor(_hCollSet, wIndex));
		}
		else
		{
			M_Full_GetSetParam_Perso(p_stValue, NULL);
		}
		break;

	case eFunc_GetColliderVector:
		{

			MTH3D_tdstVector *p_stDstVect = &M_GetSetParam_stVertexValue(p_stValue);

			M_EvalNextParameter(p_stValue);
			wIndex = M_GetSetParam_wValue(p_stValue);

			if ( _hCollSet )
				*p_stDstVect = fn_stCollSetGetColliderVector(_hCollSet, wIndex);
			else
				MTH3D_M_vNullVector(p_stDstVect);
			M_GetSetParam_Type(p_stValue) = E_vt_Vector;
		}
		break;

	case eFunc_GetColliderReal:
		{
			M_EvalNextParameter(p_stValue);
			wIndex = M_GetSetParam_wValue(p_stValue);
			M_Full_GetSetParam_Float(p_stValue, _hCollSet ? fn_xCollSetGetColliderReal(_hCollSet, wIndex) : MTH_C_ZERO );
		}
		break;
	default:
break;
	}

	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_st3DFunc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned char ucChannel;
    long lGlobalAxis = 1;
    MTH3D_tdstVector stDstVector;
    POS_tdstCompletePosition *hObjectMatrix;

    HIE_tdstSuperObject *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

    MTH3D_M_vNullVector(&stDstVector);

    switch ( eFuncId )
    {
    case eFunc_GetPersoZoomFactor:

        lGlobalAxis = 0;
        break;

    case eFunc_GetModuleRelativePosition:
    case eFunc_GetModuleZoomFactor:

        lGlobalAxis = 0;

    case eFunc_GetModuleAbsolutePosition:
    case eFunc_GetModuleSighting:
    case eFunc_GetModuleHorizon:
    case eFunc_GetModuleBanking:
        {
            HIE_tdstSuperObject *hChannelSuperObject;

            M_EvalNextParameter(p_stValue);
            ucChannel = M_GetSetParam_lValue(p_stValue);

            if ( ucChannel == C_ucUnknownChannel )
            {
                M_Full_GetSetParam_p_stVertex(p_stValue,&stDstVector);
                return fn_p_stSwapNextParameter(p_stTree);
            }

            hChannelSuperObject = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(hNewSuperObjPerso,3dData)), ucChannel);

            if ( hChannelSuperObject )
            {
                hNewSuperObjPerso = hChannelSuperObject;
            }

            if ( eFuncId == eFunc_GetModuleSighting || eFuncId == eFunc_GetModuleHorizon || eFuncId == eFunc_GetModuleBanking )
            {
                M_EvalNextParameter(p_stValue);
                lGlobalAxis = M_GetSetParam_lValue(p_stValue);
            }
        }
        break;

    case eFunc_GetPersoBanking:
    case eFunc_GetPersoHorizon:

        break;

    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return p_stTree;
        break;
    }

    HIE_fn_vUpdateGlobalMatrix(hNewSuperObjPerso);

    hObjectMatrix = lGlobalAxis ? HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso) : HIE_fn_hGetSuperObjectMatrix(hNewSuperObjPerso);

    switch ( eFuncId )
    {
    case eFunc_GetPersoBanking:
        {
            MTH3D_tdstVector stV1, stV2;
            DNM_tdstDynamics *p_stDynamic;
            MS_tdxHandleToDynam h_Dynam;

            h_Dynam = M_GetMSHandle (hNewSuperObjPerso,Dynam);
            if ( h_Dynam != 0 )
            {
                p_stDynamic = fn_p_stDynamGetDynamics (h_Dynam);
                if (( p_stDynamic != 0 ) && DNM_M_bDynamicsIsTilt (p_stDynamic))
                {
                    MTH3D_M_vSetVectorElements (& stDstVector , MTH_C_ZERO , MTH_C_ZERO , MTH_C_ONE);
                    break;
                }
            }

            MAT_fn_vGetRotationVectors(hObjectMatrix, &stV1, &stV2, &stDstVector);
        }
        break;

    case eFunc_GetPersoHorizon:

        MAT_fn_vGetRotationVectorBaseI(hObjectMatrix, &stDstVector);
        break;

    case eFunc_GetModuleBanking:
        {
            MTH3D_tdstVector stV1, stV2;

            MAT_fn_vGetRotationVectors(hObjectMatrix, &stV1, &stV2, &stDstVector);
        }
        break;

    case eFunc_GetModuleHorizon:
        MAT_fn_vGetRotationVectorBaseI(hObjectMatrix, &stDstVector);
        break;

    case eFunc_GetModuleSighting:
        MAT_fn_vGetRotationVectorBaseJ(hObjectMatrix, &stDstVector);

        MTH3D_M_vNegVector(&stDstVector, &stDstVector);
        break;

    case eFunc_GetModuleZoomFactor:
    case eFunc_GetPersoZoomFactor:
        MAT_fn_vGetScale(hObjectMatrix, &stDstVector);
        break;

    case eFunc_GetModuleRelativePosition:
    case eFunc_GetModuleAbsolutePosition:

        MTH3D_M_vCopyVector(&stDstVector, (MTH3D_tdstVector *)&hObjectMatrix->stTransformMatrix.stCol_3);
        break;

    default:
        break;
    }

    M_Full_GetSetParam_p_stVertex(p_stValue, &stDstVector);
    return p_stTree;
}

extern unsigned char IPT_fn_ucScanForAnASCIIKey(void);

/* 0x004E1690 */
tdstNodeInterpret *fn_p_stNamesFunc(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

    switch ( eFuncId )
    {
    case eFunc_GetInputEntryName:
        M_EvalNextParameter(p_stValue);
        return p_stTree;

    case eFunc_GetFormattedTextInfo:
        {
            unsigned char ucArrayStartCharId, ucArrayEndCharId, ucArrayPosVectorId, ucMaxNbLines, ucCurrentLine;
            tdstTfmtStatus stStatus;
            tdstTfmtLineResults *d_stLineResults;
            MTH_tdxReal xScreenWidth;
            char *pszString;
            M_EvalNextParameter(p_stValue);
            pszString = (char *)fn_szGetStringFromTextOrStringParam(p_stValue);
            M_EvalNextParameter(p_stValue);
            xScreenWidth = M_ReturnParam_xValue(p_stValue);
            ucArrayStartCharId = (unsigned char) M_ucVarIdInterpret(p_stTree);
            p_stTree ++;
            ucArrayEndCharId = (unsigned char) M_ucVarIdInterpret(p_stTree);
            p_stTree ++;
            ucArrayPosVectorId = (unsigned char) M_ucVarIdInterpret(p_stTree);
            p_stTree ++;
            M_EvalNextParameter(p_stValue);
            ucMaxNbLines = M_ReturnParam_lValue(p_stValue);

            d_stLineResults = (tdstTfmtLineResults *) alloca(sizeof(tdstTfmtLineResults) * ucMaxNbLines);
            ucMaxNbLines = ucCurrentLine = TFMT_wPositionModulesAccordingToText(&stStatus, p_SuperObjPerso, pszString, 0, -1, xScreenWidth, d_stLineResults, ucMaxNbLines);
            while ( ucCurrentLine -- )
            {
                M_Full_GetSetParam_Integer(p_stValue, d_stLineResults[ucCurrentLine].wStartChar);
                if ( fn_ucSetDsgVar(ucArrayStartCharId, ucCurrentLine, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue) == C_INVALID_SET )
                    break;
                M_Full_GetSetParam_Integer(p_stValue, d_stLineResults[ucCurrentLine].wEndChar);
                if ( fn_ucSetDsgVar(ucArrayEndCharId, ucCurrentLine, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue) == C_INVALID_SET )
                    break;
                M_Full_GetSetParam_p_stVertex(p_stValue, &d_stLineResults[ucCurrentLine].stLineOrigin);
                if ( fn_ucSetDsgVar(ucArrayPosVectorId, ucCurrentLine, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue) == C_INVALID_SET )
                    break;
            }
            M_Full_GetSetParam_Integer(p_stValue, ucMaxNbLines);
        }
        return p_stTree;

    case eFunc_ScanAsciiKey:
        M_Full_GetSetParam_Integer(p_stValue, IPT_fn_ucScanForAnASCIIKey());
        return p_stTree;

    case eFunc_GetStringCharAt:
        {
            register short wCpt = 0;
            short wIndexInString = 0;
            char *pszString = NULL;
            M_EvalNextParameter(p_stValue);
            pszString = (char *)fn_szGetStringFromTextOrStringParam(p_stValue);
            M_EvalNextParameter(p_stValue);
            wIndexInString = M_GetSetParam_lValue(p_stValue);
            while( pszString[wCpt++] == '/')
            {
                while( pszString[wCpt++] != ':' )
                {}
            }
            wIndexInString += wCpt-1;
            if ( (wIndexInString>= 0) && (wIndexInString < (short) strlen(pszString)) )
            {
                M_Full_GetSetParam_Integer(p_stValue, pszString[wIndexInString]);
            }
            else
            {
                M_Full_GetSetParam_Integer(p_stValue, 0);
            }
        }
        return p_stTree;

    default:
        return p_stTree;
    }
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

tdstNodeInterpret *__cdecl fn_p_stGetCollidePoint(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    DNM_tdstReport       *p_stDynamReport = NULL;
    DNM_tdstObstacle     *p_stObstacle = NULL;
    GMT_tdxMask           xMask = (GMT_tdxMask) 0;

    HIE_tdstSuperObject  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);

    switch ( eFuncId )
    {
    case eFunc_GetCollideMaterialType:
        {
            unsigned long ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);
            if ( (ulSurfState & C_WOT_ulMobile) == C_WOT_ulMobile )
            {
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                xMask |= fn_xMaskOfObstacle(p_stObstacle);
            }
            if ( (ulSurfState & C_WOT_ulGround) == C_WOT_ulGround )
            {
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                xMask |= fn_xMaskOfObstacle(p_stObstacle);
#ifndef FUDGEFUDGE

#endif
            }
            if ( (ulSurfState & C_WOT_ulWall) == C_WOT_ulWall )
            {
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                xMask |= fn_xMaskOfObstacle(p_stObstacle);
            }
            if ( (ulSurfState & C_WOT_ulWater) == C_WOT_ulWater )
            {
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                xMask |= fn_xMaskOfObstacle(p_stObstacle);
            }
            if ( (ulSurfState & C_WOT_ulCeiling) == C_WOT_ulCeiling )
            {
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                xMask |= fn_xMaskOfObstacle(p_stObstacle);
            }
            if ( ulSurfState == C_WOT_ulNoObstacle )
            {
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                xMask |= fn_xMaskOfObstacle(p_stObstacle);
            }
        }
        M_Full_GetSetParam_Mask(p_stValue, xMask);
        return p_stTree;
        break;

    case eFunc_GetCollideMaterialType2:
        {
            long lWhichObstacle;
            M_EvalNextParameter(p_stValue);
            lWhichObstacle = M_GetSetParam_lValue(p_stValue);
            switch ( lWhichObstacle )
            {
            default:
                M_Full_GetSetParam_Mask(p_stValue, (GMT_tdxMask) 0);
                return p_stTree;
                break;

            case 0:
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                break;

            case 1:
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                break;

            case 2:
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                break;

            case 3:
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                break;

            case 4:
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                break;

            case 5:
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                break;
            }
            M_Full_GetSetParam_Mask(p_stValue, fn_xMaskOfObstacle(p_stObstacle));
        }
        return p_stTree;
        break;

    case eFunc_GetCollidePoint2:
        {
            MTH3D_tdstVector stNullVector = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ZERO };
            long lWhichObstacle;
            M_EvalNextParameter(p_stValue);
            lWhichObstacle = M_GetSetParam_lValue(p_stValue);
            switch ( lWhichObstacle )
            {
            default:
                M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
                return p_stTree;
                break;

            case 0:
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                break;

            case 1:
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                break;

            case 2:
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                break;

            case 3:
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                break;

            case 4:
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                break;

            case 5:
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                break;
            }
            M_Full_GetSetParam_p_stVertex(p_stValue, DNM_M_p_stObstacleGetContact(p_stObstacle));
        }
        return p_stTree;
        break;

    case eFunc_GetHandsCollidePoint:
        {
            MTH3D_tdstVector *p_stCollidePoint = &M_GetSetParam_stVertexValue(p_stValue);
            DNM_tdstObstacle *p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);

            M_GetSetParam_Type(p_stValue) = E_vt_Vector;

            if ( GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stObstacle),0x0002) )
            {
                *p_stCollidePoint = *DNM_M_p_stObstacleGetContact(p_stObstacle);
            }
            else
            {
                MTH3D_M_vNullVector(p_stCollidePoint);
            }
        }
        return (p_stTree);
        break;

    case eFunc_GetCollidePoint:
        {
            DNM_tdstObstacle *p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
            M_Full_GetSetParam_p_stVertex(p_stValue, DNM_M_p_stObstacleGetContact(p_stObstacle));
        }
        return (p_stTree);
        break;

    case eFunc_GetCollideRate2:
        {
            long lWhichObstacle;
            M_EvalNextParameter(p_stValue);
            lWhichObstacle = M_GetSetParam_lValue(p_stValue);
            switch ( lWhichObstacle )
            {
            default:
                M_Full_GetSetParam_Float(p_stValue, MTH_C_ZERO);
                return p_stTree;
                break;

            case 0:
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                break;

            case 1:
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                break;

            case 2:
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                break;

            case 3:
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                break;

            case 4:
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                break;

            case 5:
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                break;
            }
            M_Full_GetSetParam_Float(p_stValue,DNM_M_xObstacleGetRate(p_stObstacle));
        }
        return p_stTree;
        break;

    case eFunc_GetCollideRate:
        {
            DNM_tdstObstacle *p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
            M_Full_GetSetParam_Float(p_stValue, MTH_C_ONE);
            M_Full_GetSetParam_Float(p_stValue,DNM_M_xObstacleGetRate(p_stObstacle));
        }
        return (p_stTree);
        break;

    case eFunc_GetCollideMaterialDirection:
        {
            MTH3D_tdstVector stNullVector;
            GMT_tdxHandleToCollideMaterial hCollideMat;

            MTH3D_M_vNullVector(&stNullVector);
            hCollideMat = GMT_fn_hGetCollideMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)));
            if ( hCollideMat != NULL && hCollideMat != (GMT_tdxHandleToCollideMaterial)-1 )
            {
                M_Full_GetSetParam_p_stVertex(p_stValue, GMT_fn_p_stGetCollideMaterialDirectionHandle(hCollideMat));
            }
            else
            {
                M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
            }
        }
        return p_stTree;
        break;
    case eFunc_GetCollideMaterialCoeff:
        {
            GMT_tdxHandleToCollideMaterial hCollideMat = GMT_fn_hGetCollideMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)));

            if ( hCollideMat != NULL && hCollideMat != (GMT_tdxHandleToCollideMaterial)-1 )
            {
                M_Full_GetSetParam_Float(p_stValue, GMT_fn_xGetCollideMaterialCoeff(hCollideMat));
            }
            else
            {
                M_Full_GetSetParam_Float(p_stValue, MTH_C_ZERO);
            }
        }
        return p_stTree;
        break;
    case eFunc_GetCollideMaterialTypeForAi:
        {
            GMT_tdxHandleToCollideMaterial hCollideMat = GMT_fn_hGetCollideMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)));

            if ( hCollideMat != NULL && hCollideMat != (GMT_tdxHandleToCollideMaterial)-1 )
            {
                M_Full_GetSetParam_Integer(p_stValue, GMT_fn_wGetCollideMaterialTypeForAi(hCollideMat));
            }
            else
            {
                M_Full_GetSetParam_Integer(p_stValue, 0);
            }
        }
        return p_stTree;
        break;
    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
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

tdstNodeInterpret *__cdecl fn_p_stGetCollisionWithCollideMaterial(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    MTH3D_tdstVector *p_stPoint;
    MTH3D_tdstVector *p_stVector,stVectorSave;
    unsigned long ulMode;
    unsigned long xTestedMask;
    int	bCompute = FALSE;

    M_EvalNextParameter(p_stValue);
    p_stPoint=&M_GetSetParam_stVectorValue(p_stValue);
    if (!MTH3D_M_bEqualVector (&g_stCollideParameterPoint,p_stPoint))
    {
        MTH3D_M_vCopyVector (&g_stCollideParameterPoint,p_stPoint);
        bCompute = TRUE;
    }

    M_EvalNextParameter(p_stValue);
    p_stVector=&M_GetSetParam_stVectorValue(p_stValue);
    if (!MTH3D_M_bEqualVector (&g_stCollideParameterVector,p_stVector))
    {
        MTH3D_M_vCopyVector (&g_stCollideParameterVector,p_stVector);
        bCompute = TRUE;
    }

    M_EvalNextParameter(p_stValue);
    ulMode=M_GetSetParam_ulValue (p_stValue);

    M_EvalNextParameter(p_stValue);
    xTestedMask = (unsigned long) M_GetSetParam_xMaskValue(p_stValue);

    if (bCompute ||
    g_ulCollideTimeCounter != g_stEngineStructure.stEngineTimer.ulCurrentTimerCount ||
    g_ulMode != ulMode ||
    g_ulTypeMode != 1
    )
    {
        MTH3D_M_vCopyVector (&stVectorSave,&g_stCollideParameterVector);
        g_xMask = xTestedMask;
        g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        g_ulMode = ulMode;
        g_ulTypeMode = 1;
        fn_vComputeCollideResult (p_SuperObjPerso);
        MTH3D_M_vCopyVector (&g_stCollideParameterVector,&stVectorSave);
        g_xMask = 0;
    }

    g_ulOverRideRayTraceSpoMask = HIE_C_Flag_ulNotHitByRayTrace;

    M_Full_GetSetParam_p_stVertex(p_stValue,&g_stCollideResultPoint);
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

extern long FUN_0040E530(void);

tdstNodeInterpret *__cdecl FUN_004e3a60(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, FUN_0040E530());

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

#pragma optimize("", off)
tdstNodeInterpret *__cdecl fn_p_ExecuteVariable(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

    AI_tdstMind       *v1;
    enum tdeFuncId_    v2;
    unsigned long      v3 = 0;
    unsigned long      v4;
    unsigned long      v5[16];
    AI_tdpfnPcExecVar  v6;
    unsigned long      v7;
    unsigned char     *v8;

    v2 = M_eFuncIdInterpret(p_stTree-1);
    if (v2 == eFunc_ExecuteVariable)
    {
        M_vEvalNextVarId(v1, v4);
        v6 = (AI_tdpfnPcExecVar)((tdstArray *)M_GetDsgVarAddr(v1, v4))->d_ArrayElement;
        if (*(unsigned char *)v6 != 0)
        {
            M_vEvalNextVarId(v1, v7);
            v8 = (unsigned char *)((tdstArray *)M_GetDsgVarAddr(v1, v7))->d_ArrayElement;
            MMG_PC_fn_vFillTamperApiTable(v5);
            M_EvalNextParameter(p_stValue);
            if (M_ReturnParam_lValue(p_stValue) != 0)
            {
                *v8 = (unsigned char)g_szCdRomExePath[0];
            }
            v3 = v6(v8, v5);
        }
        else
        {
            p_stTree = fn_p_stSkipThisArgument(p_stTree);
            p_stTree = fn_p_stSkipThisArgument(p_stTree);
        }
    }
    M_Full_GetSetParam_Integer(p_stValue, v3);
    return p_stTree;
}
#pragma optimize("", on)

/* 0x004E4060 */
tdstNodeInterpret *__cdecl fn_p_stDistanceToPersoCenter(
	HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_					eFuncId=M_eFuncIdInterpret(p_stTree-1);
	GEO_tdxHandleToBoundingSphere	hBoundingSphere1,hBoundingSphere2;
	MTH3D_tdstVector				stCenter1, *p_stCenter1;
	MTH3D_tdstVector				stCenter2, *p_stCenter2;
	MTH3D_tdstVector				stVect;
	HIE_tdxHandleToSuperObject		p_SuperObjTarget;
	HIE_tdxHandleToSuperObject hNewSuperObjPerso;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);
	M_EvalNextParameter(p_stValue);
	p_SuperObjTarget=M_GetSetParam_p_stSupObjValue(p_stValue);
	hBoundingSphere1 = (GEO_tdxHandleToBoundingSphere)p_SuperObjTarget->hCollideBoundingVolume;
	hBoundingSphere2 = (GEO_tdxHandleToBoundingSphere)hNewSuperObjPerso->hCollideBoundingVolume;
	if (hBoundingSphere1)
	{
		p_stCenter1 = &stCenter1;
		MAT_fn_vApplyOnVertex(p_stCenter1, p_SuperObjTarget->hGlobalMatrix, &hBoundingSphere1->stCenterPoint);
	}
	else
		p_stCenter1 = POS_fn_p_stGetTranslationVector(p_SuperObjTarget->hGlobalMatrix);
	if (hBoundingSphere2)
	{
		p_stCenter2 = &stCenter2;
		MAT_fn_vApplyOnVertex(p_stCenter2, hNewSuperObjPerso->hGlobalMatrix, &hBoundingSphere2->stCenterPoint);
	}
	else
		p_stCenter2 = POS_fn_p_stGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix);
	MTH3D_M_vSubVector(&stVect,p_stCenter1,p_stCenter2);
	M_Full_GetSetParam_Float(p_stValue, MTH3D_M_xQuickNormVector(&stVect));
	return(p_stTree);
}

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

/* 0x004E4350 */
tdstNodeInterpret* fn_p_stGetRadiusWP(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    float xReal;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xReal = WP_fnx_WayPoint_GetRadius(p_stValue->uParam.m_hWayPoint);
    p_stValue->uParam.xValue = xReal;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

/* 0x004E4390 */
tdstNodeInterpret *fn_p_stInterpolationBt3WP(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	float xRadius;
	float xRadiusPrevious;
	float xRadiusNext;
	MTH3D_tdstVector stRadiusVec;
	MTH3D_tdstVector stProjectedPos;
	WP_tdstWayPoint *hPrevious;
	WP_tdstWayPoint *hCurrent;
	WP_tdstWayPoint *hNext;
	MTH3D_tdstVector stV1;
	MTH3D_tdstVector stPV1;
	MTH3D_tdstVector stV2;
	MTH3D_tdstVector stPV2;
	MTH3D_tdstVector stPosPrevious;
	MTH3D_tdstVector stPosCurrent;
	MTH3D_tdstVector stPosNext;
	MTH3D_tdstVector stPlaneNormal;
	MTH3D_tdstVector stSighting;
	float xPlaneDist;
	float xDC1;
	float xDC2;
	float xTimeParameter;
	float xReturnValue;
	unsigned char ucVarId1;
	unsigned char ucVarId2;
	unsigned char bWpAreAligned;
	AI_tdstMind *p_stMind;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	MTH3D_tdstVector *p_stCharPos;
	MTH3D_tdstVector stP1;
	MTH3D_tdstVector stP2;
	MTH3D_tdstVector stCentre;
	MTH3D_tdstVector stTemp;
	float xDP1;
	float xDP2;
	float xCos;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	bWpAreAligned = 0;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	p_stCharPos = (MTH3D_tdstVector *)&hNewSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;

	M_vEvalNextVarId(p_stMind, ucVarId1);
	M_vEvalNextVarId(p_stMind, ucVarId2);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hPrevious = p_stValue->uParam.m_hWayPoint;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hCurrent = p_stValue->uParam.m_hWayPoint;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hNext = p_stValue->uParam.m_hWayPoint;

	if (hNext == NULL || hPrevious == NULL || hCurrent == NULL)
	{
		p_stValue->uParam.xValue = -10.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	WP_fnv_WayPoint_GetVertex(hPrevious, &stPosPrevious);
	WP_fnv_WayPoint_GetVertex(hCurrent, &stPosCurrent);
	WP_fnv_WayPoint_GetVertex(hNext, &stPosNext);

	MTH3D_M_vSubVector(&stV1, &stPosCurrent, &stPosPrevious);
	MTH3D_M_vNormalizeVector(&stV1, &stV1);
	MTH3D_M_vSubVector(&stV2, &stPosNext, &stPosCurrent);
	MTH3D_M_vNormalizeVector(&stV2, &stV2);

	xRadius = WP_fnx_WayPoint_GetRadius(hCurrent);
	xRadiusPrevious = WP_fnx_WayPoint_GetRadius(hPrevious);
	xRadiusNext = WP_fnx_WayPoint_GetRadius(hNext);

	MTH3D_M_vMulScalarVector(&stP1, xRadius, &stV1);
	MTH3D_M_vSubVector(&stP1, &stPosCurrent, &stP1);
	MTH3D_M_vMulScalarVector(&stP2, xRadius, &stV2);
	MTH3D_M_vAddVector(&stP2, &stPosCurrent, &stP2);

	MTH3D_M_vCrossProductVectorWithoutBuffer(&stPlaneNormal, &stV1, &stV2);
	if (MTH_M_bEqualZero(stPlaneNormal.xX) && MTH_M_bEqualZero(stPlaneNormal.xY) && MTH_M_bEqualZero(stPlaneNormal.xZ))
	{
		bWpAreAligned = 1;
		stPlaneNormal.xZ = 1.0f;
	}

	MTH3D_M_vNormalizeVector(&stPlaneNormal, &stPlaneNormal);

	xPlaneDist = -MTH3D_M_xDotProductVector(&stPlaneNormal, &stPosPrevious);

	MTH3D_M_vSubVector(&stPV1, p_stCharPos, &stPosPrevious);
	xDP1 = MTH3D_M_xDotProductVector(&stPV1, &stV1);
	MTH3D_M_vMulScalarVector(&stPV1, xDP1, &stV1);
	MTH3D_M_vAddVector(&stPV1, &stPV1, &stPosPrevious);

	MTH3D_M_vSubVector(&stPV2, p_stCharPos, &stPosCurrent);
	xDP2 = MTH3D_M_xDotProductVector(&stPV2, &stV2);
	xDC1 = -MTH3D_M_xDotProductVector(&stPV2, &stV1);
	MTH3D_M_vMulScalarVector(&stPV2, xDP2, &stV2);
	MTH3D_M_vAddVector(&stPV2, &stPV2, &stPosCurrent);

	MTH3D_M_vSubVector(&stTemp, p_stCharPos, &stPosNext);
	xDC2 = -MTH3D_M_xDotProductVector(&stTemp, &stV2);

	if (xDP1 < xRadiusPrevious)
	{
		p_stValue->uParam.xValue = -3.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (xDC2 < xRadiusNext)
	{
		p_stValue->uParam.xValue = 3.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if ((xDP1 > xRadiusPrevious && xDC1 > xRadius && xDP2 > xRadius) || (xDP2 > xRadius && xDC2 > xRadiusNext && xDC1 > xRadius))
	{
		p_stValue->uParam.xValue = 4.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (xDP1 > xRadiusPrevious && xDC1 > xRadius && xDP2 < xRadius)
	{
		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stPV1); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stV1); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);
		p_stValue->uParam.xValue = -2.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (xDP2 > xRadius && xDC2 > xRadiusNext && xDC1 < xRadius)
	{
		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stPV2); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stV2); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);
		p_stValue->uParam.xValue = 2.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (!bWpAreAligned)
	{
		MTH3D_M_vCrossProductVectorWithoutBuffer(&stPV1, &stPlaneNormal, &stV1);
		MTH3D_M_vCrossProductVectorWithoutBuffer(&stPV2, &stPlaneNormal, &stV2);

		if (stPV1.xX - stPV2.xX != 0.0f)
		{
			xTimeParameter = (stP2.xX - stP1.xX) / (stPV1.xX - stPV2.xX);
		}
		else if (stPV1.xY - stPV2.xY != 0.0f)
		{
			xTimeParameter = (stP2.xY - stP1.xY) / (stPV1.xY - stPV2.xY);
		}
		else if (stPV1.xZ - stPV2.xZ != 0.0f)
		{
			xTimeParameter = (stP2.xZ - stP1.xZ) / (stPV1.xZ - stPV2.xZ);
		}
		else
		{
			p_stValue->uParam.xValue = -11.0f; p_stValue->eType = E_vt_Float;
			return p_stTree;
		}

		MTH3D_M_vMulScalarVector(&stCentre, xTimeParameter, &stPV1);
		MTH3D_M_vAddVector(&stCentre, &stCentre, &stP1);
		xRadius = xTimeParameter;

		MTH3D_M_vMulScalarVector(&stProjectedPos, -xPlaneDist - MTH3D_M_xDotProductVector(&stPlaneNormal, p_stCharPos), &stPlaneNormal);
		MTH3D_M_vAddVector(&stProjectedPos, &stProjectedPos, p_stCharPos);

		MTH3D_M_vSubVector(&stRadiusVec, &stProjectedPos, &stCentre);
		MTH3D_M_vNormalizeVector(&stRadiusVec, &stRadiusVec);

		MTH3D_M_vCrossProductVectorWithoutBuffer(&stSighting, &stPlaneNormal, &stRadiusVec);

		xTimeParameter = (float)acos(MTH3D_M_xDotProductVector(&stPV1, &stPV2));
		if (xTimeParameter != 0.0f)
		{
			MTH3D_M_vNegVector(&stPV1, &stPV1);
			xCos = MTH3D_M_xDotProductVector(&stRadiusVec, &stPV1);
			if (xCos >= 1.0f)
				xReturnValue = 0.0f;
			else
				xReturnValue = (float)acos(xCos) / xTimeParameter;
		}
		else
		{
			p_stValue->uParam.xValue = -12.0f; p_stValue->eType = E_vt_Float;
			return p_stTree;
		}

		MTH3D_M_vMulScalarVector(&stRadiusVec, xRadius, &stRadiusVec);
		MTH3D_M_vAddVector(&stProjectedPos, &stCentre, &stRadiusVec);

		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stProjectedPos); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stSighting); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);

		p_stValue->uParam.xValue = xReturnValue; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}
	else
	{
		MTH3D_M_vSubVector(&stPV1, p_stCharPos, &stP1);
		xDP1 = MTH3D_M_xDotProductVector(&stPV1, &stV1);
		if (xRadius != 0.0f)
		{
			xReturnValue = xDP1 / (2.0f  *xRadius);
			MTH3D_M_vMulScalarVector(&stPV1, xRadius, &stV1);
			MTH3D_M_vAddVector(&stPV1, &stPV1, &stPosCurrent);
			MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stPV1); stParam.eType = E_vt_Vector;
			fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		}
		else
		{
			xReturnValue = 0.0f;
			MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stPosCurrent); stParam.eType = E_vt_Vector;
			fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		}
		MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &stV1); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);

		p_stValue->uParam.xValue = xReturnValue; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}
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

tdstNodeInterpret *__cdecl fn_p_stDistanceFunction(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned char         ucFlags;
    MTH_tdxReal           xReal = 0.0f;
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(
    fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eFuncId)
    {
    case eFunc_GetPersoAbsolutePosition:
        {
            MTH3D_tdstVector stVector;

            POS_fn_vGetTranslationVectorInlined(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVector);
            M_Full_GetSetParam_p_stVertex(p_stValue,&stVector);
            return (p_stTree);
            break;
        }

    case eFunc_GetAngleAroundZToPerso:
        {
            MTH3D_tdstVector     stVector1, stVector2;
            MTH_tdxReal          xAngleEnd, xAngleStart, xDeltaAngle;
            HIE_tdstSuperObject *hAimedPerso;

            p_stTree    = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            hAimedPerso = M_GetSetParam_p_stSupObjValue(p_stValue);

            MTH3D_M_vSetVectorElements(&stVector1, 0.0f, -1.0f, 0.0f);

            POS_fn_vMulMatrixVector(&stVector1, HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVector1);
            xAngleStart = fn_xComputeDirectionAngle(&stVector1);
            xAngleStart = fn_xRealModuloAround(MTH_C_ZERO, MTH_C_2Pi, xAngleStart);

            {
                MTH3D_tdstVector *p_stTrans = (MTH3D_tdstVector *)&HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso)->stTransformMatrix.stCol_3;
                MTH3D_M_vCopyVector(&stVector1, p_stTrans);
            }
            {
                MTH3D_tdstVector *p_stTrans = (MTH3D_tdstVector *)&HIE_fn_hGetSuperObjectGlobalMatrix(hAimedPerso)->stTransformMatrix.stCol_3;
                MTH3D_M_vCopyVector(&stVector2, p_stTrans);
            }
            MTH3D_M_vSubVector(&stVector2, &stVector2, &stVector1);
            xAngleEnd = fn_xComputeDirectionAngle(&stVector2);
            xAngleEnd = fn_xRealModuloAround(MTH_C_ZERO, MTH_C_2Pi, xAngleEnd);

            xDeltaAngle = MTH_M_xRadToDeg(fn_xComputeBestEcartDirectionAngle(xAngleStart, xAngleEnd));

            M_Full_GetSetParam_Float(p_stValue, xDeltaAngle);
            return (p_stTree);
            break;
        }

    case eFunc_DistanceToWP:
        {
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            xReal = fn_xDistanceBetweenPersoAndWP(hNewSuperObjPerso, M_GetSetParam_WayPointValue(p_stValue));
            M_Full_GetSetParam_Float(p_stValue, xReal);
            return (p_stTree);
            break;
        }

    default:
        {
            HIE_tdstSuperObject *p_SuperObjTarget;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            p_SuperObjTarget = M_GetSetParam_p_stSupObjValue(p_stValue);
            switch (eFuncId)
            {
                case eFunc_DistanceXToPerso:        ucFlags = C_DISTANCE_X  | DISTANCE_TO_ORIGIN; break;
                case eFunc_DistanceYToPerso:        ucFlags = C_DISTANCE_Y  | DISTANCE_TO_ORIGIN; break;
                case eFunc_DistanceZToPerso:        ucFlags = C_DISTANCE_Z  | DISTANCE_TO_ORIGIN; break;
                case eFunc_DistanceXYToPerso:       ucFlags = C_DISTANCE_XY | DISTANCE_TO_ORIGIN; break;
                case eFunc_DistanceXZToPerso:       ucFlags = C_DISTANCE_XZ | DISTANCE_TO_ORIGIN; break;
                case eFunc_DistanceYZToPerso:       ucFlags = C_DISTANCE_YZ | DISTANCE_TO_ORIGIN; break;
                case eFunc_DistanceXToPersoCenter:  ucFlags = C_DISTANCE_X  | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
                case eFunc_DistanceYToPersoCenter:  ucFlags = C_DISTANCE_Y  | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
                case eFunc_DistanceZToPersoCenter:  ucFlags = C_DISTANCE_Z  | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
                case eFunc_DistanceXYToPersoCenter: ucFlags = C_DISTANCE_XY | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
                case eFunc_DistanceXZToPersoCenter: ucFlags = C_DISTANCE_XZ | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
                case eFunc_DistanceYZToPersoCenter: ucFlags = C_DISTANCE_YZ | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
                default:   ucFlags = 0; break;
            }
            xReal = fn_xExtendedDistanceBetweenPerso(hNewSuperObjPerso, p_SuperObjTarget, ucFlags);
            M_Full_GetSetParam_Float(p_stValue, xReal);
            return (p_stTree);
            break;
        }
    }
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

/* 0x004E5D60 */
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

/* 0x004E5DB0 */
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

tdstNodeInterpret *__cdecl fn_p_stVectorFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    MTH3D_tdstVector     *p_stVector = &M_GetSetParam_stVertexValue(p_stValue);

    M_EvalNextParameter(p_stValue);

    switch ( eFuncId )
    {
    case eFunc_RotateVector:
        {

            MTH3D_tdstVector stRotated = *p_stVector;
            MTH4D_tdstMatrix stMatrix;
            MTH_tdxReal xAngle;

            M_EvalNextParameter(p_stValue);
            xAngle = M_ReturnParam_xValue(p_stValue);
            if ( !MTH_M_bIsNull(xAngle) )
            {

                M_EvalNextParameter(p_stValue);

                xAngle = MTH_M_xMul(MTH_M_xDegToRad(xAngle),MTH_M_xNeg(MTH_C_Inv2));
                MTH3D_M_vMulScalarVector(p_stVector,MTH_M_xSin(xAngle),p_stVector);
                MAT_fn_vQuatToMatrix(&stMatrix,p_stVector->xX,p_stVector->xY,p_stVector->xZ,MTH_M_xCos(xAngle));

                MTH4D_fn_vMulMatrixVector(p_stVector, &stMatrix, &stRotated);
            }
            else
            {

                p_stTree = fn_p_stSkipThisArgument(p_stTree);

                M_Full_GetSetParam_p_stVertex(p_stValue, &stRotated);
            }
        }
        return p_stTree;
        break;

    case eFunc_TemporalVectorCombination:
    case eFunc_VectorCombination:
        {
            MTH_tdxReal xScalar, xTmp;
            MTH3D_tdstVector stVCurrent = *p_stVector;

            M_EvalNextParameter(p_stValue);
            xTmp = M_ReturnParam_xValue(p_stValue);

            if ( (eFuncId == eFunc_VectorCombination) || MTH_M_bEqualZero(xTmp) )
                xScalar = xTmp;
            else
            {
                int iNbFrames = MTH_M_xRealToLong(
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
                    xScalar = xTmp;
                    break;

                case 2:
                    xScalar = MTH_M_xMul(xTmp, xTmp);
                    break;

                case 3:
                    xScalar = MTH_M_xMul(MTH_M_xMul(xTmp, xTmp), xTmp);
                    break;

                case 4:
                    xTmp = MTH_M_xMul(xTmp, xTmp);
                    xScalar = MTH_M_xMul(xTmp, xTmp);
                    break;

                case 5:
                    xScalar = MTH_M_xMul(xTmp, xTmp);
                    xScalar = MTH_M_xMul(MTH_M_xMul(xScalar, xScalar), xTmp);
                    break;

                default:
                    xScalar = MTH_M_xMul(MTH_M_xMul(xTmp, xTmp), xTmp);
                    xScalar = MTH_M_xMul(xScalar, xScalar);
                    break;
                }
            }

            M_EvalNextParameter(p_stValue);
            MTH3D_M_vSubVector(&stVCurrent, &stVCurrent, p_stVector);
            MTH3D_M_vMulScalarVector(&stVCurrent, xScalar, &stVCurrent);
            MTH3D_M_vAddVector(p_stVector, &stVCurrent, p_stVector);
        }
        return p_stTree;
        break;

    case eFunc_VectorContribution:
        {
            MTH_tdxReal xScalar;

            MTH3D_tdstVector stProjectedVector = *p_stVector;

            M_EvalNextParameter(p_stValue);

            if ( !MTH3D_M_bIsNullVector(p_stVector) )
            {
                MTH3D_M_vNormalizeVector(p_stVector, p_stVector);

                xScalar = MTH3D_M_xDotProductVector(p_stVector, &stProjectedVector);

                MTH3D_M_vMulScalarVector(p_stVector, xScalar, p_stVector);

            }
            else
                *p_stVector = stProjectedVector;
        }
        return p_stTree;
        break;

    case eFunc_ScaledVector:
        {
            MTH3D_tdstVector stVertex;
            MTH_tdxReal xScalar;

            stVertex = *p_stVector;
            M_EvalNextParameter(p_stValue);
            xScalar = M_ReturnParam_xValue(p_stValue);
            MTH3D_M_vMulScalarVector(&stVertex, xScalar, &stVertex);
            M_Full_GetSetParam_p_stVertex(p_stValue, &stVertex);
        }
        return(p_stTree);
        break;

    case eFunc_GetVectorNorm:
        M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xNormVector(p_stVector) );
        return(p_stTree);
        break;

    default:
        break;
    }
    return(p_stTree);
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

/* 0x004E6810 */
tdstNodeInterpret *fn_p_stInputFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	IPT_tdstEntryElement *hJoystickAxeX;
	IPT_tdstEntryElement *hJoystickAxeY;
	enum tdeFuncId_ eFuncId;

	eFuncId = M_eFuncIdInterpret(p_stTree-1);

	switch (eFuncId)
	{
	case eFunc_RM113:
	{
		IPT_tdstEntryElement *hEntryElement;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		hEntryElement = (IPT_tdstEntryElement*)p_stValue->uParam.lValue;
		p_stValue->uParam.ulValue = IPT_fn_ulGetUniqueValueForHandle(hEntryElement);
		p_stValue->eType = E_vt_Integer;
		break;
	}
	case eFunc_RM116:
	case eFunc_RM117:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber2((unsigned char)((p_stValue->eType == E_vt_Float) ? p_stValue->uParam.xValue : (float)p_stValue->uParam.lValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_RM116)
		{
			p_stValue->uParam.lValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX));
			p_stValue->eType = E_vt_Integer;
		}
		else if (eFuncId == eFunc_RM117)
		{
			p_stValue->uParam.xValue = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeX), 1);
			p_stValue->eType = E_vt_Float;
		}
		break;
	case eFunc_RM118:
	case eFunc_RM119:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber2((unsigned char)((p_stValue->eType == E_vt_Float) ? p_stValue->uParam.xValue : (float)p_stValue->uParam.lValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_RM118)
		{
			p_stValue->uParam.lValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY));
			p_stValue->eType = E_vt_Integer;
		}
		else if (eFuncId == eFunc_RM119)
		{
			p_stValue->uParam.xValue = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeY), 1);
			p_stValue->eType = E_vt_Float;
		}
		break;
	case eFunc_RM115:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber2((unsigned char)((p_stValue->eType == E_vt_Float) ? p_stValue->uParam.xValue : (float)p_stValue->uParam.lValue), &hJoystickAxeX, &hJoystickAxeY);
		break;
	case eFunc_InputAnalogicValueX:
	case eFunc_InputRealAnalogicValueX:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber((unsigned char)((p_stValue->eType == E_vt_Float) ? p_stValue->uParam.xValue : (float)p_stValue->uParam.lValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_InputAnalogicValueX)
		{
			p_stValue->uParam.lValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX));
			p_stValue->eType = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValueX)
		{
			p_stValue->uParam.xValue = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeX), 1);
			p_stValue->eType = E_vt_Float;
		}
		break;
	case eFunc_InputAnalogicValueY:
	case eFunc_InputRealAnalogicValueY:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber((unsigned char)((p_stValue->eType == E_vt_Float) ? p_stValue->uParam.xValue : (float)p_stValue->uParam.lValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_InputAnalogicValueY)
		{
			p_stValue->uParam.lValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY));
			p_stValue->eType = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValueY)
		{
			p_stValue->uParam.xValue = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeY), 1);
			p_stValue->eType = E_vt_Float;
		}
		break;
	case eFunc_InputAnalogicValue:
	case eFunc_InputRealAnalogicValue:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
		if (eFuncId == eFunc_InputAnalogicValue)
		{
			p_stValue->uParam.lValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue((IPT_tdstEntryElement*)p_stValue->uParam.lValue));
			p_stValue->eType = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValue)
		{
			p_stValue->uParam.xValue = MTH_M_xMul(IPT_fn_xGetAnalogicValue((IPT_tdstEntryElement*)p_stValue->uParam.lValue), 1);
			p_stValue->eType = E_vt_Float;
		}
		break;
	case eFunc_GetFirstActivePad:
		p_stValue->uParam.lValue = IPT_fn_ucGetFirstValidJoystick();
		p_stValue->eType = E_vt_Integer;
		break;
	}

	return p_stTree;
}

/* 0x004E6D60 */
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

/* 0x004E6E50 */
tdstNodeInterpret *fn_p_stVisualMaterialFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId;
	struct GLI_tdstMaterial_ *hVisualMaterial;
	GEO_tdstColor stColor;
	long lValue;
	float fU;
	float fV;

	eFuncId = M_eFuncIdInterpret(p_stTree-1);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hVisualMaterial = p_stValue->uParam.hVisualMaterial;
	if (hVisualMaterial)
	{
		switch (eFuncId)
		{
		case eFunc_GetVMTColor:
			GLI_xGetMaterialColor(hVisualMaterial, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTSpecularCoef:
			GLI_xGetMaterialSpecularCoef(hVisualMaterial, &lValue, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTSpecularExponant:
			GLI_xGetMaterialSpecularCoef(hVisualMaterial, &lValue, &stColor);
			p_stValue->uParam.lValue = lValue; p_stValue->eType = E_vt_Integer;
			return p_stTree;
		case eFunc_GetVMTDiffuseCoef:
			GLI_xGetMaterialDiffuseCoef(hVisualMaterial, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTAmbientCoef:
			GLI_xGetMaterialAmbientCoef(hVisualMaterial, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTTextureScrollingCoefU:
			GLI_xGetMaterialTextureScrollingCoef(hVisualMaterial, 0, &lValue, &fU, &fV);
			M_Full_GetSetParam_Float(p_stValue, MTH_M_xMul(fU, 1));
			return p_stTree;
		case eFunc_GetVMTTextureScrollingCoefV:
			GLI_xGetMaterialTextureScrollingCoef(hVisualMaterial, 0, &lValue, &fU, &fV);
			M_Full_GetSetParam_Float(p_stValue, MTH_M_xMul(fV, 1));
			return p_stTree;
		case eFunc_GetVMTFrame:
			p_stValue->uParam.lValue = GLI_lGetCurrentAnimatedTextureNumber(hVisualMaterial);
			p_stValue->eType = E_vt_Integer;
			return p_stTree;
		case eFunc_GetVMTNumberOfFrames:
			p_stValue->uParam.lValue = GLI_lGetMaterialNumberOfAnimatedTexture(hVisualMaterial);
			p_stValue->eType = E_vt_Integer;
			return p_stTree;
		}
	}

	p_stValue->uParam.lValue = 0; p_stValue->eType = E_vt_Integer;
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

/* 0x004E7620 */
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

/* 0x004E76B0 */
int fn_iGetActiveMainActors(HIE_tdstSuperObject **pp_SuperObjArray)
{
    struct tdstEngineObject_ *p_stEngObj;
    int i;
    HIE_tdstSuperObject *hMainChar;
    MC_tdxHandleToMainCharacterNode hMCN;

    for (i = 0; i < 4; i++)
        pp_SuperObjArray[i] = NULL;
    i = 0;
    for (hMCN = MC_fn_hGetFirstMainCharNode(); i < 4 && hMCN; hMCN = MC_fn_hGetNextMainCharNode(hMCN))
    {
        hMainChar = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
        if (hMainChar)
        {
            p_stEngObj = M_GetEngineObject(hMainChar);
            if (p_stEngObj && (p_stEngObj->h_StandardGame->ucMiscFlags & 4) == 4)
                pp_SuperObjArray[i++] = hMainChar;
        }
    }
    return i;
}

tdstNodeInterpret* fn_p_st_GetActiveMainActors(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* pp_SuperObjArray[5];
    tdstEngineObject* p_stEng;
    HIE_tdstSuperObject* hS;
    int NumberOfActiveSPO;
    AI_tdstMind* p_stMind;
    unsigned char ucVarId;
    int i;

    eFuncId = (p_stTree - 1)->uId.eFuncId;

    switch (eFuncId)
    {
    case eFunc_RM104:
        NumberOfActiveSPO = fn_iGetActiveMainActors(pp_SuperObjArray);

        for (i = 0; i < 4; i++)
        {
            M_vEvalNextVarId(p_stMind, ucVarId);
            if (fn_ucGetDsgVar(ucVarId, 0, p_stMind, &stParam) == 1)
            {
hS = pp_SuperObjArray[i]; if (hS == NULL)
 stParam.uParam.p_stEngObjValue = NULL;
else { if (hS->ulTypeOfLinkedObject != 2) p_stEng = NULL; else p_stEng = hS->hLinkedObject.p_stCharacter; stParam.uParam.p_stEngObjValue = p_stEng; }
                fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
            }
        }

        p_stValue->uParam.lValue = NumberOfActiveSPO;
        p_stValue->eType = (tdeVariableType)6;
        break;
    }

    return p_stTree;
}

/* 0x004E7810 */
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

/* 0x004E7860 */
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

/* 0x004E79D0 */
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

#include "GAM/GamSave2.h"
extern unsigned char FUN_00441660(char *p_szSaveName, SAV2_tdstHeader *p_stHeader);

/* 0x004E7A60 */
tdstNodeInterpret *fn_p_stSAV2SaveFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId;
	char *p_szElementName;
	tdstGetSetParam stParam;
	SAV2_tdstHeader stHeader;
	long lIndex;
	eFuncId = M_eFuncIdInterpret(p_stTree-1);
	p_szElementName = NULL;
	if (eFuncId != eFunc_RM122)
	{
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szElementName = fn_szGetStringFromTextOrStringParam(&stParam);
	}
	switch (eFuncId)
	{
	case eFunc_RM120:
		SAV2_fn_xGetASingleValue(p_szElementName, p_stValue);
		SAV2_fn_vDeletePipelineElement(p_szElementName);
		break;
	case eFunc_RM121:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		lIndex = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue;
		SAV2_fn_xGetAValueAtIndex(p_szElementName, lIndex, p_stValue);
		break;
	case eFunc_RM123:
		FUN_00441660(p_szElementName, &stHeader);
		p_stValue->uParam.ulValue = stHeader.ulTime;
		p_stValue->eType = E_vt_Integer;
		break;
	case eFunc_RM124:
		FUN_00441660(p_szElementName, &stHeader);
		p_stValue->uParam.ulValue = stHeader.ulDate;
		p_stValue->eType = E_vt_Integer;
		break;
	case eFunc_RM122:
		p_stValue->uParam.ulValue = SAV2_fn_ucGetNumberOfExistingSave();
		p_stValue->eType = E_vt_Integer;
		break;
	}
	return p_stTree;
}

tdstNodeInterpret* fn_p_stFFBFunctions(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    signed char cEffectNumber;
    tdstGetSetParam stParam;
    unsigned char ucPadNumber;
    MTH3D_tdstVector stFadeIn;
    MTH3D_tdstVector stConstant;
    MTH3D_tdstVector stFadeOut;
    unsigned int ulCurrentTime;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    cEffectNumber = -1;
    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = stParam.uParam.ucValue;
    if (ucPadNumber > 15)
        ucPadNumber = 0;

    switch (eFuncId)
    {
    case eFunc_RM125:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeIn = stParam.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stConstant = stParam.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeOut = stParam.uParam.stVectorValue;
        cEffectNumber = IPT_fn_cPreCreateConstantFFBEffect(ucPadNumber, stFadeIn.xX, stFadeIn.xY, stConstant.xX, stConstant.xY, stFadeOut.xX, stFadeOut.xY);
        break;

    case eFunc_RM126:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeIn = stParam.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stConstant = stParam.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeOut = stParam.uParam.stVectorValue;
        cEffectNumber = IPT_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, ucPadNumber, stFadeIn.xX, stFadeIn.xY, stConstant.xX, stConstant.xY, stFadeOut.xX, stFadeOut.xY);
        break;

    case eFunc_FFB_StopEffectWithFade:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        cEffectNumber = stParam.uParam.cValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeOut = stParam.uParam.stVectorValue;
        cEffectNumber = IPT_fn_cStopFFBEffectWithFade(ulCurrentTime, ucPadNumber, cEffectNumber, stFadeOut.xX, stFadeOut.xY);
        break;
    }

    p_stValue->uParam.lValue = cEffectNumber;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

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
