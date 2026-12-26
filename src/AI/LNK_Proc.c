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
#include "AI/LNK_Proc.h"

extern LinkActorType linkStructure[8];

extern MTH3D_tdstVector vNullVector;
extern LinkActorType* fn_p_SPO2Link(HIE_tdstSuperObject* hSPO);
extern void fn_NetSendEvent(LinkActorType* p_link, enum LinkNetEventType_ LNEvent, unsigned char iV, MTH3D_tdstVector* vV, float fV);
extern void fn_MoveCutPoint(LinkActorType* p_link, unsigned short k);
extern int bSendStatus;

extern unsigned short ui_BCPindexWrite;
extern LNK_NetEvent a_NetBuffer[1000];
extern MTH3D_tdstVector g_stCollideParameterPoint;
extern MTH3D_tdstVector g_stCollideParameterVector;
extern unsigned int g_ulMode;
extern unsigned int g_ulCollideTimeCounter;
extern struct HIE_tdstSuperObject_ *g_hSuperObjectHit;
extern void fn_vComputeCollideResult(HIE_tdstSuperObject* hSender);
extern int bSendData;

extern unsigned short ui_BCPindexRead;
extern int agoType;

extern float agoXParam;

extern void *hVisualMaterial[3];
extern MTH3D_tdstVector g_stCollideResultPoint;
extern MTH3D_tdstVector g_stCollideResultVector;
extern void FUN_004F5710(LinkActorType* p_link, LinkState eState, int bInit);
extern LinkActorType* fn_p_NewLink(HIE_tdstSuperObject* hSPO);
extern float FUN_004F57B0(LinkActorType* p_link, unsigned char ucFirst, unsigned char ucLast);
extern void FUN_004F5860(LinkActorType* p_link);
extern void fn_CheckNewCutPoint(LinkActorType* p_link, unsigned short k);
extern int fn_CheckDeletedCutPoint(LinkActorType* p_link, int k);
extern void FUN_004F67B0(LinkActorType* p_link);
extern void FUN_004F67F0(LinkActorType* p_link);
extern void FUN_004F7520(LinkActorType* p_link);
extern int fn_DeleteLoops(LinkActorType* p_link);
extern unsigned char fn_Launch(LinkActorType* p_link);
extern int fn_CrunchLink(LinkActorType* p_link);
extern void fn_NetReceiveEvents(LinkActorType* p_link);
extern int FUN_004F8230(LinkActorType* p_link);
extern void fn_DisplayLink(LinkActorType* p_link, int displayMode);
extern void fn_DeleteCutPoint(LinkActorType* p_link, unsigned char uiStart, unsigned char uiEnd);
extern void fn_CollisionRayCastLnKProc(LinkActorType* p_link, MTH3D_tdstVector* p_vPoint, MTH3D_tdstVector* p_vDirection, unsigned long ulMode);
extern void fn_Mechanics(LinkActorType* p_link);
typedef struct IntersectionPoint_
{
	float xDist;
	MTH3D_tdstVector Point;
} IntersectionPoint;
extern IntersectionPoint* fn_stSegmentDistance(LinkActorType* p_link, unsigned short k, unsigned short i);
extern void fn_InsertCutPoint(LinkActorType* p_link, MTH3D_tdstVector* p_vPosition, MTH3D_tdstVector* p_vNormal, MTH3D_tdstVector* p_vSpeed, int uc_index);
extern void fn_StateConstructor(LinkActorType* p_link);

tdstNodeInterpret* LNK_fn_p_InitAll(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int k;

    for (k = 0; k < 8; k++) {
        linkStructure[k].p_GhostLinkSPO = 0;
        linkStructure[k].p_LinkSPO = 0;
        linkStructure[k].iLinkID = -1;
    }
    ui_BCPindexWrite = 0;
    ui_BCPindexRead = 0;
    for (k = 0; k < 1000; k++) {
        a_NetBuffer[k].Time = 30000000;
    }
    agoType = 21;
    vNullVector.xX = 0; vNullVector.xY = 0; vNullVector.xZ = 0;
    return p_stTree;
}

tdstNodeInterpret* LNK_fn_p_Init(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    unsigned short cp;
    HIE_tdstSuperObject* pRemoteSPOLink;
    tdstGetSetParam stValue;
    unsigned char k;
    LinkActorType* p_link;
    LinkActorType* p_RemoteLink;

    p_link = fn_p_NewLink(p_SuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->p_RefFisher = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->p_RefFish = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        pRemoteSPOLink = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
        if (pRemoteSPOLink && pRemoteSPOLink != p_SuperObjPerso)
        {
            p_link->bIsGhost = 1;
            p_RemoteLink = fn_p_SPO2Link(pRemoteSPOLink);
            if (p_RemoteLink)
            {
                p_link->iLinkID = p_RemoteLink->iLinkID;
                p_RemoteLink->p_GhostLinkSPO = p_SuperObjPerso;
            }
        }
        else
        {
            p_link->bIsGhost = 0;
        }
        for (k = 0; k < 3; k++)
        {
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
            hVisualMaterial[k] = stValue.uParam.hVisualMaterial;
        }
        p_link->xRay = 0.7f;
        p_link->ui_CutPointNb = cp = 2;
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].Position, &p_link->p_RefFisher->hGlobalMatrix->stTransformMatrix.stCol_3);
        p_link->a_Cutpoint[0].Position.xZ += 1.2f;
MTH3D_M_vCopyVector(&p_link->a_Cutpoint[cp - 1].Position, &p_link->p_RefFish->hGlobalMatrix->stTransformMatrix.stCol_3);
        p_link->a_Cutpoint[cp - 1].Position.xZ += 0.05f;
        p_link->bStraightLink = 0;
        p_link->xEnergy = 30.0f;
        p_link->xLaunchSpeed = 100.0f;
        p_link->xGaugeSpeedFactor = 1.0f;
        p_link->ui_Material = 1;
        p_link->ulSendDataPeriod = 166;
        p_link->ulSendStatusPeriod = 2000;
        p_link->ulLastSendDataTime = 0;
        p_link->ulAvailableBand = 0;
        p_link->ulPrevFrameTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        FUN_004F5710(p_link, LS_Launch, 0);
        for (k = 0; k < 50; k++)
            MTH3D_M_vNullVector(&p_link->a_Cutpoint[k].prevPosition);
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].prevPosition, &p_link->a_Cutpoint[0].Position);
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[cp - 1].prevPosition, &p_link->a_Cutpoint[cp - 1].Position);
        p_link->ui_BCPTimeWrite = 0;
        p_link->ui_BCPTimeRead = p_link->bIsGhost ? 1 : 0;
        p_link->uiLag = 0;
        p_link->bIsMessageSent = 1;
        p_stValue->uParam.lValue = 1;
        p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    }
    else
    {
        p_stValue->uParam.lValue = 0;
        p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    }
}

