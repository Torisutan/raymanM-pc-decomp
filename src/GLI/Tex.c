#undef _DLL
#include "GLI/Material.h"
#include "GLI/Cache.h"
#include "MTH/MTH3D.h"
#include "GLI/Texture.h"
#include "GLI/Specif/PC_Texture.h"
#include "FIL/FIL_Pub.h"
#include "GLI/Specif/PC_Globals.h"
#include "acp_opfi.h"
#include <string.h>
#include <stdio.h>

#include "ERM/CpaError.h"
#include "GLI/Init_Gli.h"
#include "GLI/Specif/PC_InitGli.h"
#include "GAM/Specif/PC_GameITF.h"
#include "GLI.h"
#include "FIL/Specif/PC_Picture.h"

void *HMU_fn_p_vMalloc(unsigned long ulSize, long lHeap);
void HMU_fn_vFree(void **p_vPointer, long lHeap);
extern char g_szCdRomExePath[];
void __cdecl FUN_00424CC0(GLI_tdstTexture *p_stTexture, unsigned char ucValue);
#include "GAM/Specif/PC_GameITF.h"

long g_lTextureMode = 6;

#include "GLI/Texture.h"
#include "GLI/Memory.h"
#include "GLI/load.h"
#include "GLI/GLD.h"
#include "GEO/MMGGEO.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"

extern int _stricmp(const char *szString1, const char *szString2);

#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"

#define GLI_HALF_SUM_MASK_32 0x7f7f7f7fu

void                 *GLI_gs_p_ConvertBufferMipMapping;
unsigned long         GLI_g_ulNumberOfLoadedTexture;
long                  GLI_gs_lNumberOfTextureToCreate;
struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
unsigned long         GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
unsigned long         GLI_gsCurrentMemoryChannel;

struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile = NULL;

/* 0x0040E910 */
void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!_stricmp(szValue, "Vram"))
        g_lTextureMode = 0;
    else if (!_stricmp(szValue, "Vram+"))
        g_lTextureMode = 1;
    else if (!_stricmp(szValue, "Vram4"))
        g_lTextureMode = 2;
    else if (!_stricmp(szValue, "Vram8"))
        g_lTextureMode = 3;
    else if (!_stricmp(szValue, "Agp"))
        g_lTextureMode = 6;
    else if (!_stricmp(szValue, "Agp4"))
        g_lTextureMode = 4;
    else if (!_stricmp(szValue, "Agp8"))
        g_lTextureMode = 5;
    else
        g_lTextureMode = 6;
}

long __cdecl GLI_lGetTextureMode(void)
{
    return g_lTextureMode;
}

void __cdecl GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucChannel)
{
    GLI_gsCurrentMemoryChannel = ucChannel;
}

void __cdecl GLI_TEX_vKillMemoryChannel(unsigned char ucChannel)
{
    GLI_vUnloadTexture();
    GLI_fn_vUnallocTextureInChannel(ucChannel);
}

/* 0x0040EA30 */
long __cdecl GLI_lGetLog2n(long lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}

#define GLI_M_vAveragePair32Chroma(Dst, ulA, ulB, ulChroma)                 \
    if ((((ulA) ^ (ulChroma)) & 0x00ffffffu) != 0) {   \
        if ((((ulB) ^ (ulChroma)) & 0x00ffffffu) != 0) {   \
            (Dst) = GLI_AveragePair32((ulA), (ulB));                        \
            if ((((ulChroma) ^ (Dst)) & 0x00ffffffu) == 0) (Dst) ^= 0x100u;   \
        }                                                                   \
        else (Dst) = (ulA);                                                 \
    }                                                                       \
    else (Dst) = (ulB);

#define GLI_PC_C_ulColorMask  0x00ffffffUL
#define GLI_PC_C_ulAlphaMask  0xff000000UL
#define GLI_PC_C_ulRedMask    0x00ff0000UL
#define GLI_PC_C_ulGreenMask  0x0000ff00UL
#define GLI_PC_C_ulBlueMask   0x000000ffUL

#define GLI_PC_M_AddNeighbourColor(_ulPixel)                                    \
    if ((_ulPixel) & GLI_PC_C_ulAlphaMask)                                      \
    {                                                                           \
        xR += (float)(((_ulPixel) & GLI_PC_C_ulRedMask) >> 16) / 9.0f;          \
        xG += (float)(((_ulPixel) & GLI_PC_C_ulGreenMask) >> 8) / 9.0f;         \
        xB += (float)((_ulPixel) & GLI_PC_C_ulBlueMask) / 9.0f;                 \
    }

