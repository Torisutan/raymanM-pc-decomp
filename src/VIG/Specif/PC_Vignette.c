





#include "cpa_std.h"
#include "GAM/Specif/PC_DrawLock.h"
#include "TMP/Tmp_Ext.h"
#include "ERM/CpaError.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLD.h"
#include <string.h>
#include "GLI.h"
#include "GLI/Specif/PC_DllInterface.h"





#include "GEO/color.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Memory.h"
#include "GLI/Specif/PC_Texture.h"
#include "GLI/Gli_Vig.h"
#include "VIG/Specif/PC_Vignette.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "GLI/Specif/PC_Globals.h"
#include "acp_opfi.h"
#include "GLI/Init_Gli.h"
#include "GAM/Specif/PC_GameITF.h"

unsigned char g_ucVIGModuleId = C_ucModuleNotInitialized;


GLI_PC_tdstProgressUi VIG_g_stActualVignette;
unsigned char VIG_g_bExtendedVignettesEnabled;

unsigned short VIG_g_hGLDDevice = 0;
unsigned short VIG_g_hGLDViewport = 0;
void          *GLI_PC_g_hOverlaySemaphore = NULL;
unsigned char *VIG_g_p_ucTmpBuffer = NULL;
struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile = NULL;
char VIG_gs_szVignettesPath[100];


void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame);
void FUN_0044C300(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
void FUN_0044C090(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
void FUN_0044BC10(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
void FUN_0044B880(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
void FUN_0044AD70(FIL_tdstGF *p_stGF);
void FUN_00424AA0(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
void FUN_0049B6A0(void);

#include "cdapfn.h"
CDAPFN_DECLARE_GLOBAL(VIG_fn_vAddBarToVignette);
CDAPFN_DECLARE_GLOBAL(VIG_fn_vLoadBMPVignette);
CDAPFN_DEFINE_RECORDS(VIG_fn_vAddBarToVignette);
CDAPFN_DEFINE_RECORDS(VIG_fn_vLoadBMPVignette);






















struct IDirect3DSurface8;

struct IDirect3DSurface8;

extern char g_szCdRomExePath[];

char DAT_0080F320[256];


void __cdecl VIG_fn_vFirstInit(void)
{
    Erm_M_InitErrMsg(VIG);
}


void __cdecl VIG_fn_vInitVignette(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
}


void __cdecl VIG_fn_vOpenBigFileVignette(char *path)
{
    char szSaved[256];

    VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(path);
    if (VIG_g_hConcatVignetteFile == NULL)
    {
        strcpy(szSaved, path);
        sprintf(path, "%s\\%s", g_szCdRomExePath, szSaved);
        VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(path);
        while (VIG_g_hConcatVignetteFile == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == 2)
                GLI_FatalExitOrSleep();
            VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(path);
        }
        strcpy(path, szSaved);
    }
}




void __cdecl VIG_fn_vCloseBigFileVignette(void)
{
    FIL_fn_vCloseConcatFile(&VIG_g_hConcatVignetteFile);
}

/* 0x0040C170 */
void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle)
{
    VIG_g_hGLDDevice   = p_uArg1;
    VIG_g_hGLDViewport = p_uArg2;
    GLI_PC_g_hOverlaySemaphore = h_pGdiHandle;
}























void __cdecl VIG_fn_vRefreshBarToVignette(unsigned long old_progress, unsigned long new_progress)
{
    unsigned long ulWidth, ulHeight;
    unsigned long ulX, ulY;
    unsigned long ulYUp, ulYDown, ulXLeft, ulXRight;
    float         a_xColor[4];

    if (old_progress < new_progress)
    {
        VIG_g_stActualVignette.p_ucBuffer = FUN_00424080(VIG_g_stActualVignette.p_stSurface);
        ulWidth  = VIG_g_stActualVignette.ulBarXEnd - VIG_g_stActualVignette.ulBarXStart;
        ulHeight = VIG_g_stActualVignette.ulBarYEnd - VIG_g_stActualVignette.ulBarYStart;
        for (ulY = VIG_g_stActualVignette.ulBarYStart + 2; ulY <= VIG_g_stActualVignette.ulBarYEnd - 2U; ulY++)
        {
            ulYUp   = ulY - VIG_g_stActualVignette.ulBarYStart;
            ulYDown = VIG_g_stActualVignette.ulBarYEnd - ulY;
            for (ulX = VIG_g_stActualVignette.ulBarXStart + old_progress + 2; ulX <= VIG_g_stActualVignette.ulBarXStart + new_progress + 1; ulX++)
            {
                ulXLeft  = ulX - VIG_g_stActualVignette.ulBarXStart;
                ulXRight = VIG_g_stActualVignette.ulBarXEnd - ulX;
                a_xColor[0] = (VIG_g_stActualVignette.a_xCornerBlend[0][0] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][0] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][0] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][0] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight));
                a_xColor[1] = (VIG_g_stActualVignette.a_xCornerBlend[0][1] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][1] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][1] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][1] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight));
                a_xColor[2] = VIG_g_stActualVignette.a_xCornerBlend[0][2] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + (VIG_g_stActualVignette.a_xCornerBlend[1][2] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][2] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][2] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight));
                a_xColor[3] = (VIG_g_stActualVignette.a_xCornerBlend[0][3] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][3] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][3] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][3] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight));
                if (ulX <= VIG_g_stActualVignette.ulBarXEnd - 2U)
                    VIG_fn_vSetPointToMemoryBuffer(ulX, ulY, a_xColor);
            }
        }
        FUN_004240B0(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    }
}










