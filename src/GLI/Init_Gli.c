#include <windows.h>
#include "GLI/Init_Gli.h"
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Material.h"
#include "GLI/watrplan.h"
#include "GLI/matstack.h"
#include "GLI/Specif/d3d8.h"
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
extern void FUN_0040DDB0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);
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
