#include "COL/COL.h"
#include <string.h>
#include "MMG/Specif/PC_Stub.h"
#include "MMG/Specif/PC_SNAReloc.h"
#include "AI.h"
#include "AI/Specif/PC_Procedur.h"
#include "AI/Action.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/StdGame.h"
#include "acp_opfi.h"
#include "GLI/Specif/PC_Globals.h"
#include "AI/ProtVar.h"
#include "GAM/GameEng.h"
#include "AI/StrIntel.h"
#include "AI/EnumType.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "AI/DataRay2.h"
#include "AI/Procedur.h"
#include "AI/GSParam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "AI/CAM_Tool.h"
#include "GAM/TYPECAM.H"
#include "SPO.h"
#include "GAM/Actions/MSMag.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/effect.h"
#include "GAM/Actions/MSSound.h"
#include "SND/sndtype.h"
#include "SND/sndreal.h"
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include "GLI/Camera.h"
#include "GLI/light.h"
#include "GAM/Micros.h"
#include "MEC/MECPfm.h"
#include "AI/WPgraphe.h"
#include "GAM/Actions/MSlight.h"
#include "AI/CAM_Tool.h"
#include "GEO/GeoObj.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "MTH/MTH_flt.h"
#include "AI/ActTable.h"
#include "AI/Intell.h"
#include "MEC/MecBase.h"
#include "GAM/Clock.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Def.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"
#include "GAM/MainChar.h"
#include "GAM/Family.h"
#include "GAM/Actions/Brain.h"
#include "FIL/Specif/PC_File.h"
#include <windows.h>
#include <shellapi.h>
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDef.h"
#include "GAM/Actions/3dData.h"
#include "AI/AITools.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "POS.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "AI/CFast.h"
#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "GLI/watrplan.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "MEC.h"
#include "GAM/Objinit.h"
#include "GAM/ia_dnm.h"
#include "GAM/ObjsTbls.h"
#include "GAM/ChanList.h"
#include "GAM/Actions/3dData.h"
#include "AI/ActConst.h"
#include "AI/DsgMem.h"
#include "GLI/Material.h"
#include "AGO/AGO_pub.h"
#include "GAM/GamOpt.h"
#include "AI/GSParam.h"
#include "SND/sound3D.h"
#include "GAM/Basic.h"
#include "GAM/Actions/SectInfo.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Element.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "GAM/PlayAnim.h"
#include "AI/CAM_Base.h"
#include "HIE/HieSpObj.h"
#include "RAY/Specif/PC_Light.h"
#include "SPO/HieExt.h"
#include "GAM/TextFrmt.h"
#include "MOR/MOR.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/InitRast.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/dnmdynam.h"
#include "GAM/Micros.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "MTH/MTH_Real.h"
#include "GAM/Specif/PC_SaveSlot.h"
#include "GLI/Memory.h"
#include "GLI/mater_st.h"
#include "AI/CAM_Shooter.h"

extern CAM_Shooter_CV stCamShooter_CV;
extern struct CAM_Shooter_ a_stCamShooter[4];

extern struct tdstCineinfo_* hCineInfo;
extern void fn_GetPersoBanking(MTH3D_tdstVector *p_stVector, HIE_tdstSuperObject *hSupObj);

extern void fn_GetPersoSighting(MTH3D_tdstVector *p_stVector, HIE_tdstSuperObject *hSupObj);
extern void fn_GetPersoHorizon(MTH3D_tdstVector *p_stVector, HIE_tdstSuperObject *hSupObj);
extern void fn_RotateVectorByAngle(MTH3D_tdstVector *p_stVector, float xAngle, MTH3D_tdstVector *p_stAxis);
extern void fn_CollisionRayCast(HIE_tdstSuperObject *hSupObj, MTH3D_tdstVector *p_stOrigin, MTH3D_tdstVector *p_stDirection, unsigned long ulMode);
extern float fn_xAngleVectorXOY(MTH3D_tdstVector *p_stVectorA, MTH3D_tdstVector *p_stVectorB);
extern float fn_xAngleVectorVertical(MTH3D_tdstVector *p_stVectorA, MTH3D_tdstVector *p_stVectorB);
extern int fn_bCollideWithGround(HIE_tdstSuperObject *hPerso);
extern void fn_vGetViewportCoordinates(MTH3D_tdstVector *p_st2D, MTH3D_tdstVector *p_st3D, struct GLD_tdstViewportAttributes_ *p_stViewport);
extern struct GMT_tdstCollideMaterial_ *g_hColMatHit;
extern struct HIE_tdstSuperObject_ *g_hSuperObjectHit;
extern ACP_tdxBool INT_fn_bIntersectSemiAxeWithSphere(MTH3D_tdstVector *p_stOrigin, MTH3D_tdstVector *p_stDirection, MTH3D_tdstVector *p_stCenter, float xRadius, unsigned char *p_bBack, float *p_xT, MTH3D_tdstVector *p_stHit, MTH3D_tdstVector *p_stNormal);
extern void AGO_vSetIcon(int NumeroVp, int Num, float *V1, float *V2, float xTransparency, void *Mat);
extern int lInputAxisX;
extern int lInputAxisY;

extern void fn_InitCSH_Common(void);
extern float xMouseSensitivityFactor[4];
extern void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs);
extern int CSH_fn_bIsInComport(AI_tdstMind* p_stMind, tdstComport* p_stComport);
extern float CSH_MTH_xAbs(float _v);
extern int bMovedCameraX;
extern int lInputAxisV;
extern int bMovedCameraY;
extern int lInputAxisZ;
extern int bMovedX;
extern int bMovedY;
extern MTH3D_tdstVector g_stCollideResultPoint;
extern MTH3D_tdstVector vVectorZ;
extern MTH3D_tdstVector g_stCollideResultVector;
extern float xCameraDelayAlign;
extern unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void);
void fn_GetTheoreticalPosition_UsingRealPosition(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode);
void FUN_004FC040(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode);
float FUN_004FC160(struct CAM_Shooter_* pcs);
void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, MTH3D_tdstVector* p_vOrigin, float xDistanceToTarget);
void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, MTH3D_tdstVector* vRayCastDirection, MTH3D_tdstVector* vCentralSegment, MTH3D_tdstVector* p_vShift);
void FUN_004FCB50(struct CAM_Shooter_* pcs);
void FUN_004FCE70(struct CAM_Shooter_* pcs);
void FUN_004FCFB0(struct CAM_Shooter_* pcs);
void FUN_004FDD10(struct CAM_Shooter_* pcs);
void FUN_004FDEF0(struct CAM_Shooter_* pcs);
void FUN_004FE0B0(struct CAM_Shooter_* pcs);
void FUN_004FE1E0(struct CAM_Shooter_* pcs);
void FUN_004FD1A0(struct CAM_Shooter_* pcs);

extern void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stValue);
extern void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, float xValue);
extern struct HIE_tdstSuperObject_ *fn_h_StandardGameGetSuperObject(struct tdstStandardGame_ *_p_stStdGame);
extern int fn_bIsValidObject(HIE_tdstSuperObject *hObject);
extern unsigned char fn_BackMode(struct CAM_Shooter_ *pcs);
extern unsigned char fn_MarioMode(struct CAM_Shooter_ *pcs);
extern unsigned char fn_StrafeLockMode(struct CAM_Shooter_ *pcs);
extern void fn_GetPersoNegativeSighting(MTH3D_tdstVector *p_stVector, HIE_tdstSuperObject *hSupObj);
extern void FUN_004F9AD0(struct CAM_Shooter_ *pcs);

#define CSH_M_hCineInfo(hPerso)	((hPerso)->hLinkedObject.p_stCharacter->h_Cineinfo)
#define CSH_M_SetFlag(uwFlags, lMode, uwFlag)	CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwFlags, &hCineInfo->hVisibility->uwFlags, &hCineInfo->hWork->uwFlags, 0, lMode, uwFlag)
#define CSH_M_SetFlagOnce(uwFlags, lMode, uwFlag)	CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwFlags, &hCineInfo->hVisibility->uwFlags, &hCineInfo->hWork->uwFlags, 1, lMode, uwFlag)

extern void CAM_fn_vChangeARealParameter(struct tdstCineinfo_* _hCineInfo, float* _p_xInitialValue, float* _p_xCurrentValue, float* _p_xVisibilityValue, float* _p_xWorkValue, int _lTypeOfChange, int _lChangingMode, float _xValue);

tdstNodeInterpret* fn_p_BackMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uParam.lValue = (long)fn_BackMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

tdstNodeInterpret* fn_p_MarioMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uParam.lValue = (long)fn_MarioMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

