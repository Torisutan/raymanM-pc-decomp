#undef _DLL
#include <string.h>
#include "SND/sndclink.hpp"


long FUN_00461690(long bSet, long lHandle)
{
    static long s32_SoundHandle = -2;

    if (bSet)
        s32_SoundHandle = lHandle;
    return s32_SoundHandle;
}

/* 0x004616B0 */
extern "C" long __stdcall SND_fn_hGetCurrentSoundHandle(void)
{
    return FUN_00461690(0, 0);
}

/* 0x004616C0 */
extern "C" long __stdcall SND_fn_s32AddSemaphoreSound(long s32_SemaphoreId, long s32_SemaphoreSize)
{
    int s32_Answer;

    s32_Answer = -3;
    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_poAddSoundSemaphore(s32_SemaphoreId, s32_SemaphoreSize))
        s32_Answer = s32_SemaphoreId;
    return s32_Answer;
}

/* 0x00461720 */
extern "C" long __stdcall SND_fn_bRemoveSemaphoreSound(long s32_SemaphoreId)
{
    int b_Answer;

    b_Answer = 0;
    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_bRemoveSoundSemaphore(s32_SemaphoreId))
        b_Answer = 1;
    return b_Answer;
}

/* 0x00461770 */
extern "C" long __stdcall SND_fn_s32SendRequestSemaphoreSound(long s32_SemaphoreId, long s32_ObjectId, long s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc)
{
    int s32_Answer = -2;
    CSoundSemaphore *po_Channel = CSoundSemaphoreCont::mfn_roGetInstance().mfn_poFindSoundSemaphore(s32_SemaphoreId);

    if (!po_Channel || po_Channel->size() != po_Channel->mu32ChannelSize)
    {
        s32_Answer = SND_fn_s32SendRequestSound(s32_ObjectId, s32_ChannelId, s32_TypeId, u_RefEvt, s32_Prio, pfn_Proc);
        if (po_Channel && s32_Answer != -2)
            po_Channel->mfn_bAddSoundRequest(s32_ObjectId, s32_TypeId, s32_Answer);
    }
    return s32_Answer;
}

/* 0x00461810 */
extern "C" long __stdcall SND_fn_s32SendRequestSound(long s32_ObjectId, long s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc)
{
    int s32_Answer = -2;
    CEventResData *ro_EventResData = (CEventResData *)u_RefEvt.pstPtr;

    if (ro_EventResData != (CEventResData *)-1 && ro_EventResData != NULL)
    {
        switch (ro_EventResData->m_eEventType)
        {
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        {
            static int s32_Handle = 2;
            CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poAddActorInTypeActorInstance(s32_ObjectId, s32_ChannelId);
            CExtraEventActor *po_EventActor = po_LinkActor->mfn_poAddExtraEventActorInstance(s32_ChannelId, ro_EventResData);

            if (po_EventActor->mfn_bPlay(*ro_EventResData, s32_Handle, (void (__stdcall *)(int))pfn_Proc))
                s32_Answer = s32_Handle++;
            break;
        }
        case 1:
        {
            CResData *po_ResData = ro_EventResData->m_oTargetRes;
            CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);

            if (po_LinkActor)
            {
                CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(s32_ChannelId, NULL);

                if (po_EventActor->mfn_bExecute(1, po_ResData->m_oId))
                    s32_Answer = 1;
            }
            break;
        }
        case 5:
            SND_fn_vKillAllObjectTypeSound(-2);
            s32_Answer = 1;
            break;
        }
    }
    FUN_00461690(1, s32_Answer);
    return s32_Answer;
}


