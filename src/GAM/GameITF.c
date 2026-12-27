#include "acp_base.h"
#include "GAM/Specif/PC_WinMain.h"
#include <pbt.h>
#include "GAM/Specif/PC_Globals.h"
#include "GAM.h"
#include "GAM/Specif/PC_GameITF.h"
#include "GAM/Initeng.h"
#include "GLI.h"
#include "GLI/Camera.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "ERM/CpaError.h"
#include "SND/SND.h"

#include "SND/sndmem.h"

#  define GAM_PC_SZ_WNDCLASS  "Rayman2"
#  define GAM_PC_SZ_WNDTITLE  "Rayman II"

#include "MMG/ErrMmg.h"
#include "MMG/Specif/PC_Init.h"

#include "GLI/Init_Gli.h"

#include "GLI/GLD.h"

#include "GLI/Specif/PC_DisplayMode.h"
#include "r2common.h"

#ifndef USE_SDL
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

#ifdef WIN32
#include <io.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HINSTANCE GAM_PC_g_hInstance = (HINSTANCE)-1;

HANDLE GAM_PC_g_hSemDraw, GAM_PC_g_hEventMsgBox, GAM_PC_g_hEventExeFrame,
       GAM_PC_g_hEventExit, GAM_PC_g_hEventIsDead, GAM_PC_g_hEventIsPaused;

#define GAM_PC_SZ_PAUSE_TITLE    "Rayman2 - pause"

HANDLE g_hWnd_storage = (HANDLE)-1;

HANDLE GAM_PC_g_hEngineThread = INVALID_HANDLE_VALUE;

HANDLE GAM_PC_g_hEngineEventExeFrame, GAM_PC_g_hEngineEventExit,
       GAM_PC_g_hEngineEventIsDead, GAM_PC_g_hEngineEventIsPaused;

unsigned long g_ulDeviceWidth,g_ulDeviceHeight;

unsigned long GAM_g_ulQuitFlag = 0;

unsigned long GAM_PC_g_ulMainThreadId = 0;

static int GAM_PC_g_bDesktopNot16Bpp = 0;

static unsigned long GAM_PC_g_ulPauseFlag = 1;
static unsigned long GAM_PC_g_ulPausePending = 1;

static unsigned long GAM_PC_g_ulPauseFlagMirror = 0;
static unsigned long GAM_PC_g_ulDebounce2s = 0;
static unsigned long GAM_PC_g_ulDebounce30s = 0;

static unsigned long GAM_PC_g_ulHwndGoneFlag = 0;

static unsigned long GAM_PC_g_ulNoPauseThisTime = 0;

static unsigned long GAM_PC_g_ulPendingCompan = 1;

unsigned long GAM_PC_g_bDisplayFullScreen;

GLI_tdstSpecificAttributesFor3D g_Attributes3D;
GLD_tdhViewport                 g_hViewport;
GLD_tdhDevice                   g_hDeviceHandle;

#include "GLI/Specif/PC_Globals.h"
#include "VIG/Specif/PC_Vignette.h"

#include "SND/sound3D.h"

#include "GAM/GameEng.h"

void *GAM_PC_g_a4_pfnEngineCallback[4];

extern void FUN_00402EA0();
extern unsigned char g_ucErmModuleId, g_ucMmgModuleId;
extern unsigned long FUN_0040D7F0(void);
void FUN_004083F0(GLD_tdhDevice hDevice);
void FUN_0040BFA0(void);
void FUN_0040BFD0(void);
void FUN_0040F560(void);
void FUN_0042B910(long lParam);
void FUN_0042BAC0(long lParam);
void FUN_0040E460(void);
void FUN_0040E4A0(void);
void GLI_vReloadTextures(void);
void fn_vInitEngineWhenInitApplication(void);
void GAM_PC_fn_vPauseHandshake(void);
void FUN_00401480(void);
void FUN_00401400(void);
void *FUN_004013E0(void);
unsigned long GAM_PC_fn_ulDispatchWmActivate(void);
unsigned char GAM_PC_g_bClipCursor = 0;
char GAM_PC_g_szWindowTitle[256];
char GAM_PC_g_szRestoreTitle[256];
char GAM_PC_g_szPauseTitle[256];

extern void FUN_00402EA0();
extern unsigned char g_ucErmModuleId, g_ucMmgModuleId;
extern unsigned long FUN_0040D7F0(void);
void FUN_004083F0(GLD_tdhDevice hDevice);
void FUN_0040BFA0(void);
void FUN_0040BFD0(void);
void FUN_0040F560(void);
void FUN_0042B910(long lParam);
void FUN_0042BAC0(long lParam);
void FUN_0040E460(void);
void FUN_0040E4A0(void);
void GLI_vReloadTextures(void);
void fn_vInitEngineWhenInitApplication(void);
void GAM_PC_fn_vPauseHandshake(void);
void FUN_00401480(void);
void FUN_00401400(void);
void *fn_hGetDrawSemaphore(void);
GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
void *FUN_004013E0(void);
unsigned long GAM_PC_fn_ulDispatchWmActivate(void);
unsigned char GAM_PC_g_bClipCursor;
char GAM_PC_g_szWindowTitle[256];
char GAM_PC_g_szRestoreTitle[256];
char GAM_PC_g_szPauseTitle[256];

