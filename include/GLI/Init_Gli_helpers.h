#pragma once

void          __cdecl GLI_vInitLensFlare(void);
unsigned long __cdecl GLI_fn_lIsFullScreenMode(void);
unsigned long __cdecl GLI_fn_lDisplayModeWidth(void);
unsigned long __cdecl GLI_fn_lDisplayModeHeight(void);
unsigned long __cdecl GLI_PC_fn_ulDisplayModeBpp(void);

void __cdecl GLI_PC_fn_vAddDisplayMode(long lModeId, long lWidth, long lHeight, long lBpp);

long __cdecl GLI_PC_lFindDisplayMode(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBpp);

void __cdecl GLI_PC_fn_vReadIniString(const char *szSection, const char *szKey,
                                      unsigned long ulSize, char *szReturnBuf);
void __cdecl GLI_PC_fn_vWriteIniString(const char *szSection, const char *szKey,
                                       const char *szValue);

#include "GAM/Clock.h"

char *        __cdecl GLI_PC_fn_szStristr(char *szHaystack, char *szNeedle);

void          __cdecl GLI_fnv_SetDllFileName(const char *szBaseName);

long          __cdecl GLI_PC_fn_bApplyDeferredMode(void);

long          __cdecl GLI_fn_lRequestNewDisplayMode(long lSlot);

long          __cdecl GLI_fn_lChooseDisplayMode(void);

long          __cdecl GLI_PC_bInitDisplayModes(void);
