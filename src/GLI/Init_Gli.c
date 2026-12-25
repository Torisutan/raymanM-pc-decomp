#include <windows.h>
#include "GLI/Init_Gli.h"
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Material.h"
#include "GLI/watrplan.h"
#include "GLI/matstack.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DisplayMode.h"

long g_lGliInit = 0;

void FUN_0040E240(void);
void FUN_0040E250(void);
void FUN_004243A0(void);
void GLI_vComputeTextures(void);
void GLI_TEX_vSignalCurrentMemoryChannel(unsigned char CurrentChannel);

long __cdecl GLI_xIsGliInit(void)
{
    return g_lGliInit == 1;
}

#undef _DLL
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char ucAlign);
extern void FUN_00402EA0();
extern void *FUN_004013E0(void);
extern void FUN_004141A0(void);
extern void FUN_00417B60(void);
extern void FUN_00424230(void);
extern long FUN_0040DDB0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);
extern unsigned long fn_ulTimerTickPerSecond(short xType);
extern void fn_vInitFrameLenght(void);
extern void GLI_vIniTextRead(void);
extern struct GLI_tdstMaterial_ *GLI_g_hDefaultMaterial;
extern float GLI_g_fFrequency;
extern unsigned long GLI_g_ulUnknown847364;
extern long GLI_g_lUnknown84BF20;
long GLI_g_bFirstInit = 1;
unsigned long GLI_g_ulTicksPerFrame = 0;
HWND GLI_g_hWnd = NULL;
void FUN_0040DCC0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);

void __cdecl GLI_xInitGli(void)
{
    if (g_lGliInit == 0)
    {
        g_lGliInit = 2;
        if (GLI_g_bFirstInit)
        {
            GLI_BIG_GLOBALS = (GLI_tdstInternalGlobalValuesFor3dEngine *)HMU_fn_p_vMalloc(sizeof(GLI_tdstInternalGlobalValuesFor3dEngine), 1);
            GLI_BIG_GLOBALS->GLD_RenderingCounter = -1;
            GLI_BIG_GLOBALS->p_stActiveFog = NULL;
            GLI_BIG_GLOBALS->p_stLastComputedFog = NULL;
            GLI_BIG_GLOBALS->xFogIsOn = 0;
            GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
            GLI_BIG_GLOBALS->bDrawMirrorSymetric = 0;
            GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
            GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
            GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
            GLI_BIG_GLOBALS->pvUnknown_5A664 = NULL;
            GLI_BIG_GLOBALS->pvUnknown_5A58C = NULL;
            GLI_g_lUnknown84BF20 = 0;
            GLI_xCreateMaterial(&GLI_g_hDefaultMaterial);
            GLI_Material_fn_lSetTextureOp(GLI_g_hDefaultMaterial, 0, 2);
            GLI_vIniTextRead();
            GLI_vInitWaterplaneModule();
            FUN_00402EA0();
            GLI_xInitMatrixStack();
        }
        FUN_0040DCC0((HWND)FUN_004013E0(), GLI_fn_lIsFullScreenMode(), GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_fn_lDisplayModeBPP());
        if (GLI_g_bFirstInit)
            GLI_g_bFirstInit = 0;
        if (GLI_g_fFrequency < 40.0f || GLI_g_fFrequency >= 210.0f)
        {
            GLI_g_fFrequency = 60.0f;
            GLI_g_ulUnknown847364 |= 0x40;
        }
        GLI_g_ulTicksPerFrame = (unsigned long)(fn_ulTimerTickPerSecond(1) / GLI_g_fFrequency);
        fn_vInitFrameLenght();
        g_lGliInit = 1;
        FUN_00424230();
    }
}

void __cdecl GLI_vCloseGli(void)
{
    if (g_lGliInit == 1)
    {
        FUN_004243A0();
        g_lGliInit = 3;
        FUN_0040E240();
        g_lGliInit = 0;
    }
}

extern float GLI_g_a512_fUnknown84B720[];
extern long FUN_0040EC40(GLI_tdstTexture *p_stTexture, char *szFileName, void *pBuffer);
extern void FUN_00424CD0(GLI_tdstTexture *p_stTexture, unsigned char ucValue);