void GAM_PC_fn_vInitModulesWhenInitApplication(void)
{
    char szPath[256];
    char szDirectory[256];
    long i;

    if (g_ucErmModuleId == C_ucModuleNotInitialized)
        g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    if (g_ucMmgModuleId == C_ucModuleNotInitialized)
        g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    GetModuleFileNameA(NULL, szPath, 255);
    for (i = strlen(szPath); i >= 0 && szPath[i] != '\\'; i--)
        ;
    strncpy(szDirectory, szPath, i);
    szDirectory[i] = 0;
    SetCurrentDirectoryA(szDirectory);
    GMT_fn_vInitFor3DOS();
    fn_vInitEngineWhenInitApplication();
}

void GAM_PC_fn_vOpenEngineEventsForwarder(void)
{
    GAM_PC_fn_vOpenEngineEvents();
}

void GAM_PC_fn_vChooseTheGoodDesInit(void)
{
    fn_vChooseTheGoodDesInit();
}

void GAM_PC_fn_vOneTrameWithPauseHandshake(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    GAM_PC_fn_vPauseHandshake();
    fn_vOneTrame();
}

void __cdecl GLI_FatalExitOrSleep(void)
{

    if (GAM_PC_g_hEngineThread != INVALID_HANDLE_VALUE) {
        if (GLI_xIsGliInit() != 0) {
            GLI_vCloseGli();
        }
        SND_fn_vReleaseDriverSound();
        GAM_PC_fn_vPostWindowCmd(0x20);
        SetEvent(GAM_PC_g_hEngineEventIsDead);
        Sleep(INFINITE);
        return;
    }
    exit(-2);
}

void fn_uiEngineMainLoop(void)
{
    FUN_00402EA0();
    while (GAM_PC_fn_bExitEventOrEndOfGame() == 0)
    {
        GAM_PC_fn_vChooseTheGoodInit();
        FUN_00402EA0();
        while (GAM_PC_fn_bExitEventOrEndOfOneStep() == 0)
            GAM_PC_fn_vOneTrameWithPauseHandshake();
        FUN_00402EA0();
        GAM_PC_fn_vChooseTheGoodDesInit();
    }
    GAM_PC_fn_vEngineThreadExit();
}

unsigned long GAM_PC_fn_ulGetQuitFlag(void)
{
    return GAM_g_ulQuitFlag;
}

GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue)
{
    return g_hDeviceHandle;
}

char *__cdecl GAM_PC_fn_szGetCmdLine(void)
{
    return GAM_g_szCmdLine;
}

unsigned long GAM_PC_fn_ulGetDisplayWidth(void)
{
    return g_ulDeviceWidth;
}

unsigned long GAM_PC_fn_ulGetDisplayHeight(void)
{
    return g_ulDeviceHeight;
}

void __cdecl GAM_PC_fn_vSetDisplayFullScreen(unsigned long bFullScreen)
{
    GAM_PC_g_bDisplayFullScreen = bFullScreen;
}

void *FUN_004013E0(void)
{
    return GAM_fn_hGetWindowHandle();
}

void FUN_004013F0(void)
{
    GAM_PC_g_bClipCursor = 1;
}

void FUN_00401400(void)
{
    RECT stWindow;
    RECT stClient;
    RECT stClip;

    if (GAM_PC_g_bClipCursor)
    {
        GetWindowRect((HWND)FUN_004013E0(), &stWindow);
        GetClientRect((HWND)FUN_004013E0(), &stClient);
        stClip.left = stWindow.left + 5;
        stClip.top = stWindow.bottom - stClient.bottom;
        stClip.right = stClip.left + stClient.right - 5;
        stClip.bottom = stClip.top + stClient.bottom - 5;
        ClipCursor(&stClip);
        ShowCursor(FALSE);
    }
}

void FUN_00401480(void)
{
    ClipCursor(NULL);
    ShowCursor(TRUE);
}

void GAM_PC_fn_vPauseHandshake(void)
{
    if (GAM_PC_fn_bAreBothEventsIdle() != 0)
    {
        SetEvent(GAM_PC_g_hEngineEventIsPaused);
        fn_vSetEngineInPaused();
        GAM_PC_fn_vWaitForEitherEngineEvent();
        fn_vResetEngineFromPaused();
        ResetEvent(GAM_PC_g_hEngineEventIsPaused);
    }
}

void *fn_hGetDrawSemaphore(void)
{
    return GAM_PC_g_hSemDraw;
}

HINSTANCE GAM_PC_fn_hGetAppInstance(void)
{
    return GAM_PC_g_hInstance;
}

void *GAM_fn_hGetWindowHandle(void)
{
    return (void *)*g_hWnd;
}