tdstNodeInterpret* LNK_fn_p_SetAgo(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    agoType = stValue.uParam.lValue;
    if (agoType < 0) agoType = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    agoXParam = stValue.uParam.xValue;

    return p_stTree;
}

tdstNodeInterpret* LNK_fn_p_DoBehaviour(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    LinkActorType* p_link;
    LinkState OldState;
    unsigned short cp;
    unsigned char k;

    p_link = fn_p_SPO2Link(p_SuperObjPerso);
    if (p_link)
    {
        OldState = p_link->State;
        p_link->ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        if (!p_link->bIsGhost)
        {
            if (p_link->ulCurrentTime - p_link->ulLastSendDataTime > p_link->ulSendDataPeriod)
            {
                p_link->ulLastSendDataTime = p_link->ulCurrentTime;
                p_link->bIsMessageSent = (rand() % 10) < 9;
            }
            else
                p_link->bIsMessageSent = 0;
            if (p_link->ulCurrentTime - p_link->ulLastSendStatusTime > p_link->ulSendStatusPeriod)
            {
                p_link->ulLastSendStatusTime = p_link->ulCurrentTime;
                bSendStatus = (rand() % 10) < 9;
            }
            else
                bSendStatus = 0;
        }
        else
        {
            p_link->bIsMessageSent = 0;
            bSendStatus = 0;
        }
        bSendData = p_link->bIsMessageSent;
        p_link->ui_BCPTimeWrite++;
        cp = p_link->ui_CutPointNb;
        switch (p_link->State)
        {
        case LS_CheckCollision:
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].Position, &p_link->p_RefFisher->hGlobalMatrix->stTransformMatrix.stCol_3);
            p_link->a_Cutpoint[0].Position.xZ += 1.2f;
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[cp - 1].Position, &p_link->p_RefFish->hGlobalMatrix->stTransformMatrix.stCol_3);
            p_link->a_Cutpoint[cp - 1].Position.xZ += 0.05f;
            if (!p_link->bIsGhost)
            {
                if (p_link->bStraightLink)
                    FUN_004F5860(p_link);
                else
                {
                    fn_DeleteLoops(p_link);
                    FUN_004F67B0(p_link);
                    FUN_004F67F0(p_link);
                    fn_Mechanics(p_link);
                }
            }
            else
                fn_NetReceiveEvents(p_link);
            FUN_004F7520(p_link);
            fn_DisplayLink(p_link, 1);
            break;
        case LS_Launch:
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].Position, &p_link->p_RefFisher->hGlobalMatrix->stTransformMatrix.stCol_3);
            p_link->a_Cutpoint[0].Position.xZ += 1.2f;
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[1].Position, &p_link->p_RefFish->hGlobalMatrix->stTransformMatrix.stCol_3);
            p_link->a_Cutpoint[1].Position.xZ += 0.05f;
            switch (fn_Launch(p_link))
            {
            case 0:
                fn_DisplayLink(p_link, 0);
                break;
            case 1:
                if (!FUN_004F8230(p_link))
                    FUN_004F5710(p_link, LS_CheckCollision, 1);
                else
                    FUN_004F5710(p_link, LS_Destroying, 1);
                break;
            case 2:
                FUN_004F5710(p_link, LS_Destroying, 1);
                break;
            }
            fn_DisplayLink(p_link, 0);
            break;
        case LS_Unlaunch:
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].Position, &p_link->p_RefFisher->hGlobalMatrix->stTransformMatrix.stCol_3);
            p_link->a_Cutpoint[0].Position.xZ += 1.2f;
            if (fn_CrunchLink(p_link))
            {
                p_link->ui_CutPointNb = 0;
                FUN_004F5710(p_link, LS_Sleep, 1);
            }
            else
                fn_DisplayLink(p_link, 2);
            break;
        case LS_Destroying:
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[0].Position, &p_link->p_RefFish->hGlobalMatrix->stTransformMatrix.stCol_3);
            p_link->a_Cutpoint[0].Position.xZ += 0.05f;
            if (fn_CrunchLink(p_link))
            {
                p_link->ui_CutPointNb = 0;
                FUN_004F5710(p_link, LS_Sleep, 1);
            }
            else
                fn_DisplayLink(p_link, 3);
            break;
        }
        p_link->ulLastFrameDuration = p_link->ulCurrentTime - p_link->ulPrevFrameTime;
        p_link->ulPrevFrameTime = p_link->ulCurrentTime;
        switch (p_link->State)
        {
        case LS_Sleep:
            if (OldState == LS_Unlaunch)
                k = 3;
            else if (OldState == LS_Destroying)
                k = 4;
            else
                k = 0;
            break;
        case LS_Launch:
            k = 2;
            break;
        default:
            if (p_link->bStraightLink && p_link->xEnergy >= 60.0f)
            {
                p_link->xEnergy = 0;
                k = 5;
            }
            else
                k = 1;
            break;
        }
        p_stValue->uParam.lValue = k;
        p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    }
    else
    {
        p_stValue->uParam.lValue = 0;
        p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    }
}

tdstNodeInterpret* LNK_fn_p_Kill(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    LinkActorType* p_link;
    HIE_tdstSuperObject* hNewSuperObjPerso;

    eFuncId = p_stTree[-1].uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        FUN_004F5710(p_link, LS_Sleep, 1);
        p_stValue->uParam.lValue = 1;
        p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    }
    else
    {
        p_stValue->uParam.lValue = 0;
        p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    }
}

tdstNodeInterpret* LNK_fn_p_GetNoCutPoints(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    LinkActorType* p_link;
    unsigned short uwNumber;

    eFuncId = p_stTree[-1].uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    uwNumber = p_link ? p_link->ui_CutPointNb : 0;
    p_stValue->uParam.ulValue = uwNumber;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

tdstNodeInterpret* LNK_fn_p_GetCutPoint(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    tdstGetSetParam stValue;
    unsigned short i;
    LinkActorType* p_link;

    eFuncId = p_stTree[-1].uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    i = stValue.uParam.uwValue;
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        if (i < p_link->ui_CutPointNb && i >= 0)
        {
            MTH3D_M_vCopyVector(&p_stValue->uParam.stVectorValue, &p_link->a_Cutpoint[i].Position);
            p_stValue->eType = (tdeVariableType)0x15;
        }
        else
        {
            MTH3D_M_vCopyVector(&p_stValue->uParam.stVectorValue, &vNullVector);
        }
        p_stValue->eType = (tdeVariableType)0x15;
    }
    else
    {
        MTH3D_M_vCopyVector(&p_stValue->uParam.stVectorValue, &vNullVector);
    }
    p_stValue->eType = (tdeVariableType)0x15;
    return p_stTree;
}

tdstNodeInterpret* LNK_fn_p_SetGaugeSpeed(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    LinkActorType* p_link;
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* hNewSuperObjPerso;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->xGaugeSpeedFactor = (stValue.eType == 8) ? stValue.uParam.xValue : (float)stValue.uParam.lValue;
    }
    return p_stTree;
}

