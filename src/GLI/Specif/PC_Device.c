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

IDirect3D8          *DAT_005C02A8 = NULL;
IDirect3DDevice8    *DAT_0084B678;
GLI_tdstDisplayMode  DAT_0084B680;
GLI_tdstDisplayMode  DAT_0084B690;
unsigned long        DAT_0084B6A0;
unsigned char        GLI_g_ucUnknown84B6A4;
unsigned char        GLI_g_ucUnknown84B6A5;
unsigned char        DAT_0084B6A6;
GUID                 DAT_0084B6B0;
float                GLI_g_xUnknown84B6C0;
unsigned long        DAT_005C02C8 = 0;
unsigned long        DAT_005C02AC = 0;
unsigned long        DAT_005C02B0 = 0;
unsigned char        DAT_005C02B4 = 0;
unsigned char        DAT_005AE6B8 = 1;
long                 GLI_g_lUnknown5AE6B4 = 1;
unsigned char        DAT_00615298 = 0;
void               **GLI_g_d_vUnknown61529C = NULL;
unsigned long        GLI_g_ulNbUnknown6152A0 = 0;
void               **GLI_g_d_vUnknown6152A4 = NULL;

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;

GLI_tdstObjectCounters DAT_0084B6E0;
GLI_tdstRenderStates   DAT_008473A0;
GLI_tdstTextureStage   DAT_00847440[8];

long GLI_xIsGliInit(void);
void FUN_00402EA0(long lParam);
void FUN_00412AC0(void *p_v1, void *p_v2);
void FUN_00412C10(void *p_v);

extern void FUN_0040E250(void);

D3DFORMAT            DAT_005AE6B0 = D3DFMT_X8R8G8B8;

void FUN_0040E240(void)
{
    DAT_005C02C8 = 0;
    FUN_0040E250();
}

IDirect3DSurface8 *DAT_00611260 = NULL;

