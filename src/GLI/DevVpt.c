














#include "GLI/GLD.h"
#include "GLI/Camera.h"
#include "GLI/Memory.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/Specif/PC_DevVpt.h"
#include "GAM.h"
#include "MMG/CpaMmg.h"
#include "ERM/CpaError.h"
#include "GLD/ErrGLD.h"
#include "TMR/TMR.h"
#include "TMR/TimerPrv.h"

#include "GLD/GLD_Pub.h"
#include "GLD/Specif/DevVpt.h"
#include "GLD/Specif/MacroGLD.h"
#include "GAM/Specif/PC_DrawLock.h"
#include "GLI/Specif/PC_DisplayMode.h"



GLD_tdpstDevice g_pstGLDDevices[ C_NB_MAX_DEVICES ];






unsigned char g_ucGLDModuleId = C_ucModuleNotInitialized;










static unsigned short GLD_gs_wTimerForSmoothSyncro = 0xBEEFu;















unsigned long        GLD_RenderingCounter = 0;
static unsigned long g_bGLDSwapInProgress = 0;
static unsigned long g_bGLDBlockSwaping = 0;
unsigned long        GLI_g_ulFrameLength = 0;
static unsigned long GLD_PC_s_ulBackgroundColor = 0;
static unsigned char g_ucDftSynchro = 0;
static float         GLD_g_fTimerRatio = 0;
static unsigned long GLD_PC_s_bSmoothWaitArmed = 0;
static unsigned long GLD_PC_s_ulSmoothWaitFrames = 0;




#include "GLI/Specif/PC_DevInfo.h"





static unsigned char g_ucSynchroLowLimit = 70;
















#include <string.h>
#include <stdlib.h>

































































































static BOOL     fn_bGetVPHandle( GLD_tdhDevice, GLD_tdhViewport * );


void __cdecl GLD_vCloseErr(void);

/* 0x0040CDA0 */
long __cdecl GLD_fn_bInitGLD(void)
{
    int           iSlot;
    GLD_tdpstDevice *ppDeviceTable;


    Erm_fn_vSetCallBackForExit(GLD_vCloseErr);


    if (g_ucGLDModuleId == C_ucModuleNotInitialized) {
        g_ucGLDModuleId = Erm_fn_ucInitErrMsg();
    }


    Mmg_fn_v_InitMmg(g_ucGLDModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, 0);


    ppDeviceTable = g_pstGLDDevices;
    for (iSlot = 0; iSlot < C_NB_MAX_DEVICES; iSlot++) {
        ppDeviceTable[iSlot] = NULL;
    }


    if ((short)TMR_fn_wInitLibrary() == C_wTimerError) {
        Erm_M_UpdateLastError(GLD, C_ucErmDefaultChannel, E_uwGLD_CD_InitTimerLibFailed, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, _szPersonalMsg_);
        return 0;
    }

    GLD_PC_fn_vRestartFrameTimer();
    return 1;
}


































/* 0x0040CE40 */
BOOL GLD_bIsDeviceHandleValid(GLD_tdhDevice hDev)
{
    if (hDev >= 0 && hDev < C_NB_MAX_DEVICES) {
        return g_pstGLDDevices[hDev] != 0;
    }
    return FALSE;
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


/* 0x0040CF20 */
BOOL GLD_bCreateDevice(GLD_tdstDeviceAttributes *pstDevAttrib, short *p_hDev)
{
    short          sScan;
    GLD_tdpstDevice pDevice;
    DWORD          ulTid;
    unsigned char  ucChannel;
    static  BOOL   bFirstTime = TRUE;



    if (pstDevAttrib->hNormalModeWnd == 0) { pstDevAttrib->hNormalModeWnd = pstDevAttrib->hFullScreenModeWnd; }
    if (pstDevAttrib->hFullScreenModeWnd == 0) { pstDevAttrib->hFullScreenModeWnd = pstDevAttrib->hNormalModeWnd; }

    if ( bFirstTime )
    {
        if ( !GLD_fn_bInitGLD() )
            return FALSE;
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



BOOL GLD_bGetDeviceAttributes(GLD_tdhDevice hDev, GLD_tdpstDeviceAttributes pstDevAttrib)
{
    GLD_tdpstDevice p_stDev;

    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);
    p_stDev = GLD_pGetDevice(hDev);
    if (p_stDev == NULL) {
        return 0;
    }
    memcpy(pstDevAttrib, &p_stDev->stDevAttrib, sizeof(GLD_tdstDeviceAttributes));
    g_bGLDBlockSwaping = 0;
    return 1;
}

/* 0x0040D510 */
BOOL GLD_bWriteToViewportFinished(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice   hDev;
    GLD_tdpstDevice p_stDev;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    p_stDev->lWriteInProgress = 0;
    return TRUE;
}


#include "GLD/GLD_Pu1.h"

/* 0x0040D540 */
void __cdecl GLD_PC_fn_vRestartFrameTimer(void)
{
    if (GLD_gs_wTimerForSmoothSyncro == 0xBEEFu) {
        unsigned long ulFrequency;

        GLD_gs_wTimerForSmoothSyncro = TMR_fn_wCreateTimer(1);
        TMR_fn_wGetTimerFrequency(GLD_gs_wTimerForSmoothSyncro, &ulFrequency);



        GLD_g_fTimerRatio = 1000.0f / (float)ulFrequency;
    }

    GLD_PC_s_ulSmoothWaitFrames = 0;
    GLD_PC_s_bSmoothWaitArmed = 0;
    TMR_fn_wResetTimer((short)GLD_gs_wTimerForSmoothSyncro);
    TMR_fn_wStartTimer((short)GLD_gs_wTimerForSmoothSyncro);
}


/* 0x0040D750 */
BOOL GLD_bDeleteDevice(short hDev)
{
    GLD_tdpstDevice pDevice;
    GLD_tdhViewport hVP;

    pDevice = GLD_pGetDevice(hDev);


    if (g_bGLDSwapInProgress == 0) {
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


unsigned long __cdecl GLI_fn_lIsFullScreenMode(void);

unsigned long __cdecl GLI_fn_lDisplayModeWidth(void);

unsigned long __cdecl GLI_fn_lDisplayModeHeight(void);



BOOL GLD_bGiveSpecificAttributesToViewport(GLD_tdhDevice hNotUsed,
                                                    GLD_tdhViewport hVP,
                                                    void          *p_vSpecAttrib)
{
    GLD_tdhDevice   hDev;
    GLD_tdhViewport hOldVP;
    GLD_tdpstViewport pstView;

    hDev = M_GLD_ParentDeviceHandle(hVP);



    hOldVP = M_GLD_OldViewportHandle(hVP);
    pstView = (GLD_tdpstViewport)GLD_pGetViewport(hDev, hOldVP);
    pstView->stViewAttrib.p_vSpecificToXD = p_vSpecAttrib;

    return 1;
}


BOOL GLD_bReleaseViewportAndDevice(GLD_tdhDevice hDev, GLD_tdhViewport hVP)
{
    GLD_bDeleteViewport(hDev, hVP);
    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress)
        ;
    GLD_bDeleteDevice(hDev);
    return TRUE;
}