void FUN_0040DB90(GLI_tdstTexture *p_stTexture)
{
    unsigned char *p_ucBuffer = NULL;
    long lWidth = 0x200;
    long i;

    if (p_stTexture != NULL)
    {
        if (p_stTexture->uwRealHeight && p_stTexture->uwRealWidth)
        {
            lWidth = p_stTexture->uwRealHeight;
            p_ucBuffer = (unsigned char *)HMU_fn_p_vMalloc(p_stTexture->uwRealHeight * p_stTexture->uwRealWidth * 4, 1);
            FUN_0040EC40(p_stTexture, p_stTexture->szFileName, p_ucBuffer);
            if (p_stTexture->uwRealHeight > 0x200 || p_stTexture->uwRealWidth > 0x200)
            {
                __asm int 3
            }
        }
        else
            FUN_00402EA0("Missing light map texture ...\n");
        for (i = 0; i < lWidth; i++)
        {
            float xValue;

            if (p_ucBuffer != NULL)
                xValue = p_ucBuffer[i * p_stTexture->uwRealWidth * 4] * (1.0f / 255.0f);
            else
                xValue = i * (1.0f / 512.0f);
            GLI_g_a512_fUnknown84B720[i] = xValue * 2.0f;
        }
        if (p_ucBuffer != NULL)
            HMU_fn_vFree((void **)&p_ucBuffer, 1);
        FUN_00424CD0(p_stTexture, 1);
    }
}

void __cdecl GLI_vEndofGeometricLoad(void)
{
    GLI_vComputeTextures();
}

void __cdecl GLI_vSignalCurrentMemoryChannel(unsigned char CurrentChannel)
{
    GLI_TEX_vSignalCurrentMemoryChannel(CurrentChannel);
}

void FUN_0040DCC0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP)
{
    D3DVIEWPORT8 stViewport;

    if (GLI_BIG_GLOBALS->pvUnknown_5A664 == NULL)
        GLI_BIG_GLOBALS->pvUnknown_5A664 = HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawList), 1);
    memset(GLI_BIG_GLOBALS->pvUnknown_5A664, 0, sizeof(GLI_tdstDrawList));
    FUN_004141A0();
    GLI_g_hWnd = hWnd;
    FUN_0040DDB0(hWnd, bFullScreen, ulWidth, ulHeight, ulBPP);
    SetFocus(GLI_g_hWnd);
    hWnd = 0;
    SystemParametersInfoA(97, TRUE, &hWnd, 0);
    FUN_00417B60();
    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = 0;
    stViewport.Y = 0;
    stViewport.Width = ulWidth;
    stViewport.Height = ulHeight;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

typedef struct GLI_tdstDeviceMode_
{
    long lWidth;
    long lHeight;
    long lBitsPerPixel;
} GLI_tdstDeviceMode;
typedef struct GLI_tdstDisplayMode_
{
    unsigned char bFullScreen;
    long          lWidth;
    long          lHeight;
    long          lBitsPerPixel;
} GLI_tdstDisplayMode;

GLI_tdstDeviceMode         GLI_g_stDeviceMode;
long                       GLI_g_bDeviceFullScreen = 1;
D3DMATERIAL8               GLI_g_stDeviceMaterial;
extern IDirect3D8         *GLI_g_p_stD3D;
extern IDirect3DSurface8  *GLI_g_p_stBackBuffer;
extern GLI_tdstDisplayMode GLI_g_stWantedDisplayMode;
extern unsigned long       GLI_g_ulAdapter;
extern unsigned char       GLI_g_ucUnknown84B6A4;
extern long FUN_00423F30(D3DFORMAT eFormat);
extern void FUN_0040E8B0(void);
extern long FUN_00424B70(void);

