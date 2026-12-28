#undef _DLL
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Material.h"
#include "GEO/color.h"
#include "TEX.H"
#include <stdio.h>
#include <string.h>

extern IDirect3D8        *DAT_005C02A8;
extern IDirect3DDevice8  *DAT_0084B678;
extern unsigned long      DAT_0084B6A0;
extern D3DFORMAT          DAT_005AE6B0;

IDirect3DSurface8        *DAT_00611260;
GLI_tdstTexture          *DAT_00611268 = NULL;
ACP_tdxHandleOfMaterial   DAT_0061126C = 0;
GLI_tdstTexture          *DAT_00611270 = NULL;
IDirect3DSurface8        *DAT_00611274 = NULL;
IDirect3DSurface8        *DAT_00611278 = NULL;
IDirect3DSurface8        *DAT_0061127C = NULL;

void __cdecl FUN_00424CC0(GLI_tdstTexture *p_stTexture, unsigned char ucValue);
GLI_tdstTexture *__cdecl FUN_0040EBE0(unsigned short uwHeight, unsigned short uwWidth);
void __cdecl FUN_0040E390(long lParam1, long lParam2, long lParam3, long lParam4);
void __cdecl FUN_0040E8E0(HRESULT hr);
void __cdecl FUN_0040EC30(GLI_tdstTexture *p_stTexture);
void __cdecl GLI_vDraw2DSpriteWithUVWithOptimization(GLD_tdstViewportAttributes *p_stVpt, float xLeft, float xRight, float xTop, float xBottom,
                          float xU1, float xU0, float xV1, float xV0, ACP_tdxHandleOfMaterial hMaterial);

void __cdecl FUN_0040E8E0(HRESULT hr)
{
    char szError[512];

    D3DXGetErrorStringA(hr, szError, sizeof(szError));
}

long __cdecl FUN_00423F30(D3DFORMAT eFormat)
{
    if (eFormat == D3DFMT_X1R5G5B5 || eFormat == D3DFMT_R5G6B5)
        return 16;
    if (eFormat == D3DFMT_X8R8G8B8 || eFormat == D3DFMT_A8R8G8B8)
        return 32;
    return 0;
}

void __cdecl FUN_00423F60(IDirect3DSurface8 *p_stDst, RECT *p_stDstRect, IDirect3DSurface8 *p_stSrc, RECT *p_stSrcRect, unsigned long ulFlags, long lParam1, long lParam2)
{
    D3DXLoadSurfaceFromSurface(p_stDst, NULL, p_stDstRect, p_stSrc, NULL, p_stSrcRect, D3DX_FILTER_LINEAR, 0);
}

unsigned char *__cdecl FUN_00424080(IDirect3DSurface8 *p_stSurface)
{
    D3DLOCKED_RECT stLockedRect;

    if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_NOSYSLOCK | D3DLOCK_NO_DIRTY_UPDATE) < 0)
        return NULL;
    return (unsigned char *)stLockedRect.pBits;
}

void __cdecl FUN_004240B0(IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer)
{
    p_stSurface->lpVtbl->UnlockRect(p_stSurface);
    *pp_ucBuffer = NULL;
}

void __cdecl FUN_004240D0(IDirect3DSurface8 *p_stSurface, GLD_tdstPixelFormat *p_stPixelFormat)
{
    D3DSURFACE_DESC stDesc;

    p_stSurface->lpVtbl->GetDesc(p_stSurface, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8)
    {
        p_stPixelFormat->bAlpha = TRUE;
        p_stPixelFormat->lPixelNbBits = 32;
        p_stPixelFormat->ulPixelMask = 0xFFFFFFFF;
        p_stPixelFormat->lPixelNbBytes = 4;
        p_stPixelFormat->lRedNbBits = 8;
        p_stPixelFormat->lRedShift = 16;
        p_stPixelFormat->ulRedMask = 0x00FF0000;
        p_stPixelFormat->lGreenNbBits = 8;
        p_stPixelFormat->lGreenShift = 8;
        p_stPixelFormat->ulGreenMask = 0x0000FF00;
        p_stPixelFormat->lBlueNbBits = 8;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x000000FF;
        p_stPixelFormat->lAlphaNbBits = 8;
        p_stPixelFormat->lAlphaShift = 24;
        p_stPixelFormat->ulAlphaMask = 0xFF000000;
    }
    else if (stDesc.Format == D3DFMT_R5G6B5)
    {
        p_stPixelFormat->bAlpha = FALSE;
        p_stPixelFormat->lPixelNbBits = 16;
        p_stPixelFormat->ulPixelMask = 0xFFFF;
        p_stPixelFormat->lPixelNbBytes = 2;
        p_stPixelFormat->lRedNbBits = 5;
        p_stPixelFormat->lRedShift = 11;
        p_stPixelFormat->ulRedMask = 0xF800;
        p_stPixelFormat->lGreenNbBits = 6;
        p_stPixelFormat->lGreenShift = 5;
        p_stPixelFormat->ulGreenMask = 0xF7E0;
        p_stPixelFormat->lBlueNbBits = 5;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x1F;
        p_stPixelFormat->lAlphaNbBits = 0;
        p_stPixelFormat->lAlphaShift = 0;
        p_stPixelFormat->ulAlphaMask = 0;
    }
}