tdstNodeInterpret* fn_p_StrafeLockMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uParam.lValue = (long)fn_StrafeLockMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}
__inline void CSH_vCheckRestart(struct CAM_Shooter_* pcs);
__inline void CSH_vUpdateMouseAlpha(struct CAM_Shooter_* pcs);
void FUN_004F9A60(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stMin, MTH3D_tdstVector* p_stMax);
void FUN_004F9B30(struct CAM_Shooter_* pcs, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stVector);
int FUN_004F9BA0(HIE_tdstSuperObject* hPerso, tdstComport* p_stComport);
void FUN_004F9BD0(struct tdstCineinfo_* hCineInfo, HIE_tdstSuperObject* hTarget);
__inline void fn_InitBackMode(struct CAM_Shooter_* pcs);
void FUN_004FA4E0(struct CAM_Shooter_* pcs);
void FUN_004FA6A0(struct CAM_Shooter_* pcs);
void FUN_004FA760(struct CAM_Shooter_* pcs);
void FUN_004FA950(struct CAM_Shooter_* pcs);
void FUN_004FB010(struct CAM_Shooter_* pcs);
void FUN_004FB0A0(struct CAM_Shooter_* pcs);
void FUN_004FB390(struct CAM_Shooter_* pcs);
void FUN_004FB9B0(struct CAM_Shooter_* pcs);
void FUN_004FBA20(MTH3D_tdstVector* p_vPos, struct CAM_Shooter_* pcs);
__inline void fn_InitMarioMode(struct CAM_Shooter_* pcs);
__inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs);

tdstNodeInterpret* fn_p_InitCamShooter(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    tdstGetSetParam stValue;
    struct CAM_Shooter_* pcs;
    DNM_tdstDynamics* p_stDynamic;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    pcs->hCineInfo = hCineInfo;
    pcs->pCamera = hCamera;
    pcs->vCameraPosition = (MTH3D_tdstVector*)&pcs->pCamera->hGlobalMatrix->stTransformMatrix.stCol_3;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetActor = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetSkin = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->iViewFinderIconId = stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bMouseDriven = stValue.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bAutoAim = stValue.uParam.lValue;
    pcs->pTargetActor_position = (MTH3D_tdstVector*)&pcs->pTargetActor->hGlobalMatrix->stTransformMatrix.stCol_3;
    if (pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Dynam != NULL
        && (p_stDynamic = fn_p_stDynamGetDynamics(pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Dynam)) != NULL)
        pcs->pTargetActor_speed = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed;
    else
    {
        pcs->pTargetActor_speed->xX = 0.0f;
        pcs->pTargetActor_speed->xY = 0.0f;
        pcs->pTargetActor_speed->xZ = 0.0f;
    }
    pcs->vStartProjectilePosition.xX = -0.5f;
    pcs->vStartProjectilePosition.xY = 0.0f;
    pcs->vStartProjectilePosition.xZ = 1.4f;
    pcs->iOldInputAxisZ = 0;
    pcs->lUnknown278 = 0;
    pcs->xAlpha_User = 0.0f;
    pcs->iNumberOfMainActors = 0;
    pcs->vCollisionDirectionV.xY = 0.0f;
    pcs->vCollisionDirectionV.xX = 0.0f;
    pcs->vCollisionDirectionH.xZ = 0.0f;
    pcs->p_stViewport = &g_stEngineStructure.a_stViewportAttr[hCineInfo->hCurrent->eTypeOfViewport];
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 1)
    {
        pcs->xViewFinderWidth_2 = 4.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = 0;
    }
    else
    {
        pcs->xViewFinderWidth_2 = 6.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = hCineInfo->hCurrent->eTypeOfViewport + 1;
    }
    fn_InitCSH_Common();
    FUN_004F9AD0(pcs);
    return p_stTree;
}

tdstNodeInterpret* fn_p_InitBackMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitBackMode(pcs);
    pcs->iMode = 1;
    return p_stTree;
}

tdstNodeInterpret* fn_p_InitMarioMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitMarioMode(pcs);
    pcs->iMode = 2;
    return p_stTree;
}

tdstNodeInterpret* fn_p_InitStrafeLockMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitStrafeLockMode(pcs);
    pcs->iMode = 3;
    return p_stTree;
}

tdstNodeInterpret* fn_p_GetMainActorComports(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    tdstGetSetParam stValue;
    struct CAM_Shooter_* pcs;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Wait = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Run = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Hang = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Climb = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Reborn = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Fall = (struct tdstComport_*)stValue.uParam.ulValue;
    return p_stTree;
}

tdstNodeInterpret* fn_p_GetViewFinderDistance(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    struct CAM_Shooter_* pcs;
    MTH3D_tdstVector vTemp;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    MTH3D_M_vSubVectorASM(&vTemp, &pcs->vViewFinderPosition, pcs->pTargetActor_position);
    p_stValue->uParam.xValue = MTH3D_M_xNormVector(&vTemp);
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

/* 0x004F92E0 */
tdstNodeInterpret* fn_p_GetViewFinderVMT(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_white = (struct GLI_tdstMaterial_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_red = (struct GLI_tdstMaterial_*)stValue.uParam.ulValue;

    return p_stTree;
}

tdstNodeInterpret* fn_p_RegisterDesignVar(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    unsigned char iCSVarId;
    struct CAM_Shooter_* pCamShooter;
    unsigned char ucVarId;
    AI_tdstMind* p_stMind;
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    HIE_tdstSuperObject* p_stResultOwnerPerso;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pCamShooter = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    iCSVarId = stValue.uParam.ucValue;
    if (p_stTree->eType == 2)
    {
        p_stTree++;
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &p_stResultOwnerPerso);
    }
    else
        p_stResultOwnerPerso = p_SuperObjPerso;
    p_stMind = p_stResultOwnerPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uParam.ucValue;
    p_stTree++;

    switch (eProcedureId)
    {
    case eProc_RegisterIntegerVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->aiExternDsgVarInt[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RegisterVectorVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->avExternDsgVarVector[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RegisterPersoVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->apExternDsgVarPerso[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RM621:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->abExternDsgVarBoolean[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RegisterFloatVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->axExternDsgVarFloat[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    }
    return p_stTree;
}

tdstNodeInterpret* fn_p_AddMainActor(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* pMainActor;
    struct CAM_Shooter_* pcs;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pMainActor = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    hCineInfo = CSH_M_hCineInfo(p_SuperObjPerso);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pMainActor) && pcs->iNumberOfMainActors < 4)
    {
        pcs->apMainActors[pcs->iNumberOfMainActors] = pMainActor;
        pcs->iNumberOfMainActors++;
    }
    return p_stTree;
}

tdstNodeInterpret* fn_p_RemoveMainActor(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int bFound = 0;
    int k;
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* pMainActor;
    struct CAM_Shooter_* pcs;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pMainActor = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    hCineInfo = CSH_M_hCineInfo(p_SuperObjPerso);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    for (k = 0; k < pcs->iNumberOfMainActors; k++)
    {
        if (pcs->apMainActors[k] == pMainActor)
            bFound = 1;
        if (bFound && k < 3)
            pcs->apMainActors[k] = pcs->apMainActors[k + 1];
    }
    if (bFound)
        pcs->iNumberOfMainActors--;
    return p_stTree;
}

void fn_InitCSH_Common(void)
{
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        stCamShooter_CV.xTheta_Init = 0.4f;
        stCamShooter_CV.xTheta_Init_mario = 0.4f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 6.0f;
        stCamShooter_CV.xDistMax_Init_mario = 7.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 8.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 6.0f;
    }
    else
    {
        stCamShooter_CV.xTheta_Init = 0.2f;
        stCamShooter_CV.xTheta_Init_mario = 0.27f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 8.3f;
        stCamShooter_CV.xDistMax_Init_mario = 9.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 12.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 8.3f;
    }
    stCamShooter_CV.xMouseFactorY = xMouseSensitivityFactor[1];
    stCamShooter_CV.xMouseFactorX = xMouseSensitivityFactor[1];
    stCamShooter_CV.vViewFinderRedIconUV1.xX = 0.627f; stCamShooter_CV.vViewFinderRedIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderRedIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderRedIconUV2.xX = 0.75f; stCamShooter_CV.vViewFinderRedIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderRedIconUV2.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV1.xX = 0.502f; stCamShooter_CV.vViewFinderWhiteIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderWhiteIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV2.xX = 0.625f; stCamShooter_CV.vViewFinderWhiteIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderWhiteIconUV2.xZ = 0.0f;
}

/* 0x004F9770 */
void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stValue)
{
    MTH3D_tdstVector* p_vWorkVectorValue;
    MTH3D_tdstVector* p_vVisibilityVectorValue;
    MTH3D_tdstVector* p_vCurrentVectorValue;
    MTH3D_tdstVector* p_vInitialVectorValue;

    p_vInitialVectorValue = NULL;
    p_vCurrentVectorValue = NULL;
    p_vVisibilityVectorValue = NULL;
    p_vWorkVectorValue = NULL;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeShiftTarget:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftTarget;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftTarget;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftTarget;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftTarget;
        break;
    case eProc_Cam_ChangeShiftPos:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftPos;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftPos;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftPos;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftPos;
        break;
    }

    CAM_fn_vChangeAVectorParameter(hCineInfo, p_vInitialVectorValue, p_vCurrentVectorValue, p_vVisibilityVectorValue, p_vWorkVectorValue, lTypeOfChange, lChangingMode, p_stValue);
}

/* 0x004F97E0 */
void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, float xValue)
{
    float* p_xWorkValue;
    float* p_xVisibilityValue;
    float* p_xCurrentValue;
    float* p_xInitialValue;

    p_xInitialValue = NULL;
    p_xCurrentValue = NULL;
    p_xVisibilityValue = NULL;
    p_xWorkValue = NULL;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeDistMin:
        p_xInitialValue = &hCineInfo->hInit->xDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMin;
        p_xWorkValue = &hCineInfo->hWork->xDistMin;
        break;
    case eProc_Cam_ChangeDistMax:
        p_xInitialValue = &hCineInfo->hInit->xDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMax;
        p_xWorkValue = &hCineInfo->hWork->xDistMax;
        break;
    case eProc_Cam_ChangeBoundDistMin:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMin;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMin;
        break;
    case eProc_Cam_ChangeBoundDistMax:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMax;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMax;
        break;
    case eProc_Cam_ChangeAngleAlpha:
        p_xInitialValue = &hCineInfo->hInit->xAngleAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleAlpha;
        break;
    case eProc_Cam_ChangeAngleShiftAlpha:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftAlpha;
        break;
    case eProc_Cam_ChangeAngleTheta:
        p_xInitialValue = &hCineInfo->hInit->xAngleTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleTheta;
        break;
    case eProc_Cam_ChangeAngleShiftTheta:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftTheta;
        break;
    case eProc_Cam_ChangeLinearSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearSpeed;
        break;
    case eProc_Cam_ChangeLinearIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearIncreaseSpeed;
        break;
    case eProc_Cam_ChangeLinearDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearDecreaseSpeed;
        break;
    case eProc_Cam_ChangeAngularSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularSpeed;
        break;
    case eProc_Cam_ChangeAngularIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularIncreaseSpeed;
        break;
    case eProc_Cam_ChangeAngularDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularDecreaseSpeed;
        break;
    case eProc_Cam_ChangeTargetSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetSpeed;
        break;
    case eProc_Cam_ChangeTargetIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetIncreaseSpeed;
        break;
    case eProc_Cam_ChangeTargetDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetDecreaseSpeed;
        break;
    case eProc_Cam_ChangeFocal:
        p_xInitialValue = &hCineInfo->hInit->xFocal;
        p_xCurrentValue = &hCineInfo->hCurrent->xFocal;
        p_xVisibilityValue = &hCineInfo->hVisibility->xFocal;
        p_xWorkValue = &hCineInfo->hWork->xFocal;
        break;
    }

    CAM_fn_vChangeARealParameter(hCineInfo, p_xInitialValue, p_xCurrentValue, p_xVisibilityValue, p_xWorkValue, lTypeOfChange, lChangingMode, xValue);
}

