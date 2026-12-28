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
extern void FUN_004014A0(void);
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

HBINK DAT_0080EFC0;
BINKREALTIME DAT_0080EFC4;
unsigned long DAT_0080EFFC;
unsigned long DAT_0080F000;
unsigned long DAT_0080F004;
unsigned long DAT_0080F008;
unsigned long DAT_0080F00C;
unsigned long DAT_0080F010;
unsigned long DAT_0080F014;
unsigned long DAT_0080F018;
unsigned long DAT_0080F01C;
unsigned long DAT_0080F020;
IPT_tdxHandleToEntryElement DAT_0080F024;
struct IDirect3DTexture8 *DAT_0080F028;
void *DAT_0080F02C;
long DAT_0080F030;
unsigned long DAT_0080F034;
unsigned long DAT_0080F038;
RECT DAT_0080F03C;
unsigned char DAT_0080F04C;
tdstVideoQuality g_stVideoQuality;
HANDLE DAT_005C0254 = NULL;
unsigned long DAT_005C0258 = 0;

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
    DAT_0080F030 = ulVideoSoundVolume * 206;
}

void FUN_0040BEF0(void)
{
    unsigned long ulTime = GetTickCount();

    GAM_PC_M_ulWaitDrawSemaphore(DAT_005C0254);
    FUN_004245A0(DAT_0080F028, DAT_0080F034, DAT_0080F038, DAT_0080F03C.right, DAT_0080F03C.left, DAT_0080F03C.bottom, DAT_0080F03C.top, 1);
    FUN_0040FAA0();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GAM_PC_M_bReleaseDrawSemaphore(DAT_005C0254);
    DAT_0080F010++;
    DAT_0080F014 = GetTickCount() - ulTime;
    if (DAT_0080F014)
        DAT_0080F018 = ((DAT_0080F010 - 1) * DAT_0080F018 + DAT_0080F014) / DAT_0080F010;
}

void FUN_0040BFA0(void)
{
    if (DAT_0080EFC0 && DAT_0080F028)
    {
        FUN_00424440(&DAT_0080F028);
        DAT_0080F028 = NULL;
    }
}