DWORD WINAPI GAM_PC_fn_ulEngineThreadProc(LPVOID lpParameter)
{
    fn_uiEngineMainLoop();
    return 0;
}

void GAM_PC_fn_vSignalEngineAndPostQuit(void)
{

    unsigned long *p_ulPausePending = &GAM_PC_g_ulPausePending;

    DWORD ulWait;

    *p_ulPausePending = 0;
    GAM_PC_fn_vEngineEventControl(1);
    ulWait = WaitForSingleObject(GAM_PC_g_hEventIsDead, 0);
    if (ulWait == WAIT_OBJECT_0)
    {
        PostMessageA((HWND)(*g_hWnd), WM_QUIT, 0, 0);
    }
}

extern void __cdecl MAIN_fn_vSetDeviceWidth(unsigned long ulWidth, unsigned long ulHeight);

unsigned long __cdecl GAM_PC_fn_vEnterPauseOnDeactivate(int iReDispatch)
{
    HWND hWnd;

    if (GAM_PC_g_ulPausePending == 0)
        return 0;
    if (timeGetTime() - GAM_PC_g_ulDebounce2s < 2000)
        return 1;
    GAM_PC_fn_vResumeEngineThread();
    GAM_PC_g_ulPausePending = 0;
    GAM_PC_g_ulPauseFlagMirror = GAM_PC_g_ulPauseFlag;
    hWnd = (HWND)(*g_hWnd);
    g_stEngineStructure.eInputMode = 1;
    if (hWnd != NULL)
    {
        SetWindowTextA(hWnd, GAM_PC_g_szPauseTitle);
        UpdateWindow(hWnd);
    }
    FUN_0040BFA0();
    FUN_00401480();
    return 0;
}

extern void FUN_00402EA0();
extern unsigned char g_ucErmModuleId, g_ucMmgModuleId;
extern unsigned long FUN_0040D7F0(void);
void FUN_004083F0(GLD_tdhDevice hDevice);
void FUN_0040BFA0(void);
void FUN_0040BFD0(void);
void FUN_0040F560(void);
void FUN_0042B910(long lParam);
void FUN_0042BAC0(long lParam);
void FUN_0040E460(void);
void SHW_fn_vInitShadow(GLD_tdhDevice hDevice, short xParam);
void FUN_0040E4A0(void);
void GLI_vReloadTextures(void);
void fn_vInitEngineWhenInitApplication(void);
void GAM_PC_fn_vPauseHandshake(void);
void FUN_00401480(void);
void FUN_00401400(void);
void *fn_hGetDrawSemaphore(void);
GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
void *FUN_004013E0(void);
unsigned long GAM_PC_fn_ulDispatchWmActivate(void);
unsigned char GAM_PC_g_bClipCursor;
char GAM_PC_g_szWindowTitle[256];
char GAM_PC_g_szRestoreTitle[256];
char GAM_PC_g_szPauseTitle[256];

int GAM_PC_fn_vRestoreEngineOnActivate(void)
{
    HWND hWnd;

    if (GAM_PC_g_ulPausePending == 0 && (hWnd = (HWND)(*g_hWnd)) != NULL)
    {
        SetWindowTextA(hWnd, GAM_PC_g_szRestoreTitle);
        UpdateWindow(hWnd);
        if (GAM_PC_g_hEngineThread != INVALID_HANDLE_VALUE)
        {
            GAM_PC_g_ulPausePending = 1;
            if (GAM_PC_g_ulPauseFlagMirror != 0)
            {
                if (WaitForSingleObject(GAM_PC_g_hSemDraw, 500) == WAIT_TIMEOUT)
                    return 0;
                FUN_0040E4A0();
                FUN_004083F0(g_stEngineStructure.hGLDDevice);
                VIG_fn_vFreeVignette();
                FUN_0040F560();
                GLI_vCloseGli();
                GLI_xInitGli();
                SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 0);
                FUN_0040BFD0();
                FUN_0042B910(0);
                FUN_0042BAC0(0);
                FUN_0042B910(1);
                FUN_0042BAC0(1);
                FUN_0040E460();
                GLI_vReloadTextures();
                switch (fn_eGetEngineMode())
                {
                case 1:
                case 3:
                case 5:
                    VIG_fn_vRefreshActualVignette();
                    break;
                }
                ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
            }
            g_stEngineStructure.eInputMode = 0;
            SetWindowTextA(hWnd, GAM_PC_g_szWindowTitle);
            UpdateWindow(hWnd);
            FUN_00401400();
            GAM_PC_fn_vEngineEventControl(3);
            GAM_PC_g_ulDebounce2s = timeGetTime();
        }
    }
    return 0;
}