void FUN_004F9760(MTH3D_tdstVector* p_st2D, MTH3D_tdstVector* p_st3D, struct GLD_tdstViewportAttributes_* p_stViewport)
{
    fn_vGetViewportCoordinates(p_st2D, p_st3D, p_stViewport);
}

void FUN_004F9A60(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stMin, MTH3D_tdstVector* p_stMax)
{
    if (lChangingMode == 1)
    {
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisY, p_stMin);
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisZ, p_stMax);
    }
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, 0x4000);
}

void FUN_004F9AD0(struct CAM_Shooter_* pcs)
{
    pcs->bIsBot = pcs->bRaiseCamera = pcs->bSideCollision = pcs->bStartAlignCamera = pcs->bVerticalCollision = pcs->bWasClimbing = pcs->bFastAlign = pcs->bIsJumpFalling = pcs->bLowCeiling = pcs->bObstacleCollision = pcs->bAlignCamera = pcs->bAutoAlign = pcs->bCollision = pcs->bCollisionAlign = 0;
}

void FUN_004F9B30(struct CAM_Shooter_* pcs, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stVector)
{
    if (lChangingMode == 1)
    {
        MTH3D_M_vCopyVector(&pcs->hCineInfo->stForcePosition, p_stVector);
    }
    CAM_fn_vSetResetInternalFlag(pcs->hCineInfo, &pcs->hCineInfo->hCurrent->uwIAFlags, &pcs->hCineInfo->hVisibility->uwIAFlags, &pcs->hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, 0x2000);
}

int FUN_004F9BA0(HIE_tdstSuperObject* hPerso, tdstComport* p_stComport)
{
    AI_tdstMind* p_stMind = hPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    if (p_stMind->p_stIntelligence)
        return p_stMind->p_stIntelligence->p_stCurrentComport == p_stComport;
    return 0;
}

void FUN_004F9BD0(struct tdstCineinfo_* hCineInfo, HIE_tdstSuperObject* hTarget)
{
    hCineInfo->hCurrent->hSuperObjectTargeted = hTarget;
    hCineInfo->hVisibility->hSuperObjectTargeted = hTarget;
    hCineInfo->hWork->hSuperObjectTargeted = hTarget;
    CAM_fn_vUpdateTargetPosition(hCineInfo);
}

__inline void CSH_vCheckRestart(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDistance;

    if (*(char*)pcs->abExternDsgVarBoolean[3])
    {
        MTH3D_M_vSubVectorASM(&vDistance, pcs->pTargetActor_position, (MTH3D_tdstVector*)pcs->avExternDsgVarVector[1]);
        if (MTH3D_M_xNormVector(&vDistance) < 1.0f)
        {
            CAM_fn_vInitCompleteCineinfo(hCineInfo);
            FUN_004F9BD0(hCineInfo, pcs->pTargetActor);
            switch (pcs->iMode)
            {
            case 3:
                fn_InitStrafeLockMode(pcs);
                break;
            case 2:
                fn_InitMarioMode(pcs);
                break;
            case 1:
                fn_InitBackMode(pcs);
                break;
            }
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            FUN_004F9A60(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
            pcs->ulAlignDelayTime = 0;
            *(char*)pcs->abExternDsgVarBoolean[3] = 0;
        }
    }
}

__inline void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs)
{
    lInputAxisX = *(int*)pcs->aiExternDsgVarInt[0];
    lInputAxisY = *(int*)pcs->aiExternDsgVarInt[1];
    lInputAxisV = pcs->bIsBot ? 0 : *(int*)pcs->aiExternDsgVarInt[2];
    lInputAxisZ = *(int*)pcs->aiExternDsgVarInt[3];
    bMovedX = lInputAxisX < -25 || lInputAxisX > 25;
    bMovedY = lInputAxisY < -25 || lInputAxisY > 25;
    if (pcs->bMouseDriven)
    {
        bMovedCameraX = lInputAxisV != 0;
        bMovedCameraY = lInputAxisZ != 0;
    }
    else
    {
        bMovedCameraX = lInputAxisV < -25 || lInputAxisV > 25;
        bMovedCameraY = lInputAxisZ < -25 || lInputAxisZ > 25;
    }
}

__inline void CSH_vUpdateMouseAlpha(struct CAM_Shooter_* pcs)
{
    float xDelta;

    if (bMovedCameraX)
    {
        if (lInputAxisV < 0)
            xDelta = lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        else
            xDelta = lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        pcs->xAlpha_User -= xDelta;
        if (pcs->xAlpha_User > 1.0f)
            pcs->xAlpha_User = 1.0f;
        else if (pcs->xAlpha_User < -1.0f)
            pcs->xAlpha_User = -1.0f;
    }
}

