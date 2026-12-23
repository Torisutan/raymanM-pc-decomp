#undef _DLL
#include <string.h>
#include "SND/sndclink.hpp"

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