/* 0x004F5130 */
tdstNodeInterpret * LNK_fn_SetLaunchSpeed(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree)
{
    LinkActorType * p_link;
    tdstGetSetParam stValue;
    HIE_tdstSuperObject * hNewSuperObjPerso;
    tdeProcedureId eProcedureId;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->xLaunchSpeed = (float)stValue.uParam.ulValue;
        if (p_link->xLaunchSpeed <= 0)
        {
            p_link->xLaunchSpeed = 5.0f;
        }
    }
    return p_stTree;
}

/* 0x004F51C0 */
tdstNodeInterpret * LNK_fn_SetFlagStraight(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree)
{
    LinkActorType * p_link;
    tdstGetSetParam stValue;
    HIE_tdstSuperObject * hNewSuperObjPerso;
    tdeProcedureId eProcedureId;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        p_link->bStraightLink = stValue.uParam.lValue;
        p_link->xEnergy = p_link->bStraightLink ? 0 : 30;
    }
    return p_stTree;
}

tdstNodeInterpret* LNK_fn_SetUnlaunch(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    LinkActorType* p_link;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
        FUN_004F5710(p_link, LS_Unlaunch, 1);
    return p_stTree;
}

tdstNodeInterpret* LNK_fn_p_FollowLinkDirection(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    unsigned char cp;
    MTH3D_tdstVector vDirection;
    float xNorm;
    float xSpeed;
    tdstGetSetParam stValue;
    LinkActorType* p_link;

    eFuncId = p_stTree[-1].uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MTH3D_M_vSetVectorElements(&vDirection, 0.0f, 0.0f, 0.0f);
    p_link = fn_p_SPO2Link(p_SuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xSpeed = (stValue.eType == 8) ? stValue.uParam.xValue : (float)stValue.uParam.lValue;
        if (xSpeed <= 0.0f)
            xSpeed = p_link->xLaunchSpeed;
        cp = p_link->ui_CutPointNb;
        if (cp > 1)
        {
            MTH3D_M_vSubVector(&vDirection, &p_link->a_Cutpoint[cp - 2].Position, &p_link->a_Cutpoint[cp - 1].Position);
            xNorm = MTH3D_M_xNormVector(&vDirection);
            xSpeed = p_link->ulLastFrameDuration > 0 ? xSpeed * p_link->ulLastFrameDuration * 0.001f : 1.0f;
            if (xNorm > 0.0f)
            {
                if (cp == 2)
                {
                    MTH3D_tdstVector vGap;

                    MTH3D_M_vSubVector(&vGap, &p_link->a_Cutpoint[0].Position, &p_link->a_Cutpoint[1].Position);
                    xNorm = MTH3D_M_xNormVector(&vGap);
                    if (xNorm < 5.0f)
                        xNorm = xNorm * (3.5 - xNorm * 0.5f);
                }
                xNorm = xSpeed / xNorm;
                MTH3D_M_vMulScalarVector(&vDirection, xNorm, &vDirection);
            }
            else
            {
                if (cp > 2)
                    fn_DeleteCutPoint(p_link, (unsigned char)(cp - 2), (unsigned char)(cp - 2));
                MTH3D_M_vSetVectorElements(&vDirection, 0.0f, 0.0f, 0.0f);
            }
        }
        else
        {
            FUN_004F5710(p_link, LS_Unlaunch, 1);
        }
    }
    MTH3D_M_vCopyVector(&p_stValue->uParam.stVectorValue, &vDirection);
    p_stValue->eType = (tdeVariableType)0x15;
    return p_stTree;
}

LinkActorType* fn_p_NewLink(HIE_tdstSuperObject* hSPO)
{
    unsigned char k;

    for (k = 0; k < 8; k++)
    {
        if (linkStructure[k].p_LinkSPO == 0)
        {
            linkStructure[k].iLinkID = k;
            linkStructure[k].p_LinkSPO = hSPO;
            return &linkStructure[k];
        }
    }
    return 0;
}

LinkActorType* fn_p_SPO2Link(HIE_tdstSuperObject* hSPO)
{
    unsigned char k;

    for (k = 0; k < 8; k++)
    {
        if (linkStructure[k].p_LinkSPO == hSPO)
            return &linkStructure[k];
    }
    return 0;
}

void fn_StateConstructor(LinkActorType* p_link)
{
    float xTemp;
    MTH3D_tdstVector* vPointK;
    MTH3D_tdstVector* vPointCP_K;
    unsigned char cp_2;
    unsigned char k;

    switch (p_link->State)
    {
    case LS_CheckCollision:
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[2].Position);
        AGO_vAddParticle(45, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[1].Position, hVisualMaterial[p_link->ui_Material], 4.0f);
        break;
    case LS_Launch:
        p_link->ulPrevFrameTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[2].Position, &p_link->a_Cutpoint[0].Position);
        break;
    case LS_Unlaunch:
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        break;
    case LS_Destroying:
        p_link->ulInitTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        cp_2 = p_link->ui_CutPointNb / 2;
        for (k = 0; k < cp_2; k++)
        {
            vPointK = &p_link->a_Cutpoint[k].Position;
            vPointCP_K = &p_link->a_Cutpoint[p_link->ui_CutPointNb - 1 - k].Position;
            xTemp = vPointK->xX;
            vPointK->xX = vPointCP_K->xX;
            vPointCP_K->xX = xTemp;
            xTemp = vPointK->xY;
            vPointK->xY = vPointCP_K->xY;
            vPointCP_K->xY = xTemp;
            xTemp = vPointK->xZ;
            vPointK->xZ = vPointCP_K->xZ;
            vPointCP_K->xZ = xTemp;
        }
        break;
    case LS_Sleep:
        fn_NetSendEvent(p_link, LNE_Kill, 0, &vNullVector, 0.0f);
        p_link->iLinkID = -1;
        p_link->p_GhostLinkSPO = NULL;
        p_link->p_LinkSPO = NULL;
        break;
    }
}

void fn_StateDestructor(LinkActorType* p_link)
{
    switch (p_link->State)
    {
    case LS_CheckCollision:
        break;
    case LS_Launch:
        break;
    case LS_Unlaunch:
        break;
    case LS_Destroying:
        break;
    case LS_Sleep:
        break;
    }
}

void FUN_004F5710(LinkActorType* p_link, LinkState eState, int bInit)
{
    if (bInit)
        fn_StateDestructor(p_link);
    p_link->State = eState;
    fn_StateConstructor(p_link);
}