unsigned char fn_BackMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vPos;

    CSH_vCheckRestart(pcs);

    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);

    CSH_fn_vReadInputs(pcs);
    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;

    if (FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            pcs->bStartAlignCamera = 1;
        }
        else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000)
        {
            if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) < 0.1f)
            {
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 8.0f);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 1.0f);
            }
            else
            {
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 16.0f);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 2.0f);
            }
        }
    }
    else if (pcs->bWasClimbing)
    {
        pcs->bWasClimbing = 0;
        pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000 && fn_bCollideWithGround(pcs->pTargetSkin))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 2000
             && FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Wait))
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 16.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 1.0f);
    }

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    FUN_004F9A60(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);

    fn_CollisionRayCast(pcs->pCamera, pcs->vCameraPosition, &vVectorZ, 0);
    MTH3D_M_vCopyVector(&pcs->vCeilingCollisionPoint, &g_stCollideResultPoint);

    FUN_004FA4E0(pcs);

    if (FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Hang) || FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        if (pcs->bMouseDriven)
            CSH_vUpdateMouseAlpha(pcs);
        else
            FUN_004FA6A0(pcs);
    }
    else
        pcs->xAlpha_User = 0.0f;

    if (pcs->bMouseDriven)
        FUN_004FB390(pcs);
    else
        FUN_004FB0A0(pcs);

    pcs->xTheta_Current = pcs->xTheta_User;

    if (!pcs->bMouseDriven)
        FUN_004FA760(pcs);

    FUN_004FA950(pcs);
    FUN_004FB010(pcs);
    FUN_004FB9B0(pcs);

    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, pcs->xAlpha_User);

    if (pcs->bMouseDriven && MTH_M_xAbs((float)lInputAxisV) > 400.0f)
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 290.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 290.0f);
        FUN_004FBA20(&vPos, pcs);
        FUN_004F9B30(pcs, 1, 1, &vPos);
    }

    return 0;
}

__inline void fn_InitBackMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShiftPos;

    FUN_004F9AD0(pcs);
    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CSH_M_SetFlag(uwIAFlags, 1, 0x80);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x4);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, 35.7f);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x1);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x10);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x8);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x2);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x20);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x40);
    CSH_M_SetFlag(uwIAFlags, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 56.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    pcs->xDeltaTheta_User = 0.0f;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    pcs->hWaterGMT = (struct GMT_tdstGameMaterial_*)stCamShooter_CV.hVMTViewFinder_white;
}

void FUN_004FA4E0(struct CAM_Shooter_* pcs)
{
    float xDelta;
    int bReset;

    bReset = *(char*)pcs->abExternDsgVarBoolean[2];
    if (bMovedCameraY && (lInputAxisZ <= 0 || MTH3D_M_bIsNullVector(&pcs->vCeilingCollisionPoint)) && !bReset)
    {
        if (pcs->bMouseDriven)
            xDelta = -(lInputAxisZ / stCamShooter_CV.xMouseFactorY * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
        else if (lInputAxisZ < 0)
        {
            xDelta = (float)(lInputAxisZ + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 11000.0;
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (float)(lInputAxisZ - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 11000.0;
            xDelta = xDelta * xDelta;
        }
        pcs->xDeltaTheta_User -= xDelta;
        pcs->xTheta_User = pcs->xDeltaTheta_User + pcs->xTheta_Default;
        if (pcs->xTheta_User > pcs->xTheta_Max)
        {
            pcs->xTheta_User = pcs->xTheta_Max;
            pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
        }
        else if (pcs->xTheta_User < pcs->xTheta_Min)
        {
            pcs->xTheta_User = pcs->xTheta_Min;
            pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
        }
    }
    else if (bReset)
    {
        pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
        pcs->xDeltaTheta_User = 0.0f;
    }
    pcs->iOldInputAxisZ = lInputAxisZ;
}

void FUN_004FA6A0(struct CAM_Shooter_* pcs)
{
    float xDelta;

    if (!bMovedCameraX)
        pcs->xAlpha_User = 0.0f;
    else
    {
        if (lInputAxisV < 0)
        {
            xDelta = (float)(lInputAxisV + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 13000.0;
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (float)(lInputAxisV - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 13000.0;
            xDelta = xDelta * xDelta;
        }
        pcs->xAlpha_User -= xDelta;
        if (pcs->xAlpha_User > 1.0f)
            pcs->xAlpha_User = 1.0f;
        else if (pcs->xAlpha_User < -1.0f)
            pcs->xAlpha_User = -1.0f;
    }
}

void FUN_004FA760(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSighting;
    float xAngle;
    float xDist;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    if (xAngle > 0.2
        && !FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Hang)
        && !FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->bFastAlign = 1;
        pcs->xFastAlign_StartDistance = pcs->xDistMax;
    }
    if (pcs->bFastAlign)
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 180.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 80.0f);
        CSH_M_SetFlag(uwDNMFlags, 0, 4);
        CSH_M_SetFlag(uwDNMFlags, 1, 8);
        if (xAngle > 1.5707964f)
        {
            xDist = (xAngle - 1.5707964f) * 0.63661975f;
            xDist = 6.0f + xDist * (pcs->xFastAlign_StartDistance - 6.0f);
            if (xDist < pcs->xDistMax)
                pcs->xDistMax = xDist;
        }
        else if (xAngle > 0.2)
        {
            xDist = (xAngle - 1.5707964f) * 0.63661975f;
            xDist = 6.0f + xDist * (pcs->xDistMax_Default - 6.0f);
            if (xDist < pcs->xDistMax)
                pcs->xDistMax = xDist;
        }
        else
            pcs->bFastAlign = 0;
    }
}

void FUN_004FA950(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vCameraDistance;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vCollidePoint;
    MTH3D_tdstVector vTemp;
    float xNorm;
    float xDist;

    xNorm = pcs->xDistMax;
    MTH3D_M_vMulScalarVector(&vCameraDistance, xNorm, &pcs->vCameraSighting);
    vOrigin.xX = pcs->pTargetActor_position->xX;
    vOrigin.xY = pcs->pTargetActor_position->xY;
    vOrigin.xZ = pcs->pTargetActor_position->xZ + 1.5;
    vCollidePoint.xX = 0.0f;
    vCollidePoint.xY = 0.0f;
    vCollidePoint.xZ = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vHorizon, 0.7f, &vHorizon);
    MTH3D_M_vSubVectorASM(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    MTH3D_M_vNegVector(&vHorizon, &vHorizon);
    MTH3D_M_vSubVectorASM(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    if (!MTH3D_M_bIsNullVector(&vCollidePoint))
    {
        xNorm -= 0.6f;
        if (xNorm < 1.3f)
            xNorm = 1.3f;
        MTH3D_M_vSubVectorASM(&vCollidePoint, &vCollidePoint, &vHorizon);
        pcs->xDistMax = xNorm;
        if (xNorm < 2.0f)
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 4);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 0x20);
        }
    }
}

void FUN_004FB010(struct CAM_Shooter_* pcs)
{
    float xDist;

    if (!FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb)
        && !FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Hang)
        && pcs->xTheta_Current < pcs->xTheta_Default)
    {
        xDist = (pcs->xTheta_Current - pcs->xTheta_Min) / (pcs->xTheta_Default - pcs->xTheta_Min) * (pcs->xDistMax_Default - 3.0f) + 3.0f;
        if (xDist < pcs->xDistMax)
            pcs->xDistMax = xDist;
    }
}

void FUN_004FB0A0(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector v2D;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vIcon;
    int bLocked;

    bLocked = 0;
    fn_GetPersoSighting(&vDir, pcs->pTargetActor);
    vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
    MTH3D_M_vAddVectorASM(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    MTH3D_M_vMulScalarVector(&vDir, 200.0f / MTH3D_M_xNormVector(&vDir), &vDir);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 2);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == 2 && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            bLocked = 1;
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = g_hSuperObjectHit;
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
        }
    }
    else
    {
        MTH3D_M_vAddVectorASM(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }

    FUN_004F9760(&v2D, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vCopyVector(&vIcon, &v2D);
    v2D.xX -= pcs->xViewFinderWidth_2;
    v2D.xY -= pcs->xViewFinderHeight_2;
    vIcon.xX += pcs->xViewFinderWidth_2;
    vIcon.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVectorASM(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vMulScalarVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], MTH3D_M_xInvNormVector(&vDir), &vDir);
    if (bLocked)
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

void FUN_004FB390(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vTemp;
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector v2D;
    MTH3D_tdstVector vIcon;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vHit;
    MTH3D_tdstVector vCenter;
    MTH3D_tdstVector vNormal;
    unsigned char bBack;
    float xT;
    float xMinDist;
    float xDist;
    int bLocked;
    int i;

    bLocked = 0;
    vDir.xX = pcs->vCameraSighting.xX;
    vDir.xY = pcs->vCameraSighting.xY;
    vDir.xZ = 0.0f;
    vDir.xZ = fn_xAngleVectorVertical(&pcs->vCameraSighting, &vDir) + pcs->xTheta_Default;
    MTH3D_M_vAddVectorASM(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    MTH3D_M_vMulScalarVector(&vDir, 200.0f / MTH3D_M_xNormVector(&vDir), &vDir);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, pcs->bAutoAim ? 2 : 0);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == 2 && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            bLocked = 1;
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = g_hSuperObjectHit;
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            if (!pcs->bAutoAim)
            {
                MTH3D_M_vSubVectorASM(&vTemp, &vOrigin, &g_stCollideResultPoint);
                xMinDist = MTH3D_M_xNormVector(&vTemp);
                for (i = 0; i < pcs->iNumberOfMainActors; i++)
                {
                    MTH3D_M_vAddVectorASM(&vCenter, (MTH3D_tdstVector*)&pcs->apMainActors[i]->hGlobalMatrix->stTransformMatrix.stCol_3, &vVectorZ);
                    if (INT_fn_bIntersectSemiAxeWithSphere(&vOrigin, &vDir, &vCenter, 2.0f, &bBack, &xT, &vHit, &vNormal))
                    {
                        MTH3D_M_vSubVectorASM(&vTemp, &vOrigin, &vHit);
                        xDist = MTH3D_M_xNormVector(&vTemp);
                        if (xDist < xMinDist)
                        {
                            xMinDist = xDist;
                            bLocked = 1;
                            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &vHit);
                            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = pcs->apMainActors[i];
                        }
                    }
                }
            }
        }
    }
    else
    {
        MTH3D_M_vAddVectorASM(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }

    FUN_004F9760(&v2D, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vSubVectorASM(&vTemp, &v2D, &pcs->v2DViewFinderPosition);
    if (MTH3D_M_xNormVector(&vTemp) > 3.0f)
    {
        MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &v2D);
    }
    else
    {
        MTH3D_M_vMulScalarVector(&vTemp, 0.5f, &vTemp);
        if (MTH3D_M_xNormVector(&vTemp) < 0.5)
        {
            MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &v2D);
        }
        else
        {
            MTH3D_M_vAddVectorASM(&pcs->v2DViewFinderPosition, &pcs->v2DViewFinderPosition, &vTemp);
        }
    }

    MTH3D_M_vCopyVector(&vIcon, &pcs->v2DViewFinderPosition);
    v2D.xX -= pcs->xViewFinderWidth_2;
    v2D.xY -= pcs->xViewFinderHeight_2;
    vIcon.xX += pcs->xViewFinderWidth_2;
    vIcon.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVectorASM(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vMulScalarVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], MTH3D_M_xInvNormVector(&vDir), &vDir);
    if (bLocked)
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

