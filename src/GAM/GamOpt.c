#include "CPA_std.h"
#include "GAM/GamOpt.h"

extern long g_lSoundVolumeLineMusic;
extern long g_lSoundVolumeLineSound;
extern long g_lSoundVolumeLineVoices;
extern long g_lSoundVolumeLineAmbiance;
extern long g_lSoundVolumeLineMenu;
extern void SND_fn_vSetVolumeLineSound(long s32_LineId, long s32_VolValue);
extern void FUN_00541110(long s32_Value);
void fn_vChangeDetailsValue(unsigned long _ulValue);
void GAM_fn_vSetVolumeMusic(long s32_Value);
void GAM_fn_vSetVolumeSound(long s32_Value);
void GAM_fn_vSetVolumeVoice(long s32_Value);
void GAM_fn_vSetVolumeAmbiance(long s32_Value);
void GAM_fn_vSetVolumeMenu(long s32_Value);

tdstGameOptions g_stGameOptions;

void fn_vValidateAllOption(void)
{
    fn_vChangeDetailsValue(g_stGameOptions.ulDetails);
    GAM_fn_vSetVolumeSound(g_stGameOptions.s32VolumeSound);
    GAM_fn_vSetVolumeVoice(g_stGameOptions.s32VolumeVoice);
    GAM_fn_vSetVolumeMusic(g_stGameOptions.s32VolumeMusic);
    GAM_fn_vSetVolumeAmbiance(g_stGameOptions.s32VolumeAmbiance);
    GAM_fn_vSetVolumeMenu(g_stGameOptions.s32VolumeMenu);
}

void fn_vChangeDetailsValue(unsigned long _ulValue)
{
    g_stGameOptions.ulDetails = _ulValue;
}

void fn_vInitDefaultValuesForSoundVolumes(void)
{
    GAM_fn_vSetVolumeMusic(127);
    GAM_fn_vSetVolumeSound(127);
    GAM_fn_vSetVolumeVoice(127);
    GAM_fn_vSetVolumeAmbiance(127);
    GAM_fn_vSetVolumeMenu(127);
}

extern long g_lSoundVolumeLineMusic;
extern long g_lSoundVolumeLineSound;
extern long g_lSoundVolumeLineVoices;
extern long g_lSoundVolumeLineAmbiance;
extern long g_lSoundVolumeLineMenu;
extern void SND_fn_vSetVolumeLineSound(long s32_LineId, long s32_VolValue);
extern void FUN_00541110(long s32_Value);
#define M_ClampVolume(s32_Value) ((0 > (127 < (s32_Value) ? 127 : (s32_Value))) ? 0 : (127 < (s32_Value) ? 127 : (s32_Value)))
void fn_vChangeDetailsValue(unsigned long _ulValue);
void GAM_fn_vSetVolumeMusic(long s32_Value);
void GAM_fn_vSetVolumeSound(long s32_Value);
void GAM_fn_vSetVolumeVoice(long s32_Value);
void GAM_fn_vSetVolumeAmbiance(long s32_Value);
void GAM_fn_vSetVolumeMenu(long s32_Value);

void GAM_fn_vSetVolumeMusic(long s32_Value)
{
    g_stGameOptions.s32VolumeMusic = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMusic, g_stGameOptions.s32VolumeMusic);
    FUN_00541110(g_stGameOptions.s32VolumeMusic);
}

void GAM_fn_vSetVolumeSound(long s32_Value)
{
    g_stGameOptions.s32VolumeSound = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineSound, g_stGameOptions.s32VolumeSound);
}

void GAM_fn_vSetVolumeVoice(long s32_Value)
{
    g_stGameOptions.s32VolumeVoice = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineVoices, g_stGameOptions.s32VolumeVoice);
}

void GAM_fn_vSetVolumeAmbiance(long s32_Value)
{
    g_stGameOptions.s32VolumeAmbiance = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineAmbiance, g_stGameOptions.s32VolumeAmbiance);
}

void GAM_fn_vSetVolumeMenu(long s32_Value)
{
    g_stGameOptions.s32VolumeMenu = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMenu, g_stGameOptions.s32VolumeMenu);
}

short FUN_00440600(void)
{
    return -1;
}