/* 0x004F5740 */
void fn_CollisionRayCastLnKProc(LinkActorType* p_link, MTH3D_tdstVector* p_vPoint, MTH3D_tdstVector* p_vDirection, unsigned long ulMode)
{
    MTH3D_M_vCopyVector(&g_stCollideParameterPoint, p_vPoint);
    ((int*)&g_stCollideParameterVector)[0] = ((int*)p_vDirection)[0]; ((int*)&g_stCollideParameterVector)[1] = ((int*)p_vDirection)[1]; ((int*)&g_stCollideParameterVector)[2] = ((int*)p_vDirection)[2];
    g_ulMode = ulMode;
    g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_hSuperObjectHit = 0;
    fn_vComputeCollideResult(p_link->p_LinkSPO);
}

float FUN_004F57B0(LinkActorType* p_link, unsigned char ucFirst, unsigned char ucLast)
{
    MTH3D_tdstVector vGap;
    float xLength;
    unsigned char k;

    xLength = 0.0f;
    for (k = ucFirst; k < ucLast; k++)
    {
        MTH3D_M_vSubVector(&vGap, &p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k].Position);
        xLength += MTH3D_M_xNormVector(&vGap);
    }
    return xLength;
}

void FUN_004F5860(LinkActorType* p_link)
{
    MTH3D_tdstVector vDirection;

    MTH3D_M_vSubVector(&vDirection, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[0].Position);
    fn_CollisionRayCastLnKProc(p_link, &p_link->a_Cutpoint[0].Position, &vDirection, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        AGO_vAddParticle(45, &g_stCollideResultPoint, &g_stCollideResultPoint, hVisualMaterial[p_link->ui_Material], 4.0f);
        FUN_004F5710(p_link, LS_Destroying, 1);
    }
}

void fn_InsertCutPoint(LinkActorType* p_link, MTH3D_tdstVector* p_vPosition, MTH3D_tdstVector* p_vNormal, MTH3D_tdstVector* p_vSpeed, int uc_index)
{
    unsigned char k;
    MTH3D_tdstVector vGap;

    if (p_link->ui_CutPointNb < 100)
    {
        if (uc_index == p_link->ui_CutPointNb)
        {
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Position, p_vPosition);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Normal, p_vNormal);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Speed, p_vSpeed);
            p_link->ui_CutPointNb++;
        }
        else
        {
            if (uc_index > 0)
            {
                MTH3D_M_vSubVector(&vGap, p_vPosition, &p_link->a_Cutpoint[uc_index - 1].Position);
                if (!(MTH3D_M_xNormVector(&vGap) > 0.001))
                    return;
            }
            MTH3D_M_vSubVector(&vGap, p_vPosition, &p_link->a_Cutpoint[uc_index].Position);
            if (!(MTH3D_M_xNormVector(&vGap) > 0.001))
                return;
            for (k = p_link->ui_CutPointNb - 1; k >= uc_index; k--)
                p_link->a_Cutpoint[k + 1] = p_link->a_Cutpoint[k];
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Position, p_vPosition);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Normal, p_vNormal);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[uc_index].Speed, p_vSpeed);
            p_link->ui_CutPointNb++;
        }
    }
    fn_NetSendEvent(p_link, LNE_CreateCP, uc_index, p_vPosition, 0);
    fn_NetSendEvent(p_link, LNE_SetCPNormal, uc_index, p_vNormal, 0);
    fn_NetSendEvent(p_link, LNE_SetCPSpeed, uc_index, p_vSpeed, 0);
}

/* 0x004F5B90 */
void fn_DeleteCutPoint(LinkActorType* p_link, unsigned char uiStart, unsigned char uiEnd)
{
    unsigned char* p_uiCutPointNb;
    int k;
    int nDeletedCutPoints;

    nDeletedCutPoints = uiEnd - uiStart + 1;

    if (uiStart <= uiEnd)
    {
        p_uiCutPointNb = &p_link->ui_CutPointNb;
        if (*p_uiCutPointNb > 0)
        {
            *p_uiCutPointNb -= nDeletedCutPoints;

            for (k = uiStart; k <= uiEnd; k++)
                fn_NetSendEvent(p_link, LNE_DeleteCP, k, &vNullVector, 0);

            if (uiStart != *p_uiCutPointNb)
            {
                for (k = uiStart; k < *p_uiCutPointNb; k++)
                    memcpy(&p_link->a_Cutpoint[k], &p_link->a_Cutpoint[nDeletedCutPoints + k], sizeof(LNK_CutPoint));

                p_link->a_Cutpoint[*p_uiCutPointNb].Position.xX = 0; p_link->a_Cutpoint[*p_uiCutPointNb].Position.xY = 0; p_link->a_Cutpoint[*p_uiCutPointNb].Position.xZ = 0;
            }
        }
    }
}