void FUN_004FB9B0(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShift;

    if (pcs->xDistMax < 4.0f)
    {
        vShift.xX = hCineInfo->hCurrent->stShiftPos.xX;
        vShift.xY = hCineInfo->hCurrent->stShiftPos.xY;
        vShift.xZ = hCineInfo->hCurrent->stShiftPos.xZ + (4.0f - pcs->xDistMax) / 3.0f;
        fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 1, 1, &vShift);
    }
}

void FUN_004FBA20(MTH3D_tdstVector* p_vPos, struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vHorizon;

    MTH3D_M_vAddVectorASM(p_vPos, pcs->pTargetActor_position, &hCineInfo->hWork->stShiftPos);
    fn_GetPersoNegativeSighting(&vDir, pcs->pTargetActor);
    fn_GetPersoHorizon(&vHorizon, pcs->pTargetActor);
    MTH3D_M_vMulScalarVector(&vDir, pcs->xDistMax, &vDir);
    fn_RotateVectorByAngle(&vDir, pcs->xTheta_Current, &vHorizon);
    fn_RotateVectorByAngle(&vDir, pcs->xAlpha_User, &vVectorZ);
    MTH3D_M_vAddVectorASM(p_vPos, p_vPos, &vDir);
}

__inline void fn_InitMarioMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShiftPos;

    FUN_004F9AD0(pcs);
    CSH_M_SetFlag(uwIAFlags, 0, 0x80);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x4);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x1);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x10);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x8);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x2);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x20);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularIncreaseSpeed, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularDecreaseSpeed, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearIncreaseSpeed, 0, 1, 5.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearDecreaseSpeed, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 24.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 0, 1, 24.0f);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x40);
    CSH_M_SetFlag(uwIAFlags, 1, 8);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 4.5f;
    }
    else
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 3.0f;
    }
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    pcs->bIsBot = *(char*)pcs->abExternDsgVarBoolean[4];
}

void fn_GetTheoreticalPosition_UsingRealPosition(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    float xNorm;
    MTH3D_tdstVector* p_vShift;
    MTH3D_tdstVector vCenter;
    MTH3D_tdstVector vDiff;
    MTH3D_tdstVector vHorizon;

    if (iMode == 0)
        p_vShift = &hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVectorASM(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vSubVectorASM(&vDiff, pcs->vCameraPosition, &vCenter);
    vDiff.xZ = 0.0f;
    xNorm = MTH3D_M_xNormVector(&vDiff);
    if (xNorm == 0.0f)
    {
        MTH3D_M_vCopyVector(vTPosition, pcs->vCameraPosition);
        return;
    }
    MTH3D_M_vMulScalarVector(&vDiff, pcs->xDistMax / xNorm, &vDiff);
    fn_GetPersoNegativeSighting(&vHorizon, pcs->pCamera);
    vHorizon.xZ = 0.0f;
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    MTH3D_M_vMulScalarVector(&vHorizon, MTH3D_M_xQuickInvNormVector(&vHorizon), &vHorizon);
    fn_RotateVectorByAngle(&vDiff, pcs->bObstacleCollision ? pcs->xTheta_Imposed : pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVectorASM(vTPosition, &vCenter, &vDiff);
}

void FUN_004FC040(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    MTH3D_tdstVector* p_vShift;
    MTH3D_tdstVector vCenter;
    MTH3D_tdstVector vDiff;
    MTH3D_tdstVector vHorizon;

    if (iMode == 0)
        p_vShift = &hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVectorASM(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vMulScalarVector(&vDiff, pcs->xDistMax, &pcs->vRefAxis);
    MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    fn_RotateVectorByAngle(&vDiff, pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVectorASM(vTPosition, &vCenter, &vDiff);
}

float FUN_004FC160(struct CAM_Shooter_* pcs)
{
    float xDist;

    if (pcs->xTheta_User < pcs->xTheta_Default)
        xDist = (pcs->xTheta_User - pcs->xTheta_Min) * (pcs->xDistMax_Default - 4.5) / (pcs->xTheta_Default - pcs->xTheta_Min) + 4.5;
    else
        xDist = (pcs->xTheta_User - pcs->xTheta_Max) * (pcs->xDistMax_Default - 2.0f) / (pcs->xTheta_Default - pcs->xTheta_Max) + 2.0f;
    if (xDist > pcs->xDistMax_Default)
        xDist = pcs->xDistMax_Default;
    return xDist;
}

void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, MTH3D_tdstVector* p_vOrigin, float xDistanceToTarget)
{
    MTH3D_tdstVector vRayCast;
    MTH3D_tdstVector vTemp;
    MTH3D_tdstVector vHorizon;
    float xFactor;
    float xAngle;
    float xTheoreticalDistance;
    float xNewTheta;
    static float xMultiplier = 1.0f;

    xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &vVectorZ));
    if (xAngle < 0.7853982f || xAngle > 2.3561945f)
    {
        pcs->xDistMax = xDistanceToTarget;
        pcs->xTheta_Imposed = pcs->xTheta_User;
    }
    else
    {
        xTheoreticalDistance = pcs->xDistMax_Default + 0.6f;
        xFactor = (xTheoreticalDistance - xDistanceToTarget) / xTheoreticalDistance;
        if (xFactor < 0.0f)
            xFactor = 0.0f;
        else
            xFactor *= xMultiplier;
        xNewTheta = (1.0f - pcs->xTheta_Default) * xFactor + pcs->xTheta_Default;
        if (xNewTheta > 1.0f)
            xNewTheta = 1.0f;
        pcs->xTheta_Imposed = xNewTheta;
        MTH3D_M_vCopyVector(&vRayCast, &pcs->vRayCastDirection);
        vRayCast.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&vRayCast))
            fn_GetPersoNegativeSighting(&vRayCast, pcs->pTargetActor);
        MTH3D_M_vMulScalarVector(&vRayCast, xTheoreticalDistance / MTH3D_M_xNormVector(&vRayCast), &vRayCast);
        MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
        fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
        fn_RotateVectorByAngle(&vRayCast, xNewTheta, &vHorizon);
        fn_CollisionRayCast(pcs->pCamera, &pcs->vRayCastOrigin, &vRayCast, 0);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
            pcs->xDistMax = pcs->xDistMax_Default;
        else
        {
            MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &pcs->vRayCastOrigin);
            pcs->xDistMax = MTH3D_M_xNormVector(&vTemp) - 0.6f;
            if (pcs->xDistMax < pcs->xDistMax_Default)
            {
                pcs->bObstacleCollision = 1;
                if (pcs->xDistMax < 1.0f)
                    pcs->xDistMax = 1.0f;
            }
            else
                pcs->xDistMax = pcs->xDistMax_Default;
        }
    }
}

