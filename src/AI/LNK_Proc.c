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
extern int g_hSuperObjectHit;
extern void fn_vComputeCollideResult(HIE_tdstSuperObject* hSender);
extern int bSendData;

extern unsigned short ui_BCPindexRead;
extern int agoType;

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

extern float agoXParam;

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
        fn_ChangeState(p_link, 2, 1);
    return p_stTree;
}

void fn_CollisionRayCastLnKProc(LinkActorType* p_link, MTH3D_tdstVector* p_vPoint, MTH3D_tdstVector* p_vDirection, unsigned long ulMode)
{
    MTH3D_M_vCopyVector(&g_stCollideParameterPoint, p_vPoint);
    ((int*)&g_stCollideParameterVector)[0] = ((int*)p_vDirection)[0]; ((int*)&g_stCollideParameterVector)[1] = ((int*)p_vDirection)[1]; ((int*)&g_stCollideParameterVector)[2] = ((int*)p_vDirection)[2];
    g_ulMode = ulMode;
    g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_hSuperObjectHit = 0;
    fn_vComputeCollideResult(p_link->p_LinkSPO);
}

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

extern unsigned short ui_BCPindexRead;
extern int agoType;
extern float agoXParam;
extern void fn_StateConstructor(LinkActorType* p_link);
extern void LNK_vCheckCollisionParticle(LinkActorType* p_link);
extern void LNK_vMoveCutPointAdd(MTH3D_tdstVector* _d, MTH3D_tdstVector* _a, float _k, float _x, float _y, float _z);
extern void LNK_vMoveCutPointSub(MTH3D_tdstVector* _d, MTH3D_tdstVector* _a, float _k, float _x, float _y, float _z);
extern void LNK_vMoveCutPointRayCast(LinkActorType* p_link, MTH3D_tdstVector* p_vPoint, MTH3D_tdstVector* p_vDirection, unsigned long ulMode);
extern MTH3D_tdstVector g_stCollideResultPoint;
extern void LNK_vMoveCutPointCopy(MTH3D_tdstVector* _d, MTH3D_tdstVector* _s);
extern void LNK_vMoveCutPointSubSub(MTH3D_tdstVector* _d, MTH3D_tdstVector* _a, MTH3D_tdstVector* _b, MTH3D_tdstVector* _c);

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
