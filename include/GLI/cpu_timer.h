#pragma once

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

unsigned long __cdecl fn_ulTimerEventTickPerSecond(short channel);

void          __cdecl fn_vTimerGetCounter(short channel, void *p_vTarget);
unsigned long __cdecl TMR_PC_fn_bHasCPUID(void);
unsigned long __cdecl TMR_PC_fn_ulGetCPUSignature(void);
unsigned long __cdecl TMR_PC_fn_ulReadCpuVendorString(void);
int           __cdecl TMR_PC_fn_bIsTscUsableForVendor(void);

unsigned long __cdecl fn_ulTimerTickPerSecond(short sChannel);

short         __cdecl TMR_fn_wInitLibrary(void);
