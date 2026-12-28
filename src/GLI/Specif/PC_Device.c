#undef _DLL
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct GLI_tdstDisplayMode_
{
    unsigned char bFullScreen;
    long          lWidth;
    long          lHeight;
    long          lBitsPerPixel;
} GLI_tdstDisplayMode;

IDirect3D8          *GLI_g_p_stD3D = NULL;
IDirect3DDevice8    *GLI_g_p_stD3DDevice;
GLI_tdstDisplayMode  GLI_g_stWantedDisplayMode;
GLI_tdstDisplayMode  GLI_g_stDisplayMode;
unsigned long        GLI_g_ulAdapter;
unsigned char        GLI_g_ucUnknown84B6A4;
unsigned char        GLI_g_ucUnknown84B6A5;
unsigned char        GLI_g_bTrilinear;
GUID                 GLI_g_stDeviceIdentifier;
float                GLI_g_xUnknown84B6C0;
unsigned long        GLI_g_ulVertexShader = 0;
unsigned long        GLI_g_ulLastFlipTime = 0;
unsigned long        GLI_g_ulCurrentFlipTime = 0;
unsigned char        GLI_g_bFlipHasWaited = 0;
unsigned char        GLI_g_bFirstFlip = 1;
long                 GLI_g_lUnknown5AE6B4 = 1;
unsigned char        GLI_g_bHasStencil = 0;
void               **GLI_g_d_vUnknown61529C = NULL;
unsigned long        GLI_g_ulNbUnknown6152A0 = 0;
void               **GLI_g_d_vUnknown6152A4 = NULL;

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;

GLI_tdstObjectCounters GLI_g_stObjectCounters;
GLI_tdstRenderStates   GLI_g_stRenderStates;
GLI_tdstTextureStage   GLI_g_a_stTextureStages[8];

long GLI_xIsGliInit(void);
void FUN_00402EA0(long lParam);
void FUN_00412AC0(void *p_v1, void *p_v2);
void FUN_00412C10(void *p_v);

extern void FUN_0040E250(void);

D3DFORMAT            GLI_g_eAdapterFormat = D3DFMT_X8R8G8B8;

void FUN_0040E240(void)
{
    GLI_g_ulVertexShader = 0;
    FUN_0040E250();
}

IDirect3DSurface8 *GLI_g_p_stBackBuffer = NULL;

void FUN_0040E250(void)
{
    if (GLI_g_p_stD3DDevice)
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    if (GLI_g_p_stBackBuffer)
    {
        GLI_g_stObjectCounters.lNbSurfacesReleased++;
        GLI_g_p_stBackBuffer->lpVtbl->Release(GLI_g_p_stBackBuffer);
        GLI_g_p_stBackBuffer = NULL;
    }
    if (GLI_g_a_stTextureStages[1].p_stTexture)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        GLI_g_a_stTextureStages[1].p_stTexture = NULL;
    }
    if (GLI_g_a_stTextureStages[0].p_stTexture)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_a_stTextureStages[0].p_stTexture = NULL;
    }
    while (GLI_g_p_stD3DDevice->lpVtbl->Release(GLI_g_p_stD3DDevice) != 0)
        ;
    while (GLI_g_p_stD3D->lpVtbl->Release(GLI_g_p_stD3D) != 0)
        ;
}

void __cdecl FUN_0040E300(long lParam1, long lParam2)
{
    GLI_g_lUnknown5AE6B4 = lParam2;
    if (lParam2 != 0)
        FUN_00402EA0(lParam1);
}

