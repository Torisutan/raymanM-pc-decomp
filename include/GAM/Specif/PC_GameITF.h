#ifndef GAM_SPECIF_PC_GAMEITF_H
#define GAM_SPECIF_PC_GAMEITF_H

extern void *GAM_PC_g_hEngineThread;

extern unsigned long GAM_g_ulQuitFlag;

void                GAM_PC_fn_vInitModulesWhenInitApplication(void);

unsigned long       GAM_PC_fn_ulGetQuitFlag(void);

void *GAM_fn_hGetWindowHandle(void);

void __cdecl GLI_FatalExitOrSleep(void);

int __cdecl GAM_PC_fn_bAreBothEventsIdle(void);

#define GAM_g_szCmdLine (GAM_g_aszCmdLine)

extern char GAM_g_aszCmdLine[260];

#endif
