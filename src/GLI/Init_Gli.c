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
GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
extern IDirect3DDevice8 *DAT_0084B678;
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
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;
#include "GLI/Specif/PC_DevInfo.h"
long GLI_g_lUnknown84BF20;
long DAT_005AE62C = 1;
extern unsigned long GLI_g_ulFrameLength;
HWND DAT_005C02A4 = NULL;
void FUN_0040DCC0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);

void __cdecl GLI_xInitGli(void)
{
    if (g_lGliInit == 0)
    {
        g_lGliInit = 2;
        if (DAT_005AE62C)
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
            GLI_xCreateMaterial(&gs_hDefaultMaterial);
            GLI_Material_fn_lSetTextureOp(gs_hDefaultMaterial, 0, 2);
            GLI_vIniTextRead();
            GLI_vInitWaterplaneModule();
            FUN_00402EA0();
            GLI_xInitMatrixStack();
        }
        FUN_0040DCC0((HWND)FUN_004013E0(), GLI_fn_lIsFullScreenMode(), GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_fn_lDisplayModeBPP());
        if (DAT_005AE62C)
            DAT_005AE62C = 0;
        if (GLI_g_stCaps.xRefreshRate < 40.0f || GLI_g_stCaps.xRefreshRate >= 210.0f)
        {
            GLI_g_stCaps.xRefreshRate = 60.0f;
            GLI_g_stCaps.ulDriverCaps |= 0x40;
        }
        GLI_g_ulFrameLength = (unsigned long)(fn_ulTimerTickPerSecond(1) / GLI_g_stCaps.xRefreshRate);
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

float GLI_g_a512_fUnknown84B720[512];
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
    DAT_005C02A4 = hWnd;
    FUN_0040DDB0(hWnd, bFullScreen, ulWidth, ulHeight, ulBPP);
    SetFocus(DAT_005C02A4);
    hWnd = 0;
    SystemParametersInfoA(97, TRUE, &hWnd, 0);
    FUN_00417B60();
    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = 0;
    stViewport.Y = 0;
    stViewport.Width = ulWidth;
    stViewport.Height = ulHeight;
    DAT_0084B678->lpVtbl->SetViewport(DAT_0084B678, &stViewport);
    DAT_0084B678->lpVtbl->BeginScene(DAT_0084B678);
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

GLI_tdstDeviceMode         DAT_005C0298 = {0};
long                       DAT_005AE6AC = 1;
D3DMATERIAL8               DAT_008473E0;
extern IDirect3D8         *DAT_005C02A8;
extern IDirect3DSurface8  *DAT_00611260;
extern GLI_tdstDisplayMode DAT_0084B680;
extern unsigned long       DAT_0084B6A0;
extern unsigned char       GLI_g_ucUnknown84B6A4;
extern long FUN_00423F30(D3DFORMAT eFormat);
extern void FUN_0040E8B0(void);
extern long FUN_00424B70(void);

long FUN_0040DDB0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP)
{
    D3DPRESENT_PARAMETERS stParam;
    D3DDISPLAYMODE stMode;
    long i;

    memset(&DAT_0084B6E0, 0, sizeof(DAT_0084B6E0));
    memset(&DAT_008473A0, 0, sizeof(DAT_008473A0));
    memset(DAT_00847440, 0, sizeof(DAT_00847440));
    for (i = 0; i < 8; i++)
        DAT_00847440[i].xUnknown24 = -1.0f;
    DAT_005AE6AC = bFullScreen;
    if (bFullScreen)
    {
        DAT_005C0298.lWidth = ulWidth;
        DAT_005C0298.lHeight = ulHeight;
        DAT_005C0298.lBitsPerPixel = ulBPP;
    }
    else
    {
        DAT_005C0298.lWidth = DAT_0084B680.lWidth;
        DAT_005C0298.lHeight = DAT_0084B680.lHeight;
        DAT_005C0298.lBitsPerPixel = DAT_0084B680.lBitsPerPixel;
        if (!ulWidth)
            ulWidth = DAT_005C0298.lWidth;
        if (!ulHeight)
            ulHeight = DAT_005C0298.lHeight;
        if (!ulBPP)
            ulBPP = DAT_005C0298.lBitsPerPixel;
    }
    DAT_005C02A8 = Direct3DCreate8(120);
    if (!DAT_005C02A8)
        return 1;
    if (DAT_005C02A8->lpVtbl->GetAdapterDisplayMode(DAT_005C02A8, 0, &stMode) < 0)
        return 1;
    memset(&stParam, 0, sizeof(stParam));
    stParam.Windowed = !DAT_005AE6AC;
    if (DAT_005AE6AC)
    {
        stParam.SwapEffect = 2;
        stParam.BackBufferFormat = (ulBPP == 16) ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
    }
    else
    {
        stParam.SwapEffect = 4;
        stParam.BackBufferFormat = stMode.Format;
        DAT_005C0298.lBitsPerPixel = FUN_00423F30(stMode.Format);
    }
    stParam.BackBufferWidth = ulWidth;
    stParam.BackBufferHeight = ulHeight;
    stParam.BackBufferCount = 1;
    stParam.EnableAutoDepthStencil = TRUE;
    stParam.AutoDepthStencilFormat = 71;
    stParam.FullScreen_RefreshRateInHz = 0;
    stParam.FullScreen_PresentationInterval = DAT_005AE6AC ? 1 : 0;
    if (DAT_005C02A8->lpVtbl->CheckDeviceFormat(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, stParam.BackBufferFormat, 2, 1, 71))
    {
        stParam.AutoDepthStencilFormat = D3DFMT_D16;
        DAT_005C02A8->lpVtbl->CheckDeviceFormat(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, stParam.BackBufferFormat, 2, 1, D3DFMT_D16);
    }
    stParam.Flags = 1;
    if (GLI_g_ucUnknown84B6A4)
    {
        if (DAT_005C02A8->lpVtbl->CreateDevice(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, hWnd, 0x44, &stParam, &DAT_0084B678) < 0)
        {
            if (DAT_005C02A8->lpVtbl->CreateDevice(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, hWnd, 0x24, &stParam, &DAT_0084B678) < 0)
                return 1;
        }
    }
    else
    {
        if (DAT_005C02A8->lpVtbl->CreateDevice(DAT_005C02A8, DAT_0084B6A0, D3DDEVTYPE_HAL, hWnd, 0x24, &stParam, &DAT_0084B678) < 0)
            return 1;
    }
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 7, 1);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 23, 4);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 26, 1);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 29, 0);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 22, 1);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, 2, 2);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, 3, 0);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, 1, 4);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, 17, 2);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, 16, 2);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 1, 17, 2);
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 1, 16, 2);
    FUN_0040E8B0();
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 15, 0);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 25, 7);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 24, 0xC0);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 136, 1);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 137, 1);
    DAT_008473E0.Diffuse.r = DAT_008473E0.Diffuse.g = DAT_008473E0.Diffuse.b = DAT_008473E0.Diffuse.a = 1.0f;
    DAT_008473E0.Ambient.r = DAT_008473E0.Ambient.g = DAT_008473E0.Ambient.b = DAT_008473E0.Ambient.a = 1.0f;
    DAT_008473E0.Emissive.r = DAT_008473E0.Emissive.g = DAT_008473E0.Emissive.b = 0.0f;
    DAT_008473E0.Emissive.a = 1.0f;
    DAT_008473E0.Power = 0.0f;
    DAT_0084B678->lpVtbl->SetMaterial(DAT_0084B678, &DAT_008473E0);
    DAT_0084B678->lpVtbl->SetRenderState(DAT_0084B678, 140, 3);
    if (!DAT_00611260 && DAT_0084B678->lpVtbl->GetBackBuffer(DAT_0084B678, 0, 0, &DAT_00611260))
        return 0;
    {
        D3DDISPLAYMODE stDeviceMode;

        DAT_0084B678->lpVtbl->GetDisplayMode(DAT_0084B678, &stDeviceMode);
        GLI_g_stCaps.xRefreshRate = (float)stDeviceMode.RefreshRate;
    }
    FUN_00424B70();
    return 0;
}
