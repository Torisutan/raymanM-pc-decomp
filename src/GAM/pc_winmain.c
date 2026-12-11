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

#include "GLI/GLD.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GLI/ui_state.h"
#include "SND/sound3D.h"
#include "GAM/GameEng.h"

/* 0x004010F0 */
void GAM_PC_fn_vEngineThreadExit(void)
{
    GAM_PC_fn_vPostWindowCmd(0x20);
    SetEvent(GAM_PC_g_hEngineEventIsDead);
    Sleep(INFINITE);
}

/* 0x00401160 */
int GAM_PC_fn_bExitEventOrEndOfGame(void)
{

    if (WaitForSingleObject(GAM_PC_g_hEngineEventExit, 0) == WAIT_OBJECT_0)
    {
        return 1;
    }
    return GAM_fn_bIsStoppingProgram() & 0xFF;
}

/* 0x00401190 */
int GAM_PC_fn_bExitEventOrEndOfOneStep(void)
{

    if (WaitForSingleObject(GAM_PC_g_hEngineEventExit, 0) == WAIT_OBJECT_0)
    {

        fn_vChangeEngineMode(E_EM_ModeStoppingProgram);
        return 1;
    }
    return GAM_fn_bIsDesInitMode() & 0xFF;
}

/* 0x00401290 */
void GAM_PC_fn_vOpenEngineEvents(void)
{
    GAM_PC_g_hEngineEventExeFrame = OpenEventA(EVENT_ALL_ACCESS, TRUE, "EXEFRAMEEVT");
    GAM_PC_g_hEngineEventExit     = OpenEventA(EVENT_ALL_ACCESS, TRUE, "EXITEVT");
    GAM_PC_g_hEngineEventIsDead   = OpenEventA(EVENT_ALL_ACCESS, TRUE, "ISDEADEVT");
    GAM_PC_g_hEngineEventIsPaused = OpenEventA(EVENT_ALL_ACCESS, TRUE, "ISPAUSEDEVT");
    GAM_g_ulQuitFlag = 1;

}

/* 0x00401300 */
int __cdecl GAM_PC_fn_bAreBothEventsIdle(void)
{
    HANDLE h[2];
    h[0] = GAM_PC_g_hEngineEventExeFrame;
    h[1] = GAM_PC_g_hEngineEventExit;
    return WaitForMultipleObjects(2, h, FALSE, 0) == WAIT_TIMEOUT;
}

/* 0x00401340 */
void __cdecl GAM_PC_fn_vWaitForEitherEngineEvent(void)
{

    HANDLE h[2];
    h[0] = GAM_PC_g_hEngineEventExeFrame;
    h[1] = GAM_PC_g_hEngineEventExit;
    WaitForMultipleObjects(2, h, FALSE, INFINITE);
}

/* 0x004014E0 */
void GAM_PC_fn_vGetAppContext(unsigned long *p_aContext)
{
    p_aContext[0] = (unsigned long)(GAM_PC_g_hInstance);
    p_aContext[1] = (unsigned long)(*g_hWnd);
    p_aContext[2] = 0;
}

/* 0x00401620 */
void GAM_PC_fn_vCreateEngineThread(void)
{
    DWORD  ulThreadId;
    HANDLE hThread;

    hThread = CreateThread(NULL,
                           0,
                           GAM_PC_fn_ulEngineThreadProc,
                           NULL,
                           0,
                           &ulThreadId);
    GAM_PC_g_hEngineThread = hThread;
    SetThreadPriority(hThread, 0x80);
}

static GLD_tdhDevice                   g_hDeviceHandle;