void fn_CheckNewCutPoint(LinkActorType* p_link, unsigned short k)
{
    MTH3D_tdstVector* p_stPoint1;
    MTH3D_tdstVector* p_stPoint2;
    MTH3D_tdstVector p_Direction;
    MTH3D_tdstVector p_stCollidedPoint1;
    MTH3D_tdstVector p_stCollidedPoint2;
    MTH3D_tdstVector p_stNormal1;
    MTH3D_tdstVector p_stNormal2;
    MTH3D_tdstVector p_stPointMid;
    MTH3D_tdstVector p_stNormalMid;
    MTH3D_tdstVector p_stMovePoint;

    p_stPoint1 = &p_link->a_Cutpoint[k].Position;
    MTH3D_M_vSubVector(&p_Direction, &p_link->a_Cutpoint[k + 1].Position, p_stPoint1);
    fn_CollisionRayCastLnKProc(p_link, p_stPoint1, &p_Direction, 2);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint) && g_hSuperObjectHit != p_link->p_RefFish && g_hSuperObjectHit != p_link->p_RefFisher)
    {
        if (p_link->bStraightLink)
        {
            AGO_vAddParticle(45, &g_stCollideResultPoint, &g_stCollideResultPoint, hVisualMaterial[p_link->ui_Material], 4.0f);
            FUN_004F5710(p_link, LS_Destroying, 1);
            return;
        }
        MTH3D_M_vCopyVector(&p_stCollidedPoint1, &g_stCollideResultPoint);
        MTH3D_M_vCopyVector(&p_stNormal1, &g_stCollideResultVector);
        p_stPoint1 = &p_link->a_Cutpoint[k + 1].Position;
        MTH3D_M_vSubVector(&p_Direction, &p_link->a_Cutpoint[k].Position, p_stPoint1);
        fn_CollisionRayCastLnKProc(p_link, p_stPoint1, &p_Direction, 2);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
        {
            MTH3D_M_vMulScalarVector(&p_stNormal1, p_link->xRay, &p_stNormal1);
            MTH3D_M_vAddVector(&p_stCollidedPoint1, &p_stCollidedPoint1, &p_stNormal1);
            fn_InsertCutPoint(p_link, &p_stCollidedPoint1, &p_stNormal1, &vNullVector, k + 1);
        }
        else
        {
            MTH3D_M_vCopyVector(&p_stCollidedPoint2, &g_stCollideResultPoint);
            MTH3D_M_vCopyVector(&p_stNormal2, &g_stCollideResultVector);
            MTH3D_M_vCrossProductVectorASM(&p_stMovePoint, &p_stNormal1, &p_stNormal2);
            if (!MTH3D_M_bIsNullVector(&p_stMovePoint))
                MTH3D_M_vNormalizeVector(&p_stMovePoint, &p_stMovePoint);
            MTH3D_M_vAddVector(&p_stPointMid, &p_stCollidedPoint1, &p_stCollidedPoint2);
            MTH3D_M_vMulScalarVector(&p_stPointMid, 0.5f, &p_stPointMid);
            MTH3D_M_vAddVector(&p_stNormalMid, &p_stNormal1, &p_stNormal2);
            MTH3D_M_vMulScalarVector(&p_stNormalMid, 0.5f, &p_stNormalMid);
            if (MTH3D_M_bIsNullVector(&p_stNormalMid))
            {
                MTH3D_M_vSubVector(&p_stMovePoint, &p_link->a_Cutpoint[k + 1].prevPosition, &p_link->a_Cutpoint[k].Position);
                MTH3D_M_vAddVector(&p_stMovePoint, &p_stMovePoint, &p_link->a_Cutpoint[k].prevPosition);
                MTH3D_M_vSubVector(&p_stMovePoint, &p_stMovePoint, &p_link->a_Cutpoint[k].Position);
                MTH3D_M_vAddVector(&p_stPointMid, &p_stPointMid, &p_stMovePoint);
                MTH3D_M_vMulScalarVector(&p_Direction, -2.0f, &p_stMovePoint);
                fn_CollisionRayCastLnKProc(p_link, &p_stPointMid, &p_Direction, 2);
                if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                {
                    MTH3D_M_vCopyVector(&p_stPointMid, &g_stCollideResultPoint);
                    MTH3D_M_vCopyVector(&p_stNormalMid, &g_stCollideResultVector);
                }
                else
                {
                    MTH3D_M_vNegVector(&p_Direction, &p_Direction);
                    MTH3D_M_vNormalizeVector(&p_stNormalMid, &p_Direction);
                }
                MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Position, &p_link->a_Cutpoint[k].prevPosition);
                MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k + 1].prevPosition);
                MTH3D_M_vNullVector(&p_stMovePoint);
            }
            MTH3D_M_vMulScalarVector(&p_stNormalMid, p_link->xRay, &p_stNormalMid);
            MTH3D_M_vAddVector(&p_stPointMid, &p_stPointMid, &p_stNormalMid);
            fn_InsertCutPoint(p_link, &p_stPointMid, &p_stNormalMid, &p_stMovePoint, k + 1);
        }
    }
}

int fn_CheckDeletedCutPoint(LinkActorType* p_link, int k)
{
    MTH3D_tdstVector* p_stPointA;
    MTH3D_tdstVector* p_stPointB;
    MTH3D_tdstVector* p_stPointC;
    MTH3D_tdstVector* p_stNormalB;
    MTH3D_tdstVector p_tempVector;
    float xNorm;
    float xAngle;
    int bRemoved;

    p_stPointA = &p_link->a_Cutpoint[k].Position;
    p_stPointB = &p_link->a_Cutpoint[k + 1].Position;
    p_stPointC = &p_link->a_Cutpoint[k + 2].Position;
    p_stNormalB = &p_link->a_Cutpoint[k + 1].Normal;
    MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointB);
    xNorm = MTH3D_M_xNormVector(&p_tempVector);
    if (xNorm < 0.1)
        bRemoved = 1;
    else
    {
        xNorm = 1.0f / xNorm;
        MTH3D_M_vMulScalarVector(&p_tempVector, xNorm, &p_tempVector);
        xAngle = MTH3D_M_xDotProductVector(&p_tempVector, p_stNormalB);
        MTH3D_M_vSubVector(&p_tempVector, p_stPointC, p_stPointB);
        xNorm = MTH3D_M_xNormVector(&p_tempVector);
        if (xNorm < 0.1)
            bRemoved = 1;
        else
        {
            xNorm = 1.0f / xNorm;
            MTH3D_M_vMulScalarVector(&p_tempVector, xNorm, &p_tempVector);
            if (MTH3D_M_xDotProductVector(&p_tempVector, p_stNormalB) + xAngle >= 0.0f)
                bRemoved = 1;
            else
                bRemoved = 0;
        }
    }
    if (!bRemoved)
        return 0;
    MTH3D_M_vAddVector(p_stPointA, p_stPointA, p_stPointB);
    MTH3D_M_vMulScalarVector(p_stPointA, 0.5f, p_stPointA);
    MTH3D_M_vAddVector(&p_link->a_Cutpoint[k].Normal, &p_link->a_Cutpoint[k].Normal, &p_link->a_Cutpoint[k + 1].Normal);
    MTH3D_M_vMulScalarVector(&p_link->a_Cutpoint[k].Normal, 0.5f, &p_link->a_Cutpoint[k].Normal);
    fn_DeleteCutPoint(p_link, k + 1, k + 1);
    return 1;
}

void FUN_004F67B0(LinkActorType* p_link)
{
    unsigned short n;
    unsigned short k;

    n = p_link->ui_CutPointNb;
    for (k = 0; k < n - 1; k++)
        fn_CheckNewCutPoint(p_link, k);
}

void FUN_004F67F0(LinkActorType* p_link)
{
    unsigned short k;

    for (k = 0; k < p_link->ui_CutPointNb - 2; )
    {
        if (!fn_CheckDeletedCutPoint(p_link, k))
            k++;
    }
}

