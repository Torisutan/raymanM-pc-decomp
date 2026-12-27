#undef _DLL
#include "CPA_std.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "ERM/CpaError.h"
#include "GLD/GLD_Pub.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GAM/Specif/PC_DrawLock.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Anal.h"
#include "VID/VID_Pub.h"
#include "VID/Specif/VID_Specif.h"

struct IDirect3DTexture8;

extern VID_tdstGeneral VID_g_stGeneralVideos;
extern unsigned char g_ucVIDModuleId;
extern char g_szCdRomExePath[];
extern char *FUN_0050CB80(void);
extern void __stdcall SND_fn_vKillAllObjectSound(void);
extern void GAM_PC_fn_vPauseHandshake(void);
extern GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
extern unsigned char FUN_004243D0(struct IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP);
extern void FUN_00424440(struct IDirect3DTexture8 **pp_stTexture);
extern void *FUN_00424450(struct IDirect3DTexture8 *p_stTexture, long *p_lPitch);
extern void FUN_00424490(struct IDirect3DTexture8 *p_stTexture, void **pp_vBuffer);
extern void FUN_004244B0(struct IDirect3DTexture8 *p_stTexture, GLD_tdstPixelFormat *p_stPixelFormat);
extern void FUN_004245A0(struct IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulUnknown);
extern void FUN_0040FAA0(void);
extern void GLI_fn_vInitInstantFadeIn(long lNbFrames);
extern void GLI_fn_vDoCompleteFadeOut(long lNbFrames);

void FUN_0040B580(void);
void FUN_0040BB20(void);
void FUN_0040BC70(void);
void FUN_0040BEF0(void);

HBINK gs_hBink;
BINKREALTIME gs_stRealtime;
unsigned long gs_ulLastRealtimeCheck;
unsigned long gs_ulLastService;
unsigned long gs_ulCurrentTime;
unsigned long gs_ulNbRealtimeChecks;
unsigned long gs_ulMeanFramesTime;
unsigned long gs_ulNbFlips;
unsigned long gs_ulFlipTime;
unsigned long gs_ulMeanFlipTime;
unsigned long gs_ulNbSlowChecks;
unsigned long gs_ulNbFastChecks;
IPT_tdxHandleToEntryElement gs_hStopVideo;
struct IDirect3DTexture8 *gs_p_stTexture;
void *gs_p_vBuffer;
long gs_lVideoVolume;
unsigned long gs_ulVideoWidth;
unsigned long gs_ulVideoHeight;
RECT gs_stRect;
unsigned char gs_bStopVideo;
tdstVideoQuality g_stVideoQuality;
HANDLE gs_hDrawSemaphore = NULL;
unsigned long gs_ulKeySequence = 0;

void FUN_0040B490(void)
{
    BinkSetSoundSystem((BINKSNDSYSOPEN)BinkOpenDirectSound, 0);
    BinkSetSoundOnOff(NULL, 0);
    BinkSetIOSize(0x80000000);
}

void FUN_0040B4C0(void)
{
    char szFileName[MAX_PATH];

    GetWindowsDirectoryA(szFileName, MAX_PATH);
    strcat(szFileName, "/UbiSoft/Ubi.ini");
    g_stVideoQuality.ucWantedQuality = GetPrivateProfileIntA("RaymanM", "Video_WantedQuality", 0, szFileName);
    g_stVideoQuality.ucRealQuality = GetPrivateProfileIntA("RaymanM", "Video_RealQuality", 0, szFileName);
    g_stVideoQuality.ucBPP = GetPrivateProfileIntA("RaymanM", "Video_BPP", 32, szFileName);
    g_stVideoQuality.bAutoAdjustQuality = GetPrivateProfileIntA("RaymanM", "Video_AutoAdjustQuality", 1, szFileName);
}

void FUN_0040B6C0(void)
{
    FUN_0040B4C0();
    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucWantedQuality);
}

void FUN_0040B740(GLD_tdstPixelFormat *p_stPixelFormat)
{
    g_stVideoQuality.lSurfaceType = p_stPixelFormat->lPixelNbBits == 16 ? BINKSURFACE565 : BINKSURFACE32;
}

void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume)
{
    gs_lVideoVolume = ulVideoSoundVolume * 206;
}

void FUN_0040BEF0(void)
{
    unsigned long ulTime = GetTickCount();

    GAM_PC_M_ulWaitDrawSemaphore(gs_hDrawSemaphore);
    FUN_004245A0(gs_p_stTexture, gs_ulVideoWidth, gs_ulVideoHeight, gs_stRect.right, gs_stRect.left, gs_stRect.bottom, gs_stRect.top, 1);
    FUN_0040FAA0();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GAM_PC_M_bReleaseDrawSemaphore(gs_hDrawSemaphore);
    gs_ulNbFlips++;
    gs_ulFlipTime = GetTickCount() - ulTime;
    if (gs_ulFlipTime)
        gs_ulMeanFlipTime = ((gs_ulNbFlips - 1) * gs_ulMeanFlipTime + gs_ulFlipTime) / gs_ulNbFlips;
}