#include "GLI.h"
#include "GLI/Specif/PC_DevInfo.h"

#define GLI_PC_C_ulEvenChannelMask  0xfefefefeUL

#define GLI_PC_M_MixNeighbourColor(_ulPixel)                                    \
    if ((_ulPixel) & GLI_PC_C_ulAlphaMask)                                      \
        ulColor = (((_ulPixel) & GLI_PC_C_ulEvenChannelMask) >> 1) + ((ulColor & GLI_PC_C_ulEvenChannelMask) >> 1);

#include "GLI/Cache.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "TEX.H"
#include "GLI/Specif/PC_TextureCompression.h"
#include "GLI/Init_Gli.h"

long GLI_gs_lConvertBufferMipMappingSizeInBytes;

#include "GLI/mater_st.h"

void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath)
{
    char szOriginalPath[256];

    GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
    if (GLI_g_hConcatTexturesFile == NULL)
    {
        strcpy(szOriginalPath, p_szArchivePath);
        sprintf(p_szArchivePath, "%s\\%s", g_szCdRomExePath, szOriginalPath);
        GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        while (GLI_g_hConcatTexturesFile == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                GLI_FatalExitOrSleep();
            GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        }
        strcpy(p_szArchivePath, szOriginalPath);
    }
}

void __cdecl GLI_fn_vCloseBigFileTextures(void)
{
    FIL_fn_vCloseConcatFile(&GLI_g_hConcatTexturesFile);
}

void GLI_xCreateTexture(GLI_tdstTexture **h_stTexture)
{
    *h_stTexture = (GLI_tdstTexture *)HMU_fn_p_vMalloc(sizeof(GLI_tdstTexture), 0);
    memset(*h_stTexture, 0, sizeof(GLI_tdstTexture));
    FUN_00424CC0(*h_stTexture, 20);
}

GLI_tdstTexture *__cdecl FUN_0040EBE0(unsigned short uwHeight, unsigned short uwWidth)
{
    GLI_tdstTexture *p_stTexture;

    p_stTexture = (GLI_tdstTexture *)HMU_fn_p_vMalloc(sizeof(GLI_tdstTexture), 1);
    memset(p_stTexture, 0, sizeof(GLI_tdstTexture));
    p_stTexture->uwHeight = p_stTexture->uwRealHeight = uwHeight;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth = uwWidth;
    FUN_00424CC0(p_stTexture, 20);
    return p_stTexture;
}

void __cdecl FUN_0040EC30(GLI_tdstTexture *p_stTexture)
{
    HMU_fn_vFree((void **)&p_stTexture, 1);
}

extern void FUN_0044CFD0(FIL_tdxHandleToConcatFile, char *, char *, FIL_tdstGF *);
extern void FUN_0044B720(FIL_tdstGF *, FIL_tdstGF *, long);
extern char *FUN_00424CE0(void);