void __cdecl FUN_0040E320(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor)
{
    if (GLI_xIsGliInit())
        GLI_g_p_stD3DDevice->lpVtbl->Clear(GLI_g_p_stD3DDevice, 0, NULL, (GLI_g_bHasStencil ? D3DCLEAR_STENCIL : 0) | (bClearZBuffer ? D3DCLEAR_ZBUFFER : 0) | (bClearTarget ? D3DCLEAR_TARGET : 0), (((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF)), 1.0f, 0);
}

void __cdecl FUN_0040E390(long lParam1, long lParam2, long lParam3, long lParam4)
{
    FUN_0040E320(TRUE, FALSE, 0);
}

void __cdecl FUN_0040E3A0(void)
{
    if (!GLI_xIsGliInit())
        return;
    if (GLI_g_bFirstFlip)
    {
        GLI_g_bFirstFlip = 0;
        GLI_g_ulCurrentFlipTime = GLI_g_ulLastFlipTime = GetTickCount();
    }
    else
    {
        unsigned long ulTime = GetTickCount();

        GLI_g_bFlipHasWaited = 0;
        while (1)
        {
            GLI_g_ulCurrentFlipTime = ulTime;
            if ((GLI_g_ulCurrentFlipTime - GLI_g_ulLastFlipTime) != 0 && 1000 / (GLI_g_ulCurrentFlipTime - GLI_g_ulLastFlipTime) <= 70)
                break;
            ulTime = GetTickCount();
            GLI_g_bFlipHasWaited = 1;
        }
        GLI_g_ulLastFlipTime = GLI_g_ulCurrentFlipTime;
    }
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->Present(GLI_g_p_stD3DDevice, NULL, NULL, NULL, NULL);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

void __cdecl FUN_0040E460(void)
{
    void **p_v1 = GLI_g_d_vUnknown61529C;
    void **p_v2 = GLI_g_d_vUnknown6152A4;
    void **p_vEnd = p_v1 + GLI_g_ulNbUnknown6152A0;

    for (; p_v1 < p_vEnd; p_v1++, p_v2++)
        FUN_00412AC0(*p_v1, *p_v2);
}

void __cdecl FUN_0040E4A0(void)
{
    void **p_v = GLI_g_d_vUnknown61529C;
    void **p_vEnd = p_v + GLI_g_ulNbUnknown6152A0;

    for (; p_v < p_vEnd; p_v++)
        FUN_00412C10(*p_v);
    if (GLI_g_ulVertexShader != 0)
    {
        GLI_g_stObjectCounters.lNbVertexShadersDeleted++;
        GLI_g_p_stD3DDevice->lpVtbl->DeleteVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulVertexShader);
        GLI_g_ulVertexShader = 0;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, NULL, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, NULL, 0);
}

long FUN_0040E530(HWND hWnd)
{
    return 1;
}

void __cdecl FUN_0040E540(char *p_szMode)
{
    char *p_cParse;

    GLI_g_stDisplayMode.bFullScreen = GLI_g_stWantedDisplayMode.bFullScreen = (*p_szMode == '1');
    GLI_g_xUnknown84B6C0 = 1.0f;
    if ((p_cParse = strchr(p_szMode, '-')) != NULL)
    {
        GLI_g_stDisplayMode.lWidth = GLI_g_stWantedDisplayMode.lWidth = atoi(p_cParse + 1);
        if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
        {
            GLI_g_stDisplayMode.lHeight = GLI_g_stWantedDisplayMode.lHeight = atoi(p_cParse + 1);
            if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
                GLI_g_stDisplayMode.lBitsPerPixel = GLI_g_stWantedDisplayMode.lBitsPerPixel = atoi(p_cParse + 1);
        }
    }
}

void __cdecl FUN_0040E5D0(char *p_szIdentifier)
{
    unsigned long a_ulValue[11];

    sscanf(p_szIdentifier, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", &a_ulValue[0], &a_ulValue[1], &a_ulValue[2], &a_ulValue[3], &a_ulValue[4], &a_ulValue[5], &a_ulValue[6], &a_ulValue[7], &a_ulValue[8], &a_ulValue[9], &a_ulValue[10]);
    GLI_g_stDeviceIdentifier.Data1 = a_ulValue[0];
    GLI_g_stDeviceIdentifier.Data2 = (unsigned short)a_ulValue[1];
    GLI_g_stDeviceIdentifier.Data3 = (unsigned short)a_ulValue[2];
    GLI_g_stDeviceIdentifier.Data4[0] = (unsigned char)a_ulValue[3];
    GLI_g_stDeviceIdentifier.Data4[1] = (unsigned char)a_ulValue[4];
    GLI_g_stDeviceIdentifier.Data4[2] = (unsigned char)a_ulValue[5];
    GLI_g_stDeviceIdentifier.Data4[3] = (unsigned char)a_ulValue[6];
    GLI_g_stDeviceIdentifier.Data4[4] = (unsigned char)a_ulValue[7];
    GLI_g_stDeviceIdentifier.Data4[5] = (unsigned char)a_ulValue[8];
    GLI_g_stDeviceIdentifier.Data4[6] = (unsigned char)a_ulValue[9];
    GLI_g_stDeviceIdentifier.Data4[7] = (unsigned char)a_ulValue[10];
}

void __cdecl FUN_0040E690(unsigned char ucValue)
{
    GLI_g_ucUnknown84B6A4 = ucValue;
}

void __cdecl FUN_0040E6A0(unsigned char ucValue)
{
    GLI_g_bTrilinear = ucValue;
}

void __cdecl FUN_0040E6B0(unsigned long ulAdapter)
{
    GLI_g_ulAdapter = ulAdapter;
}

void __cdecl FUN_0040E6C0(unsigned char ucValue)
{
    GLI_g_ucUnknown84B6A5 = ucValue;
}

unsigned char __cdecl FUN_0040E6D0(void)
{
    return GLI_g_ucUnknown84B6A4;
}

extern void FUN_00418240(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial);

void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial)
{
    FUN_00418240(_p_stViewport, c, uvs, pVisualMaterial);
}

void __cdecl FUN_0040E890(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_NONE);
}

void __cdecl FUN_0040E8B0(void)
{
    if (!GLI_g_bTrilinear)
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_POINT);
    else
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
}
