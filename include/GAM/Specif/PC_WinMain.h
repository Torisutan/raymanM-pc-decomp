#pragma once

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

extern HINSTANCE GAM_PC_g_hInstance;

extern HANDLE GAM_PC_g_hEngineEventExeFrame;
extern HANDLE GAM_PC_g_hEngineEventExit;
extern HANDLE GAM_PC_g_hEngineEventIsDead;
extern HANDLE GAM_PC_g_hEngineEventIsPaused;

HINSTANCE GAM_PC_fn_hGetAppInstance(void);

unsigned long GAM_PC_fn_ulGetDisplayWidth(void);

unsigned long GAM_PC_fn_ulGetDisplayHeight(void);

void __cdecl GAM_PC_fn_vSetDisplayFullScreen(unsigned long bFullScreen);

unsigned long __cdecl GAM_PC_fn_vHandleActivateEnterFullScreen(int bRebuildMode);

unsigned long __cdecl GAM_PC_fn_vHandleActivateExitToWindowed(int bRebuildMode);

unsigned long GAM_PC_fn_ulDispatchWmActivate(void);

unsigned long __cdecl GAM_PC_fn_vEnterPauseOnDeactivate(int iReDispatch);

void GAM_PC_fn_vResumeAfterFocusReturn(void);

unsigned long GAM_PC_fn_vProbeDisplayBpp(void);

void GAM_PC_fn_vResumeEngineThread(void);

void GAM_PC_fn_vEngineEventControl(unsigned short uwCmd);

void GAM_PC_fn_vPostWindowCmd(unsigned short uwCmd);

void GAM_PC_fn_vPostResumeAfterFocus(void);

void GAM_PC_fn_vSignalEngineAndPostQuit(void);

int GAM_PC_fn_vRestoreEngineOnActivate(void);

int GAM_PC_fn_vDispatchWmUser(WPARAM wParam, LPARAM lParam);

int GAM_PC_fn_vHandleWmPowerBroadcast(WPARAM wParam, LPARAM lParam,
                                      LRESULT *p_lResult);

void GAM_PC_fn_vCreateSyncObjects(void);

int GAM_PC_fn_bInitDisplayAndSync(void);

void GAM_PC_fn_vOpenEngineEvents(void);

void GAM_PC_fn_vEngineThreadExit(void);

int GAM_PC_fn_bExitEventOrEndOfGame(void);
int GAM_PC_fn_bExitEventOrEndOfOneStep(void);

#include "GLD/GLD_Pub.h"
void           __cdecl GAM_PC_fn_vWaitForEitherEngineEvent(void);

#include "GAM/engine.h"

void GAM_PC_fn_vChooseTheGoodInit(void);

#ifndef USE_SDL
DWORD WINAPI GAM_PC_fn_ulEngineThreadProc(LPVOID lpParameter);
#endif

void GAM_PC_fn_vCreateEngineThread(void);

void GAM_PC_fn_vKillEngineThreadAfterExit(void);

unsigned long GAM_PC_fn_ulStopEngineAndReleaseDisplay(void);

#ifndef USE_SDL
int GAM_PC_fn_lDispatchAppMessage(MSG *p_msg);
#endif

void GAM_PC_fn_vClearAndFlipDevice(void);

void __cdecl GAM_PC_fn_vFreeMmgTableAndHelperDll(void);

int GAM_fn_bCreateMainWindow(HINSTANCE hInstance, int iShowCmd);

#ifndef USE_SDL
LRESULT CALLBACK GAM_fn_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);
#endif

int __stdcall GAM_PC_fn_WinMain(HINSTANCE hInstance,
                      HINSTANCE hPrevInstance,
                      char     *p_szCmdLine,
                      int       iShowCmd);