extern "C" long __stdcall SND_fn_bReaffectChannelSound(long s32_ObjectId, long s32_ChannelId, long s32_TypeId, long s32_NewChannelId)
{
    int b_Answer = 0;
    CLinkTypeActor *po_Type = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);

    if (po_Type)
    {
        CLinkActor *po_LinkActor = po_Type->mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);

        if (po_LinkActor)
        {
            CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(s32_ChannelId, NULL);

            if (po_EventActor)
            {
                po_EventActor->ms32ACPChannelId = s32_NewChannelId;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

/* 0x00461980 */
extern "C" long __stdcall SND_fn_s32GetSoundHandleState(long s32_ObjectId, long s32_TypeId, long s32_HandleId)
{
    long s32_Answer = -1;

    if (s32_HandleId != -2)
    {
        CLinkTypeActor *po_TypeActor;

        s32_Answer = 3;
        po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
        if (po_TypeActor)
        {
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);

            if (po_LinkActor)
            {
                usnd::sstring o_Name;
                CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(-1, NULL);

                if (po_EventActor && FUN_0046D310(s32_HandleId, o_Name))
                {
                    CActorProgramContext &ro_Context = po_EventActor->mpoActorObj->FUN_004649C0();
                    usnd::slist_class<CResObj *> o_ResObjs;

                    ro_Context.fv_vUnknown2(o_Name, o_ResObjs);
                    if (!o_ResObjs.empty())
                    {
                        int s32_Playing;
                        CBoolRefParam o_BoolRef(&s32_Playing);

                        o_ResObjs.front()->fv_vExecCmd(4, &o_BoolRef);
                        s32_Answer = s32_Playing ? 0 : 2;
                    }
                }
            }
        }
    }
    return s32_Answer;
}

/* 0x00461A70 */
extern "C" long __stdcall SND_fn_bIsSoundPlaying(SND_tduRefEvt u_RefEvt)
{
    unsigned char b_Answer = 0;
    CEventResData *ro_EventResData = (CEventResData *)u_RefEvt.pstPtr;

    if (ro_EventResData != (CEventResData *)-1 && ro_EventResData != NULL)
    {
        CResData *po_ResData = ro_EventResData->m_oTargetRes;

        if (po_ResData)
        {
            CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
            CLinkTypeActorCont::iterator it_Type;

            for (it_Type = ro_TypeActorCont.begin(); it_Type != ro_TypeActorCont.end(); it_Type++)
            {
                CLinkTypeActor *po_Type = (*it_Type).second;
                CLinkTypeActor::iterator it_Actor;

                for (it_Actor = po_Type->begin(); it_Actor != po_Type->end(); it_Actor++)
                {
                    CLinkActor *poActor = (*it_Actor).second;
                    CLinkActor::iterator it;

                    for (it = poActor->begin(); it != poActor->end(); it++)
                    {
                        usnd::slist_class<CResObj *> o_ResObjs;
                        usnd::slist<CResObj *>::iterator it_Obj;

                        (*it)->mpoActorObj->FUN_004649C0().fv_uiGetAllRunningObjs(o_ResObjs);
                        for (it_Obj = o_ResObjs.begin(); it_Obj != o_ResObjs.end(); it_Obj++)
                        {
                            CResObj *po_ResObj = *it_Obj;

                            if (po_ResData->m_oId == po_ResObj->f_roGetResData().m_oId)
                            {
                                CBoolRefParam o_BoolRef;

                                po_ResObj->fv_vExecCmd(4, &o_BoolRef);
                                b_Answer = o_BoolRef.f_bGetValue();
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return b_Answer;
}


extern "C" void SND_fn_vStopSoundFromHandle(long s32_HandleId)
{
    usnd::sstring o_Name;
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    unsigned char bSearch = FUN_0046D310(s32_HandleId, o_Name);
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); bSearch && it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        CLinkTypeActor *po_Type = (*it_Type).second;
        CLinkTypeActor::iterator it_Actor;

        for (it_Actor = po_Type->begin(); bSearch && it_Actor != po_Type->end(); it_Actor++)
        {
            CLinkActor *poActor = (*it_Actor).second;
            CLinkActor::iterator it;

            for (it = poActor->begin(); bSearch && it != poActor->end(); it++)
            {
                usnd::slist_class<CResObj *> o_ResObjs;

                (*it)->mpoActorObj->FUN_004649C0().fv_vUnknown2(o_Name, o_ResObjs);
                if (o_ResObjs.size())
                {
                    o_ResObjs.front()->fv_vExecCmd(1, NULL);
                    bSearch = 0;
                }
            }
        }
    }
}


extern "C" void SND_fn_vPauseSoundFromHandle(long s32_HandleId)
{
    usnd::sstring o_Name;
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    unsigned char bSearch = FUN_0046D310(s32_HandleId, o_Name);
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); bSearch && it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        CLinkTypeActor *po_Type = (*it_Type).second;
        CLinkTypeActor::iterator it_Actor;

        for (it_Actor = po_Type->begin(); bSearch && it_Actor != po_Type->end(); it_Actor++)
        {
            CLinkActor *poActor = (*it_Actor).second;
            CLinkActor::iterator it;

            for (it = poActor->begin(); bSearch && it != poActor->end(); it++)
            {
                usnd::slist_class<CResObj *> o_ResObjs;

                (*it)->mpoActorObj->FUN_004649C0().fv_vUnknown2(o_Name, o_ResObjs);
                if (o_ResObjs.size())
                {
                    o_ResObjs.front()->fv_vExecCmd(2, NULL);
                    bSearch = 0;
                }
            }
        }
    }
}


extern "C" void SND_fn_vResumeSoundFromHandle(long s32_HandleId)
{
    usnd::sstring o_Name;
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    unsigned char bSearch = FUN_0046D310(s32_HandleId, o_Name);
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); bSearch && it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        CLinkTypeActor *po_Type = (*it_Type).second;
        CLinkTypeActor::iterator it_Actor;

        for (it_Actor = po_Type->begin(); bSearch && it_Actor != po_Type->end(); it_Actor++)
        {
            CLinkActor *poActor = (*it_Actor).second;
            CLinkActor::iterator it;

            for (it = poActor->begin(); bSearch && it != poActor->end(); it++)
            {
                usnd::slist_class<CResObj *> o_ResObjs;

                (*it)->mpoActorObj->FUN_004649C0().fv_vUnknown2(o_Name, o_ResObjs);
                if (o_ResObjs.size())
                {
                    o_ResObjs.front()->fv_vExecCmd(3, NULL);
                    bSearch = 0;
                }
            }
        }
    }
}

/* 0x00461F40 */
extern "C" void SND_fn_vSynchroSound(void)
{
    CLinkCallbackResObjCont::mfn_roGetInstance().mfn_bSynchroCallbackInstance();
    CLinkMicroCont::mfn_roGetInstance().mfn_bSynchroMicroInstance();
    CLinkTypeActorCont::mfn_roGetInstance().FUN_004640C0();
    CSoundSemaphoreCont::mfn_roGetInstance().mfn_bSynchroSoundSemaphore();
}


extern "C" SndReal SND_fn_rGetPosSound(long handle)
{
    return -1;
}

static long gs_lUnknown005B1860 = 1;


extern "C" void __stdcall SND_fn_vSetNearestMicro(long lValue)
{
    gs_lUnknown005B1860 = lValue;
}


extern "C" long __stdcall SND_fn_bGetNearestMicro(void)
{
    return gs_lUnknown005B1860;
}


extern "C" void SND_fn_vGetTargetLabelSound(char *name, int nb_char)
{
    strncpy(name, "SNDHARMONX", nb_char);
}

extern "C" void FUN_00467FA0(char *szMessage, const char *szFile, int iLine);


extern "C" void __stdcall SND_fn_vDisplayError(unsigned short uwErrNum, char *message)
{
#line 579 "X:\\CPA\\tempgrp\\snd\\src\\snd3d.cpp"
    FUN_00467FA0(message, __FILE__, __LINE__);
}


extern "C" void SND_fn_vSetDopplerFactorSound(SndReal factor)
{
}

extern "C" void SND_fn_vChangeVolumeSound(long indice, long type, long lNewVolume)
{
}

extern "C" void SND_fn_vSetStereoSound(SndBool active)
{
}

extern "C" void SND_fn_vSetReverseStereoSound(SndBool active)
{
}

extern "C" void SND_PrintUsedStaticMemory(void)
{
}


extern "C" SndBool SND_fn_bGetStereoSound(void)
{
    return 1;
}


extern "C" SndBool SND_fn_bIsMusicPlayingSound(void)
{
    return 0;
}

extern "C" SndBool SND_fn_bGetReverseStereoSound(void)
{
    return 0;
}

extern "C" SND_tdstBlockEvent *SND_fn_pstGetLastEventForObjectTypeSound(long type)
{
    return 0;
}