/* 0x004010B0 */
void GAM_PC_fn_vClearAndFlipDevice(void)
{

    GLD_bClearDevice(g_hDeviceHandle);
    GLD_bFlipDeviceWithSynchro(g_hDeviceHandle, C_NoSynchro);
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

static HANDLE GAM_PC_g_hSemDraw, GAM_PC_g_hEventMsgBox, GAM_PC_g_hEventExeFrame,
              GAM_PC_g_hEventExit, GAM_PC_g_hEventIsDead, GAM_PC_g_hEventIsPaused;

/* 0x00401530 */
void GAM_PC_fn_vCreateSyncObjects(void)
{
    GAM_PC_g_hSemDraw       = CreateSemaphoreA(NULL, 1, 1, "DRAWSEM");
    GAM_PC_g_hEventMsgBox   = CreateEventA(NULL, TRUE, FALSE, "MSGBOX");
    GAM_PC_g_hEventExeFrame = CreateEventA(NULL, TRUE, TRUE,  "EXEFRAMEEVT");
    GAM_PC_g_hEventExit     = CreateEventA(NULL, TRUE, FALSE, "EXITEVT");
    GAM_PC_g_hEventIsDead   = CreateEventA(NULL, TRUE, FALSE, "ISDEADEVT");
    GAM_PC_g_hEventIsPaused = CreateEventA(NULL, TRUE, FALSE, "ISPAUSEDEVT");
}

static int GAM_PC_g_bDesktopNot16Bpp;

/* 0x004015B0 */
unsigned long GAM_PC_fn_vProbeDisplayBpp(void)
{
    HDC hdc = GetDC(NULL);
    int iPlanes = GetDeviceCaps(hdc, PLANES);
    int iBits = iPlanes * GetDeviceCaps(hdc, BITSPIXEL);
    ReleaseDC(NULL, hdc);
    GAM_PC_g_bDesktopNot16Bpp = (iBits != 16);
    return 1;
}

/* 0x004016A0 */
void GAM_PC_fn_vKillEngineThreadAfterExit(void)
{
    WaitForSingleObject(GAM_PC_g_hEventIsDead, INFINITE);
    TerminateThread(GAM_PC_g_hEngineThread, 0);
}

/* 0x004016C0 */
void GAM_PC_fn_vResumeEngineThread(void)
{
    GAM_PC_fn_vEngineEventControl(2);
    ResumeThread       (GAM_PC_g_hEngineThread);
    WaitForSingleObject(GAM_PC_g_hEventIsPaused, 200);
}

/* 0x004016F0 */
void GAM_PC_fn_vEngineEventControl(unsigned short uwCmd)
{
    switch (uwCmd)
    {
        case 1:
            ResetEvent(GAM_PC_g_hEventExeFrame);
            SetEvent  (GAM_PC_g_hEventExit);
            break;
        case 2:
            ResetEvent(GAM_PC_g_hEventExeFrame);
            break;
        case 3:
            SetEvent  (GAM_PC_g_hEventExeFrame);
            break;
        case 4:
            PulseEvent(GAM_PC_g_hEventExeFrame);
            break;
    }
}

static GLD_tdhViewport                 g_hViewport;

/* 0x00401CA0 */
unsigned long GAM_PC_fn_ulStopEngineAndReleaseDisplay(void)
{

    fn_vChangeEngineMode(2);

    GLD_bReleaseViewportAndDevice(g_hDeviceHandle,
                                  g_hViewport);
    fn_vDesinitEngineWhenLeaveApplication();
    return 0;
}

static unsigned long GAM_PC_g_ulPausePending = 1;

/* 0x00401DB0 */
int GAM_PC_fn_vHandleWmPowerBroadcast(WPARAM wParam, LPARAM lParam,
                                      LRESULT *p_lResult)
{
    (void)wParam;

    switch (lParam)
    {
        case 0:
        case 1:
            *p_lResult = 1;
            return 1;

        case 2:
        case 3:
        case 9:
        case 10:
        case PBT_APMOEMEVENT:
            break;

        case 4:
        case 5:
            if (GAM_PC_g_ulPausePending != 0 &&
                GAM_PC_g_hEngineThread != INVALID_HANDLE_VALUE)
            {
                WaitForSingleObject(GAM_PC_g_hSemDraw, INFINITE);
                SND_fn_vPauseSound();
                SuspendThread(GAM_PC_g_hEngineThread);
                ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
            }
            *p_lResult = 1;
            return 1;

        case 6:
        case 7:
        case 8:
            if (GAM_PC_g_ulPausePending != 0 &&
                GAM_PC_g_hEngineThread != INVALID_HANDLE_VALUE)
            {
                ResumeThread(GAM_PC_g_hEngineThread);
                SND_fn_vResumeSound();
            }
            *p_lResult = 1;
            return 1;

        default:
            *p_lResult = 0x424D5144;
    }
    return 1;
}
