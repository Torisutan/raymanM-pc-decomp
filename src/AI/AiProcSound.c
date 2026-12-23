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
#include "FON/fontext.h"
#include "SND/sndspace.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/Actions/MS_Micro.h"

extern int g_lSoundObjectTypeAmbiance;
extern int g_lSoundObjectTypeVoice;
extern void GAM_fn_vSetVolumeSound(int iVolume);
extern void GAM_fn_vSetVolumeVoice(int iVolume);
extern void GAM_fn_vSetVolumeMusic(int iVolume);
extern void GAM_fn_vSetVolumeAmbiance(int iVolume);
extern void GAM_fn_vSetVolumeMenu(int iVolume);

extern int g_lSoundVolumeLineAmbiance;
extern int g_lSoundVolumeLineMenu;

extern int SND_CALL SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId);
extern int SND_CALL SND_fn_bLoadBank(char* pch_NameWithoutExt);
extern int SND_CALL SND_fn_bUnloadBank(char* pIdStr);
extern int SND_CALL SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize);
extern int SND_CALL SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, int s32_ObjectId, int s32_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int));
extern int g_lSoundObjectTypeMenu;
extern SND_tduRefEvt g_uMenuSoundEvent;
extern SND_tduRefEvt g_uSavedMusicEvent;
extern int g_bMusicThemeSaved;

extern void fn_vMicroSetActivationFlag(tdstEngineObject* hEngObj, struct tdstMicro_* h_MS_Micro, unsigned char _bActive);
extern int SND_CALL SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId);
extern int SND_CALL SND_fn_bLoadBank(char* pch_NameWithoutExt);
extern int SND_CALL SND_fn_bUnloadBank(char* pIdStr);
extern int SND_CALL SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize);
extern int SND_CALL SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, int s32_ObjectId, int s32_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int));
extern int g_lSoundObjectTypeMenu;
extern SND_tduRefEvt g_uMenuSoundEvent;
extern SND_tduRefEvt g_uSavedMusicEvent;
extern int g_bMusicThemeSaved;

tdstNodeInterpret* fn_p_stSoundProcedureSendRequest(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId e_ProcedureId;
    tdstGetSetParam st_Param;
    HIE_tdstSuperObject* h_UltraAbleObject;
    int s32_SemaphoreId;
    int s32_ObjectId;
    int s32_TypeId;
    SND_tduRefEvt u_RefEvt;

    e_ProcedureId = (p_stTree - 1)->uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_SemaphoreId = -3;
    s32_ObjectId = -1;
    u_RefEvt.pstPtr = st_Param.uParam.pSoundEvent;

    switch (e_ProcedureId)
    {
    case eProc_SND_SendSoundRequestSemaphore:
    case eProc_SND_SendVoiceRequestSemaphore:
    case eProc_SND_SendMusicRequestSemaphore:
    case eProc_SND_SendAmbianceRequestSemaphore:
    case eProc_SND_SendMenuSndRequestSemaphore:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        s32_SemaphoreId = st_Param.uParam.lValue;
        break;
    }

    switch (e_ProcedureId)
    {
    case eProc_SND_SendSoundRequestSemaphore:
    case eProc_SND_SendSoundRequest:
        s32_ObjectId = (int)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_SendVoiceRequestSemaphore:
    case eProc_SND_SendVoiceRequest:
        s32_ObjectId = (int)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_SendMusicRequestSemaphore:
    case eProc_SND_SendMusicRequest:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_SendAmbianceRequestSemaphore:
    case eProc_SND_SendAmbianceRequest:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_SendMenuSndRequestSemaphore:
    case eProc_SND_SendMenuSndRequest:
        s32_TypeId = g_lSoundObjectTypeMenu;
        g_uMenuSoundEvent = u_RefEvt;
        break;
    default:
        s32_TypeId = -1;
        break;
    }

    SND_fn_s32SendRequestSemaphoreSound(s32_SemaphoreId, s32_ObjectId, -1, s32_TypeId, u_RefEvt, 0, 0);
    return p_stTree;
}