void fn_MoveCutPoint(LinkActorType* p_link, unsigned short k)
{
    MTH3D_tdstVector* p_stPointA;
    MTH3D_tdstVector* p_stPointB;
    MTH3D_tdstVector* p_stPointC;
    MTH3D_tdstVector* p_stSpeedB;
    MTH3D_tdstVector* p_stNormalB;
    MTH3D_tdstVector p_tempVector;
    MTH3D_tdstVector p_NewPointB;
    MTH3D_tdstVector p_stPointD;
    MTH3D_tdstVector p_stPointE;
    MTH3D_tdstVector stHalfSpeed;
    float sumAngle;
    int bMovePoint;

    p_stPointA = &p_link->a_Cutpoint[k].Position;
    p_stPointB = &p_link->a_Cutpoint[k + 1].Position;
    p_stPointC = &p_link->a_Cutpoint[k + 2].Position;
    p_stSpeedB = &p_link->a_Cutpoint[k + 1].Speed;
    p_stNormalB = &p_link->a_Cutpoint[k + 1].Normal;
    if (!MTH3D_M_bIsNullVector(p_stSpeedB))
    {
        bMovePoint = 0;
        MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointB);
        MTH3D_M_vNormalizeVector(&p_tempVector, &p_tempVector);
        sumAngle = MTH3D_M_xDotProductVector(&p_tempVector, p_stSpeedB);
        MTH3D_M_vSubVector(&p_tempVector, p_stPointC, p_stPointB);
        MTH3D_M_vNormalizeVector(&p_tempVector, &p_tempVector);
        sumAngle += MTH3D_M_xDotProductVector(&p_tempVector, p_stSpeedB);
        if (sumAngle > 0.125)
        {
            MTH3D_M_vMulScalarVector(&stHalfSpeed, 0.5f, p_stSpeedB);
            MTH3D_M_vAddVector(&p_NewPointB, p_stPointB, &stHalfSpeed);
            bMovePoint = 1;
        }
        else if (sumAngle < -0.125)
        {
            MTH3D_M_vMulScalarVector(&stHalfSpeed, 0.5f, p_stSpeedB);
            MTH3D_M_vSubVector(&p_NewPointB, p_stPointB, &stHalfSpeed);
            bMovePoint = 1;
        }
        if (bMovePoint)
        {
            MTH3D_M_vSubVector(&p_tempVector, &p_NewPointB, p_stPointB);
            fn_CollisionRayCastLnKProc(p_link, p_stPointB, &p_tempVector, 0);
            if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                MTH3D_M_vCopyVector(p_stPointB, &p_NewPointB);
        }
    }
    MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointC);
    fn_CollisionRayCastLnKProc(p_link, p_stPointC, &p_tempVector, 0);
    if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        MTH3D_M_vSubVector(&p_tempVector, p_stPointA, p_stPointB);
        MTH3D_M_vAddVector(&p_tempVector, &p_tempVector, p_stPointC);
        MTH3D_M_vSubVector(&p_tempVector, &p_tempVector, p_stPointB);
        MTH3D_M_vMulScalarVector(&p_tempVector, 0.3333f, &p_tempVector);
        MTH3D_M_vAddVector(&p_NewPointB, p_stPointB, &p_tempVector);
        MTH3D_M_vCopyVector(&p_tempVector, p_stNormalB);
        MTH3D_M_vAddVector(&p_stPointD, p_stPointB, &p_tempVector);
        MTH3D_M_vSubVector(&p_stPointE, p_stPointB, &p_tempVector);
        MTH3D_M_vSubVector(&p_tempVector, &p_stPointE, &p_stPointD);
        fn_CollisionRayCastLnKProc(p_link, &p_stPointD, &p_tempVector, 0);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
            MTH3D_M_vCopyVector(p_stPointB, &p_NewPointB);
    }
}

/* 0x004F6E90 */
void fn_Mechanics(LinkActorType * p_link)
{
    unsigned short k;
    unsigned short n;

    n = (unsigned short)(p_link->ui_CutPointNb - 2);
    if (n > 0)
    {
        for (k = 0; k < n; k++)
        {
            fn_MoveCutPoint(p_link, k);
        }
        if (bSendStatus)
        {
            fn_NetSendEvent(p_link, (enum LinkNetEventType_)0x6b, 0, &vNullVector, 0.0f);
        }
    }
}

IntersectionPoint* fn_stSegmentDistance(LinkActorType* p_link, unsigned short k, unsigned short i)
{
    static IntersectionPoint DP;
    MTH3D_tdstVector* p0;
    MTH3D_tdstVector* p1;
    MTH3D_tdstVector* p2;
    MTH3D_tdstVector* p3;
    MTH3D_tdstVector u, v, w;
    float a, b, c, d, e, f;
    float s, t, det;

    p0 = &p_link->a_Cutpoint[k].Position;
    p1 = &p_link->a_Cutpoint[k + 1].Position;
    p2 = &p_link->a_Cutpoint[i].Position;
    p3 = &p_link->a_Cutpoint[i + 1].Position;
    MTH3D_M_vSubVector(&u, p1, p0);
    MTH3D_M_vSubVector(&v, p3, p2);
    MTH3D_M_vSubVector(&w, p0, p2);
    a = MTH3D_M_xDotProductVector(&u, &u);
    b = -MTH3D_M_xDotProductVector(&u, &v);
    c = MTH3D_M_xDotProductVector(&v, &v);
    d = MTH3D_M_xDotProductVector(&u, &w);
    e = -MTH3D_M_xDotProductVector(&v, &w);
    f = MTH3D_M_xDotProductVector(&w, &w);
    det = a * c - b * b;
    if (det > 0.0f)
    {
        det = 1.0f / det;
        s = (b * e - c * d) * det;
        t = (b * d - a * e) * det;
        if (s >= 0.0f && s <= 1.0f && t >= 0.0f && t <= 1.0f)
        {
            DP.xDist = a * s * s + 2.0f * (b * s * t + d * s + e * t) + c * t * t + f;
            MTH3D_M_vMulScalarVector(&u, s, &u);
            MTH3D_M_vMulScalarVector(&v, t, &v);
            MTH3D_M_vAddVector(&u, p0, &u);
            MTH3D_M_vAddVector(&v, p2, &v);
            MTH3D_M_vAddVector(&DP.Point, &u, &v);
            MTH3D_M_vMulScalarVector(&DP.Point, 0.5f, &DP.Point);
        }
        else
            DP.xDist = -1.0f;
    }
    else
        DP.xDist = -1.0f;
    return &DP;
}

int fn_DeleteLoops(LinkActorType* p_link)
{
    static MTH3D_tdstVector stLastSegment;
    static MTH3D_tdstVector stFirstSegment;
    unsigned short nb;
    int bLoop;
    unsigned short i;
    short temp16;
    short k;
    IntersectionPoint* Ipoint;

    i = 0;
    bLoop = 0;
    Ipoint = NULL;
    nb = p_link->ui_CutPointNb;
    if (nb > 3)
    {
        k = -1;
        while (!bLoop && k < nb - 2)
        {
            k++;
            for (i = 0; i < nb - 2; i++)
            {
                if (k != i && k != i - 1 && k != i + 1)
                {
                    Ipoint = fn_stSegmentDistance(p_link, k, i);
                    if (Ipoint->xDist >= 0.0f && Ipoint->xDist < p_link->xRay)
                    {
                        bLoop = 1;
                        break;
                    }
                }
            }
        }
        if (bLoop)
        {
            if (i < k)
            {
                temp16 = i;
                i = k;
                k = temp16;
            }
            MTH3D_M_vSubVector(&stFirstSegment, &p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k].Position);
            MTH3D_M_vSubVector(&stLastSegment, &p_link->a_Cutpoint[i].Position, &p_link->a_Cutpoint[i + 1].Position);
            MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k + 1].Position, &Ipoint->Point);
            MTH3D_M_vAddVector(&p_link->a_Cutpoint[k + 1].Normal, &p_link->a_Cutpoint[k + 1].Normal, &p_link->a_Cutpoint[i].Normal);
            MTH3D_M_vMulScalarVector(&p_link->a_Cutpoint[k + 1].Normal, 0.5f, &p_link->a_Cutpoint[k + 1].Normal);
            MTH3D_M_vMulScalarVector(&p_link->a_Cutpoint[k + 1].Speed, 0.3f, &p_link->a_Cutpoint[k + 1].Normal);
            fn_DeleteCutPoint(p_link, k + 2, i);
            AGO_vAddParticle(45, &Ipoint->Point, &Ipoint->Point, hVisualMaterial[p_link->ui_Material], 4.0f);
        }
    }
    return bLoop;
}