void __cdecl GLI_fn_vBlitSurfaceForBlitInBackBuffer(IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam)
{
    RECT stSrcRect;
    RECT stDstRect;

    stSrcRect.left = 0;
    stSrcRect.top = 0;
    stSrcRect.right = lWidth;
    stSrcRect.bottom = lHeight;
    stDstRect.left = lLeft;
    stDstRect.top = lTop;
    stDstRect.right = lRight;
    stDstRect.bottom = lBottom;
    FUN_00423F60(DAT_00611260, &stDstRect, p_stSurface, &stSrcRect, 0x8000000, 0, lParam);
}

void __cdecl FUN_00424230(void)
{
    IDirect3DTexture8 *p_stTexture;
    GEO_tdstColor      stColor = { 1.0f, 1.0f, 1.0f, 1.0f };
    D3DSURFACE_DESC    stDesc;

    if (DAT_00611268 == NULL || DAT_00611268->p_stSpecParam == NULL)
    {
        DAT_00611260->lpVtbl->GetDesc(DAT_00611260, &stDesc);
        D3DXCreateTexture(DAT_0084B678, 512, 512, 1, 0, stDesc.Format, D3DPOOL_MANAGED, &p_stTexture);
        if (DAT_00611268 == NULL)
        {
            GLI_xCreateTexture(&DAT_00611268);
            TEX_vSetTextureCyclingMode(DAT_00611268, 0);
            FUN_00424CC0(DAT_00611268, 30);
            TEX_vSetTextureTilingMode(DAT_00611268, FALSE, FALSE);
            strcpy(DAT_00611268->szFileName, "BlitTexture");
            DAT_00611268->lNumberOfLod = 1;
            DAT_00611268->uwWidth = 512;
            DAT_00611268->uwRealWidth = 512;
            DAT_00611268->uwHeight = 512;
            DAT_00611268->uwRealHeight = 512;
            GLI_xCreateMaterial(&DAT_0061126C);
            GLI_xSetMaterialType(DAT_0061126C, 0xFFFFFFF7);
            GLI_xSetMaterialTexture(DAT_0061126C, DAT_00611268);
            GLI_Material_fn_lSetTextureOp(DAT_0061126C, 0, 2);
            GLI_xSetMaterialAmbientCoef(DAT_0061126C, &stColor);
        }
        DAT_00611268->p_stSpecParam = p_stTexture;
        DAT_00611268->ucIsLoaded = 1;
    }
}

unsigned char __cdecl FUN_004243D0(IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight)
{
    D3DSURFACE_DESC stDesc;
    unsigned char   ucBitsPerPixel = 0;

    if (ulWidth > 512 || ulHeight > 512)
        return 0;
    *pp_stTexture = (IDirect3DTexture8 *)DAT_00611268->p_stSpecParam;
    ((IDirect3DTexture8 *)DAT_00611268->p_stSpecParam)->lpVtbl->GetLevelDesc((IDirect3DTexture8 *)DAT_00611268->p_stSpecParam, 0, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8 || stDesc.Format == D3DFMT_A8R8G8B8)
        ucBitsPerPixel = 32;
    else if (stDesc.Format == D3DFMT_R5G6B5)
        ucBitsPerPixel = 16;
    return ucBitsPerPixel;
}

void __cdecl FUN_00424440(IDirect3DTexture8 **pp_stTexture)
{
    *pp_stTexture = NULL;
}

void *__cdecl FUN_00424450(IDirect3DTexture8 *p_stTexture, long *p_lPitch)
{
    D3DLOCKED_RECT stLockedRect;

    if (p_stTexture->lpVtbl->LockRect(p_stTexture, 0, &stLockedRect, NULL, 0) < 0)
        return NULL;
    *p_lPitch = stLockedRect.Pitch;
    return stLockedRect.pBits;
}

void __cdecl FUN_00424490(IDirect3DTexture8 *p_stTexture, void **pp_vBuffer)
{
    p_stTexture->lpVtbl->UnlockRect(p_stTexture, 0);
    *pp_vBuffer = NULL;
}