void FUN_0040BFA0(void)
{
    if (gs_hBink && gs_p_stTexture)
    {
        FUN_00424440(&gs_p_stTexture);
        gs_p_stTexture = NULL;
    }
}

void FUN_0040BFD0(void)
{
    if (gs_hBink && !gs_p_stTexture)
    {
        g_stVideoQuality.ucBPP = FUN_004243D0(&gs_p_stTexture, gs_hBink->Width, gs_hBink->Height, g_stVideoQuality.ucBPP);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 3);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 3);
    }
}

void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality)
{
    ucVideoQuality = max(g_stVideoQuality.ucWantedQuality, min(4, ucVideoQuality));
    g_stVideoQuality.ucRealQuality = ucVideoQuality;
    g_stVideoQuality.ulNbFramesToDo = ucVideoQuality + 1;
    g_stVideoQuality.ucBPP = ucBPP;
    g_stVideoQuality.ulCopyFlags = (g_stVideoQuality.ulNbFramesToDo - 1) ? BINKCOPYALL : 0;
}

void FUN_0040B580(void)
{
    char szFileName[MAX_PATH];
    char szValue[256];

    GetWindowsDirectoryA(szFileName, MAX_PATH);
    strcat(szFileName, "/UbiSoft/Ubi.ini");
    sprintf(szValue, "%d", g_stVideoQuality.ucWantedQuality);
    WritePrivateProfileStringA("RaymanM", "Video_WantedQuality", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.ucRealQuality);
    WritePrivateProfileStringA("RaymanM", "Video_RealQuality", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.ucBPP);
    WritePrivateProfileStringA("RaymanM", "Video_BPP", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.bAutoAdjustQuality);
    WritePrivateProfileStringA("RaymanM", "Video_AutoAdjustQuality", szValue, szFileName);
}

void FUN_0040BB20(void)
{
    while (!gs_bStopVideo)
    {
        while (!gs_bStopVideo && gs_hBink->FrameNum < gs_hBink->Frames)
        {
            GAM_PC_fn_vPauseHandshake();
            if (!BinkWait(gs_hBink))
                FUN_0040BC70();
            if (VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt)
            {
                IPT_fn_vReadInput(0);
                if ((gs_hStopVideo && IPT_fn_bIsJustValidated(gs_hStopVideo)) || (GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000))
                    gs_bStopVideo = 1;
            }
            if (GetAsyncKeyState('E') && gs_ulKeySequence == 0)
                gs_ulKeySequence = 1;
            else if (GetAsyncKeyState('S') && gs_ulKeySequence == 1)
                gs_ulKeySequence = 2;
            else if (GetAsyncKeyState('C') && gs_ulKeySequence == 2)
                gs_ulKeySequence = 3;
            else if (gs_ulKeySequence == 3)
            {
                gs_ulKeySequence = 0;
                gs_bStopVideo = 1;
            }
        }
        if (VID_g_stGeneralVideos.stNextVideoToPlay.bLoop && !gs_bStopVideo)
            BinkGoto(gs_hBink, 0, 1);
        else
            gs_bStopVideo = 1;
    }
}

void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, long lVolume)
{
    char szFileName[MAX_PATH];
    GLD_tdstViewportAttributes stViewAttrib;
    GLD_tdstPixelFormat stPixelFormat;
    unsigned char ucVideoNumber = VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber;

    g_stVideoQuality.ucDisplayBPP = (unsigned char)GLI_fn_lDisplayModeBPP();
    gs_hStopVideo = IPT_fn_hGetEntryActionHandle("StopVideo");
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucRealQuality);
    if (p_szDirectFileName == NULL)
    {
        sprintf(szFileName, "%s\\%s", FUN_0050CB80(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
        gs_hBink = BinkOpen(szFileName, BINKFROMMEMORY_CD);
        if (gs_hBink == NULL)
        {
            sprintf(szFileName, "%s\\%s\\%s", g_szCdRomExePath, FUN_0050CB80(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
            gs_hBink = BinkOpen(szFileName, BINKPRELOAD_CD);
            if (gs_hBink == NULL)
                return;
        }
    }
    else
    {
        gs_hBink = BinkOpen(p_szDirectFileName, BINKFROMMEMORY_CD);
        if (gs_hBink == NULL && g_szCdRomExePath[0])
        {
            sprintf(szFileName, "%s\\%s", g_szCdRomExePath, p_szDirectFileName);
            gs_hBink = BinkOpen(szFileName, BINKPRELOAD_CD);
            if (gs_hBink == NULL)
                return;
        }
    }
    gs_bStopVideo = 0;
    gs_ulNbSlowChecks = 0;
    gs_ulNbFastChecks = 0;
    gs_ulNbRealtimeChecks = 0;
    gs_ulMeanFramesTime = 0;
    gs_ulNbFlips = 0;
    gs_ulMeanFlipTime = 0;
    g_stVideoQuality.ulNbFramesLate = 1;
    if (gs_hBink)
    {
        float fRatio;
        unsigned long ulWidth, ulHeight;

        gs_ulVideoWidth = gs_hBink->Width;
        gs_ulVideoHeight = gs_hBink->Height;
        g_stVideoQuality.ucBPP = FUN_004243D0(&gs_p_stTexture, gs_hBink->Width, gs_hBink->Height, g_stVideoQuality.ucBPP);
        if (gs_p_stTexture == NULL)
            return;
        VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucRealQuality);
        FUN_004244B0(gs_p_stTexture, &stPixelFormat);
        FUN_0040B740(&stPixelFormat);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 1);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 1);
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        fRatio = (float)((double)stViewAttrib.dwWidth / (double)(gs_ulVideoWidth * 2));
        ulWidth = (unsigned long)(gs_ulVideoWidth * fRatio * 2.0f);
        ulHeight = (unsigned long)(gs_ulVideoHeight * fRatio);
        gs_stRect.left = (stViewAttrib.dwHeight - ulHeight) / 2;
        gs_stRect.right = (stViewAttrib.dwWidth - ulWidth) / 2;
        gs_stRect.top = gs_stRect.left + ulHeight;
        gs_stRect.bottom = gs_stRect.right + ulWidth;
        BinkSetSoundOnOff(gs_hBink, 1);
        BinkSetSoundTrack(0);
        if (lVolume == -1)
            BinkSetVolume(gs_hBink, gs_lVideoVolume);
        else
            BinkSetVolume(gs_hBink, lVolume);
        GLI_fn_vInitInstantFadeIn(4);
        FUN_0040BB20();
        FUN_00424440(&gs_p_stTexture);
        BinkSetSoundOnOff(gs_hBink, 0);
        BinkClose(gs_hBink);
        gs_hBink = NULL;
        FUN_0040B580();
        GLI_fn_vDoCompleteFadeOut(4);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 3);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 3);
    }
    else
        Erm_fn_v_UpdateLastError(6, g_ucVIDModuleId, 0, 7, -1, 0xFF, 0xFF, szFileName);
}