long FUN_0040EC40(GLI_tdstTexture *p_stTexture, char *szFileName, void *pBuffer)
{
    FIL_tdstGF stGF, stSmall;
    char szPath[260];
    unsigned char *p_ucBuffer = (unsigned char *)pBuffer;
    unsigned long ulSize;
    long lLod, lFormat;
    unsigned long lWidth, lHeight;

    if (p_stTexture->ulTextureCaps & 0x20000)
    {
        p_stTexture->uwHeight = 1;
        p_stTexture->uwRealHeight = 1;
    }
    strcpy(szPath, szFileName);
    strcpy(strrchr(szPath, '.'), ".gf");
    FUN_0044CFD0(GLI_g_hConcatTexturesFile, FUN_00424CE0(), szPath, &stGF);
    if (stGF.ucBytesPerPixel == 0)
        return 0;
    p_stTexture->uwRealWidth = p_stTexture->uwWidth = (unsigned short)stGF.lWidth;
    p_stTexture->uwRealHeight = p_stTexture->uwHeight = (unsigned short)stGF.lHeight;
    ulSize = FUN_0044AD20(&stGF);
    memcpy(p_ucBuffer, stGF.p_ucBitMap, stGF.ucBytesPerPixel * ulSize);
    if (!(p_stTexture->ulTextureCaps & 0x20000) && p_stTexture->lNumberOfLod)
    {
        if (stGF.ucUnknown4 == 0)
        {
            lWidth = stGF.lWidth;
            lHeight = stGF.lHeight;
            p_ucBuffer += stGF.ucBytesPerPixel * lHeight * lWidth;
            for (lLod = 1; lLod < p_stTexture->lNumberOfLod; lLod++)
            {
                if (lWidth != 1)
                    lWidth = (unsigned long)lWidth >> 1;
                if (lHeight != 1)
                    lHeight = (unsigned long)lHeight >> 1;
                if (p_stTexture->ulTextureCaps & 0x100)
                    FUN_0044B720(&stSmall, &stGF, 0x613);
                else
                    FUN_0044B720(&stSmall, &stGF, 0);
                memcpy(p_ucBuffer, stSmall.p_ucBitMap, stSmall.ucBytesPerPixel * stSmall.lHeight * stSmall.lWidth);
                p_ucBuffer += stSmall.ucBytesPerPixel * lHeight * lWidth;
                FUN_0044AD70(&stGF);
                stGF = stSmall;
            }
        }
        else
            p_stTexture->lNumberOfLod = stGF.ucUnknown4;
    }
    if (p_stTexture->ulTextureCaps & 0x20000)
    {
        p_stTexture->uwRealHeight = p_stTexture->uwRealWidth;
        p_stTexture->uwHeight = p_stTexture->uwWidth;
        if (stGF.lUnknown10 == 0x378 || stGF.lUnknown10 == 0x22B8)
        {
            unsigned long *p_ulFirst = (unsigned long *)pBuffer;
            unsigned long *p_ulDst = p_ulFirst + p_stTexture->uwRealWidth;
            unsigned long x, y, ulValue, ulWidth = p_stTexture->uwRealWidth;

            for (y = 1; y < ulWidth; y++)
            {
                for (x = 0; x < ulWidth; x++)
                {
                    ulValue = (p_ulFirst[x] & 0xFF) - (p_ulFirst[0] & 0xFF) + (p_ulFirst[y] & 0xFF);
                    if (ulValue > 0xFF)
                        ulValue = 0xFF;
                    *p_ulDst++ = ((((0xFFFFFF00 | ulValue) << 8) | ulValue) << 8) | ulValue;
                }
            }
        }
    }
    switch (stGF.lUnknown10)
    {
    case 0x22B8:
    case 0x115C:
        if (!(p_stTexture->ulTextureCaps & 0x100))
            p_stTexture->ulTextureCaps |= 8;
        break;
    case 0x613:
        p_stTexture->ulTextureCaps |= 0x100;
        break;
    }
    lFormat = stGF.lUnknown10;
    FUN_0044AD70(&stGF);
    return lFormat;
}

long FUN_0040EF40(GLI_tdstTexture *p_stTexture, void *pBuffer, unsigned long ulUnused)
{
    long lSize;

    if (p_stTexture)
    {
        GLI_g_ulNumberOfLoadedTexture++;
        if (p_stTexture->ulTextureCaps & 0x8000)
        {
            lSize = FUN_0040EC40(p_stTexture, p_stTexture->szFileName, pBuffer);
            p_stTexture->p_vBitMap = pBuffer;
            return lSize;
        }
    }
    return 0;
}

void __cdecl GLI_vRealyComputeLod(GLI_tdstTexture *p_stTexture)
{
    if ((p_stTexture->uwHeight > 1) && (p_stTexture->uwWidth > 1))
    {
        long lLodH = GLI_lGetLog2n(p_stTexture->uwHeight);
        long lLodW = GLI_lGetLog2n(p_stTexture->uwWidth);

        if (lLodH > lLodW)
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwHeight) + 1;
        else
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwWidth) + 1;
    }
}

void __cdecl TEX_fn_vComputeLODForAllTextures(void)
{
    long lIdx;

    lIdx = 0;
    do {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated &&
            GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->lNumberOfLod != 0) {
            GLI_vRealyComputeLod(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
        }
        lIdx++;
    } while (lIdx < 1024);
}

extern void FUN_0040F250(long lNumber, long lTextureMode, int bReload);

void *HMU_fn_p_vMalloc(unsigned long ulSize, long lHeap);
void HMU_fn_vFree(void **p_vPointer, long lHeap);
void FUN_0040F560(void);
void GLI_vUnloadTexture(void);

void __cdecl GLI_vComputeTextures(void)
{
    GLI_vUnloadTexture();
    TEX_fn_vComputeLODForAllTextures();
    GLI_vDownLoadTexture(0);
}

void GLI_vUnloadTexture(void)
{
    FUN_0040F560();
}

void __cdecl GLI_vAllocLoadingBloc(void)
{
    GLI_gs_lConvertBufferMipMappingSizeInBytes = GLI_lGetBigestSizeOfTexture();
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        GLI_gs_p_ConvertBufferMipMapping = HMU_fn_p_vMalloc(GLI_gs_lConvertBufferMipMappingSizeInBytes, 1);
}