void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, MTH3D_tdstVector* vRayCastDirection, MTH3D_tdstVector* vCentralSegment, MTH3D_tdstVector* p_vShift)
{
    MTH3D_tdstVector vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(vRayCastDirection, vCentralSegment);
    if ((xNorm = MTH3D_M_xNormVector(vRayCastDirection)) != 0.0f)
    {
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default / xNorm + 0.6f, vRayCastDirection);
    }
    else
    {
        fn_GetPersoNegativeSighting(&vTemp, pcs->pCamera);
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default + 0.6f, &vTemp);
    }
}

__inline void CSH_vCheckClimb(struct CAM_Shooter_* pcs)
{
    float xSpeed;

    if (FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->bStartAlignCamera = 1;
        }
    }
    else
    {
        pcs->bWasClimbing = 0;
        if (pcs->bLowCeiling)
        {
            CSH_M_SetFlagOnce(uwIAFlags, 1, 0x80);
            pcs->xTheta_Default = 0.1f;
            bMovedCameraY = 0;
        }
        else if (!fn_bCollideWithGround(pcs->pTargetSkin) && pcs->pTargetActor_speed->xZ < -0.2 && !FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb))
        {
            CSH_M_SetFlagOnce(uwIAFlags, 1, 0x80);
            CSH_M_SetFlagOnce(uwDNMFlags, 1, 0x20);
            CSH_M_SetFlagOnce(uwDNMFlags, 1, 2);
            xSpeed = MTH3D_M_xNormVector(pcs->pTargetActor_speed) * 1.1;
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, xSpeed);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, xSpeed);
        }
        else
            pcs->bRaiseCamera = 0;
    }
}

__inline void CSH_vComputeTargetAngle(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSighting;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
}

__inline void CSH_vLimitDistance(struct CAM_Shooter_* pcs)
{
    float xDist;

    xDist = FUN_004FC160(pcs);
    if (xDist < pcs->xDistMax)
        pcs->xDistMax = xDist;
}

unsigned char fn_MarioMode(struct CAM_Shooter_* pcs)
{
    float xAngularSpeed;

    CSH_vCheckRestart(pcs);
    if (*(char*)pcs->abExternDsgVarBoolean[0] && !pcs->bIsBot)
        return 3;

    CSH_fn_vReadInputs(pcs);
    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    FUN_004FCB50(pcs);
    CSH_vCheckClimb(pcs);
    CSH_vComputeTargetAngle(pcs);
    FUN_004FCE70(pcs);
    if (!pcs->bAlignCamera)
        FUN_004FCFB0(pcs);
    if (fn_bCollideWithGround(pcs->pTargetSkin) && MTH_M_xAbs(pcs->xTargetAngle) > 1.5707964f)
        CSH_M_SetFlagOnce(uwIAFlags, 1, 0x80);
    FUN_004FC040(&pcs->vTheoreticalPosition, pcs, 0);
    FUN_004FD1A0(pcs);
    FUN_004FDD10(pcs);
    FUN_004FDEF0(pcs);
    CSH_vLimitDistance(pcs);
    FUN_004FE0B0(pcs);
    xAngularSpeed = MTH_M_xSqrt(pcs->xDistMax * 0.1f) * 3.5;
    if (xAngularSpeed > 3.5 || bMovedCameraX || bMovedCameraY)
        xAngularSpeed = 3.5f;
    else if (xAngularSpeed < 1.0f)
        xAngularSpeed = 1.0f;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, xAngularSpeed);
    FUN_004FE1E0(pcs);
    MTH3D_M_vCopyVector(&pcs->vOldPosition, pcs->vCameraPosition);
    return 0;
}

void FUN_004FCB50(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vVertical;
    float xSpeedX;
    float xSpeedY;

    if (bMovedCameraX)
    {
        if (lInputAxisV < 0)
            xSpeedX = (float)(lInputAxisV + 25);
        else
            xSpeedX = (float)(lInputAxisV - 25);
    }
    else
        xSpeedX = 0.0f;
    if (bMovedCameraY)
    {
        if (lInputAxisZ < 0)
            xSpeedY = (float)(25 - lInputAxisZ);
        else
            xSpeedY = (float)(-25 - lInputAxisZ);
    }
    else
        xSpeedY = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vHorizon, xSpeedX, &vHorizon);
    fn_GetPersoBanking(&vVertical, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vVertical, xSpeedY, &vVertical);
    MTH3D_M_vAddVectorASM(&pcs->vProposedSpeed, &vHorizon, &vVertical);
    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
    {
        MTH3D_M_vMulScalarVector(&pcs->vProposedSpeed, MTH3D_M_xInvNormVector(&pcs->vProposedSpeed), &pcs->vProposedSpeed);
    }

    if (pcs->bAlignCamera)
    {
        fn_GetPersoHorizon(&pcs->vActualSpeed, pcs->pCamera);
        if (pcs->xTargetAngle > 0.0f)
        {
            MTH3D_M_vNegVector(&pcs->vActualSpeed, &pcs->vActualSpeed);
        }
    }
    else
    {
        MTH3D_M_vSubVectorASM(&pcs->vActualSpeed, pcs->vCameraPosition, &pcs->vOldPosition);
        if (MTH3D_M_xNormVector(&pcs->vActualSpeed) > 0.05)
        {
            MTH3D_M_vMulScalarVector(&pcs->vActualSpeed, MTH3D_M_xInvNormVector(&pcs->vActualSpeed), &pcs->vActualSpeed);
        }
        else
        {
            MTH3D_M_vNullVector(&pcs->vActualSpeed);
        }
    }
}

void FUN_004FCE70(struct CAM_Shooter_* pcs)
{
    float xDelta;
    float xDefault;

    if (!pcs->bIsDigitalInput)
    {
        xDefault = pcs->xTheta_Default;
        if (!bMovedCameraY)
        {
            pcs->xDeltaTheta_User *= 0.5f;
            xDelta = pcs->xDeltaTheta_User;
            if (MTH_M_xAbs(xDelta) < 0.05)
            {
                pcs->xDeltaTheta_User = 0.0f;
                pcs->xTheta_User = xDefault;
            }
            else
                pcs->xTheta_User = xDelta + xDefault;
        }
        else
        {
            xDelta = (float)lInputAxisZ;
            if (xDelta < 0.0f)
                xDelta += 12.0f;
            else
                xDelta -= 12.0f;
            xDelta = xDelta * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 13000.0;
            pcs->xDeltaTheta_User -= xDelta * MTH_M_xAbs(xDelta);
            pcs->xTheta_User = pcs->xDeltaTheta_User + xDefault;
        }
    }
    if (pcs->xTheta_User > pcs->xTheta_Max)
    {
        pcs->xTheta_User = pcs->xTheta_Max;
        pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
    }
    else if (pcs->xTheta_User < pcs->xTheta_Min)
    {
        pcs->xTheta_User = pcs->xTheta_Min;
        pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
    }
}

void FUN_004FCFB0(struct CAM_Shooter_* pcs)
{
    int lAxis;

    if (bMovedCameraX)
    {
        CSH_M_SetFlagOnce(uwIAFlags, 1, 0x80);
        CSH_M_SetFlagOnce(uwDNMFlags, 0, 4);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 6.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 67.0f);
        pcs->ulAlignDelayTime = 0;
        lAxis = (lInputAxisV > 0 ? lInputAxisV - 12 : lInputAxisV + 12);
        fn_RotateVectorByAngle(&pcs->vRefAxis, (float)lAxis * -0.000025 * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime, &vVectorZ);
    }
    else if (!pcs->bSideCollision)
    {
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pCamera);
        pcs->vRefAxis.xZ = 0.0f;
        if (!MTH3D_M_bIsNullVector(&pcs->vRefAxis))
        {
            MTH3D_M_vMulScalarVector(&pcs->vRefAxis, MTH3D_M_xInvNormVector(&pcs->vRefAxis), &pcs->vRefAxis);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
}