unsigned long GAM_PC_fn_ulDispatchWmActivate(void)
{
    HWND hWnd;
    int iIdle;
    RECT stDesktop;

    if (GLI_xIsGliInit() == 0)
        return 0;
    FUN_0040D7F0();
    hWnd = (HWND)(*g_hWnd);
    if (GAM_PC_g_ulPauseFlag != 0)
    {
        WaitForSingleObject(GAM_PC_g_hSemDraw, 500);
        iIdle = GAM_PC_fn_bAreBothEventsIdle();
        if (iIdle == 0)
        {
            GAM_PC_fn_vResumeEngineThread();
            SetWindowTextA(hWnd, GAM_PC_g_szRestoreTitle);
            UpdateWindow(hWnd);
        }
        GLD_bSwapDeviceMode(g_hDeviceHandle, 1);
        GAM_PC_g_ulPauseFlag = 0;
        if (fn_eGetEngineMode() != EM_ModeStoppingProgram)
            GAM_fn_vActualizeAllGameViewportSize();
        ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
        if (iIdle == 0)
        {
            GAM_PC_fn_vEngineEventControl(3);
            SetWindowTextA(hWnd, GAM_PC_g_szWindowTitle);
            UpdateWindow(hWnd);
        }
        GetWindowRect(GetDesktopWindow(), &stDesktop);
        MoveWindow((HWND)(*g_hWnd), (stDesktop.right - (long)GLI_fn_lDisplayModeWidth()) / 2, (stDesktop.bottom - (long)GLI_fn_lDisplayModeHeight()) / 2,
            GLI_fn_lDisplayModeWidth() + 12, GLI_fn_lDisplayModeHeight() + 32, TRUE);
    }
    else
    {
        if (IsIconic(hWnd))
            DefWindowProcA(hWnd, WM_SYSCOMMAND, SC_RESTORE, 0);
        WaitForSingleObject(GAM_PC_g_hSemDraw, 500);
        iIdle = GAM_PC_fn_bAreBothEventsIdle();
        if (iIdle == 0)
        {
            GAM_PC_fn_vResumeEngineThread();
            SetWindowTextA(hWnd, GAM_PC_g_szRestoreTitle);
            UpdateWindow(hWnd);
        }
        GAM_PC_g_ulPauseFlag = 1;
        GLD_bSwapToWindowedMode(g_hDeviceHandle, 1);
        ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
        if (iIdle == 0)
        {
            GAM_PC_fn_vEngineEventControl(3);
            SetWindowTextA(hWnd, GAM_PC_g_szWindowTitle);
            UpdateWindow(hWnd);
        }
    }
    return 0;
}

void FUN_00401B70(void)
{
    HWND hWnd;
    int iIdle;

    if (GLI_xIsGliInit() != 0 && GAM_PC_g_ulPauseFlag == 0 && (hWnd = (HWND)(*g_hWnd)) != NULL)
    {
        iIdle = GAM_PC_fn_bAreBothEventsIdle();
        if (iIdle == 0)
        {
            GAM_PC_fn_vResumeEngineThread();
            SetWindowTextA(hWnd, GAM_PC_g_szRestoreTitle);
            UpdateWindow(hWnd);
        }
        if (WaitForSingleObject(GAM_PC_g_hSemDraw, 500) == WAIT_OBJECT_0)
        {
            FUN_00402EA0();
            ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
        }
        if (iIdle == 0)
        {
            GAM_PC_fn_vEngineEventControl(3);
            SetWindowTextA(hWnd, GAM_PC_g_szWindowTitle);
            UpdateWindow(hWnd);
        }
    }
}

void GAM_PC_fn_vResumeAfterFocusReturn(void)
{

    int iInitialPoll;
    int iIdle;

    if (GLI_xIsGliInit() == 0 || GAM_PC_g_ulPauseFlag == 0
        || GAM_PC_g_ulPausePending == 0)
    {
        return;
    }

    iInitialPoll = GAM_PC_fn_bAreBothEventsIdle();
    if (iInitialPoll == 0)
    {
        GAM_PC_fn_vResumeEngineThread();
        for (iIdle = GAM_PC_fn_bAreBothEventsIdle(); iIdle == 0; iIdle = GAM_PC_fn_bAreBothEventsIdle())
        {

        }
    }

    if (WaitForSingleObject(GAM_PC_g_hSemDraw, 500) == WAIT_OBJECT_0)
    {
        GLI_PC_fn_bApplyDeferredMode();
        MAIN_fn_vSetDeviceWidth(GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight());
        ReleaseSemaphore(GAM_PC_g_hSemDraw, 1, NULL);
    }

    if (iInitialPoll == 0)
    {
        GAM_PC_fn_vEngineEventControl(3);
    }
}

