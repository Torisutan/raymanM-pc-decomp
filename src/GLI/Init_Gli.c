#include <windows.h>
#include "GLI/Init_Gli.h"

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
