#undef _DLL
#include <string.h>
#include "SND/sndclink.hpp"

RollOffParam  CLinkTypeActorCont::moACPRolloff;
CRolloffParam CLinkTypeActorCont::moRolloff(10.0f, 100.0f, -100.0f);

/* 0x00463900 */
int fn_bObjectPosition(int s32_Unused0, int s32_Unused1, struct _stVector *pst_Vector)
{
    int b_Answer = 0;

    if (pst_Vector)
    {
        pst_Vector->f32x = 0.0f;
        pst_Vector->f32y = 0.0f;
        pst_Vector->f32z = 0.0f;
        b_Answer = 1;
    }
    return b_Answer;
}

/* 0x00463920 */
int fn_bGhostObjectRollOff(int s32_Unused0, int s32_Unused1, struct _RollOffParam *pst_RollOff)
{
    int b_Answer = 0;

    if (pst_RollOff)
    {
        pst_RollOff->rDistBackGround = 0;
        pst_RollOff->rDistSatur = 0;
        b_Answer = 1;
    }
    return b_Answer;
}

/* 0x00463940 */
int fn_bGhostObjectInfo(int s32_Unused0, int s32_Unused1, char *pch_String, int s32_Size)
{
    return strncpy(pch_String, "Nul string", s32_Size) != NULL;
}

static SndReal fn_s32GhostObjectCoordinate(long obj)
{
    return 0;
}

static unsigned char fn_u8GhostObjectReverb(long obj)
{
    return 0;
}

static void fn_vGhostObjectExtraCoef(long obj, SND_tduRefEvt evt, SndReal *pitch, SndReal *pan, SndReal *vol)
{
    if (pitch)
        *pitch = 0x10000;
    if (pan)
        *pan = 0x400000;
    if (vol)
        *vol = 0x400000;
}

static SND_tdxHandleToSoundInfo fn_s32GhostObjectSwitch(long obj, long type_switch)
{
    return 0;
}

static SndBool fn_bGhostObjectLink(long obj, long micro)
{
    return 1;
}

static int fn_bGhostObjectLinkBis(int s32_Unused0, int s32_Unused1, int s32_Unused2)
{
    return 1;
}

static const tdstAllRetObjectSound gst_IGhostActor =
{
    fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate,
    fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate, fn_s32GhostObjectCoordinate,
    fn_u8GhostObjectReverb,
    fn_vGhostObjectExtraCoef,
    fn_s32GhostObjectSwitch,
    fn_bGhostObjectLink,
    fn_bObjectPosition,
    fn_bObjectPosition,
    fn_bGhostObjectLinkBis,
    fn_bGhostObjectRollOff,
    fn_bGhostObjectInfo
};

static inline int fn_bUnknownInlinedIsComplete(const tdstAllRetObjectSound *pst_IActor)
{
    return pst_IActor
        && pst_IActor->X && pst_IActor->Y && pst_IActor->Z
        && pst_IActor->VX && pst_IActor->VY && pst_IActor->VZ
        && pst_IActor->REVERB && pst_IActor->ExtraCoef && pst_IActor->Switch && pst_IActor->MicroLink
        && pst_IActor->pfnPosition && pst_IActor->pfnVelocity && pst_IActor->pfnMicroLink
        && pst_IActor->pfnRollOff && pst_IActor->pfnInfo;
}

extern "C" long __stdcall SND_fn_s32AddVolumeLineSound(void);

/* 0x00463990 */
CLinkTypeActorCont::CLinkTypeActorCont()
{
    static unsigned char bFirst = 1;

    if (bFirst)
    {
        bFirst = 0;
        mfn_s32AddActorType(SND_fn_s32AddVolumeLineSound(), NULL);
    }
}

/* 0x00463AA0 */
CLinkTypeActor *CLinkTypeActorCont::mfn_poGetActorTypeFromId(int s32_TypeId)
{
    CLinkTypeActor *po_Answer = NULL;
    iterator oIt;

    oIt = find(s32_TypeId);
    if (oIt != end())
        po_Answer = (*oIt).second;
    return po_Answer;
}

