#include "SND/sndclink.hpp"

/* 0x004636B0 */
extern "C" long __stdcall SND_fn_s32AddVolumeLineSound(void)
{
    static int s32_LineId = 0;
    int s32_Answer = -1;
    char ch_Buffer[256];

    if (fn_bGetVolumeLineModifierString(s32_LineId, ch_Buffer, 256))
    {
        if (fn_bCreateVolumeModifier(ch_Buffer, 0.0f))
            s32_Answer = s32_LineId++;
    }
    return s32_Answer;
}

extern "C" long __stdcall SND_fn_bRemoveVolumeLineSound(long s32_LineId)
{
    int b_Answer = 0;
    char ch_Buffer[256];

    if (fn_bGetVolumeLineModifierString(s32_LineId, ch_Buffer, 256))
    {
        if (FUN_0046CF80(ch_Buffer))
            b_Answer = 1;
    }
    return b_Answer;
}

/* 0x00463760 */
extern "C" void SND_fn_vSetVolumeLineSound(long s32_LineId, long s32_VolValue)
{
    char ch_Buffer[256];

    if (fn_bGetVolumeLineModifierString(s32_LineId, ch_Buffer, 256))
        fn_bSetVolumeModifier(ch_Buffer, s32_VolValue);
}

/* 0x004637A0 */
extern "C" long SND_fn_s32GetVolumeLineSound(long s32_LineId)
{
    int s32_Answer = -1;
    char ch_Buffer[256];

    if (fn_bGetVolumeLineModifierString(s32_LineId, ch_Buffer, 256))
        s32_Answer = fn_s32GetVolumeModifier(ch_Buffer);
    return s32_Answer;
}

/* 0x004637F0 */
extern "C" long SND_fn_lCreateMicroSound(void)
{
    return CLinkMicroCont::mfn_roGetInstance().mfn_s32AddMicroInstance();
}