void FUN_0040E250(void)
{
    if (DAT_0084B678)
        DAT_0084B678->lpVtbl->EndScene(DAT_0084B678);
    if (DAT_00611260)
    {
        DAT_0084B6E0.lNbSurfacesReleased++;
        DAT_00611260->lpVtbl->Release(DAT_00611260);
        DAT_00611260 = NULL;
    }
    if (DAT_00847440[1].p_stTexture)
    {
        DAT_0084B678->lpVtbl->SetTexture(DAT_0084B678, 1, NULL);
        DAT_00847440[1].p_stTexture = NULL;
    }
    if (DAT_00847440[0].p_stTexture)
    {
        DAT_0084B678->lpVtbl->SetTexture(DAT_0084B678, 0, NULL);
        DAT_00847440[0].p_stTexture = NULL;
    }
    while (DAT_0084B678->lpVtbl->Release(DAT_0084B678) != 0)
        ;
    while (DAT_005C02A8->lpVtbl->Release(DAT_005C02A8) != 0)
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
        DAT_0084B678->lpVtbl->Clear(DAT_0084B678, 0, NULL, (DAT_00615298 ? D3DCLEAR_STENCIL : 0) | (bClearZBuffer ? D3DCLEAR_ZBUFFER : 0) | (bClearTarget ? D3DCLEAR_TARGET : 0), (((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF)), 1.0f, 0);
}

void __cdecl FUN_0040E390(long lParam1, long lParam2, long lParam3, long lParam4)
{
    FUN_0040E320(TRUE, FALSE, 0);
}

void __cdecl FUN_0040E3A0(void)
{
    if (!GLI_xIsGliInit())
        return;
    if (DAT_005AE6B8)
    {
        DAT_005AE6B8 = 0;
        DAT_005C02B0 = DAT_005C02AC = GetTickCount();
    }
    else
    {
        unsigned long ulTime = GetTickCount();

        DAT_005C02B4 = 0;
        while (1)
        {
            DAT_005C02B0 = ulTime;
            if ((DAT_005C02B0 - DAT_005C02AC) != 0 && 1000 / (DAT_005C02B0 - DAT_005C02AC) <= 70)
                break;
            ulTime = GetTickCount();
            DAT_005C02B4 = 1;
        }
        DAT_005C02AC = DAT_005C02B0;
    }
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    DAT_0084B678->lpVtbl->EndScene(DAT_0084B678);
    DAT_0084B678->lpVtbl->Present(DAT_0084B678, NULL, NULL, NULL, NULL);
    DAT_0084B678->lpVtbl->BeginScene(DAT_0084B678);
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
    if (DAT_005C02C8 != 0)
    {
        DAT_0084B6E0.lNbVertexShadersDeleted++;
        DAT_0084B678->lpVtbl->DeleteVertexShader(DAT_0084B678, DAT_005C02C8);
        DAT_005C02C8 = 0;
    }
    DAT_0084B678->lpVtbl->SetStreamSource(DAT_0084B678, 0, NULL, 0);
    DAT_0084B678->lpVtbl->SetStreamSource(DAT_0084B678, 1, NULL, 0);
}

long FUN_0040E530(HWND hWnd)
{
    return 1;
}

void __cdecl FUN_0040E540(char *p_szMode)
{
    char *p_cParse;

    DAT_0084B690.bFullScreen = DAT_0084B680.bFullScreen = (*p_szMode == '1');
    GLI_g_xUnknown84B6C0 = 1.0f;
    if ((p_cParse = strchr(p_szMode, '-')) != NULL)
    {
        DAT_0084B690.lWidth = DAT_0084B680.lWidth = atoi(p_cParse + 1);
        if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
        {
            DAT_0084B690.lHeight = DAT_0084B680.lHeight = atoi(p_cParse + 1);
            if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
                DAT_0084B690.lBitsPerPixel = DAT_0084B680.lBitsPerPixel = atoi(p_cParse + 1);
        }
    }
}

void __cdecl FUN_0040E5D0(char *p_szIdentifier)
{
    unsigned long a_ulValue[11];

    sscanf(p_szIdentifier, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", &a_ulValue[0], &a_ulValue[1], &a_ulValue[2], &a_ulValue[3], &a_ulValue[4], &a_ulValue[5], &a_ulValue[6], &a_ulValue[7], &a_ulValue[8], &a_ulValue[9], &a_ulValue[10]);
    DAT_0084B6B0.Data1 = a_ulValue[0];
    DAT_0084B6B0.Data2 = (unsigned short)a_ulValue[1];
    DAT_0084B6B0.Data3 = (unsigned short)a_ulValue[2];
    DAT_0084B6B0.Data4[0] = (unsigned char)a_ulValue[3];
    DAT_0084B6B0.Data4[1] = (unsigned char)a_ulValue[4];
    DAT_0084B6B0.Data4[2] = (unsigned char)a_ulValue[5];
    DAT_0084B6B0.Data4[3] = (unsigned char)a_ulValue[6];
    DAT_0084B6B0.Data4[4] = (unsigned char)a_ulValue[7];
    DAT_0084B6B0.Data4[5] = (unsigned char)a_ulValue[8];
    DAT_0084B6B0.Data4[6] = (unsigned char)a_ulValue[9];
    DAT_0084B6B0.Data4[7] = (unsigned char)a_ulValue[10];
}

void __cdecl FUN_0040E690(unsigned char ucValue)
{
    GLI_g_ucUnknown84B6A4 = ucValue;
}

void __cdecl FUN_0040E6A0(unsigned char ucValue)
{
    DAT_0084B6A6 = ucValue;
}

void __cdecl FUN_0040E6B0(unsigned long ulAdapter)
{
    DAT_0084B6A0 = ulAdapter;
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
    DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, D3DTSS_MIPFILTER, D3DTEXF_NONE);
}

void __cdecl FUN_0040E8B0(void)
{
    if (!DAT_0084B6A6)
        DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, D3DTSS_MIPFILTER, D3DTEXF_POINT);
    else
        DAT_0084B678->lpVtbl->SetTextureStageState(DAT_0084B678, 0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
}