void __cdecl GLI_vUnAllocLoadingBloc(void)
{
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        HMU_fn_vFree(&GLI_gs_p_ConvertBufferMipMapping, 1);
}

void __cdecl GLI_vDownLoadTexture(int bReload)
{
    GLI_vAllocLoadingBloc();
    GLI_g_ulNumberOfLoadedTexture = 0;
    FUN_0040F250(0, GLI_lGetTextureMode(), bReload);
    GLI_vUnAllocLoadingBloc();
}

void __cdecl GLI_vReloadTextures(void)
{
    GLI_vDownLoadTexture(1);
}

extern IDirect3DDevice8  *GLI_g_p_stD3DDevice;
extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;
extern void FUN_00402EA0();

long FUN_0040F0C0(void *p_vBitMap, IDirect3DTexture8 *p_stTexture, long lFormat, long lLevel)
{
    D3DSURFACE_DESC stDesc;
    D3DSURFACE_DESC *p_stDesc = &stDesc;
    IDirect3DSurface8 *p_stSurface;
    RECT stRect;
    char szError[1024];
    D3DFORMAT eFormat;
    long lNbBytes;
    HRESULT hr;

    if (!p_vBitMap)
        return 0;
    p_stTexture->lpVtbl->GetLevelDesc(p_stTexture, lLevel, p_stDesc);
    stRect.left = 0;
    stRect.top = 0;
    stRect.right = p_stDesc->Width;
    stRect.bottom = p_stDesc->Height;
    if (lFormat == 0x378)
    {
        eFormat = D3DFMT_R8G8B8;
        lNbBytes = 3;
    }
    else if (lFormat == 0x22B8)
    {
        eFormat = D3DFMT_A8R8G8B8;
        lNbBytes = 4;
    }
    else if (lFormat == 0x235)
    {
        eFormat = D3DFMT_R5G6B5;
        lNbBytes = 2;
    }
    else if (lFormat == 0x613)
    {
        eFormat = D3DFMT_A1R5G5B5;
        lNbBytes = 2;
    }
    else if (lFormat == 0x115C)
    {
        eFormat = D3DFMT_A4R4G4B4;
        lNbBytes = 2;
    }
    else
        return 0;
    p_stTexture->lpVtbl->GetSurfaceLevel(p_stTexture, lLevel, &p_stSurface);
    GLI_g_stObjectCounters.lNbSurfacesCreated++;
    D3DXLoadSurfaceFromMemory(p_stSurface, NULL, NULL, p_vBitMap, eFormat, p_stDesc->Width * lNbBytes, NULL, &stRect, D3DX_FILTER_POINT, 0);
    GLI_g_stObjectCounters.lNbSurfacesReleased++;
    hr = p_stSurface->lpVtbl->Release(p_stSurface);
    D3DXGetErrorStringA(hr, szError, 1024);
    return 1;
}

void FUN_0040F1F0(GLI_tdstTexture *p_stTexture, long lError, char *szText)
{
    char szMessage[128];

    sprintf(szMessage, "texture.c :%s : %X -> ", szText, lError);
    if (p_stTexture)
        FUN_00402EA0(szMessage, p_stTexture->szFileName);
    else
        FUN_00402EA0(szMessage, "Unknown texture name");
}

long gs_lNumberOfTextureToCreate;
extern unsigned char GLI_g_ucUnknown84B6A5;
extern unsigned char FUN_00424BD0(D3DFORMAT eFormat);
extern void FUN_0040E8E0(HRESULT hr);

