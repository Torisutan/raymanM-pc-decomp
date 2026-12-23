#include "SND/sndclink.hpp"

long FUN_00461690(long bSet, long lHandle)
{
    static long s32_SoundHandle = -2;

    if (bSet)
        s32_SoundHandle = lHandle;
    return s32_SoundHandle;
}

/* 0x004616B0 */
extern "C" long SND_fn_hGetCurrentSoundHandle(void)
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