void __cdecl FUN_004244B0(IDirect3DTexture8 *p_stTexture, GLD_tdstPixelFormat *p_stPixelFormat)
{
    D3DSURFACE_DESC stDesc;

    p_stTexture->lpVtbl->GetLevelDesc(p_stTexture, 0, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8)
    {
        p_stPixelFormat->bAlpha = TRUE;
        p_stPixelFormat->lPixelNbBits = 32;
        p_stPixelFormat->ulPixelMask = 0xFFFFFFFF;
        p_stPixelFormat->lPixelNbBytes = 4;
        p_stPixelFormat->lRedNbBits = 8;
        p_stPixelFormat->lRedShift = 16;
        p_stPixelFormat->ulRedMask = 0x00FF0000;
        p_stPixelFormat->lGreenNbBits = 8;
        p_stPixelFormat->lGreenShift = 8;
        p_stPixelFormat->ulGreenMask = 0x0000FF00;
        p_stPixelFormat->lBlueNbBits = 8;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x000000FF;
        p_stPixelFormat->lAlphaNbBits = 8;
        p_stPixelFormat->lAlphaShift = 24;
        p_stPixelFormat->ulAlphaMask = 0xFF000000;
    }
    else if (stDesc.Format == D3DFMT_R5G6B5)
    {
        p_stPixelFormat->bAlpha = FALSE;
        p_stPixelFormat->lPixelNbBits = 16;
        p_stPixelFormat->ulPixelMask = 0xFFFF;
        p_stPixelFormat->lPixelNbBytes = 2;
        p_stPixelFormat->lRedNbBits = 5;
        p_stPixelFormat->lRedShift = 11;
        p_stPixelFormat->ulRedMask = 0xF800;
        p_stPixelFormat->lGreenNbBits = 6;
        p_stPixelFormat->lGreenShift = 5;
        p_stPixelFormat->ulGreenMask = 0xF7E0;
        p_stPixelFormat->lBlueNbBits = 5;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x1F;
        p_stPixelFormat->lAlphaNbBits = 0;
        p_stPixelFormat->lAlphaShift = 0;
        p_stPixelFormat->ulAlphaMask = 0;
    }
}

void __cdecl FUN_004245A0(IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GLI_vDraw2DSpriteWithUVWithOptimization(&stViewAttrib, (float)ulLeft, (float)ulRight, (float)ulTop, (float)ulBottom, ulWidth * (1.0f / 512.0f), 0.0f, ulHeight * (1.0f / 512.0f), 0.0f, DAT_0061126C);
}

void __cdecl FUN_00424670(void)
{
    IDirect3DTexture8 *p_stTexture = NULL;
    D3DSURFACE_DESC    stDesc;
    char               szError[512];
    HRESULT            hr;

    if (DAT_00611270 == NULL || DAT_00611270->p_stSpecParam == NULL)
    {
        DAT_00611260->lpVtbl->GetDesc(DAT_00611260, &stDesc);
        hr = D3DXCreateTexture(DAT_0084B678, 512, 512, 1, D3DUSAGE_RENDERTARGET, stDesc.Format, D3DPOOL_DEFAULT, &p_stTexture);
        if (hr < 0)
        {
            hr = D3DXCreateTexture(DAT_0084B678, 512, 512, 1, 0, stDesc.Format, D3DPOOL_DEFAULT, &p_stTexture);
            if (hr < 0)
            {
                D3DXGetErrorStringA(hr, szError, sizeof(szError));
                printf("%s\n", szError);
                return;
            }
        }
        hr = DAT_0084B678->lpVtbl->CreateDepthStencilSurface(DAT_0084B678, 512, 512, D3DFMT_D16, 0, &DAT_0061127C);
        if (hr < 0)
        {
            FUN_0040E8E0(hr);
            return;
        }
        if (DAT_00611270 == NULL)
        {
            DAT_00611270 = FUN_0040EBE0(512, 512);
            TEX_vSetTextureCyclingMode(DAT_00611270, 0);
            FUN_00424CC0(DAT_00611270, 30);
            TEX_vSetTextureTilingMode(DAT_00611270, FALSE, FALSE);
            strcpy(DAT_00611270->szFileName, "RenderingTexture");
            DAT_00611270->lNumberOfLod = 1;
        }
        DAT_00611270->p_stSpecParam = p_stTexture;
        DAT_00611270->ucIsLoaded = 1;
        p_stTexture->lpVtbl->GetSurfaceLevel(p_stTexture, 0, &DAT_00611274);
    }
    DAT_0084B678->lpVtbl->GetDepthStencilSurface(DAT_0084B678, &DAT_00611278);
    DAT_0084B678->lpVtbl->EndScene(DAT_0084B678);
    DAT_0084B678->lpVtbl->SetRenderTarget(DAT_0084B678, DAT_00611274, DAT_0061127C);
    FUN_0040E390(0, 0, 0, 0);
    DAT_0084B678->lpVtbl->BeginScene(DAT_0084B678);
}