void FUN_0040F250(long lNumber, long lTextureMode, int bReload)
{
    IDirect3DTexture8 *p_stD3DTexture;
    GLI_tdstTexture *p_stTexture;
    D3DFORMAT eFormat;
    unsigned char *p_ucBitMap;
    unsigned long ulWidth, ulHeight;
    long i, lLod, lFormat, lNext;
    BOOL bLod;
    HRESULT hr;

    lNext = gs_lNumberOfTextureToCreate / 10;
    eFormat = D3DFMT_UNKNOWN;
    bLod = GLI_g_stCaps.ulTextureCaps & 4;
    for (i = 0; i < 1024; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_TEXIsUnallocated && GLI_gs_aDEFTableOfTextureAlreadyRead[i])
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (!bLod || !p_stTexture->lNumberOfLod)
                p_stTexture->lNumberOfLod = 1;
            p_stTexture->uwWidth = p_stTexture->uwRealWidth;
            p_stTexture->uwHeight = p_stTexture->uwRealHeight;
            lFormat = FUN_0040EF40(p_stTexture, GLI_gs_p_ConvertBufferMipMapping, bReload);
            GLI_gs_aDEFTableOfTextureAlreadyRead[i]->bIsAvailable = lFormat;
            if (GLI_g_ucUnknown84B6A5 && FUN_00424BD0(D3DFMT_DXT3) && FUN_00424BD0(D3DFMT_DXT1))
            {
                if (lFormat == 0x22B8 || lFormat == 0x115C || lFormat == 0x613)
                    eFormat = D3DFMT_DXT3;
                else if (lFormat == 0x378 || lFormat == 0x235)
                    eFormat = D3DFMT_DXT1;
                else
                    FUN_0040F1F0(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
            }
            else if (lFormat == 0x22B8)
                eFormat = FUN_00424BD0(D3DFMT_A8R8G8B8) ? D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4;
            else if (lFormat == 0x115C)
                eFormat = D3DFMT_A4R4G4B4;
            else if (lFormat == 0x613)
                eFormat = D3DFMT_A1R5G5B5;
            else if (lFormat == 0x378)
            {
                if (FUN_00424BD0(D3DFMT_R8G8B8))
                    eFormat = D3DFMT_R8G8B8;
                else
                    eFormat = FUN_00424BD0(D3DFMT_A8R8G8B8) ? D3DFMT_A8R8G8B8 : D3DFMT_R5G6B5;
            }
            else if (lFormat == 0x235)
                eFormat = D3DFMT_R5G6B5;
            else
                FUN_0040F1F0(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
            GLI_g_stObjectCounters.lUnknown28++;
            hr = GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod, 0, eFormat, D3DPOOL_MANAGED, &p_stD3DTexture);
            if (hr < 0)
                FUN_0040E8E0(hr);
            p_ucBitMap = (unsigned char *)p_stTexture->p_vBitMap;
            ulWidth = p_stTexture->uwRealWidth;
            ulHeight = p_stTexture->uwRealHeight;
            for (lLod = 0; lLod < p_stTexture->lNumberOfLod; lLod++)
            {
                if (!FUN_0040F0C0(p_ucBitMap, p_stD3DTexture, lFormat, lLod))
                    FUN_0040F1F0(p_stTexture, 5, "Copy bitmap failed");
                else
                {
                    if (p_stTexture->bIsAvailable == 0x235 || p_stTexture->bIsAvailable == 0x613 || p_stTexture->bIsAvailable == 0x115C)
                        p_ucBitMap += ulHeight * ulWidth * 2;
                    else if (p_stTexture->bIsAvailable == 0x378)
                        p_ucBitMap += ulHeight * ulWidth * 3;
                    else if (p_stTexture->bIsAvailable == 0x22B8)
                        p_ucBitMap += ulHeight * ulWidth * 4;
                    if (ulWidth != 1)
                        ulWidth >>= 1;
                    if (ulHeight != 1)
                        ulHeight >>= 1;
                }
            }
            p_stTexture->p_stSpecParam = p_stD3DTexture;
            p_stTexture->ucIsLoaded = 1;
            if (i >= lNext)
                lNext += gs_lNumberOfTextureToCreate / 10;
        }
    }
}

void FUN_0040F560(void)
{
    GLI_tdstTexture *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    struct IDirect3DTexture8Vtbl *p_stVtbl;
    long i;

    if (GLI_g_p_stD3DDevice)
    {
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 2, NULL);
    }
    for (i = 0; i < 1024; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_TEXIsUnallocated)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (p_stTexture && p_stTexture->ucIsLoaded)
            {
                p_stD3DTexture = (IDirect3DTexture8 *)p_stTexture->p_stSpecParam;
                if (p_stD3DTexture)
                {
                    do
                    {
                        GLI_g_stObjectCounters.lNbTexturesReleased++;
                        p_stVtbl = p_stD3DTexture->lpVtbl;
                    } while (p_stVtbl->Release(p_stD3DTexture));
                    p_stTexture->p_stSpecParam = NULL;
                    p_stTexture->ucIsLoaded = 0;
                }
            }
        }
    }
    GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, 0, &GLI_g_p_stBackBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

int TEX_fn_lGetTextureCaps(GLI_tdstTexture *p_stTexture)
{
    return p_stTexture->ulTextureCaps;
}

void TEX_fn_vSetTextureCaps(GLI_tdstTexture *p_stTexture, int _lTextureCaps)
{
    p_stTexture->ulTextureCaps = _lTextureCaps;
}
