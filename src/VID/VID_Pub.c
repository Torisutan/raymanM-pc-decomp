#include "CPA_std.h"
#include "VID/VID_Pub.h"
#include "ERM/CpaError.h"
#include "VID/Specif/VID_Specif.h"

extern VID_tdstGeneral VID_g_stGeneralVideos;


extern int strcasecmp(const char* s1, const char* s2);

extern void FUN_0040B490(void);
extern void FUN_0040B6C0(void);
extern unsigned char g_ucVIDModuleId;


void FUN_005410D0(void)
{
    Erm_M_InitErrMsg(VID);
    FUN_0040B6C0();
    FUN_0040B490();
}


void VID_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality)
{
    VIDSPE_fn_vSetVideoQuality(ucBPP, ucVideoQuality);
}


void VID_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume)
{
    VIDSPE_fn_vSetVideoSoundVolume(ulVideoSoundVolume);
}

/* 0x00541120 */
void VID_fn_vNextVideoToPlay(char* p_szVideoName, unsigned char bCanBeInterrupt, unsigned char bLoop)
{
    unsigned int i;

    VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt = bCanBeInterrupt;
    VID_g_stGeneralVideos.stNextVideoToPlay.bLoop = bLoop;
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    for (i = 0; i < VID_g_stGeneralVideos.ulTrueNumberOfVideos; i++)
    {
        if (strcasecmp((char*)VID_g_stGeneralVideos.p_stVideos[i].p_szVideoName, p_szVideoName) == 0)
            VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber = (unsigned char)i;
    }
}


void VID_fn_vPlayVideoAfterLevel(void)
{
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 1;
}

/* 0x00541190 */
void VID_fn_vPlayVideoIfAskedAfterLevel(void)
{
    if (VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel != 0)
    {
        VIDSPE_fn_vPlayVideoNow(0, 1, -1);
        VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    }
}

/* 0x005411B0 */
void VID_fn_vPlayVideoNow(void)
{
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    VIDSPE_fn_vPlayVideoNow(0, 1, -1);
}


void FUN_005411D0(char *p_szFileName, unsigned char bCanBeInterrupt, unsigned char bLoop, unsigned char bStopSound, long lVolume)
{
    VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt = bCanBeInterrupt;
    VID_g_stGeneralVideos.stNextVideoToPlay.bLoop = bLoop;
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    VIDSPE_fn_vPlayVideoNow(p_szFileName, bStopSound, lVolume);
}
