#include "GLI/GLD.h"
#include "GLI/Camera.h"
#include "GLI/Memory.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_types.h"
#include "MMG/MMG_pubaccess.h"
#include "MMG/MMG_alloc.h"
#include "ERM/CpaError.h"
#include "GLD/ErrGLD.h"
#include "TMR/TMR.h"
#include "GLI/cpu_timer.h"
#include "GLD/GLD_Pub.h"
#include "GLD/Specif/DevVpt.h"
#include "GAM/GAM_PC_DrawLock.h"
#include "GLI/Init_Gli_helpers.h"
#include "GLI/devinfo.h"
#include <string.h>
#include <stdlib.h>

static GLD_tdpstDevice g_pstGLDDevices[ C_NB_MAX_DEVICES ];

/* 0x0040CE40 */
BOOL GLD_bIsDeviceHandleValid(GLD_tdhDevice hDev)
{
    if (hDev >= 0 && hDev < C_NB_MAX_DEVICES) {
        return g_pstGLDDevices[hDev] != 0;
    }
    return FALSE;
}

static unsigned char g_ucGLDModuleId = C_ucModuleNotInitialized;

/* 0x0040CF20 */
BOOL GLD_bCreateDevice(GLD_tdstDeviceAttributes *pstDevAttrib, short *p_hDev)
{
    int            iInitOk;
    short          sScan;
    GLD_tdpstDevice pDevice;
    DWORD          ulTid;
    unsigned char  ucChannel;
    static  BOOL   bFirstTime = TRUE;

    if (pstDevAttrib->hNormalModeWnd == 0) { pstDevAttrib->hNormalModeWnd = pstDevAttrib->hFullScreenModeWnd; }
    if (pstDevAttrib->hFullScreenModeWnd == 0) { pstDevAttrib->hFullScreenModeWnd = pstDevAttrib->hNormalModeWnd; }

    if ( bFirstTime )
    {
        iInitOk = GLD_fn_bInitGLD();
        if (iInitOk == 0) {
            return 0;
        }
        bFirstTime = FALSE;
    }

    if (pstDevAttrib->bFullScreen != 0) {
        for (sScan = 0; sScan < C_NB_MAX_DEVICES; sScan++) {
            GLD_tdstDevice *p_stExistingDev = g_pstGLDDevices[sScan];
            if (p_stExistingDev != NULL &&
                p_stExistingDev->stDevAttrib.bFullScreen != 0) {
                pstDevAttrib->bFullScreen = 0;
                break;
            }
        }
    }

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    pDevice = (GLD_tdpstDevice)fn_p_vGenAlloc(sizeof(GLD_tdstDevice), Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));

    memset(pDevice, 0, sizeof(GLD_tdstDevice));

    pstDevAttrib->dwWidth  = pstDevAttrib->dwFullScreenModeX;
    pstDevAttrib->dwHeight = pstDevAttrib->dwFullScreenModeY;

    {
        GLD_PC_lFindFreeDeviceHandle(p_hDev);
    }

    g_pstGLDDevices[*p_hDev] = pDevice;

    pstDevAttrib->xInvPixelDimensionX = 0.0003125f;
    pstDevAttrib->xInvPixelDimensionY = 0.0003125f;
    pstDevAttrib->p_cVirtualScreen    = NULL;
    pstDevAttrib->lPitch              = -1;

    memcpy(&pDevice->stDevAttrib, pstDevAttrib, sizeof(GLD_tdstDeviceAttributes));

    pDevice->lWriteInProgress   = 0;
    pDevice->a7_dwPCReserved[6] = 0;

    return 1;
}

/* 0x0040D020 */
long __cdecl GLD_PC_lFindFreeDeviceHandle(short *p_hDev)
{
    short sSlot;

    for (sSlot = 0; sSlot < C_NB_MAX_DEVICES; sSlot++) {
        if (g_pstGLDDevices[sSlot] == NULL) {
            *p_hDev = sSlot;
            return 1;
        }
    }
    *p_hDev = -1;
    return 0;
}

/* 0x0040D510 */
BOOL GLD_bWriteToViewportFinished(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice   hDev;
    GLD_tdpstDevice p_stDev;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_PC_pGetDevice(hDev);
    p_stDev->lWriteInProgress = 0;
    return TRUE;
}

static unsigned short GLD_PC_s_wTimerHandle = 0xBEEFu;

static float         GLD_PC_s_xTickToMsScale;

static unsigned long GLD_PC_s_ulSmoothWaitFrames;

static unsigned long GLD_PC_s_bSmoothWaitArmed;

/* 0x0040D540 */
void __cdecl GLD_PC_fn_vRestartFrameTimer(void)
{
    if (GLD_PC_s_wTimerHandle == 0xBEEFu) {
        unsigned long ulFrequency;

        GLD_PC_s_wTimerHandle = TMR_fn_wCreateTimer(1);
        TMR_fn_wGetTimerFrequency(GLD_PC_s_wTimerHandle, &ulFrequency);

        GLD_PC_s_xTickToMsScale = 1000.0f / (float)ulFrequency;
    }

    GLD_PC_s_ulSmoothWaitFrames = 0;
    GLD_PC_s_bSmoothWaitArmed = 0;
    TMR_fn_wResetTimer((short)GLD_PC_s_wTimerHandle);
    TMR_fn_wStartTimer((short)GLD_PC_s_wTimerHandle);
}

static unsigned long GLD_PC_g_bSwapingDevice;
static unsigned long GLD_PC_g_bBlockSwaping;

/* 0x0040D750 */
BOOL GLD_bDeleteDevice(short hDev)
{
    GLD_tdpstDevice pDevice;
    GLD_tdhViewport hVP;

    pDevice = GLD_PC_pGetDevice(hDev);

    if (GLD_PC_g_bSwapingDevice == 0) {
        for (hVP = 0; hVP < C_NB_MAX_VPT_IN_DEV; hVP++) {
            if (pDevice->pstViewports[hVP]) {
                memset(pDevice->pstViewports[hVP], 0xCC, sizeof(GLD_tdstViewport));
                pDevice->pstViewports[hVP] = NULL;
            }
        }
    }

    memset(pDevice, 0xCC, sizeof(GLD_tdstDevice));

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    fn_vGenFree(pDevice, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));

    g_pstGLDDevices[hDev] = NULL;
    return 1;
}

/* 0x0040CE70 */
GLD_tdstViewport * __cdecl GLD_pGetViewport(GLD_tdhDevice hDev, GLD_tdhViewport hOldVP)
{
    GLD_tdpstDevice p_stDevice = g_pstGLDDevices[hDev];
    return p_stDevice->pstViewports[hOldVP];
}

/* 0x0040CE90 */
GLD_tdstDevice * __cdecl GLD_pGetDevice(GLD_tdhDevice hDev)
{
    return g_pstGLDDevices[hDev];
}

/* 0x0040CEA0 */
BOOL GLD_bClearDevice(short hDev)
{
    return GLD_bClearDeviceWithChoice(*(unsigned long *)&hDev, 3);
}

BOOL GLD_bReleaseViewportAndDevice(GLD_tdhDevice hDev, GLD_tdhViewport hVP)
{
    GLD_bDeleteViewport(hDev, hVP);
    GLD_PC_g_bBlockSwaping = 1;
    while (GLD_PC_g_bSwapingDevice)
        ;
    GLD_bDeleteDevice(hDev);
    return TRUE;
}