void FUN_0040BFD0(void)
{
    if (DAT_0080EFC0 && !DAT_0080F028)
    {
        g_stVideoQuality.ucBPP = FUN_004243D0(&DAT_0080F028, DAT_0080EFC0->Width, DAT_0080EFC0->Height, g_stVideoQuality.ucBPP);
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
    while (!DAT_0080F04C)
    {
        while (!DAT_0080F04C && DAT_0080EFC0->FrameNum < DAT_0080EFC0->Frames)
        {
            FUN_004014A0();
            if (!BinkWait(DAT_0080EFC0))
                FUN_0040BC70();
            if (VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt)
            {
                IPT_fn_vReadInput(0);
                if ((DAT_0080F024 && IPT_fn_bIsJustValidated(DAT_0080F024)) || (GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000))
                    DAT_0080F04C = 1;
            }
            if (GetAsyncKeyState('E') && DAT_005C0258 == 0)
                DAT_005C0258 = 1;
            else if (GetAsyncKeyState('S') && DAT_005C0258 == 1)
                DAT_005C0258 = 2;
            else if (GetAsyncKeyState('C') && DAT_005C0258 == 2)
                DAT_005C0258 = 3;
            else if (DAT_005C0258 == 3)
            {
                DAT_005C0258 = 0;
                DAT_0080F04C = 1;
            }
        }
        if (VID_g_stGeneralVideos.stNextVideoToPlay.bLoop && !DAT_0080F04C)
            BinkGoto(DAT_0080EFC0, 0, 1);
        else
            DAT_0080F04C = 1;
    }
}

void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, long lVolume)
{
    char szFileName[MAX_PATH];
    GLD_tdstViewportAttributes stViewAttrib;
    GLD_tdstPixelFormat stPixelFormat;
    unsigned char ucVideoNumber = VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber;

    g_stVideoQuality.ucDisplayBPP = (unsigned char)GLI_fn_lDisplayModeBPP();
    DAT_0080F024 = IPT_fn_hGetEntryActionHandle("StopVideo");
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucRealQuality);
    if (p_szDirectFileName == NULL)
    {
        sprintf(szFileName, "%s\\%s", FUN_0050CB80(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
        DAT_0080EFC0 = BinkOpen(szFileName, BINKFROMMEMORY_CD);
        if (DAT_0080EFC0 == NULL)
        {
            sprintf(szFileName, "%s\\%s\\%s", g_szCdRomExePath, FUN_0050CB80(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
            DAT_0080EFC0 = BinkOpen(szFileName, BINKPRELOAD_CD);
            if (DAT_0080EFC0 == NULL)
                return;
        }
    }
    else
    {
        DAT_0080EFC0 = BinkOpen(p_szDirectFileName, BINKFROMMEMORY_CD);
        if (DAT_0080EFC0 == NULL && g_szCdRomExePath[0])
        {
            sprintf(szFileName, "%s\\%s", g_szCdRomExePath, p_szDirectFileName);
            DAT_0080EFC0 = BinkOpen(szFileName, BINKPRELOAD_CD);
            if (DAT_0080EFC0 == NULL)
                return;
        }
    }
    DAT_0080F04C = 0;
    DAT_0080F01C = 0;
    DAT_0080F020 = 0;
    DAT_0080F008 = 0;
    DAT_0080F00C = 0;
    DAT_0080F010 = 0;
    DAT_0080F018 = 0;
    g_stVideoQuality.ulNbFramesLate = 1;
    if (DAT_0080EFC0)
    {
        float fRatio;
        unsigned long ulWidth, ulHeight;

        DAT_0080F034 = DAT_0080EFC0->Width;
        DAT_0080F038 = DAT_0080EFC0->Height;
        g_stVideoQuality.ucBPP = FUN_004243D0(&DAT_0080F028, DAT_0080EFC0->Width, DAT_0080EFC0->Height, g_stVideoQuality.ucBPP);
        if (DAT_0080F028 == NULL)
            return;
        VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucRealQuality);
        FUN_004244B0(DAT_0080F028, &stPixelFormat);
        FUN_0040B740(&stPixelFormat);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 1);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 1);
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        fRatio = (float)((double)stViewAttrib.dwWidth / (double)(DAT_0080F034 * 2));
        ulWidth = (unsigned long)(DAT_0080F034 * fRatio * 2.0f);
        ulHeight = (unsigned long)(DAT_0080F038 * fRatio);
        DAT_0080F03C.left = (stViewAttrib.dwHeight - ulHeight) / 2;
        DAT_0080F03C.right = (stViewAttrib.dwWidth - ulWidth) / 2;
        DAT_0080F03C.top = DAT_0080F03C.left + ulHeight;
        DAT_0080F03C.bottom = DAT_0080F03C.right + ulWidth;
        BinkSetSoundOnOff(DAT_0080EFC0, 1);
        BinkSetSoundTrack(0);
        if (lVolume == -1)
            BinkSetVolume(DAT_0080EFC0, DAT_0080F030);
        else
            BinkSetVolume(DAT_0080EFC0, lVolume);
        GLI_fn_vInitInstantFadeIn(4);
        FUN_0040BB20();
        FUN_00424440(&DAT_0080F028);
        BinkSetSoundOnOff(DAT_0080EFC0, 0);
        BinkClose(DAT_0080EFC0);
        DAT_0080EFC0 = NULL;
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

    for (i = 0; (i < g_stVideoQuality.ulNbFramesToDo - 1 || i < g_stVideoQuality.ulNbFramesLate - 1) && DAT_0080EFC0->FrameNum < DAT_0080EFC0->Frames - 1; i++)
    {
        BinkDoFrame(DAT_0080EFC0);
        BinkNextFrame(DAT_0080EFC0);
        while (BinkWait(DAT_0080EFC0))
            ;
    }
    while (BinkDoFrame(DAT_0080EFC0))
    {
        BinkNextFrame(DAT_0080EFC0);
        while (BinkWait(DAT_0080EFC0))
            ;
    }
    ulFlags = g_stVideoQuality.lSurfaceType | g_stVideoQuality.ulCopyFlags | (g_stVideoQuality.ulNbFramesLate == 1 ? 0 : BINKCOPYALL);
    DAT_0080F02C = FUN_00424450(DAT_0080F028, &lPitch);
    BinkCopyToBuffer(DAT_0080EFC0, DAT_0080F02C, lPitch, DAT_0080EFC0->Height, 0, 0, ulFlags);
    FUN_00424490(DAT_0080F028, &DAT_0080F02C);
    FUN_0040BEF0();
    g_stVideoQuality.ulNbFramesLate = 1;
    BinkNextFrame(DAT_0080EFC0);
    DAT_0080F004 = GetTickCount();
    if (DAT_0080F004 - DAT_0080F000 > 2000)
    {
        DAT_0080F000 = DAT_0080F004;
        BinkService(DAT_0080EFC0);
    }
    if (DAT_0080F004 - DAT_0080EFFC > 250)
    {
        DAT_0080EFFC = DAT_0080F004;
        BinkGetRealtime(DAT_0080EFC0, &DAT_0080EFC4, 0);
        if (DAT_0080EFC4.FramesTime > 800 && DAT_0080EFC4.FramesTime < 2000)
        {
            DAT_0080F008++;
            DAT_0080F00C = ((DAT_0080F008 - 1) * DAT_0080F00C + DAT_0080EFC4.FramesTime) / DAT_0080F008;
            if (DAT_0080EFC4.FramesTime > 990)
            {
                BinkService(DAT_0080EFC0);
                DAT_0080F020 = 0;
                DAT_0080F01C++;
                g_stVideoQuality.ulNbFramesLate = g_stVideoQuality.ulNbFramesToDo + 1;
                if (DAT_0080F01C >= 3 && g_stVideoQuality.bAutoAdjustQuality)
                {
                    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality + 1));
                    DAT_0080F01C = 0;
                }
            }
            else if (DAT_0080EFC4.FramesTime < 960 && DAT_0080F00C < 975)
            {
                BinkService(DAT_0080EFC0);
                DAT_0080F01C = 0;
                DAT_0080F020++;
                if (DAT_0080F020 >= 10 && g_stVideoQuality.bAutoAdjustQuality)
                {
                    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality - 1));
                    DAT_0080F020 = 0;
                }
            }
            else
            {
                DAT_0080F020 = 0;
                DAT_0080F01C = 0;
            }
        }
    }
}