void FUN_004FD1A0(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSegment;
    MTH3D_tdstVector vRayCastDirection1;
    MTH3D_tdstVector vRayCastDirection2;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vTemp;
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vOrigin1;
    MTH3D_tdstVector vOrigin2;
    float xAngle;
    float xAngleXOY;
    float xDist1;
    float xDist2;
    float xDistance;
    int bOk;
    unsigned char bOtherWall;
    int bWall;
    int bHit1;
    int bHit2;

    MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
    vOrigin.xZ += (FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Hang) || FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb)) ? 3.5 : 1.5;
    if (pcs->bAlignCamera && !pcs->bObstacleCollision)
    {
        fn_GetTheoreticalPosition_UsingRealPosition(&vTemp, pcs, 0);
        MTH3D_M_vSubVectorASM(&vSegment, &vTemp, &vOrigin);
    }
    else
    {
        MTH3D_M_vSubVectorASM(&vSegment, &pcs->vTheoreticalPosition, &vOrigin);
    }

    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
    {
        MTH3D_M_vMulScalarVector(&vDir, MTH3D_M_xInvNormVector(&pcs->vProposedSpeed), &pcs->vProposedSpeed);
        bOk = 1;
    }
    else if (!MTH3D_M_bIsNullVector(&pcs->vActualSpeed))
    {
        MTH3D_M_vMulScalarVector(&vDir, MTH3D_M_xInvNormVector(&pcs->vActualSpeed), &pcs->vActualSpeed);
        bOk = 1;
    }
    else
    {
        MTH3D_M_vNullVector(&vDir);
        bOk = 0;
    }
    if (bOk)
        bOk = MTH_M_xAbs(MTH3D_M_xDotProductVector(&pcs->vCameraSighting, &vDir)) < 0.95;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    if (!pcs->bObstacleCollision && bOk)
    {
        pcs->iIndexSector = (long)(fn_xAngleVectorVertical(&vDir, &vHorizon) * 0.63661975f);
        xAngle = pcs->iIndexSector * 1.5707964f;
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift, &vHorizon);
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift1, &vHorizon);
        if (xAngle >= 0.0f)
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle + 0.7853982f, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle - 0.7853982f, &pcs->vCameraSighting);
        }
        else
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle - 0.7853982f, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle + 0.7853982f, &pcs->vCameraSighting);
        }
    }
    fn_CreateRaycastDirection(pcs, &vRayCastDirection1, &vSegment, &pcs->vCheckCollisionShift);
    fn_CreateRaycastDirection(pcs, &vRayCastDirection2, &vSegment, &pcs->vCheckCollisionShift1);

    MTH3D_M_vAddVectorASM(&vOrigin1, &vOrigin, &pcs->vCheckCollisionShift);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin1, &vRayCastDirection1, 0);
    bHit1 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    MTH3D_M_vSubVectorASM(&vTemp, &vOrigin1, &g_stCollideResultPoint);
    xDist1 = MTH3D_M_xNormVector(&vTemp);
    MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
    MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);

    MTH3D_M_vAddVectorASM(&vOrigin2, &vOrigin, &pcs->vCheckCollisionShift1);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin2, &vRayCastDirection2, 0);
    MTH3D_M_vSubVectorASM(&vTemp, &vOrigin2, &g_stCollideResultPoint);
    xDist2 = MTH3D_M_xNormVector(&vTemp);
    bHit2 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    pcs->bCollision = bHit1 || bHit2;
    if ((xDist1 > xDist2 || !bHit1) && bHit2)
    {
        MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection2);
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin2);
    }
    else
    {
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin1);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection1);
    }

    if (pcs->bCollision)
    {
        MTH3D_M_vSubVectorASM(&vTemp, &vOrigin, &pcs->vCollisionPoint);
        xDistance = MTH3D_M_xNormVector(&vTemp);
        MTH3D_M_vAddVectorASM(&vTemp, &pcs->vRayCastOrigin, &pcs->vRayCastDirection);
        MTH3D_M_vNegVector(&vRayCastDirection1, &pcs->vRayCastDirection);
        fn_CollisionRayCast(pcs->pCamera, &vTemp, &vRayCastDirection1, 0);
        bOtherWall = !MTH3D_M_bIsNullVector(&g_stCollideResultVector) && !MTH3D_M_bEqualVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        if (bOtherWall)
        {
            if (!bMovedCameraX)
            {
                xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &g_stCollideResultVector));
                xAngleXOY = MTH_M_xAbs(fn_xAngleVectorXOY(&pcs->vNormalCollision, &g_stCollideResultVector));
                bWall = (xAngle < 0.7853982f || xAngle > 2.3561945f) && xAngleXOY < 2.3561945f;
                if (bWall)
                {
                    if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) > 0.1)
                    {
                        if (!pcs->bAlignCamera)
                            pcs->bStartAlignCamera = 1;
                        pcs->bObstacleCollision = 0;
                    }
                    else
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                }
                else
                {
                    fn_xAngleVectorVertical(&g_stCollideResultVector, &vVectorZ);
                    MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, pcs->vCameraPosition);
                    if (lInputAxisZ > 25 || pcs->bObstacleCollision)
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    else
                    {
                        fn_GetPersoNegativeSighting(&vRayCastDirection1, pcs->pTargetActor);
                        MTH3D_M_vMulScalarVector(&vRayCastDirection1, pcs->xDistMax_Default, &vRayCastDirection1);
                        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vRayCastDirection1, 0);
                        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                        {
                            if (!pcs->bAlignCamera)
                                pcs->bStartAlignCamera = 1;
                            pcs->bObstacleCollision = 0;
                        }
                        else
                            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    }
                }
            }
            else
                fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
        }
        else
            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
    }
    else
        pcs->bObstacleCollision = 0;
}

void FUN_004FDD10(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSighting;

    if (bMovedX || bMovedY || bMovedCameraX || bMovedCameraY)
        pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulAlignDelayTime > 2000 || *(char*)pcs->abExternDsgVarBoolean[2])
    {
        pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        pcs->bAutoAlign = 1;
        pcs->bStartAlignCamera = 1;
    }
    else if (FUN_004F9BA0(pcs->pTargetActor, pcs->pMAComport_Climb))
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    if (pcs->bStartAlignCamera)
    {
        if (!pcs->bAlignCamera)
        {
            pcs->bAlignCamera = 1;
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        fn_GetPersoNegativeSighting(&vSighting, pcs->pCamera);
        if (MTH_M_xAbs(fn_xAngleVectorXOY(&vSighting, &pcs->vRefAxis)) > 0.1 && !pcs->bSideCollision)
        {
            CSH_M_SetFlagOnce(uwIAFlags, 1, 0x80);
            CSH_M_SetFlagOnce(uwDNMFlags, 1, 8);
        }
        else
        {
            pcs->bAutoAlign = 0;
            pcs->bAlignCamera = 0;
            pcs->bStartAlignCamera = 0;
        }
    }
    else if (!bMovedCameraX && !pcs->bAlignCamera)
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleShiftAlpha, 1, 1, 3.2f);
}

void FUN_004FDEF0(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDiff;
    MTH3D_tdstVector vFlat;

    if (!pcs->bVerticalCollision && !pcs->bObstacleCollision)
        pcs->xTheta_Current = pcs->xTheta_User;
    else
    {
        if (pcs->xTheta_User < pcs->xTheta_Default)
        {
            MTH3D_M_vAddVectorASM(&vDiff, pcs->pTargetActor_position, &hCineInfo->hCurrent->stShiftPos);
            MTH3D_M_vSubVectorASM(&vDiff, &pcs->vTheoreticalPosition, &vDiff);
            if (MTH3D_M_xNormVector(&vDiff) < 0.5)
            {
                MTH3D_M_vCopyVector(&vFlat, &vDiff);
                vFlat.xZ = 0.0f;
                pcs->xTheta_Current = fn_xAngleVectorVertical(&vDiff, &vFlat);
            }
            else
                pcs->xTheta_Current = pcs->xTheta_Imposed + pcs->xTheta_User - pcs->xTheta_Default;
            if (pcs->xTheta_Current < 0.2f)
                pcs->xTheta_Current = 0.2f;
        }
        else if (pcs->xTheta_User > pcs->xTheta_Imposed)
            pcs->xTheta_Current = pcs->xTheta_User;
        else
            pcs->xTheta_Current = pcs->xTheta_Imposed;
        pcs->xTheta_Imposed = pcs->xTheta_Current;
    }
}

void FUN_004FE0B0(struct CAM_Shooter_* pcs)
{
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    FUN_004F9A60(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    if (MTH_M_xAbs(pcs->xDistMax - pcs->xOldDistMax) > 0.2 || pcs->bObstacleCollision)
    {
        CSH_M_SetFlagOnce(uwIAFlags, 1, 0x80);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 180.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, 180.0f);
    }
    pcs->xOldDistMax = pcs->xDistMax;
}