void __cdecl VIG_fn_vRefreshActualVignette(void)
{
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        VIG_fn_vDisplayVignette(0);
}


void __cdecl VIG_fn_vDisplayVignette(unsigned char bFade)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GLI_fn_vBlitSurfaceForBlitInBackBuffer(VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, stViewAttrib.dwClipLeftInPix, stViewAttrib.dwClipTopInPix, stViewAttrib.dwClipRightInPix, stViewAttrib.dwClipBottomInPix, 0);
    if (bFade)
        GLI_fn_vDoCompleteFadeIn(4);
    else
        GLD_bFlipDeviceWithSynchro(VIG_g_hGLDDevice, C_NoSynchro);
    GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
}


void __cdecl VIG_fn_vDisplayBarToVignette(void)
{
    if (VIG_g_stActualVignette.ucProgressBarEnabled && VIG_g_stActualVignette.ulProgressBarCurPos > VIG_g_stActualVignette.ulProgressBarLastPos)
        VIG_fn_vDisplayVignette(0);
}


void __cdecl GLI_RefreshUiSurfaceUnsynchronized(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GLI_fn_vBlitSurfaceForBlitInBackBuffer(VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, stViewAttrib.dwClipLeftInPix, stViewAttrib.dwClipTopInPix, stViewAttrib.dwClipRightInPix, stViewAttrib.dwClipBottomInPix, 0);
}


void CDAPFN0506_X_VIG_fn_vAddBarToVignette(void)
{
    CDAPFN_ENDMARK_X(VIG_fn_vAddBarToVignette);
}


void __cdecl VIG_fn_vAddBarToVignette(void)
{
    unsigned long ulX, ulY;

    if (VIG_g_stActualVignette.ulProgressBarDivisor == 0)
        VIG_g_stActualVignette.ulProgressBarDivisor = 100;
    VIG_g_stActualVignette.p_ucBuffer = FUN_00424080(VIG_g_stActualVignette.p_stSurface);
    for (ulY = VIG_g_stActualVignette.ulBarYStart; ulY <= VIG_g_stActualVignette.ulBarYEnd; ulY++)
        for (ulX = VIG_g_stActualVignette.ulBarXStart; ulX <= VIG_g_stActualVignette.ulBarXEnd; ulX++)
            VIG_fn_vSetPointToMemoryBuffer(ulX, ulY, VIG_g_stActualVignette.a_xBackgroundBlend);
    for (ulX = VIG_g_stActualVignette.ulBarXStart + 1; ulX <= VIG_g_stActualVignette.ulBarXEnd - 1; ulX++)
    {
        VIG_fn_vSetPointToMemoryBuffer(ulX, VIG_g_stActualVignette.ulBarYStart, VIG_g_stActualVignette.a_xBorderBlend);
        VIG_fn_vSetPointToMemoryBuffer(ulX, VIG_g_stActualVignette.ulBarYEnd, VIG_g_stActualVignette.a_xBorderBlend);
    }
    for (ulY = VIG_g_stActualVignette.ulBarYStart; ulY <= VIG_g_stActualVignette.ulBarYEnd; ulY++)
    {
        VIG_fn_vSetPointToMemoryBuffer(VIG_g_stActualVignette.ulBarXStart, ulY, VIG_g_stActualVignette.a_xBorderBlend);
        VIG_fn_vSetPointToMemoryBuffer(VIG_g_stActualVignette.ulBarXEnd, ulY, VIG_g_stActualVignette.a_xBorderBlend);
    }
    FUN_004240B0(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    VIG_fn_vRefreshBarToVignette(0, VIG_g_stActualVignette.ulProgressBarCurPos);
    CDAPFN_ENDMARK(VIG_fn_vAddBarToVignette);
}


void __cdecl VIG_fn_vAddToProgressBar(long lIncrement)
{
    unsigned long ulSpan;

    ulSpan = VIG_g_stActualVignette.ulBarXEnd - VIG_g_stActualVignette.ulBarXStart - 3;
    FUN_0049B6A0();
    if (VIG_g_stActualVignette.ucProgressBarEnabled)
    {
        VIG_g_stActualVignette.ulProgressBarAccum += lIncrement;
        VIG_g_stActualVignette.ulProgressBarCurPos = ulSpan * VIG_g_stActualVignette.ulProgressBarAccum / VIG_g_stActualVignette.ulProgressBarDivisor;
        if (VIG_g_stActualVignette.ulProgressBarCurPos > VIG_g_stActualVignette.ulProgressBarLastPos && VIG_g_stActualVignette.ulProgressBarCurPos - VIG_g_stActualVignette.ulProgressBarLastPos > ulSpan / 10 / 5)
        {
            VIG_fn_vRefreshBarToVignette(VIG_g_stActualVignette.ulProgressBarLastPos, VIG_g_stActualVignette.ulProgressBarCurPos);
            VIG_fn_vDisplayBarToVignette();
            VIG_g_stActualVignette.ulProgressBarLastPos = VIG_g_stActualVignette.ulProgressBarCurPos;
        }
    }
}


void CDAPFN0506_X_VIG_fn_vLoadBMPVignette(void)
{
    CDAPFN_ENDMARK_X(VIG_fn_vLoadBMPVignette);
}


void __cdecl VIG_fn_vLoadVignetteInStructure(char *p_szName)
{
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadBMPVignette(p_szName);
}


void __cdecl VIG_fn_vFreeVignette(void)
{
    VIG_g_stActualVignette.ucProgressBarEnabled = 0;
    VIG_g_stActualVignette.szName[0] = 0;
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        GLI_fn_vFreeSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface);
}