int GAM_PC_fn_vDispatchWmUser(WPARAM wParam, LPARAM lParam)
{
    int uRet = 0;

    switch (wParam)
    {
    case 0x21:
    {
        HWND hWnd = (HWND)(*g_hWnd);

        SetWindowTextA(hWnd, (LPCSTR)lParam);
        UpdateWindow(hWnd);
        return 1;
    }
    case C_uiWinCm_RequestMessageBox:
    {
        DWORD ulSavePendingCompan = GAM_PC_g_ulPendingCompan;
        HWND hWnd = (HWND)(*g_hWnd);
        tdstMsgBox *p_stRequest;

        GAM_PC_g_ulPendingCompan = 0;
        ShowCursor(TRUE);
        GAM_PC_fn_vEnterPauseOnDeactivate(1);
        p_stRequest = (tdstMsgBox *)lParam;
        GAM_PC_g_ulNoPauseThisTime = 1;
        p_stRequest->iResult = MessageBoxA(hWnd, p_stRequest->szText, p_stRequest->szTitle, p_stRequest->uiStyle | MB_TOPMOST);
        GAM_PC_g_ulNoPauseThisTime = 0;
        ShowCursor(FALSE);
        GAM_PC_g_ulPendingCompan = ulSavePendingCompan;
        return 1;
    }
    case 0x22:
        if (GAM_PC_g_ulPauseFlag == 0 && GAM_PC_g_ulPausePending != 0)
            return (int)GAM_PC_fn_ulDispatchWmActivate();
        break;
    case 0x25:
        GAM_PC_fn_vResumeAfterFocusReturn();
        uRet = 1;
        break;
    }
    return uRet;
}

int GAM_PC_fn_lDispatchAppMessage(MSG *p_msg)
{
    int iRet = 0;

    if (p_msg->message == WM_USER)
        iRet = GAM_PC_fn_vDispatchWmUser(p_msg->wParam, p_msg->lParam);
    return iRet;
}

#include "IPT/IPT_Main.h"
#include "IPT/Specif/PC_Main.h"

#include "GLD/Specif/DevVpt.h"

unsigned long GAM_PC_g_ulUnknown5C0064 = 0;

/* 0x004023F0 */
int GAM_fn_bCreateMainWindow(HINSTANCE hInstance, int iShowCmd)
{
    WNDCLASSA wc;
    int       iWidth, iHeight;
    HWND      hWnd;

    GAM_PC_g_ulUnknown5C0064 = 1;
    wc.style         = CS_HREDRAW | CS_VREDRAW | CS_BYTEALIGNCLIENT | CS_BYTEALIGNWINDOW;
    wc.lpfnWndProc   = GAM_fn_WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIconA(hInstance, MAKEINTRESOURCE(101));
    wc.hCursor       = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)6;
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = GAM_PC_g_szWindowTitle;
    if (RegisterClassA(&wc) != 0)
    {
        iWidth  = GetSystemMetrics(SM_CXFRAME) * 2 + 320;
        iHeight = GetSystemMetrics(SM_CYFRAME) * 2 + GetSystemMetrics(SM_CYCAPTION) + 240;
        hWnd = CreateWindowExA(0, GAM_PC_g_szWindowTitle, GAM_PC_g_szWindowTitle,
                               WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX,
                               1, 1, iWidth, iHeight, NULL, NULL, hInstance, NULL);
        if (hWnd != NULL)
        {
            *g_hWnd = (HANDLE)hWnd;
            SetWindowTextA(hWnd, "Rayman M");
            if (GAM_PC_g_ulHwndGoneFlag)
                ShowWindow(hWnd, SW_MINIMIZE);
            else
                ShowWindow(hWnd, SW_SHOW);
            SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE);
            EnableWindow(hWnd, TRUE);
            SetFocus(hWnd);
            UpdateWindow(hWnd);
            while (GetFocus() != hWnd)
            {
                SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE);
                EnableWindow(hWnd, TRUE);
                SetFocus(hWnd);
                UpdateWindow(hWnd);
            }
            Erm_fn_vSetWndHdl4Request(hWnd);
            GAM_PC_g_ulUnknown5C0064 = 0;
            return fn_bCreateMainDisplayScreen();
        }
    }
    return 0;
}

static unsigned long GAM_PC_g_ulUnknown5C006C = 0;
static unsigned long GAM_PC_g_ulUnknown5C0070 = 0;
static unsigned long GAM_PC_g_ulUnknown5AC400 = 1;