/* 0x004F3330 */
tdstNodeInterpret* fn_p_stSoundProcedureChangeVolumeId(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId e_ProcedureId;
    tdstGetSetParam st_Param;
    int s32_ObjectId;
    int s32_TypeId;
    int s32_Volume;
    int s32_Handle;
    HIE_tdstSuperObject* h_UltraAbleObject;

    e_ProcedureId = (p_stTree - 1)->uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    s32_Handle = (int)h_UltraAbleObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_ObjectId = st_Param.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SND_ChangeVolumeIdAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        s32_Handle = -1;
        break;
    case eProc_SND_ChangeVolumeIdVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_ChangeVolumeIdMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        s32_Handle = -1;
        break;
    default:
        s32_TypeId = -1;
        s32_Handle = s32_TypeId;
        break;
    }

    SND_fn_vChangeVolumeSound(s32_Handle, s32_Volume, s32_TypeId, s32_ObjectId);
    return p_stTree;
}

/* 0x004F33C0 */
tdstNodeInterpret* fn_p_stSoundProcedureStopRequest(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int s32_TypeId;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (e_ProcedureId)
    {
    case eProc_SND_StopMenuSnd:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_SND_StopSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_StopMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_StopAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_StopVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_StopAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vKillAllObjectTypeSound(s32_TypeId);

    return p_stTree;
}

extern void SND_fn_vPauseAllObjectTypeSound(long lType);
tdstNodeInterpret *fn_p_stSoundProcedurePause(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    long s32_TypeId;
    tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);

    switch (eProcedureId)
    {
    case eProc_PauseSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_PauseVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_PauseMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_PauseAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_PauseMenuSound:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_PauseAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vPauseAllObjectTypeSound(s32_TypeId);
    return p_stTree;
}

extern void SND_fn_vResumeAllObjectTypeSound(long lType);
tdstNodeInterpret *fn_p_stSoundProcedureResume(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    long s32_TypeId;
    tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);

    switch (eProcedureId)
    {
    case eProc_ResumeSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_ResumeVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_ResumeMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_ResumeAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_ResumeMenuSound:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_ResumeAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vResumeAllObjectTypeSound(s32_TypeId);
    return p_stTree;
}

tdstNodeInterpret* fn_p_stSoundProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    HIE_tdstSuperObject* h_MechaCharacter;
    struct tdstEngineObject_* pst_Object;
    int s32_SemaphoreId;
    char* pch_BankName;
    HIE_tdstSuperObject* h_UltraAbleObject;
    tdstGetSetParam st_Param;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    switch (e_ProcedureId)
    {
    case eProc_SND_KillSemaphore:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        SND_fn_bRemoveSemaphoreSound(st_Param.uParam.lValue);
        break;
    case eProc_SND_SaveCurrentTheme:
    case eProc_SND_RestoreLastTheme:
        if (e_ProcedureId == eProc_SND_SaveCurrentTheme)
            g_bMusicThemeSaved = 1;
        else if (g_bMusicThemeSaved != 0 && g_uSavedMusicEvent.pstPtr != NULL)
        {
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, g_uSavedMusicEvent, 0, 0);
            g_uSavedMusicEvent.pstPtr = NULL;
            g_bMusicThemeSaved = 0;
        }
        break;
    case eProc_SND_LoadBank:
    case eProc_SND_UnloadBank:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        pch_BankName = FON_fn_szGetTextPointerForHandle(st_Param.uParam.lValue);
        if (e_ProcedureId == eProc_SND_LoadBank)
            SND_fn_bLoadBank(pch_BankName);
        else if (e_ProcedureId == eProc_SND_UnloadBank)
            SND_fn_bUnloadBank(pch_BankName);
        break;
    case eProc_SND_SetSemaphoreCapacity:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        s32_SemaphoreId = st_Param.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        SND_fn_s32AddSemaphoreSound(s32_SemaphoreId, st_Param.uParam.lValue);
        break;
    case eProc_SND_SetMicroActivation:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        pst_Object = h_UltraAbleObject->hLinkedObject.p_stCharacter;
        fn_vMicroSetActivationFlag(pst_Object, pst_Object->h_Micro, st_Param.uParam.ucValue);
        break;
    case eProc_SND_SetMechaSoundCharacter:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        h_MechaCharacter = fn_h_StandardGameGetSuperObject(st_Param.uParam.p_stEngObjValue->h_StandardGame);
        pst_Object = h_UltraAbleObject->hLinkedObject.p_stCharacter;
        if (pst_Object->h_MSSound != NULL)
            fn_vMSSoundSetMechaCharacter(pst_Object->h_MSSound, h_MechaCharacter);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}

