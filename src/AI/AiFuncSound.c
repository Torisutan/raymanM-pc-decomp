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

extern int g_lSoundVolumeLineMenu;
extern int g_lSoundVolumeLineAmbiance;
extern int SND_fn_s32GetVolumeLineSound(int s32_LineId);

extern int SND_CALL SND_fn_bIsSoundPlaying(SND_tduRefEvt u_RefEvt);
extern int SND_CALL SND_fn_hGetCurrentSoundHandle(void);

/* 0x005005A0 */
tdstNodeInterpret* fn_p_stOptionGetHandle(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    (void)p_SuperObjPerso;
    *(int*)p_stValue = SND_fn_hGetCurrentSoundHandle();
    p_stValue->eType = 6;
    return p_stTree;
}

/* 0x00500660 */
tdstNodeInterpret* fn_p_stOptionGetTypeVolume(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    int s32_LineId;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;

    switch (eFuncId)
    {
        case eFunc_SND_GetMenuSndVolume:
            s32_LineId = g_lSoundVolumeLineMenu;
            break;
        case eFunc_SND_GetMusicVolume:
            s32_LineId = g_lSoundVolumeLineMusic;
            break;
        case eFunc_SND_GetSoundVolume:
            s32_LineId = g_lSoundVolumeLineSound;
            break;
        case eFunc_SND_GetVoiceVolume:
            s32_LineId = g_lSoundVolumeLineVoices;
            break;
        case eFunc_SND_GetAmbianceVolume:
            s32_LineId = g_lSoundVolumeLineAmbiance;
            break;
        default:
            s32_LineId = -1;
            break;
    }

    p_stValue->uParam.lValue = SND_fn_s32GetVolumeLineSound(s32_LineId); p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

unsigned char SND_CALL SND_fn_bIsSoundPlayingX(long lHandle);

/* 0x005006D0 */
tdstNodeInterpret* fn_p_stIsSoundPlaying(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    SND_tduRefEvt u_RefEvt;
    int bIsPlaying;
    tdstGetSetParam st_Param;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    u_RefEvt.Id = st_Param.uParam.ulValue;

    bIsPlaying = SND_fn_bIsSoundPlaying(u_RefEvt);

    p_stValue->uParam.lValue = (unsigned char)bIsPlaying;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}