LRESULT CALLBACK GAM_fn_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = -1;
    int     iHandled = 0;
    int     iAction = 0;

    switch (uMsg)
    {
        case WM_SETFOCUS:
            GAM_PC_g_ulUnknown5AC400 = 1;
            break;

        case WM_ACTIVATE:
            if (wParam == 0)
                iAction = 1;
            break;

        case WM_MOVE:
        case WM_SIZE:
            if (GAM_PC_g_ulPausePending != 0 && GAM_PC_g_ulPauseFlag == 0)
            {
                lResult = 0;
                FUN_00401B70();
                iHandled = 1;
            }
            break;

        case WM_CLOSE:
            PostMessageA((HWND)*g_hWnd, WM_DESTROY, 0, 0);
            iHandled = 1;
            lResult = 1;
            break;

        case WM_DESTROY:
            iAction = 3;
            break;

        case WM_ACTIVATEAPP:
            if (GAM_PC_g_ulNoPauseThisTime == 0)
                iAction = wParam ? 2 : 1;
            else
                iHandled = 1;
            break;

        case WM_GETMINMAXINFO:
        {
            int iCySize = GetSystemMetrics(SM_CYSIZE);
            MINMAXINFO *p_stMinMax = (MINMAXINFO *)lParam;

            if (p_stMinMax->ptMinTrackSize.x < 50)
                p_stMinMax->ptMinTrackSize.x = 50;
            p_stMinMax->ptMinTrackSize.y = iCySize + 50;
            lResult = 0;
            iHandled = 0;
            break;
        }

        case WM_SETCURSOR:
            if (GAM_PC_g_ulPausePending != 0 && GAM_PC_g_ulPauseFlag != 0)
            {
                SetCursor(NULL);
                iHandled = 1;
                lResult = 1;
            }
            break;

        case WM_KEYUP:
            switch (wParam)
            {
                case VK_LWIN:
                case VK_RWIN:
                    iAction = 1;
                    break;
                case VK_APPS:
                    iHandled = 1;
                    lResult = 0;
                    break;
            }
            break;

        case WM_SYSKEYUP:
            switch (wParam)
            {
                case VK_F4:
                    iAction = 3;
                    break;
                case VK_RETURN:
                    if (GAM_PC_g_ulPausePending != 0)
                    {
                        iHandled = GAM_PC_fn_ulDispatchWmActivate();
                        IPT_fn_vActivateAllEntryElements();
                    }
                    break;
                case VK_TAB:
                    if (GAM_PC_g_ulUnknown5C006C == 0)
                        iAction = 1;
                    break;
            }
            break;

        case WM_NCMOUSEMOVE:
            if (GAM_PC_g_ulPausePending != 0 && GAM_PC_g_ulPauseFlag != 0)
            {
                iHandled = 1;
                lResult = 0;
            }
            break;

        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONUP:
        case WM_NCLBUTTONDBLCLK:
        case WM_NCRBUTTONDOWN:
        case WM_NCRBUTTONUP:
        case WM_NCRBUTTONDBLCLK:
        case WM_NCMBUTTONDOWN:
        case WM_NCMBUTTONUP:
        case WM_NCMBUTTONDBLCLK:
            iHandled = 1;
            lResult = 0;
            break;

        case WM_SYSKEYDOWN:
            switch (wParam)
            {
                case VK_RETURN:
                    IPT_fn_vResetInputEntry();
                    IPT_fn_vDesactivateAllEntryElements();
                    break;

                case VK_MENU:
                    if (!(lParam & 0x40000000))
                        GAM_PC_g_ulUnknown5C006C = GAM_PC_g_ulUnknown5C0070;
                    if (GAM_PC_g_ulPausePending != 0 && GAM_PC_g_ulPauseFlag != 0)
                    {
                        iHandled = 1;
                        lResult = 0;
                    }
                    break;
            }
            break;

        case WM_SYSCOMMAND:
            switch (wParam)
            {
                case SC_SIZE:
                case SC_MOVE:
                case SC_KEYMENU:
                    if (GAM_PC_g_ulPausePending != 0 && GAM_PC_g_ulPauseFlag != 0)
                    {
                        iHandled = 1;
                        lResult = 0;
                    }
                    break;

                case SC_CLOSE:
                    PostMessageA((HWND)*g_hWnd, WM_DESTROY, 0, 0);
                    iHandled = 1;
                    lResult = 1;
                    break;

                case SC_MINIMIZE:
                    iHandled = 0;
                    break;

                case SC_SCREENSAVE:
                case SC_MONITORPOWER:
                    iHandled = 1;
                    break;
            }
            break;

        case WM_USER:
            iHandled = GAM_PC_fn_vDispatchWmUser(wParam, lParam);
            break;

        case WM_POWER:
        case WM_POWERBROADCAST:
            iHandled = GAM_PC_fn_vHandleWmPowerBroadcast(wParam, lParam, &lResult);
            break;
    }

    if (iAction != 0)
    {
        if (iAction == 3)
        {
            if (GAM_PC_g_ulUnknown5C0070 != 2)
            {
                ShowCursor(TRUE);
                GAM_PC_fn_vSignalEngineAndPostQuit();
                GAM_PC_g_ulUnknown5C0070 = 2;
            }
        }
        else if (iAction == 1)
        {
            if (GAM_PC_g_ulUnknown5C0070 == 0)
            {
                iHandled = GAM_PC_fn_vEnterPauseOnDeactivate(1);
                GAM_PC_g_ulUnknown5C0070 = 1;
                GAM_PC_g_ulUnknown5AC400 = 0;
            }
        }
        else if (iAction == 2)
        {
            if (GAM_PC_g_ulUnknown5C0070 == 1 && GAM_PC_g_ulUnknown5AC400 != 0)
            {
                iHandled = GAM_PC_fn_vRestoreEngineOnActivate();
                GAM_PC_g_ulUnknown5C0070 = 0;
                GAM_PC_g_ulUnknown5C006C = 1;
            }
        }
    }

    if (iHandled == 0)
        return DefWindowProcA(hWnd, uMsg, wParam, lParam);
    return lResult;
}

#include "GLD/GLD_Pub.h"

#include "MMG/CpaMmg.h"

static unsigned char GAM_PC_gs_ucErmChannelIdB = 0xFF;