void __cdecl FUN_00424860(void)
{
    DAT_0084B678->lpVtbl->EndScene(DAT_0084B678);
    DAT_0084B678->lpVtbl->SetRenderTarget(DAT_0084B678, DAT_00611260, DAT_00611278);
    DAT_0084B678->lpVtbl->BeginScene(DAT_0084B678);
}

GLI_tdstTexture *__cdecl FUN_004248A0(void)
{
    return DAT_00611270;
}

void __cdecl FUN_00424AA0(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight)
{
    long lNbPixels;

    for (lNbPixels = lWidth * lHeight; lNbPixels > 0; lNbPixels--)
    {
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst = *p_ucSrc++;
        p_ucDst += 2;
    }
}

extern BOOL FUN_0040E6F0(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);

BOOL FUN_00424B50(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return FUN_0040E6F0(ulWidth, ulHeight, p_ucBuffer);
}

#include "GLI/Specif/PC_DevInfo.h"

long FUN_00424B70(void)
{
    D3DCAPS8 stCaps;

    memset(&stCaps, 0, sizeof(stCaps));
    DAT_005C02A8->lpVtbl->GetDeviceCaps(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, &stCaps);
    GLI_g_stCaps.ulUnknown2C = stCaps.MaxStreams;
    if (stCaps.TextureCaps & 1)
        GLI_g_stCaps.ulTextureCaps |= 4;
    return 0;
}

unsigned char __cdecl FUN_00424BD0(D3DFORMAT eFormat)
{
    return DAT_005C02A8->lpVtbl->CheckDeviceFormat(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, DAT_005AE6B0, 0, D3DRTYPE_TEXTURE, eFormat) == 0;
}

void __cdecl GLI_fn_vFreeSurfaceForBlit(IDirect3DSurface8 **pp_stSurface)
{
    IDirect3DSurface8 *p_stSurface = *pp_stSurface;

    DAT_0084B6E0.lNbSurfacesReleased++;
    p_stSurface->lpVtbl->Release(p_stSurface);
    *pp_stSurface = NULL;
}

void __cdecl FUN_004243A0(void)
{
    IDirect3DTexture8 *p_stTexture = (IDirect3DTexture8 *)DAT_00611268->p_stSpecParam;

    DAT_0084B6E0.lNbTexturesReleased++;
    p_stTexture->lpVtbl->Release(p_stTexture);
    DAT_00611268->p_stSpecParam = NULL;
    DAT_00611268->ucIsLoaded = 0;
}

void __cdecl FUN_004248B0(void)
{
    if (DAT_0061127C != NULL)
    {
        DAT_0084B6E0.lNbSurfacesReleased++;
        DAT_0061127C->lpVtbl->Release(DAT_0061127C);
        DAT_0061127C = NULL;
    }
    if (DAT_00611274 != NULL)
    {
        DAT_0084B6E0.lNbSurfacesReleased++;
        DAT_00611274->lpVtbl->Release(DAT_00611274);
        DAT_00611274 = NULL;
    }
    if (DAT_00611270 != NULL)
    {
        IDirect3DTexture8 *p_stTexture = (IDirect3DTexture8 *)DAT_00611270->p_stSpecParam;

        if (p_stTexture != NULL)
        {
            DAT_0084B6E0.lNbTexturesReleased++;
            p_stTexture->lpVtbl->Release(p_stTexture);
        }
        FUN_0040EC30(DAT_00611270);
        DAT_00611270 = NULL;
    }
}

unsigned char __cdecl FUN_00423F90(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted)
{
    IDirect3DSurface8 *p_stSurface;
    D3DSURFACE_DESC    stDesc;
    unsigned char      ucBitsPerPixel = 0;
    HRESULT            hr;
    D3DFORMAT          eFormat;

    DAT_00611260->lpVtbl->GetDesc(DAT_00611260, &stDesc);
    if (ucBitsPerPixelWanted == 16)
        eFormat = D3DFMT_R5G6B5;
    else
        eFormat = D3DFMT_A8R8G8B8;
    DAT_0084B6E0.lNbSurfacesCreated++;
    hr = DAT_0084B678->lpVtbl->CreateImageSurface(DAT_0084B678, lWidth, lHeight, eFormat, &p_stSurface);
    if (hr < 0)
        FUN_0040E8E0(hr);
    hr = p_stSurface->lpVtbl->GetDesc(p_stSurface, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8 || stDesc.Format == D3DFMT_A8R8G8B8)
        ucBitsPerPixel = 32;
    else if (stDesc.Format == D3DFMT_R5G6B5)
        ucBitsPerPixel = 16;
    if (hr == 0 && p_stSurface != NULL)
        *pp_stSurface = p_stSurface;
    else
        *pp_stSurface = NULL;
    return ucBitsPerPixel;
}