/* 0x004F3860 */
tdstNodeInterpret* fn_p_stSoundProcedureChangeVolume(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int s32_LineId;
    int s32_Volume;
    HIE_tdstSuperObject* h_UltraAbleObject;
    tdstGetSetParam st_Param;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_ChangeVolumeSound:
        s32_LineId = g_lSoundVolumeLineSound;
        break;
    case eProc_ChangeVolumeVoice:
        s32_LineId = g_lSoundVolumeLineVoices;
        break;
    case eProc_ChangeVolumeMusic:
        s32_LineId = g_lSoundVolumeLineMusic;
        break;
    case eProc_ChangeVolumeAmbiance:
        s32_LineId = g_lSoundVolumeLineAmbiance;
        break;
    case eProc_ChangeVolumeMenuSnd:
        s32_LineId = g_lSoundVolumeLineMenu;
        break;
    default:
        s32_LineId = -1;
    }

    SND_fn_vSetVolumeLineSound(s32_LineId, s32_Volume);
    return p_stTree;
}

/* 0x004F3900 */
tdstNodeInterpret* fn_p_stSoundProcedureSetVolume(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam st_Param;
    int s32_Volume;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SetVolumeSound:
        GAM_fn_vSetVolumeSound(s32_Volume);
        break;
    case eProc_SetVolumeVoice:
        GAM_fn_vSetVolumeVoice(s32_Volume);
        break;
    case eProc_SetVolumeMusic:
        GAM_fn_vSetVolumeMusic(s32_Volume);
        break;
    case eProc_SetVolumeAmbiance:
        GAM_fn_vSetVolumeAmbiance(s32_Volume);
        break;
    case eProc_SetVolumeMenuSnd:
        GAM_fn_vSetVolumeMenu(s32_Volume);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
    }

    return p_stTree;
}

extern int SND_CALL SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId);
extern void SND_fn_vSaveLastTheme(void);
extern int SND_fn_bGetLastTheme(SND_tduRefEvt* p_RefEvt);
extern int SND_CALL SND_fn_bLoadBank(char* pch_NameWithoutExt);
extern int SND_CALL SND_fn_bUnloadBank(char* pIdStr);
extern int SND_CALL SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize);
extern void fn_vMicroSetActivationFlag(tdstEngineObject* hEngObj, struct tdstMicro_* h_MS_Micro, unsigned char _bActive);
extern void GAM_fn_vSaveBlockEventSlotMemory(SND_tdstBlockEvent* pst_BlockEvent, int s32_Index);
extern int SND_CALL SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, int s32_ObjectId, int s32_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int));

tdstNodeInterpret* fn_p_stSetRollOffDistances(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    RollOffParam st_RollOff;
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    float xSatur;
    float xBackGround;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xSatur = (stParam.eType == 8) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xBackGround = (stParam.eType == 8) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;

    st_RollOff.rDistSatur = (int)(65536.0f * xSatur);
    st_RollOff.rDistBackGround = (int)(65536.0f * xBackGround);

    switch (eProcedureId)
    {
    case eProc_SetRollOffDistances:
    {
        MS_tdxHandleToMSSound h_MSSound;
        HIE_tdstSuperObject* h_UltraAbleObject;

        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
        h_MSSound = h_UltraAbleObject->hLinkedObject.p_stCharacter->h_MSSound;
        if (h_MSSound != NULL)
        {
            fn_vMSSoundSetSaturationDistance(h_MSSound, st_RollOff.rDistSatur);
            fn_vMSSoundSetBackGroundDistance(h_MSSound, st_RollOff.rDistBackGround);
        }
        break;
    }
    case eProc_SetDefaultRollOffDistances:
        SND_fn_vSetDefaultRollOff(&st_RollOff);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }

    return p_stTree;
}

/* 0x004F3B90 */
tdstNodeInterpret* fn_p_stSaveCurrentSoundRequest(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    SND_tduRefEvt u_RefEvt;
    SND_tdstBlockEvent* pst_BlockEvent;
    tdeProcedureId eProcedureId;
    int s32_Index;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Index = stParam.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_SaveCurrentRequest:
        pst_BlockEvent = SND_fn_pstGetLastEventForObjectTypeSound(g_lSoundObjectTypeMusic);
        GAM_fn_vSaveBlockEventSlotMemory(pst_BlockEvent, s32_Index);
        break;
    case eProc_RestoreRequest:
        u_RefEvt.pstPtr = GAM_p_stGetBlockEventSlotMemory(s32_Index);
        SND_fn_s32SendRequestSemaphoreSound(-3, -1, -1, g_lSoundObjectTypeMusic, u_RefEvt, 0, 0);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}