void __cdecl VIG_fn_vLoadBMPVignette(char *p_szName)
{
    char                szFile[260];
    GLD_tdstPixelFormat stSrcFormat;
    GLD_tdstPixelFormat stDstFormat;
    FIL_tdstGF          stGF;
    unsigned char       ucBitsPerPixel;

    strcpy(szFile, p_szName);
    strcpy(VIG_gs_szVignettesPath, fn_szGetVignettesDataPath());
    strcpy(strrchr(szFile, '.'), ".gf");
    FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(VIG_g_hConcatVignetteFile, VIG_gs_szVignettesPath, szFile, &stGF);
    if (stGF.p_ucBitMap == NULL)
    {
        strcpy(strrchr(szFile, '.'), ".tga");
        FUN_0044C300(VIG_gs_szVignettesPath, szFile, &stGF);
        if (stGF.p_ucBitMap == NULL)
        {
            strcpy(strrchr(szFile, '.'), ".jpg");
            FUN_0044C090(VIG_gs_szVignettesPath, szFile, &stGF);
            if (stGF.p_ucBitMap == NULL)
            {
                strcpy(strrchr(szFile, '.'), ".png");
                FUN_0044BC10(VIG_gs_szVignettesPath, szFile, &stGF);
                if (stGF.p_ucBitMap == NULL)
                {
                    strcpy(strrchr(szFile, '.'), ".bmp");
                    FUN_0044B880(VIG_gs_szVignettesPath, szFile, &stGF);
                    if (stGF.p_ucBitMap == NULL)
                    {
                        Erm_fn_ClearLastError(0);
                        Erm_fn_v_UpdateLastError(10, g_ucVIGModuleId, 0, 4, -1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
                        return;
                    }
                }
            }
        }
    }
    VIG_g_stActualVignette.lBufferDimC = stGF.lWidth;
    VIG_g_stActualVignette.lBufferDim8 = stGF.lHeight;
    ucBitsPerPixel = (unsigned char)(stGF.ucBytesPerPixel << 3);
    strcpy(VIG_g_stActualVignette.szName, szFile);
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        GLI_fn_vFreeSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface);
    VIG_g_stActualVignette.ucBitsPerPixel = FUN_00423F90(&VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, ucBitsPerPixel);
    VIG_g_stActualVignette.p_ucBuffer = FUN_00424080(VIG_g_stActualVignette.p_stSurface);
    if (VIG_g_stActualVignette.ucBitsPerPixel == ucBitsPerPixel)
        memcpy(VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, (unsigned long)(VIG_g_stActualVignette.ucBitsPerPixel * VIG_g_stActualVignette.lBufferDim8 * VIG_g_stActualVignette.lBufferDimC) >> 3);
    else if (VIG_g_stActualVignette.ucBitsPerPixel == 32 && ucBitsPerPixel == 24)
        FUN_00424AA0(VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8);
    else if (VIG_g_stActualVignette.ucBitsPerPixel == 16 && ucBitsPerPixel == 24)
    {
        GLD_vBitmapConvert24bTo16bPixelFormat((unsigned short *)VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8);
        GLD_vSetDefinedPixelFormat(&stSrcFormat, 12);
        FUN_004240D0(VIG_g_stActualVignette.p_stSurface, &stDstFormat);
        GLD_vBitmapConvert16bPixelFormat(&stDstFormat, &stSrcFormat, (unsigned short *)VIG_g_stActualVignette.p_ucBuffer, VIG_g_stActualVignette.lBufferDimC * VIG_g_stActualVignette.lBufferDim8 * 2);
    }
    else
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(10, g_ucVIGModuleId, 0, 5, -1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }
    FUN_004240B0(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    FUN_0044AD70(&stGF);
    CDAPFN_ENDMARK(VIG_fn_vLoadBMPVignette);
}
