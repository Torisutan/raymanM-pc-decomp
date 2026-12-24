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
