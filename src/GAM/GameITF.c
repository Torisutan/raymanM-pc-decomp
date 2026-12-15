#include "GAM/GAM_pc.h"
#include <pbt.h>
#include "GAM/GAM_globals.h"
#include "GAM/GAM_types.h"
#include "GLI/misc_trivial.h"
#include "GLI/Camera.h"
#include "POS/POS_types.h"
#include "MTH/MTH3D.h"
#include "ERM/CpaError.h"
#include "SND/SND.h"
#include "MMG/MMG_globals.h"
#include "GLI/Init_Gli.h"
#include "GLI/GLD.h"
#include "GLI/Init_Gli_helpers.h"
#include <mmsystem.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GLI/ui_state.h"
#include "SND/sound3D.h"
#include "GAM/GameEng.h"
#include "IPT/IPT_Main.h"
#include "GLD/Specif/DevVpt.h"
#include "GLD/GLD_Pub.h"
#include "MMG/CpaMmg.h"

static unsigned long GAM_PC_g_ulDisplayWidth, GAM_PC_g_ulDisplayHeight;

/* 0x00401390 */
void __cdecl GAM_PC_fn_vSetDisplaySize(unsigned long ulWidth,
                                        unsigned long ulHeight)
{
    GAM_PC_g_ulDisplayWidth  = ulWidth;
    GAM_PC_g_ulDisplayHeight = ulHeight;
}

/* 0x00401600 */
int GAM_PC_fn_bInitDisplayAndSync(void)
{
    if (GAM_PC_fn_vProbeDisplayBpp() == 0)
    {
        return 0;
    }
    GAM_PC_fn_vCreateSyncObjects();
    return 1;
}

static unsigned long GAM_PC_g_ulPendingCompan = 1;

static void *GAM_PC_g_a4_pfnEngineCallback[4];

static unsigned long GAM_PC_g_ulDebounce30s;

/* 0x00401110 */
void GAM_PC_fn_vChooseTheGoodInit(void)
{
    GAM_PC_g_ulPendingCompan = 1;

    GAM_PC_g_a4_pfnEngineCallback[1] = (void *)SND_PrintUsedStaticMemory;
    GAM_PC_g_a4_pfnEngineCallback[0] = (void *)SND_PrintUsedStaticMemory;
    GAM_PC_g_a4_pfnEngineCallback[3] = (void *)SND_PrintUsedStaticMemory;
    GAM_PC_g_a4_pfnEngineCallback[2] = (void *)SND_PrintUsedStaticMemory;

    GAM_PC_g_ulDebounce30s = timeGetTime();

    fn_vChooseTheGoodInit();

    GAM_PC_g_ulPendingCompan = 0;
}

/* 0x00401760 */
void GAM_PC_fn_vPostWindowCmd(unsigned short uwCmd)
{

    switch (uwCmd)
    {
        case 0x20:
            PostMessageA((HWND)(*g_hWnd), WM_QUIT, 0, 0);
            break;
        case 0x22:
            PostMessageA((HWND)(*g_hWnd), WM_USER, 0x22, 0);
            break;
        case 0x24:
            PostMessageA((HWND)(*g_hWnd), WM_USER, C_uiWinCm_RequestMessageBox, 0);
            break;
        case 0x25:
            PostMessageA((HWND)(*g_hWnd), WM_USER, 0x25, 0);
            break;
    }
}