void FUN_004FE1E0(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector v2D;
    MTH3D_tdstVector vIcon;
    MTH3D_tdstVector vOrigin;
    int bLocked;

    bLocked = 0;
    if (pcs->xTargetAngle < -1.5707964f || pcs->xTargetAngle > 1.5707964f)
    {
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vVectorZ.xX, &vVectorZ.xX, 0.0f, stCamShooter_CV.hVMTViewFinder_red);
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
        MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
        vOrigin.xZ += 1.0f;
        MTH3D_M_vMulScalarVector(&vDir, 200.0f, &vDir);
        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 2);
        if (g_hSuperObjectHit)
        {
            if (g_hSuperObjectHit->ulTypeOfLinkedObject == 2 && g_hSuperObjectHit != pcs->pTargetSkin)
            {
                bLocked = 1;
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
                pcs->vViewFinderPosition.xZ += 1.0f;
                *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = g_hSuperObjectHit;
            }
            else
            {
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            }
        }
        else
        {
            MTH3D_M_vAddVectorASM(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        }

        FUN_004F9760(&v2D, &pcs->vViewFinderPosition, pcs->p_stViewport);
        if (v2D.xX < -5.0f || v2D.xX > 105.0f || v2D.xY < 0.0f)
        {
            v2D.xX = -300.0f;
            v2D.xY = -300.0f;
            v2D.xZ = 0.0f;
            fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
        }
        else
        {
            MTH3D_M_vSubVectorASM(&vDir, &pcs->vViewFinderPosition, &vOrigin);
            MTH3D_M_vMulScalarVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], MTH3D_M_xInvNormVector(&vDir), &vDir);
        }
        MTH3D_M_vCopyVector(&vIcon, &v2D);
        v2D.xX -= pcs->xViewFinderWidth_2;
        v2D.xY -= pcs->xViewFinderHeight_2;
        vIcon.xX += pcs->xViewFinderWidth_2;
        vIcon.xY += pcs->xViewFinderHeight_2;
        if (bLocked)
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
        }
        else
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 140.0f, stCamShooter_CV.hVMTViewFinder_white);
        }
    }
}

__inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShiftPos;
    MTH3D_tdstVector vTemp1;

    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CSH_M_SetFlag(uwIAFlags, 1, 0x80);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x4);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, 5.7f);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x1);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x10);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x8);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x2);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x20);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x40);
    CSH_M_SetFlag(uwIAFlags, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 2.5f;
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 26.0f);
    }
    else
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 36.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;

    if (*(char*)pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVectorASM(&vTemp1, pcs->pTargetActor_position, (MTH3D_tdstVector*)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp1.xZ = 0.0f;
            if (!MTH3D_M_bIsNullVector(&vTemp1))
            {
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp1);
            }
            else
                fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    pcs->xFastAlign_StartDistance = pcs->xDistMax;
    pcs->bFastAlign = 1;
}

__inline void CSH_vUpdateViewFinder(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vPos;
    MTH3D_tdstVector vLocked;
    MTH3D_tdstVector vIcon2;
    MTH3D_tdstVector vIcon1;
    MTH3D_tdstVector vSighting;
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(&vPos, pcs->pTargetActor_position);
    vPos.xZ += 1.0f;
    if (*(char*)pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            MTH3D_M_vCopyVector(&vLocked, (MTH3D_tdstVector*)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vLocked.xZ += 1.0f;
            MTH3D_M_vSubVectorASM(&vDir, &vLocked, &vPos);
            vTemp.xX = vDir.xX;
            vTemp.xY = vDir.xY;
            fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
            xNorm = MTH2D_M_xNormVector(&vTemp);
            MTH3D_M_vMulScalarVector(&vDir, xNorm, &vSighting);
            vDir.xZ = vLocked.xZ - vPos.xZ;
            if (pcs->xAlphaLock != 0.0f)
                fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
            if (pcs->xThetaLock != 0.0f)
            {
                fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
                fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
            }
            MTH3D_M_vAddVectorASM(&pcs->vViewFinderPosition, &vPos, &vDir);
        }
        else
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        if (pcs->xAlphaLock != 0.0f)
            fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
        if (pcs->xThetaLock != 0.0f)
        {
            fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
            fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
        }
        MTH3D_M_vMulScalarVector(&vDir, 5.0f, &vDir);
        MTH3D_M_vAddVectorASM(&pcs->vViewFinderPosition, &vPos, &vDir);
    }

    FUN_004F9760(&pcs->v2DViewFinderPosition, &pcs->vViewFinderPosition, pcs->p_stViewport);
    if (pcs->v2DViewFinderPosition.xX < -5.0f || pcs->v2DViewFinderPosition.xX > 105.0f || pcs->v2DViewFinderPosition.xY < 0.0f)
    {
        pcs->v2DViewFinderPosition.xY = pcs->v2DViewFinderPosition.xX = -300.0f;
        pcs->v2DViewFinderPosition.xZ = 0.0f;
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        MTH3D_M_vSubVectorASM(&vDir, &pcs->vViewFinderPosition, &vPos);
        MTH3D_M_vNormalizeVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], &vDir);
    }

    MTH3D_M_vCopyVector(&vIcon1, &pcs->v2DViewFinderPosition);
    vIcon2.xX = pcs->v2DViewFinderPosition.xX - pcs->xViewFinderWidth_2;
    vIcon2.xY = pcs->v2DViewFinderPosition.xY - pcs->xViewFinderHeight_2;
    vIcon1.xX += pcs->xViewFinderWidth_2;
    vIcon1.xY += pcs->xViewFinderHeight_2;
    AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon2.xX, &vIcon1.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
}

__inline void CSH_vUpdateLockAngles(struct CAM_Shooter_* pcs)
{
    float xSpeed;
    float xTheta;
    float xAlpha;
    float xDeltaTime;
    float xSmooth;
    float xAxis;

    if (pcs->axExternDsgVarFloat[0])
    {
        xDeltaTime = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        xSpeed = *(float*)pcs->axExternDsgVarFloat[0] * xDeltaTime;
        if (xSpeed == 0.0f)
            xSpeed = xDeltaTime * 0.001;
    }
    else
    {
        xDeltaTime = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        xSpeed = xDeltaTime * 0.001;
    }

    if (lInputAxisZ < -25)
    {
        xAxis = (lInputAxisZ + 25) / 75.0f;
        xTheta = xAxis * xAxis * 0.45;
    }
    else if (lInputAxisZ > 25)
    {
        xAxis = (lInputAxisZ - 25) / 75.0f;
        xTheta = -(xAxis * xAxis) * 0.45;
    }
    else
        xTheta = 0.0f;
    if (lInputAxisV < -25)
    {
        xAxis = (lInputAxisV + 25) / 75.0f;
        xAlpha = xAxis * xAxis * 0.45;
    }
    else if (lInputAxisV > 25)
    {
        xAxis = (lInputAxisV - 25) / 75.0f;
        xAlpha = -(xAxis * xAxis) * 0.45;
    }
    else
        xAlpha = 0.0f;

    xSmooth = xDeltaTime * 0.125f;
    if (MTH_M_bEqualZero(xSmooth))
        xSmooth = 0.125f;

    if (MTH_M_xAbs(pcs->xAlphaLock - xAlpha) >= xSpeed)
        pcs->xAlphaLock += pcs->xAlphaLock < xAlpha ? xSpeed : -xSpeed;
    else
        pcs->xAlphaLock = xAlpha;
    if (MTH_M_xAbs(pcs->xThetaLock - xTheta) >= xSpeed)
        pcs->xThetaLock += pcs->xThetaLock < xTheta ? xSpeed : -xSpeed;
    else
        pcs->xThetaLock = xTheta;
}

unsigned char fn_StrafeLockMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vTemp1;
    MTH3D_tdstVector vTemp2;
    float xAngle;

    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    if (*(char*)pcs->abExternDsgVarBoolean[0])
    {
        CSH_vCheckRestart(pcs);

        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
        pcs->xTheta_Min = -0.8f;
        pcs->xTheta_Max = 1.2f;
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;

        CSH_fn_vReadInputs(pcs);

        if (*(char*)pcs->abExternDsgVarBoolean[1])
        {
            pcs->pLockedActor = *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[0];
            if (fn_bIsValidObject(pcs->pLockedActor))
            {
                MTH3D_M_vSubVectorASM(&vTemp1, pcs->pTargetActor_position, (MTH3D_tdstVector*)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
                vTemp2.xX = vTemp1.xX;
                vTemp2.xY = vTemp1.xY;
                vTemp2.xZ = 0.0f;
                xAngle = fn_xAngleVectorVertical(&vTemp1, &vTemp2);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, MTH_M_xSign(vTemp1.xZ) * MTH_M_xAbs(xAngle) + 0.15f);
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
                vTemp2.xZ = 0.0f;
                if (!MTH3D_M_bIsNullVector(&vTemp2))
                {
                    MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
                }
                else
                    fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            }
            else
            {
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
                vTemp2.xZ = 0.0f;
                if (!MTH3D_M_bIsNullVector(&vTemp2))
                {
                    MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
                }
                else
                    fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, 0.15f);
            }
        }
        else
        {
            pcs->pLockedActor = 0;
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            vTemp2.xZ = 0.0f;
            if (!MTH3D_M_bIsNullVector(&vTemp2))
            {
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
            }
            else
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, 0.15f);
        }

        FUN_004F9A60(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);

        CSH_vUpdateLockAngles(pcs);
        CSH_vUpdateViewFinder(pcs);

        xAngle = hCineInfo->hCurrent->xAngleTheta;
        pcs->xTheta_Current = xAngle;
        FUN_004FB010(pcs);
        CSH_vComputeTargetAngle(pcs);
        FUN_004FA950(pcs);
        FUN_004FA760(pcs);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
        return 0;
    }
    return 2;
}