/* 0x00463B00 */
int CLinkTypeActorCont::mfn_s32AddActorType(int s32_VolId, const tdstAllRetObjectSound *pst_IActor)
{
    static int s32_TypeId = 0;
    int s32_Answer = -1;
    const tdstAllRetObjectSound *pst_Table = &gst_IGhostActor;
    char ch_Buffer[256];

    if (fn_bUnknownInlinedIsComplete(pst_IActor))
        pst_Table = pst_IActor;

    fn_bGetVolumeLineModifierString(s32_VolId, ch_Buffer, 256);
    TTypedVar<float> *po_Var = (TTypedVar<float> *)CGlobalVarAccess::fs_roGetInst().fv_poGetVar(ch_Buffer);
    if (po_Var)
    {
        CLinkTypeActor *po_Type = new CLinkTypeActor(*po_Var, s32_TypeId, s32_VolId, pst_Table);

        if (po_Type)
        {
            usnd::spair<const int, CLinkTypeActor *> o_Pair(s32_TypeId, po_Type);

            insert(o_Pair);
            s32_Answer = s32_TypeId;
        }
        s32_TypeId++;
    }
    return s32_Answer;
}

/* 0x00463F30 */
unsigned char CLinkTypeActorCont::mfn_bExecuteActorType(int s32_Cmd, int s32_TypeId)
{
    unsigned char b_Answer = 0;

    if (s32_TypeId != -2)
    {
        iterator it = find(s32_TypeId);
        if (it != end())
            b_Answer = (*it).second->mfn_bExecuteActorInTypeActorInstance(s32_Cmd, -2);
    }
    else
    {
        usnd::slist<int> o_Types;
        iterator it;

        for (it = begin(); it != end(); it++)
            o_Types.push_back((*it).first);
        b_Answer = FUN_00464070(s32_Cmd, o_Types);
    }
    return b_Answer;
}

unsigned char CLinkTypeActorCont::FUN_00464070(int s32_Cmd, usnd::slist<int> &ro_Types)
{
    unsigned char b_Answer = 0;
    usnd::slist<int>::iterator it = ro_Types.begin();

    if (it != ro_Types.end())
    {
        b_Answer = 1;
        for (; it != ro_Types.end(); it++)
        {
            b_Answer = mfn_bExecuteActorType(s32_Cmd, *it) && b_Answer;
            if (*it == -2)
                break;
        }
    }
    return b_Answer;
}

unsigned char CLinkTypeActorCont::FUN_004640C0(void)
{
    iterator it;
    unsigned char b_Answer = 1;

    for (it = begin(); it != end(); ++it)
        b_Answer = (*it).second->FUN_004664D0() && b_Answer;
    return b_Answer;
}

/* 0x00464130 */
void CLinkTypeActorCont::mfn_vSetDefaultRolloff(const RollOffParam *pst_RollOff)
{
    float fSaturation = (float)pst_RollOff->rDistSatur / 65536.0f;
    float fStabilisation = (float)pst_RollOff->rDistBackGround / 65536.0f;
    float fVolume;

    moACPRolloff.rDistSatur = pst_RollOff->rDistSatur;
    moACPRolloff.rDistBackGround = pst_RollOff->rDistBackGround;
    if (fSaturation * 8.0f <= fStabilisation)
        fVolume = -100.0f;
    else
        fVolume = int2dB((int)((fStabilisation - fSaturation) / fStabilisation * 127.0f));
    moRolloff.m_fStabilisationVolume = fVolume;
    moRolloff.m_fSaturationDistance = fSaturation;
    moRolloff.m_fStabilisationDistance = fStabilisation;
}

/* 0x004641C0 */
CLinkTypeActorCont &CLinkTypeActorCont::mfn_roGetInstance(void)
{
    static CLinkTypeActorCont o_LinkTypeActorCont;

    return o_LinkTypeActorCont;
}

CLinkTypeActorCont::~CLinkTypeActorCont()
{
}