char GAM_g_aszCmdLine[256];

/* 0x004010B0 */
void GAM_PC_fn_vClearAndFlipDevice(void)
{

    GLD_bClearDevice(g_hDeviceHandle);
    GLD_bFlipDeviceWithSynchro(g_hDeviceHandle, C_NoSynchro);
}

/* 0x004010F0 */
void GAM_PC_fn_vEngineThreadExit(void)
{
    GAM_PC_fn_vPostWindowCmd(0x20);
    SetEvent(GAM_PC_g_hEngineEventIsDead);
    Sleep(INFINITE);
}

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

        fn_vChangeEngineMode(EM_ModeStoppingProgram);
        return 1;
    }
    return fn_bEndOfOneStep() & 0xFF;
}

#include "GAM/engine.h"

void *fn_hGetDrawSemaphore(void);

GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);

GLD_tdhViewport fn_hGetGLDViewport(unsigned long _ulValue);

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

/* 0x00401390 */
void __cdecl MAIN_fn_vSetDeviceWidth(unsigned long ulWidth,
                                        unsigned long ulHeight)
{
    g_ulDeviceWidth  = ulWidth;
    g_ulDeviceHeight = ulHeight;
}

/* 0x004014E0 */
void fn_vInitSoundStruct(unsigned long *p_aContext)
{
    p_aContext[0] = (unsigned long)(GAM_PC_g_hInstance);
    p_aContext[1] = (unsigned long)(*g_hWnd);
    p_aContext[2] = 0;
}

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
    SetPriorityClass(hThread, HIGH_PRIORITY_CLASS);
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

unsigned long __cdecl GLI_fn_lIsFullScreenMode(void);

unsigned long __cdecl GLI_fn_lDisplayModeWidth(void);

unsigned long __cdecl GLI_fn_lDisplayModeHeight(void);

long          __cdecl GLI_fn_lChooseDisplayMode(void);

/* 0x00401CA0 */
unsigned long GAM_PC_fn_ulStopEngineAndReleaseDisplay(void)
{

    fn_vChangeEngineMode(2);

    GLD_bReleaseViewportAndDevice(g_hDeviceHandle,
                                  g_hViewport);
    fn_vDesinitEngineWhenLeaveApplication();
    return 0;
}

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

#include <direct.h>
extern char g_szTrueExePath[];
char DAT_00766280[256];
void FUN_0042DFE0(void);

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR p_szCmdLine, int iShowCmd)
{
    BOOL bScreenSaverActive;
    BOOL bScreenSaverRunning;
    BOOL bNotInstalled;
    RECT rect;
    unsigned long ulReady;
    MSG  msg;
    char szPath[260];
    char szIniPath[260];
    char szAdapter[256];
    char szIdentifier[256];
    char szTitle[256];
    char szGliMode[256];

    sprintf(DAT_00766280, "%s", "RaymanM");
    sprintf(GAM_PC_g_szWindowTitle, "%s", "Rayman M");
    sprintf(GAM_PC_g_szPauseTitle, "%s - pause", "Rayman M");
    sprintf(GAM_PC_g_szRestoreTitle, "%s - restoring data... please wait", "Rayman M");
    if (hPrevInstance)
        return -1;
    GetWindowsDirectoryA(szIniPath, 260);
    strcat(szIniPath, "/UbiSoft/Ubi.ini");
    strcpy(szPath, GetCommandLineA() + 1);
    if (strrchr(szPath, '\\'))
    {
        *strrchr(szPath, '\\') = 0;
        if (_chdir(szPath) == -1)
        {
            GetPrivateProfileStringA("RaymanM", "Directory", "None", szPath, 255, szIniPath);
            if (stricmp(szPath, "None"))
                _chdir(szPath);
        }
    }
    else
    {
        GetPrivateProfileStringA("RaymanM", "Directory", "None", szPath, 255, szIniPath);
        if (stricmp(szPath, "None"))
            _chdir(szPath);
    }
    strcpy(g_szTrueExePath, szPath);
    strlwr(g_szTrueExePath);
    while (strlen(g_szTrueExePath) && g_szTrueExePath[strlen(g_szTrueExePath) - 1] == '\\')
        g_szTrueExePath[strlen(g_szTrueExePath) - 1] = 0;
    CreateMutexA(NULL, TRUE, DAT_00766280);
    if (GetLastError() == ERROR_ALREADY_EXISTS)
        return -1;
    GetWindowsDirectoryA(szIniPath, 260);
    strcat(szIniPath, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA("RaymanM", "Adapter", "", szAdapter, 255, szIniPath);
    GetPrivateProfileStringA("RaymanM", "Identifier", "", szIdentifier, 255, szIniPath);
    GetPrivateProfileStringA("RaymanM", "Gli_Mode", "", szGliMode, 255, szIniPath);
    bNotInstalled = szAdapter[0] == 0 || szIdentifier[0] == 0 || szGliMode[0] == 0;
    if (bNotInstalled)
    {
        sprintf(szPath, "Please run the %s setup.", "Rayman M");
        sprintf(szTitle, "%s not initialized.", "Rayman M");
        Erm_fn_iMessageBox(szPath, szTitle, 0);
        exit(-1);
    }
    FUN_0042DFE0();
    if (!GAM_PC_fn_bInitDisplayAndSync())
        return -1;
    GAM_PC_g_hInstance = hInstance;
    GAM_PC_g_ulMainThreadId = GetCurrentThreadId();
    strcpy(GAM_g_szCmdLine, p_szCmdLine);
    SetErrorMode(SEM_FAILCRITICALERRORS);
    if (strstr(p_szCmdLine, "-cc"))
        return 0;
    GAM_PC_fn_vInitModulesWhenInitApplication();
    if (!GAM_fn_bCreateMainWindow(hInstance, iShowCmd))
        return -1;
    GAM_PC_fn_vOpenEngineEventsForwarder();
    GLI_xInitGli();
    GAM_PC_g_ulPauseFlag = GLI_fn_lIsFullScreenMode();
    GetWindowRect(GetDesktopWindow(), &rect);
    MoveWindow((HWND)g_hWnd_storage, (rect.right - (long)GLI_fn_lDisplayModeWidth()) / 2, (rect.bottom - (long)GLI_fn_lDisplayModeHeight()) / 2,
               GLI_fn_lDisplayModeWidth() + 12, GLI_fn_lDisplayModeHeight() + 32, TRUE);
    GAM_PC_fn_vClearAndFlipDevice();
    SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &bScreenSaverActive, 0);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, NULL, 0);
    GAM_PC_fn_vCreateEngineThread();
    for (ulReady = GAM_PC_fn_ulGetQuitFlag(); ulReady == 0; ulReady = GAM_PC_fn_ulGetQuitFlag())
        ;
    ShowCursor(FALSE);
    bScreenSaverRunning = 0;
    SystemParametersInfoA(SPI_SCREENSAVERRUNNING, TRUE, &bScreenSaverRunning, 0);
    while (GetMessageA(&msg, NULL, 0, 0))
    {
        if (GAM_PC_fn_lDispatchAppMessage(&msg) == 0)
        {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    GLI_vCloseGli();
    bScreenSaverRunning = 0;
    SystemParametersInfoA(SPI_SCREENSAVERRUNNING, FALSE, &bScreenSaverRunning, 0);
    ShowCursor(TRUE);
    GAM_PC_fn_vKillEngineThreadAfterExit();
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, bScreenSaverActive, NULL, 0);
    GAM_PC_fn_ulStopEngineAndReleaseDisplay();
    return 0;
}