void FUN_0040BC70(void)
{
    unsigned long i;
    long lPitch;
    unsigned long ulFlags;

    for (i = 0; (i < g_stVideoQuality.ulNbFramesToDo - 1 || i < g_stVideoQuality.ulNbFramesLate - 1) && gs_hBink->FrameNum < gs_hBink->Frames - 1; i++)
    {
        BinkDoFrame(gs_hBink);
        BinkNextFrame(gs_hBink);
        while (BinkWait(gs_hBink))
            ;
    }
    while (BinkDoFrame(gs_hBink))
    {
        BinkNextFrame(gs_hBink);
        while (BinkWait(gs_hBink))
            ;
    }
    ulFlags = g_stVideoQuality.lSurfaceType | g_stVideoQuality.ulCopyFlags | (g_stVideoQuality.ulNbFramesLate == 1 ? 0 : BINKCOPYALL);
    gs_p_vBuffer = FUN_00424450(gs_p_stTexture, &lPitch);
    BinkCopyToBuffer(gs_hBink, gs_p_vBuffer, lPitch, gs_hBink->Height, 0, 0, ulFlags);
    FUN_00424490(gs_p_stTexture, &gs_p_vBuffer);
    FUN_0040BEF0();
    g_stVideoQuality.ulNbFramesLate = 1;
    BinkNextFrame(gs_hBink);
    gs_ulCurrentTime = GetTickCount();
    if (gs_ulCurrentTime - gs_ulLastService > 2000)
    {
        gs_ulLastService = gs_ulCurrentTime;
        BinkService(gs_hBink);
    }
    if (gs_ulCurrentTime - gs_ulLastRealtimeCheck > 250)
    {
        gs_ulLastRealtimeCheck = gs_ulCurrentTime;
        BinkGetRealtime(gs_hBink, &gs_stRealtime, 0);
        if (gs_stRealtime.FramesTime > 800 && gs_stRealtime.FramesTime < 2000)
        {
            gs_ulNbRealtimeChecks++;
            gs_ulMeanFramesTime = ((gs_ulNbRealtimeChecks - 1) * gs_ulMeanFramesTime + gs_stRealtime.FramesTime) / gs_ulNbRealtimeChecks;
            if (gs_stRealtime.FramesTime > 990)
            {
                BinkService(gs_hBink);
                gs_ulNbFastChecks = 0;
                gs_ulNbSlowChecks++;
                g_stVideoQuality.ulNbFramesLate = g_stVideoQuality.ulNbFramesToDo + 1;
                if (gs_ulNbSlowChecks >= 3 && g_stVideoQuality.bAutoAdjustQuality)
                {
                    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality + 1));
                    gs_ulNbSlowChecks = 0;
                }
            }
            else if (gs_stRealtime.FramesTime < 960 && gs_ulMeanFramesTime < 975)
            {
                BinkService(gs_hBink);
                gs_ulNbSlowChecks = 0;
                gs_ulNbFastChecks++;
                if (gs_ulNbFastChecks >= 10 && g_stVideoQuality.bAutoAdjustQuality)
                {
                    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality - 1));
                    gs_ulNbFastChecks = 0;
                }
            }
            else
            {
                gs_ulNbFastChecks = 0;
                gs_ulNbSlowChecks = 0;
            }
        }
    }
}
