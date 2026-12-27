#include <windows.h>
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLD/GLD_Pu1.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/PixFmt.h"
#include "VIG/Specif/PC_Vignette.h"

typedef struct GLI_tdstDisplayMode_
{
    unsigned char bFullScreen;
    long          lWidth;
    long          lHeight;
    long          lBpp;
} GLI_tdstDisplayMode;

GLI_tdstDisplayMode GLI_g_stDisplayMode;
unsigned long GLI_g_ulFadeCurrentFrameOut;
unsigned long GLI_g_ulFadeNumberOfFrameOut;
unsigned long GLI_g_ulFadeCurrentFrameIn;
unsigned long GLI_g_ulFadeNumberOfFrameIn;
extern struct GLI_tdstMaterial_ *GLI_g_hShadowMaterial;

short fn_hGetGLDDevice(long lDevice);
void FUN_0041C280(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor);

long GLI_fn_lIsFullScreenMode(void)
{
    return GLI_g_stDisplayMode.bFullScreen;
}

long GLI_fn_lDisplayModeWidth(void)
{
    return GLI_g_stDisplayMode.lWidth;
}

long GLI_fn_lDisplayModeHeight(void)
{
    return GLI_g_stDisplayMode.lHeight;
}

long GLI_fn_lDisplayModeBPP(void)
{
    return GLI_g_stDisplayMode.lBpp;
}

long GLI_fn_lGetBrightness(void)
{
    return 100;
}

extern IDirect3D8       *GLI_g_p_stD3D;
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;
extern HWND              GLI_g_hWnd;
extern void FUN_00423F60(IDirect3DSurface8 *p_stDest, const RECT *p_stDestRect, IDirect3DSurface8 *p_stSource, const RECT *p_stSourceRect, long lParam5, long lParam6, long lParam7);
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
void FUN_0040F7E0(unsigned long ulNumberOfFrame);
void FUN_0040F800(void);
void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame);
void FUN_0040FAA0(void);

void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame)
{
    GLD_tdstPixelFormat stPixelFormat;
    GLD_tdstViewportAttributes stViewAttrib;
    D3DDISPLAYMODE stMode;
    RECT stSource;
    RECT stDest;
    IDirect3DSurface8 *p_stSurface;

    FUN_0040F7E0(ulNumberOfFrame);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stDest.left = 0;
    stDest.top = 0;
    stDest.right = stViewAttrib.dwWidth;
    stDest.bottom = stViewAttrib.dwHeight;
    GLD_bGetPixelFormatOfDevice(&stPixelFormat, 0, 0);
    if (!GLI_g_stDisplayMode.bFullScreen)
    {
        GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, 0, &stMode);
        FUN_00423F90(&p_stSurface, stMode.Width, stMode.Height, 32);
        GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface);
        GetWindowRect(GLI_g_hWnd, &stSource);
    }
    else
    {
        stSource = stDest;
        FUN_00423F90(&p_stSurface, stDest.right - stDest.left, stDest.bottom - stDest.top, 32);
        GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface);
    }
    while (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        FUN_00423F60(GLI_g_p_stBackBuffer, &stDest, p_stSurface, &stSource, 0, 0, 0);
        FUN_0040F800();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

void FUN_0040F7E0(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameOut = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameOut = 0;
}

void FUN_0040F800(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_g_ulFadeCurrentFrameOut++;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        if (GLI_g_ulFadeCurrentFrameOut == GLI_g_ulFadeNumberOfFrameOut)
        {
            FUN_0041C280(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, 0xFF000000);
            GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
            FUN_0041C280(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, 0xFF000000);
        }
        else
            FUN_0041C280(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, ((GLI_g_ulFadeCurrentFrameOut * 255) / GLI_g_ulFadeNumberOfFrameOut) << 24);
    }
}

void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame)
{
    GLD_tdstViewportAttributes stViewAttrib;
    GLD_tdstPixelFormat stPixelFormat;
    IDirect3DSurface8 *p_stBackBuffer;
    RECT stRect;
    IDirect3DSurface8 *p_stSurface;

    GLI_fn_vInitInstantFadeIn(ulNumberOfFrame);
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stRect.left = 0;
    stRect.top = 0;
    stRect.right = stViewAttrib.dwWidth;
    stRect.bottom = stViewAttrib.dwHeight;
    GLD_bGetPixelFormatOfDevice(&stPixelFormat, 0, 0);
    FUN_00423F90(&p_stSurface, stRect.right - stRect.left, stRect.bottom - stRect.top, (unsigned char)stPixelFormat.lPixelNbBits);
    GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &p_stBackBuffer);
    D3DXLoadSurfaceFromSurface(p_stSurface, NULL, &stRect, p_stBackBuffer, NULL, &stRect, D3DX_FILTER_LINEAR, 0);
    GLI_g_stObjectCounters.lNbSurfacesReleased++;
    p_stBackBuffer->lpVtbl->Release(p_stBackBuffer);
    while (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_fn_vBlitSurfaceForBlitInBackBuffer(p_stSurface, stRect.right - stRect.left, stRect.bottom - stRect.top, stRect.left, stRect.top, stRect.right, stRect.bottom, 0);
        FUN_0040FAA0();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameIn = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameIn = 0;
}

void FUN_0040FAA0(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_g_ulFadeCurrentFrameIn++;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        FUN_0041C280(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, ((GLI_g_ulFadeNumberOfFrameIn * 255 - GLI_g_ulFadeCurrentFrameIn * 255) / GLI_g_ulFadeNumberOfFrameIn) << 24);
    }
}

long GLI_fn_lGetNumberOfDisplayModes(void)
{
    return 0;
}

long __cdecl GLI_PC_bInitDisplayModes(void)
{
    return 1;
}

long __cdecl GLI_PC_fn_bApplyDeferredMode(void)
{
    return 1;
}

long __cdecl GLI_fn_lChooseDisplayMode(void)
{
    return 1;
}

long __cdecl GLI_fn_lGetDisplayModeDescription(long lMode, char *szName)
{
    return 1;
}

long __cdecl GLI_fn_lRequestNewDisplayMode(long lSlot)
{
    return 1;
}

long __cdecl GLI_lIsDisplayModeAvailable(long lSlot)
{
    return 1;
}

void __cdecl GLI_fn_vSetBrightness(long lValue)
{
}