/* 0x00402570 */
BOOL __cdecl fn_bCreateMainDisplayScreen(void)
{

    GLD_tdstDeviceAttributes stDevAttrib;
    GLD_tdstViewportAttributes stVpAttrib;
    RECT           rect;

    if (GLI_PC_bInitDisplayModes() == 0)
        exit(-1);
    if (GLI_fn_lChooseDisplayMode() == 0)
        exit(-1);

    MAIN_fn_vSetDeviceWidth(GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight());

    GAM_PC_fn_vSetDisplayFullScreen(GLI_fn_lIsFullScreenMode());

    GetClientRect((HWND)*g_hWnd, &rect);

    stDevAttrib.bFullScreen         = (GAM_PC_g_ulHwndGoneFlag == 0);
    stDevAttrib.dwFullScreenModeX   = GAM_PC_fn_ulGetDisplayWidth();
    stDevAttrib.dwFullScreenModeY   = GAM_PC_fn_ulGetDisplayHeight();
    stDevAttrib.hFullScreenModeWnd  = (HWND)*g_hWnd;
    stDevAttrib.hNormalModeWnd      = (HWND)*g_hWnd;
    stDevAttrib.dwFullScreenModeBpp = C_dwScreenDepth;
    stDevAttrib.uiTypeDriver        = 10;

    if (GLD_bCreateDevice(&stDevAttrib, &g_hDeviceHandle) == 0)
        goto fail;

    stVpAttrib.dwClipRightInPerMille  = 1000;
    stVpAttrib.dwClipBottomInPerMille = 1000;
    stVpAttrib.dwClipLeftInPerMille   = 0;
    stVpAttrib.dwClipTopInPerMille    = 0;
    stVpAttrib.dwWidthInPercent       = 100;
    stVpAttrib.dwHeightInPercent      = 100;
    stVpAttrib.iOffsetPosX            = 0;
    stVpAttrib.iOffsetPosY            = 0;

    if (GLD_bCreateViewport(g_hDeviceHandle, &stVpAttrib, &g_hViewport) == 0
        || GLD_bGiveSpecificAttributesToViewport(g_hDeviceHandle, g_hViewport, (void *)&g_Attributes3D) == 0)
        goto fail;

    if (g_Attributes3D.p_stCam != NULL)
        GLI_xAdjustCameraToViewport(g_hDeviceHandle, g_hViewport, g_Attributes3D.p_stCam);

    return 1;

fail:
    return 0;
}