void FUN_004F7520(LinkActorType* p_link)
{
    unsigned short n;
    unsigned short k;

    n = p_link->ui_CutPointNb;
    for (k = 0; k < n - 1; k++)
        MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].prevPosition, &p_link->a_Cutpoint[k].Position);
}

unsigned char fn_Launch(LinkActorType* p_link)
{
    float xNorm;
    MTH3D_tdstVector stDiff;
    float xScale;

    xScale = (float)(p_link->ulCurrentTime - p_link->ulPrevFrameTime);
    if (xScale > 0.0f)
        xScale = xScale * p_link->xLaunchSpeed * 0.001f;
    else
        xScale = 1.0f;
    MTH3D_M_vSubVector(&stDiff, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[2].Position);
    fn_CollisionRayCastLnKProc(p_link, &p_link->a_Cutpoint[0].Position, &stDiff, 0);
    if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (!MTH3D_M_bIsNullVector(&stDiff))
        {
            MTH3D_M_vNormalizeVector(&stDiff, &stDiff);
            MTH3D_M_vMulScalarVector(&stDiff, xScale, &stDiff);
            MTH3D_M_vAddVector(&p_link->a_Cutpoint[2].Position, &p_link->a_Cutpoint[2].Position, &stDiff);
            MTH3D_M_vSubVector(&stDiff, &p_link->a_Cutpoint[1].Position, &p_link->a_Cutpoint[2].Position);
            xNorm = MTH3D_M_xNormVector(&stDiff);
            return (xNorm < xScale) ? 1 : 0;
        }
        return 1;
    }
    else
    {
        AGO_vAddParticle(45, &g_stCollideResultPoint, &g_stCollideResultPoint, hVisualMaterial[p_link->ui_Material], 8.0f);
        return 2;
    }
}

int fn_CrunchLink(LinkActorType* p_link)
{
    float xScale;
    unsigned char cp;
    unsigned char k;
    float xTempLength;
    float xCurrentLength = 0.0f;
    MTH3D_tdstVector stSegment;

    cp = p_link->ui_CutPointNb;
    xScale = (float)(p_link->ulCurrentTime - p_link->ulPrevFrameTime);
    if (xScale > 0.0f)
        xScale = xScale * p_link->xLaunchSpeed * 0.001f;
    else
        xScale = 1.0f;
    MTH3D_M_vNullVector(&stSegment);
    if (cp > 1)
    {
        xTempLength = FUN_004F57B0(p_link, 0, (unsigned char)(cp - 1)) - xScale;
        for (k = 0; k < cp - 1 && xCurrentLength < xTempLength; k++)
        {
            MTH3D_M_vSubVector(&stSegment, &p_link->a_Cutpoint[k + 1].Position, &p_link->a_Cutpoint[k].Position);
            xCurrentLength += MTH3D_M_xNormVector(&stSegment);
        }
        cp = k + 1;
        p_link->ui_CutPointNb = cp;
        xScale = MTH3D_M_xNormVector(&stSegment);
        if (xScale > 0.0f)
        {
            xScale = (xTempLength - (xCurrentLength - MTH3D_M_xNormVector(&stSegment))) / xScale;
            MTH3D_M_vMulScalarVector(&stSegment, xScale, &stSegment);
            MTH3D_M_vAddVector(&p_link->a_Cutpoint[cp - 1].Position, &stSegment, &p_link->a_Cutpoint[cp - 2].Position);
        }
        return 0;
    }
    return 1;
}

/* 0x004F7A50 */
tdstNodeInterpret * LNK_fn_SetSendDataRate(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree)
{
    LinkActorType * p_link;
    tdstGetSetParam stValue;
    HIE_tdstSuperObject * hNewSuperObjPerso;
    tdeProcedureId eProcedureId;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        if (stValue.uParam.ucValue > 0)
        {
            p_link->ulSendDataPeriod = 1000 / stValue.uParam.ucValue;
        }
        else
        {
            p_link->ulSendDataPeriod = 166;
        }
    }
    return p_stTree;
}

tdstNodeInterpret* LNK_fn_SetSendStatusPeriod(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    LinkActorType* p_link;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stValue;
    unsigned int k;
    HIE_tdstSuperObject* hNewSuperObjPerso;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_link = fn_p_SPO2Link(hNewSuperObjPerso);
    if (p_link)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        k = stValue.uParam.ulValue;
        if (k > 0)
            p_link->ulSendStatusPeriod = k;
        else
            p_link->ulSendStatusPeriod = 2000;
    }
    return p_stTree;
}

void FUN_004F7B60(LinkActorType* p_link)
{
    fn_Mechanics(p_link);
}

void fn_NetReceiveEvents(LinkActorType* p_link)
{
    int i;
    int k;
    unsigned short cp;
    unsigned short iAnotherLinkEventIndex;

    iAnotherLinkEventIndex = 1000;
    p_link->ui_BCPTimeRead++;
    FUN_004F7B60(p_link);
    if (!p_link->uiLag)
    {
        p_link->ulLastSendDataTime = p_link->ulCurrentTime;
        while (p_link->ui_BCPTimeRead >= a_NetBuffer[ui_BCPindexRead].Time)
        {
            if (p_link->iLinkID == a_NetBuffer[ui_BCPindexRead].iLinkID)
            {
                switch (a_NetBuffer[ui_BCPindexRead].Event)
                {
                case LNE_CreateCP:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    cp = p_link->ui_CutPointNb;
                    if (cp > 0)
                    {
                        for (i = cp - 1; i >= k; i--)
                            p_link->a_Cutpoint[i + 1] = p_link->a_Cutpoint[i];
                    }
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Position, &a_NetBuffer[ui_BCPindexRead].vValue);
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].prevPosition, &p_link->a_Cutpoint[k].Position);
                    p_link->ui_CutPointNb++;
                    break;
                case LNE_SetCPNormal:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Normal, &a_NetBuffer[ui_BCPindexRead].vValue);
                    break;
                case LNE_CPsStatus:
                    p_link->ui_CutPointNb = a_NetBuffer[ui_BCPindexRead].iValue;
                    p_link->xEnergy = a_NetBuffer[ui_BCPindexRead].fValue;
                    break;
                case LNE_SetCPSpeed:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Speed, &a_NetBuffer[ui_BCPindexRead].vValue);
                    break;
                case LNE_DeleteCP:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    p_link->ui_CutPointNb--;
                    cp = p_link->ui_CutPointNb;
                    for (; k < cp; k++)
                        p_link->a_Cutpoint[k] = p_link->a_Cutpoint[k + 1];
                    break;
                case LNE_MoveCP:
                    k = a_NetBuffer[ui_BCPindexRead].iValue;
                    MTH3D_M_vCopyVector(&p_link->a_Cutpoint[k].Position, &a_NetBuffer[ui_BCPindexRead].vValue);
                    break;
                case LNE_SetEnergy:
                    p_link->xEnergy = a_NetBuffer[ui_BCPindexRead].fValue;
                    break;
                case LNE_Kill:
                    FUN_004F5710(p_link, LS_Sleep, 1);
                    break;
                }
                a_NetBuffer[ui_BCPindexRead].iLinkID = -1;
            }
            else
            {
                if (iAnotherLinkEventIndex == 1000 && a_NetBuffer[ui_BCPindexRead].iLinkID >= 0)
                    iAnotherLinkEventIndex = ui_BCPindexRead;
            }
            ui_BCPindexRead = (ui_BCPindexRead + 1) % 1000;
        }
        if (iAnotherLinkEventIndex != 1000)
            ui_BCPindexRead = iAnotherLinkEventIndex;
    }
}

