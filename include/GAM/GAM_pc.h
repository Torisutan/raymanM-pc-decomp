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

void GAM_PC_fn_vGetAppContext(unsigned long *p_aContext);

HINSTANCE GAM_PC_fn_hGetAppInstance(void);

void __cdecl GAM_PC_fn_vSetDisplaySize(unsigned long ulWidth,
                                        unsigned long ulHeight);

unsigned long GAM_PC_fn_ulGetDisplayWidth(void);

unsigned long GAM_PC_fn_ulGetDisplayHeight(void);

void __cdecl GAM_PC_fn_vSetDisplayFullScreen(unsigned long bFullScreen);

unsigned long __cdecl GAM_PC_fn_vHandleActivateEnterFullScreen(int bRebuildMode);

unsigned long __cdecl GAM_PC_fn_vHandleActivateExitToWindowed(int bRebuildMode);

unsigned long GAM_PC_fn_vDispatchWmActivate(void);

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

HANDLE fn_hGetDrawSemaphore(void);

void GAM_PC_fn_vCreateSyncObjects(void);

int GAM_PC_fn_bInitDisplayAndSync(void);

void GAM_PC_fn_vOpenEngineEvents(void);

void GAM_PC_fn_vEngineThreadExit(void);

int GAM_PC_fn_bExitEventOrEndOfGame(void);
int GAM_PC_fn_bExitEventOrEndOfOneStep(void);

unsigned short __cdecl fn_hGetGLDDevice(int);
unsigned short __cdecl fn_hGetGLDViewport(int);
void           __cdecl GAM_PC_fn_vWaitForEitherEngineEvent(void);

unsigned int fn_uiEngineMainLoop(void);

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

int __cdecl fn_bCreateMainDisplayScreen(void);

#ifndef USE_SDL
LRESULT CALLBACK GAM_fn_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);
#endif

int __stdcall GAM_PC_fn_WinMain(HINSTANCE hInstance,
                      HINSTANCE hPrevInstance,
                      char     *p_szCmdLine,
                      int       iShowCmd);

long  __cdecl GAM_PC_fn_lGetSaveSlotId(long lSlotId);

char *__cdecl GAM_PC_fn_p_szGetSaveSlotNameScore(long lSlotId);

int   __cdecl GAM_PC_fn_lEnsureDefaultSaveSlot(void);

char *__cdecl GAM_PC_fn_szFormatSaveSlotDate(long lSlotId);

unsigned char __cdecl fn_bSaveCurrentGameOptions(void);

unsigned char __cdecl GAM_PC_fn_bBuildSaveSlotPath(char *pszOut, long lSlotId);

long  __cdecl GAM_PC_fn_lCountSaveSlotDirs(char *pszPath);

unsigned char __cdecl GAM_PC_fn_ucGrowSaveSlotList(long lCount);

long  __cdecl fn_lGetNbAvailableSlots(void);

typedef struct GAM_tdstSaveSlot_ {
    long                       lSlotId;
    struct GAM_tdstSaveSlot_  *pNext;
    char                       szNameScore[0xB];
    char                       szScoreTail[0xD];
} GAM_tdstSaveSlot;

extern long              GAM_PC_g_lNbSaveSlots;
extern unsigned long     GAM_PC_g_ulSaveSlotCount2;
extern GAM_tdstSaveSlot *GAM_PC_g_p_stSaveSlotHead;

extern char *GAM_PC_g_szHiddenSlot;

extern char GAM_g_szSlotNameWork[4];

extern unsigned char GAM_PC_g_ucMode6SaveFlag;

int   __cdecl GAM_PC_fn_bDeleteDirectoryTree(char *pszDir);
