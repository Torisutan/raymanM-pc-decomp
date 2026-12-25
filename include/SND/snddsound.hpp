#ifndef SND_SNDDSOUND_HPP
#define SND_SNDDSOUND_HPP

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

struct tdstBufferDesc
{
    DWORD          dwSize;
    DWORD          dwFlags;
    DWORD          dwBufferBytes;
    DWORD          dwReserved;
    LPWAVEFORMATEX lpwfxFormat;
    GUID           guid3DAlgorithm;
};

DECLARE_INTERFACE_(IDirectSound8, IDirectSound)
{
    STDMETHOD(VerifyCertification)(THIS_ LPDWORD pdwCertified) PURE;
};
extern "C" const GUID IID_IDirectSoundBuffer8;
extern "C" const GUID DS3DALG_NO_VIRTUALIZATION;
extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *p_stGuidDevice, IDirectSound8 **ppDS8, LPUNKNOWN pUnkOuter);

namespace usnd
{

long FUN_0046E4A0(float f_Volume);
long FUN_0046E4C0(float f_Pan);
IDirectSoundBuffer *FUN_0046E630(WAVEFORMATEX *p_stFormat, unsigned int uiFlags, unsigned int uiSize);
bool FUN_0046E720(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos, void *pv_Data, unsigned int uiSize);

inline bool fn_bIsPlaying(IDirectSoundBuffer *p_stBuffer)
{
    DWORD ulStatus;

    p_stBuffer->GetStatus(&ulStatus);
    return (ulStatus & DSBSTATUS_PLAYING) != 0;
}
inline bool fn_bSetVolume(IDirectSoundBuffer *p_stBuffer, float f_Volume)
{
    long lVolume = FUN_0046E4A0(f_Volume);

    return p_stBuffer->SetVolume(lVolume) >= 0;
}
inline bool fn_bSetPan(IDirectSoundBuffer *p_stBuffer, float f_Pan)
{
    return p_stBuffer->SetPan(FUN_0046E4C0(f_Pan)) >= 0;
}
inline bool fn_bSetFrequency(IDirectSoundBuffer *p_stBuffer, float f_Frequency)
{
    unsigned int uiFrequency = (unsigned int)f_Frequency;

    if (uiFrequency < DSBFREQUENCY_MIN)
        uiFrequency = DSBFREQUENCY_MIN;
    else if (uiFrequency > DSBFREQUENCY_MAX)
        uiFrequency = DSBFREQUENCY_MAX;
    return p_stBuffer->SetFrequency(uiFrequency) >= 0;
}
inline bool fn_bSetPos(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos)
{
    return p_stBuffer->SetCurrentPosition(uiPos) >= 0;
}
inline unsigned int fn_uiGetPos(IDirectSoundBuffer *p_stBuffer)
{
    DWORD ulWrite = 0;
    DWORD ulPlay = 0;

    if (p_stBuffer->GetCurrentPosition(&ulPlay, &ulWrite) < 0)
        return 0;
    return ulPlay;
}
inline bool fn_bPlay(IDirectSoundBuffer *p_stBuffer, bool bLoop)
{
    return p_stBuffer->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0) >= 0;
}
bool FUN_0046E4E0(HWND hWnd, WAVEFORMATEX *p_stFormat);
void FUN_0046E590(void);
IDirectSoundBuffer *FUN_0046E5B0(WAVEFORMATEX *p_stFormat, unsigned int uiFlags);
void FUN_0046E8D0(int iPeriod);
void FUN_0046E920(void);
}

#endif
