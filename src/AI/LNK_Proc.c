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