/* 0x004F7F10 */
void fn_NetSendEvent(LinkActorType* p_link, LinkNetEventType LNEvent, unsigned char iV, MTH3D_tdstVector* vV, float fV)
{
    unsigned char k;

    if (p_link->bIsGhost) {
        return;
    }
    if (!bSendData) {
        if (!bSendStatus && LNEvent != LNE_Kill && LNEvent != LNE_CreateCP && LNEvent != LNE_DeleteCP) {
            return;
        }
    }
    bSendData = 1;
    if (LNEvent != LNE_CPsStatus) {
        a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
        a_NetBuffer[ui_BCPindexWrite].Event = LNEvent;
        a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
        a_NetBuffer[ui_BCPindexWrite].iValue = iV;
        if (LNEvent == LNE_SetEnergy) {
            a_NetBuffer[ui_BCPindexWrite].fValue = fV;
        } else {
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, vV);
        }
        ui_BCPindexWrite = (ui_BCPindexWrite + 1) % 1000;
        a_NetBuffer[ui_BCPindexWrite].Time = 30000000;
    } else {
        a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
        a_NetBuffer[ui_BCPindexWrite].Event = LNE_CPsStatus;
        a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
        a_NetBuffer[ui_BCPindexWrite].iValue = p_link->ui_CutPointNb;
        a_NetBuffer[ui_BCPindexWrite].fValue = p_link->xEnergy;
        ui_BCPindexWrite = (ui_BCPindexWrite + 1) % 1000;
        for (k = (unsigned char)bSendData; k < p_link->ui_CutPointNb - 1; k++) {
            a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
            a_NetBuffer[ui_BCPindexWrite].Event = LNE_MoveCP;
            a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
            a_NetBuffer[ui_BCPindexWrite].iValue = k;
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, &p_link->a_Cutpoint[k].Position);
            ui_BCPindexWrite = (ui_BCPindexWrite + 1) % 1000;
            a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
            a_NetBuffer[ui_BCPindexWrite].Event = LNE_SetCPNormal;
            a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
            a_NetBuffer[ui_BCPindexWrite].iValue = k;
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, &p_link->a_Cutpoint[k].Normal);
            ui_BCPindexWrite = (ui_BCPindexWrite + 1) % 1000;
            a_NetBuffer[ui_BCPindexWrite].iLinkID = p_link->iLinkID;
            a_NetBuffer[ui_BCPindexWrite].Event = LNE_SetCPSpeed;
            a_NetBuffer[ui_BCPindexWrite].Time = p_link->ui_BCPTimeWrite;
            a_NetBuffer[ui_BCPindexWrite].iValue = k;
            MTH3D_M_vCopyVector(&a_NetBuffer[ui_BCPindexWrite].vValue, &p_link->a_Cutpoint[k].Speed);
            ui_BCPindexWrite = (ui_BCPindexWrite + 1) % 1000;
        }
        a_NetBuffer[ui_BCPindexWrite].Time = 30000000;
    }
}

/* 0x004F81C0 */
HIE_tdstSuperObject* fn_p_Fisher2Fish(HIE_tdstSuperObject* p_Fisher)
{
    unsigned char k;

    if (p_Fisher) {
        for (k = 0; k < 8; k++) {
            if (linkStructure[k].p_RefFisher == p_Fisher && linkStructure[k].iLinkID >= 0) {
                return linkStructure[k].p_RefFish;
            }
        }
    }
    return 0;
}

int FUN_004F8230(LinkActorType* p_link)
{
    HIE_tdstSuperObject* p_Fisher;
    HIE_tdstSuperObject* p_Fish;

    p_Fisher = p_link->p_RefFisher;
    p_Fish = fn_p_Fisher2Fish(p_Fisher);
    while (p_Fish && p_Fish != p_Fisher)
        p_Fish = fn_p_Fisher2Fish(p_Fish);
    return p_Fish != NULL;
}

void FUN_004F8270(LinkActorType* p_link, unsigned short a, unsigned short b)
{
    float xParam;

    if (agoType == 21)
    {
        MTH3D_tdstVector vGap;

        MTH3D_M_vSubVector(&vGap, &p_link->a_Cutpoint[b].Position, &p_link->a_Cutpoint[a].Position);
        xParam = (float)floor(MTH3D_M_xNormVector(&vGap) / 1.5 + 0.1);
    }
    else
        xParam = agoXParam;
    if (!p_link->bIsGhost && p_link->p_GhostLinkSPO)
        AGO_vAddParticle(51, &p_link->a_Cutpoint[a].Position, &p_link->a_Cutpoint[b].Position, hVisualMaterial[p_link->bIsGhost ? 0 : 1], xParam);
    else
        AGO_vAddParticle(agoType, &p_link->a_Cutpoint[a].Position, &p_link->a_Cutpoint[b].Position, hVisualMaterial[p_link->bIsGhost ? 0 : 1], xParam);
}

void fn_DisplayLink(LinkActorType* p_link, int displayMode)
{
    unsigned short k;
    unsigned short cp;

    cp = p_link->ui_CutPointNb;
    switch (displayMode)
    {
    case 1:
        for (k = 0; k < cp - 1; k++)
            FUN_004F8270(p_link, (unsigned char)k, (unsigned char)(k + 1));
        break;
    case 0:
        FUN_004F8270(p_link, 0, 2);
        break;
    case 2:
    case 3:
        for (k = 0; k < cp - 1; k++)
            FUN_004F8270(p_link, (unsigned char)k, (unsigned char)(k + 1));
        break;
    }
}
