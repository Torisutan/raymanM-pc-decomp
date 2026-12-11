#pragma once

#include "MTH/MTH_types.h"

struct GLI_tdstTexture_;
struct GLI_tdstInternalGlobalValuesFor3dEngine_;
struct GLI_tdstAligned2DVector_;
struct GLI_tdstAligned3DVector_;
struct GLI_tdst2DUVValues_;
struct GLD_tdstViewportAttributes_;
struct GEO_tdstColor;
struct POS_tdstCompletePosition_;

extern void *GLI_g_hConcatTexturesFile;

extern void *GLI_gs_p_ConvertBufferMipMapping;

extern unsigned long GLI_g_ulNumberOfLoadedTexture;

extern long GLI_gs_lNumberOfTextureToCreate;

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];

extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];

extern struct POS_tdstCompletePosition_ *GLI_g_p_stCurrentMatrix;

extern struct GLI_tdstInternalGlobalValuesFor3dEngine_ *GLI_BIG_GLOBALS;

extern void (*GLI_DRV_g_vSendSpriteToClipWithUV)(
    struct GLI_tdstAligned2DVector_ *a4_st2DVertex,
    MTH_tdxReal *a8_stUVVertex,
    MTH_tdxReal  xZ,
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
#define GLI_DRV_vSendSpriteToClipWithUV_ (&GLI_DRV_g_vSendSpriteToClipWithUV)

extern void (*GLI_DRV_g_vSendSpriteToClip)(
    struct GLI_tdstAligned2DVector_ *a4_st2DVertex,
    MTH_tdxReal  xZ,
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
#define GLI_DRV_vSendSpriteToClip_ (&GLI_DRV_g_vSendSpriteToClip)

extern void (*GLI_DRV_g_vSendSpriteToClipWithColors)(
    struct GLI_tdstAligned2DVector_ *a4_st2DVertex,
    unsigned long                  *a4_ulColors,
    MTH_tdxReal                     xZ,
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
#define GLI_DRV_vSendSpriteToClipWithColors_ (&GLI_DRV_g_vSendSpriteToClipWithColors)

extern void (*GLI_DRV_g_vFlipDeviceWithSyncro)(void);
#define GLI_DRV_vFlipDeviceWithSyncro_ (&GLI_DRV_g_vFlipDeviceWithSyncro)

extern void (*GLI_DRV_g_vFlipDevice)(void);
#define GLI_DRV_vFlipDevice (&GLI_DRV_g_vFlipDevice)

extern void (*GLI_DRV_g_vSendSingleTrianglesToClip)(
    struct GLI_tdstAligned2DVector_ *a3_st2DVertex,
    struct GLI_tdst2DUVValues_      *a3_stUV,
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT);
#define GLI_DRV_vSendSingleTrianglesToClip_ (&GLI_DRV_g_vSendSingleTrianglesToClip)

extern void (*GLI_DRV_g_vSendSingleLineToClip)(
    struct GLD_tdstViewportAttributes_ *p_stVpt,
    struct GLI_tdstAligned3DVector_    *p_stVertex1,
    struct GLI_tdstAligned2DVector_    *p_st2DVertex1,
    struct GLI_tdstAligned3DVector_    *p_stVertex2,
    struct GLI_tdstAligned2DVector_    *p_st2DVertex2,
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals,
    long                               lDrawModeMask,
    struct GEO_tdstColor              *p_stColor);
#define GLI_DRV_vSendSingleLineToClip_ (&GLI_DRV_g_vSendSingleLineToClip)

extern int (*GLI_DRV_g_bEndScene)(void);
#define GLI_DRV_bEndScene_ (&GLI_DRV_g_bEndScene)

extern void (*GLI_DRV_g_xSendListToViewport)(
    struct GLD_tdstViewportAttributes_ *p_stVpt);
#define GLI_DRV_xSendListToViewport_ (&GLI_DRV_g_xSendListToViewport)

extern void (*GLI_DRV_g_vReadaptDisplay)(void);
#define GLI_DRV_vReadaptDisplay_ (&GLI_DRV_g_vReadaptDisplay)

extern void (*GLI_DRV_g_vWrite16bBitmapToBackBuffer)(void *p_vSourceBuffer, long lWidth, long lHeight,
    long lDestLeft, long lDestTop, long lDestRight, long lDestBottom);
extern void (*GLI_DRV_g_vAddBlackPolygon)(long lLeft, long lTop, long lRight, long lBottom);
extern void (*GLI_DRV_g_vNoBlackPolygon)(void);
extern int  (*GLI_DRV_g_bBeginScene)(void);
extern void (*GLI_DRV_g_vDownLoadTextures)(long bRestore, long lTextureMode, int bReloading);
extern void (*GLI_DRV_g_vUnLoadTextures)(void);
extern long (*GLI_DRV_g_lGetSizeOfTexture)(struct GLI_tdstTexture_ *p_stTexture);
extern void (*GLI_DRV_g_vClearDevice)(int bZBuffer, int bColorBuffer, unsigned long ulColor);
extern void (*GLI_DRV_g_vCloseDriver)(void);
extern void (*GLI_DRV_g_vClearZBufferRegion)(long lXStart, long lXEnd, long lYStart, long lYEnd);
extern long (*GLI_DRV_g_fnl_EnumModes)(char *szDriverName, char *szDeviceName);
extern long (*GLI_DRV_g_hChangeMode)(int bFullscreen, long lWidth, long lHeight, long lBpp);
extern int  (*GLI_DRV_g_bLockDevice)(void **pp_vVirtualScreen, long *p_lPitch);
extern int  (*GLI_DRV_g_bUnlockDevice)(void);
extern int  (*GLI_DRV_g_bPrepareForGliWindowed)(void *hWnd);
extern void (*GLI_DRV_g_vPrepareForGliFullScreen)(void *hWnd);
extern void (*GLI_DRV_g_vActivateGli)(void *hWnd, int bActivate);
extern int  (*GLI_DRV_g_bWindowedModeIsOptimized)(void);
extern void (*GLI_DRV_g_vOptimizedWindowedMode)(void);
extern void (*GLI_DRV_g_vNonOptimizedWindowedMode)(void);
extern void (*GLI_DRV_g_xClearViewingList)(void);
extern void (*GLI_DRV_g_xSendElementTIToClip_TRIANGLES)(void *p_stLocalElementIndexedTriangle,
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT);
extern void *GLI_DRV_g_lRequest;
#define GLI_DRV_vWrite16bBitmapToBackBuffer      (&GLI_DRV_g_vWrite16bBitmapToBackBuffer)
#define GLI_DRV_vAddBlackPolygon                 (&GLI_DRV_g_vAddBlackPolygon)
#define GLI_DRV_vNoBlackPolygon                  (&GLI_DRV_g_vNoBlackPolygon)
#define GLI_DRV_bBeginScene                      (&GLI_DRV_g_bBeginScene)
#define GLI_DRV_vDownLoadTextures                (&GLI_DRV_g_vDownLoadTextures)
#define GLI_DRV_vUnLoadTextures                  (&GLI_DRV_g_vUnLoadTextures)
#define GLI_DRV_lGetSizeOfTexture                (&GLI_DRV_g_lGetSizeOfTexture)
#define GLI_DRV_vClearDevice                     (&GLI_DRV_g_vClearDevice)
#define GLI_DRV_vCloseDriver                     (&GLI_DRV_g_vCloseDriver)
#define GLI_DRV_vClearZBufferRegion              (&GLI_DRV_g_vClearZBufferRegion)
#define GLI_DRV_fnl_EnumModes                    (&GLI_DRV_g_fnl_EnumModes)
#define GLI_DRV_hChangeMode                      (&GLI_DRV_g_hChangeMode)
#define GLI_DRV_bLockDevice                      (&GLI_DRV_g_bLockDevice)
#define GLI_DRV_bUnlockDevice                    (&GLI_DRV_g_bUnlockDevice)
#define GLI_DRV_bPrepareForGliWindowed           (&GLI_DRV_g_bPrepareForGliWindowed)
#define GLI_DRV_vPrepareForGliFullScreen         (&GLI_DRV_g_vPrepareForGliFullScreen)
#define GLI_DRV_vActivateGli                     (&GLI_DRV_g_vActivateGli)
#define GLI_DRV_bWindowedModeIsOptimized         (&GLI_DRV_g_bWindowedModeIsOptimized)
#define GLI_DRV_vOptimizedWindowedMode           (&GLI_DRV_g_vOptimizedWindowedMode)
#define GLI_DRV_vNonOptimizedWindowedMode        (&GLI_DRV_g_vNonOptimizedWindowedMode)
#define GLI_DRV_xClearViewingList                (&GLI_DRV_g_xClearViewingList)
#define GLI_DRV_xSendElementTIToClip_TRIANGLES   (&GLI_DRV_g_xSendElementTIToClip_TRIANGLES)
#define GLI_DRV_lRequest                         (&GLI_DRV_g_lRequest)

extern unsigned long GLI_PC_g_ulCurrentTextureMemoryChannel;

extern unsigned long GLI_PC_g_ulNbDisplayModes;

extern long GLI_PC_g_lTickBudget;

extern char GLI_PC_g_aszConfiguredDllName[0x40];
extern char GLI_PC_g_aszDllInfoScratch[0x100];
extern char GLI_PC_g_aszDllVersion[0x10];
extern char GLI_PC_g_aszDllCode[0x4];
extern char GLI_PC_g_aszDllFileName[0x104];
#define GLI_PC_g_szConfiguredDllName (GLI_PC_g_aszConfiguredDllName)
#define GLI_PC_g_szDllInfoScratch    (GLI_PC_g_aszDllInfoScratch)
#define GLI_PC_g_szDllVersion        (GLI_PC_g_aszDllVersion)
#define GLI_PC_g_szDllCode           (GLI_PC_g_aszDllCode)
#define GLI_PC_g_szDllFileName       (GLI_PC_g_aszDllFileName)

extern char GLI_PC_g_aszEnumModesDriver[0x20];
extern char GLI_PC_g_aszEnumModesDevice[0x20];
#define GLI_PC_g_szEnumModesDriver (GLI_PC_g_aszEnumModesDriver)
#define GLI_PC_g_szEnumModesDevice (GLI_PC_g_aszEnumModesDevice)

extern unsigned char GLI_PC_g_aucErrorChannelId;
extern unsigned char GLI_PC_g_aucRandomPickEnabled;
#define GLI_PC_g_ucErrorChannelId    GLI_PC_g_aucErrorChannelId
#define GLI_PC_g_ucRandomPickEnabled GLI_PC_g_aucRandomPickEnabled

extern char GLI_PC_g_aszTexArchiveFileName[0x100];
#define GLI_PC_g_szTexArchiveFileName (GLI_PC_g_aszTexArchiveFileName)

extern const float GLI_K_xOne;

extern const float GLI_K_xOneOver255;
extern const float GLI_PRJ_K_xHalf;

extern unsigned long GLI_PC_g_ulRequestedWidth;
extern unsigned long GLI_PC_g_ulRequestedHeight;
extern unsigned long GLI_PC_g_ulRequestedBpp;

extern int           GLI_PC_aSpriteRegKey[10];
extern int           GLI_PC_aSpriteRegValue[10];
extern int           GLI_PC_aSpriteRegState[10];
extern unsigned char GLI_PC_aSpriteRegFlag[10];
extern int           GLI_PC_lSpriteRegCount;

extern MTH_tdxReal   GLI_PC_g_a3_xWaterDepthColorCoef[3];
extern unsigned long GLI_PC_g_ulWaterDepthColorFlags;
#define GLI_M_pWaterDepthColorCoef  GLI_PC_g_a3_xWaterDepthColorCoef
#define GLI_M_WaterDepthColorFlags  GLI_PC_g_ulWaterDepthColorFlags

extern MTH3D_tdstVector GLI_PC_stSinEffectAmp;
extern float GLI_PC_a64_x2CosTable[64];
extern long  GLI_PC_a3_lSinEffectFreq[3];
extern long  GLI_PC_a3_lSinEffectBase[3];
#define GLI_M_stSinEffectAmp    GLI_PC_stSinEffectAmp
#define GLI_M_p2CosTable        GLI_PC_a64_x2CosTable
#define GLI_M_a3_lSinEffectFreq GLI_PC_a3_lSinEffectFreq
#define GLI_M_a3_lSinEffectBase GLI_PC_a3_lSinEffectBase

extern MTH_tdxReal a3_lSinRLIAmp[3];
extern MTH_tdxReal a3_lSinRLIBase[3];

extern MTH_tdxReal GLI_fSinEffectBase;

extern unsigned short GLI_PC_g_uwOverlayDevice;
extern unsigned short GLI_PC_g_uwOverlayViewport;
extern void          *GLI_PC_g_hOverlaySemaphore;

#include "GLI/PixFmt.h"
typedef struct GLI_PC_stProgressUi
{
    char                szName[0x208];
    long                lBufferSize;
    void               *p_vBuffer;
    long                lBufferDimC;
    long                lBufferDim8;
    long                lFormatKind;
    GLD_tdstPixelFormat stPixelFormat;

    unsigned char       ucProgressBarEnabled;
    unsigned char       aucPad25D[3];
    unsigned long       ulProgressBarDivisor;
    unsigned long       ulProgressBarAccum;
    unsigned long       ulProgressBarLastPos;
    unsigned long       ulProgressBarCurPos;
    long                lBarXStart;
    long                lBarYStart;
    long                lBarXEnd;
    long                lBarYEnd;
    float               a_xBorderBlend[4];
    float               a_xBackgroundBlend[4];
    float               a_xCornerBlend[4][4];
} GLI_PC_tdstProgressUi;
extern GLI_PC_tdstProgressUi GLI_PC_g_stProgressUi;

extern unsigned char *GLI_PC_g_p_ucLoadingScreenBitmap;
extern void          *GLI_PC_g_hCdFallbackFile;
#define GLI_AA_uwOverlayWidth     OFFSET GLI_PC_g_uwOverlayDevice
#define GLI_AA_uwOverlayHeight    OFFSET GLI_PC_g_uwOverlayViewport
#define GLI_AA_hOverlaySemaphore  OFFSET GLI_PC_g_hOverlaySemaphore

#define GLI_AA_cSinusEffectState  OFFSET g_cSinusEffectState

extern void (*GLI_DRV_g_vDoOpaqueTextureSelection)(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT);
extern void (*GLI_DRV_g_vSetZClip)(MTH_tdxReal xZClip, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT);
extern void (*GLI_DRV_g_vSetClipWindow)(MTH_tdxReal fXMin, MTH_tdxReal fXMax, MTH_tdxReal fYMin, MTH_tdxReal fYMax,
                                        struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT);
extern void (*GLI_DRV_g_vComputeFogEffect)(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stBG);
#define GLI_DRV_vDoOpaqueTextureSelection_PTR (&GLI_DRV_g_vDoOpaqueTextureSelection)
#define GLI_DRV_vSetZClip_PTR                 (&GLI_DRV_g_vSetZClip)
#define GLI_DRV_vSetClipWindow_PTR            (&GLI_DRV_g_vSetClipWindow)
#define GLI_DRV_vComputeFogEffect_PTR         (&GLI_DRV_g_vComputeFogEffect)
#define GLI_AA_DrvDoOpaqueTextureSelection    OFFSET GLI_DRV_g_vDoOpaqueTextureSelection
#define GLI_AA_DrvSetZClip                    OFFSET GLI_DRV_g_vSetZClip
#define GLI_AA_DrvSetClipWindow               OFFSET GLI_DRV_g_vSetClipWindow
#define GLI_AA_DrvComputeFogEffect            OFFSET GLI_DRV_g_vComputeFogEffect

extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

extern unsigned char GLI_PC_g_bProgressBarEnabled;
extern unsigned long GLI_PC_g_lProgressBarDivisor;
extern unsigned long GLI_PC_g_lProgressBarAccum;
extern unsigned long GLI_PC_g_lProgressBarLastPos;
extern unsigned long GLI_PC_g_lProgressBarCurPos;
extern unsigned long GLI_PC_g_lProgressBarStart;
extern unsigned long GLI_PC_g_lProgressBarEnd;
#define GLI_PC_g_bProgressBarEnabled  (GLI_PC_g_stProgressUi.ucProgressBarEnabled)
#define GLI_PC_g_lProgressBarDivisor  (GLI_PC_g_stProgressUi.ulProgressBarDivisor)
#define GLI_PC_g_lProgressBarAccum    (GLI_PC_g_stProgressUi.ulProgressBarAccum)
#define GLI_PC_g_lProgressBarLastPos  (GLI_PC_g_stProgressUi.ulProgressBarLastPos)
#define GLI_PC_g_lProgressBarCurPos   (GLI_PC_g_stProgressUi.ulProgressBarCurPos)
#define GLI_PC_g_lProgressBarStart    (GLI_PC_g_stProgressUi.lBarXStart)
#define GLI_PC_g_lProgressBarEnd      (GLI_PC_g_stProgressUi.lBarXEnd)

#define GLI_AA_ProgressBarEnabled  GLI_PC_g_stProgressUi.ucProgressBarEnabled
#define GLI_AA_ProgressBarDivisor  GLI_PC_g_stProgressUi.ulProgressBarDivisor
#define GLI_AA_ProgressBarAccum    GLI_PC_g_stProgressUi.ulProgressBarAccum
#define GLI_AA_ProgressBarLastPos  GLI_PC_g_stProgressUi.ulProgressBarLastPos
#define GLI_AA_ProgressBarCurPos   GLI_PC_g_stProgressUi.ulProgressBarCurPos
#define GLI_AA_ProgressBarStart    GLI_PC_g_stProgressUi.lBarXStart
#define GLI_AA_ProgressBarEnd      GLI_PC_g_stProgressUi.lBarXEnd