long FUN_0040DDB0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP)
{
    D3DPRESENT_PARAMETERS stParam;
    D3DDISPLAYMODE stMode;
    long i;

    memset(&GLI_g_stObjectCounters, 0, sizeof(GLI_g_stObjectCounters));
    memset(&GLI_g_stRenderStates, 0, sizeof(GLI_g_stRenderStates));
    memset(GLI_g_a_stTextureStages, 0, sizeof(GLI_g_a_stTextureStages));
    for (i = 0; i < 8; i++)
        GLI_g_a_stTextureStages[i].xUnknown24 = -1.0f;
    GLI_g_bDeviceFullScreen = bFullScreen;
    if (bFullScreen)
    {
        GLI_g_stDeviceMode.lWidth = ulWidth;
        GLI_g_stDeviceMode.lHeight = ulHeight;
        GLI_g_stDeviceMode.lBitsPerPixel = ulBPP;
    }
    else
    {
        GLI_g_stDeviceMode.lWidth = GLI_g_stWantedDisplayMode.lWidth;
        GLI_g_stDeviceMode.lHeight = GLI_g_stWantedDisplayMode.lHeight;
        GLI_g_stDeviceMode.lBitsPerPixel = GLI_g_stWantedDisplayMode.lBitsPerPixel;
        if (!ulWidth)
            ulWidth = GLI_g_stDeviceMode.lWidth;
        if (!ulHeight)
            ulHeight = GLI_g_stDeviceMode.lHeight;
        if (!ulBPP)
            ulBPP = GLI_g_stDeviceMode.lBitsPerPixel;
    }
    GLI_g_p_stD3D = Direct3DCreate8(120);
    if (!GLI_g_p_stD3D)
        return 1;
    if (GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, 0, &stMode) < 0)
        return 1;
    memset(&stParam, 0, sizeof(stParam));
    stParam.Windowed = !GLI_g_bDeviceFullScreen;
    if (GLI_g_bDeviceFullScreen)
    {
        stParam.SwapEffect = 2;
        stParam.BackBufferFormat = (ulBPP == 16) ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
    }
    else
    {
        stParam.SwapEffect = 4;
        stParam.BackBufferFormat = stMode.Format;
        GLI_g_stDeviceMode.lBitsPerPixel = FUN_00423F30(stMode.Format);
    }
    stParam.BackBufferWidth = ulWidth;
    stParam.BackBufferHeight = ulHeight;
    stParam.BackBufferCount = 1;
    stParam.EnableAutoDepthStencil = TRUE;
    stParam.AutoDepthStencilFormat = 71;
    stParam.FullScreen_RefreshRateInHz = 0;
    stParam.FullScreen_PresentationInterval = GLI_g_bDeviceFullScreen ? 1 : 0;
    if (GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, stParam.BackBufferFormat, 2, 1, 71))
    {
        stParam.AutoDepthStencilFormat = D3DFMT_D16;
        GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, stParam.BackBufferFormat, 2, 1, D3DFMT_D16);
    }
    stParam.Flags = 1;
    if (GLI_g_ucUnknown84B6A4)
    {
        if (GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, 0x44, &stParam, &GLI_g_p_stD3DDevice) < 0)
        {
            if (GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, 0x24, &stParam, &GLI_g_p_stD3DDevice) < 0)
                return 1;
        }
    }
    else
    {
        if (GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, 0x24, &stParam, &GLI_g_p_stD3DDevice) < 0)
            return 1;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 7, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 23, 4);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 26, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 29, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 22, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 2, 2);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 3, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 1, 4);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 17, 2);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 16, 2);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, 17, 2);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, 16, 2);
    FUN_0040E8B0();
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 15, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 25, 7);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 24, 0xC0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 136, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 137, 1);
    GLI_g_stDeviceMaterial.Diffuse.r = GLI_g_stDeviceMaterial.Diffuse.g = GLI_g_stDeviceMaterial.Diffuse.b = GLI_g_stDeviceMaterial.Diffuse.a = 1.0f;
    GLI_g_stDeviceMaterial.Ambient.r = GLI_g_stDeviceMaterial.Ambient.g = GLI_g_stDeviceMaterial.Ambient.b = GLI_g_stDeviceMaterial.Ambient.a = 1.0f;
    GLI_g_stDeviceMaterial.Emissive.r = GLI_g_stDeviceMaterial.Emissive.g = GLI_g_stDeviceMaterial.Emissive.b = 0.0f;
    GLI_g_stDeviceMaterial.Emissive.a = 1.0f;
    GLI_g_stDeviceMaterial.Power = 0.0f;
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, &GLI_g_stDeviceMaterial);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 140, 3);
    if (!GLI_g_p_stBackBuffer && GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, 0, &GLI_g_p_stBackBuffer))
        return 0;
    {
        D3DDISPLAYMODE stDeviceMode;

        GLI_g_p_stD3DDevice->lpVtbl->GetDisplayMode(GLI_g_p_stD3DDevice, &stDeviceMode);
        GLI_g_fFrequency = (float)stDeviceMode.RefreshRate;
    }
    FUN_00424B70();
    return 0;
}
