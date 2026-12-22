#ifndef TMR_SPECIF_PC_TIMER_H
#define TMR_SPECIF_PC_TIMER_H

extern unsigned short TMR_PC_g_bTimerPeriodSet;

unsigned long __cdecl TMR_PC_fn_bHasCPUID(void);

unsigned long __cdecl TMR_PC_fn_ulGetCPUSignature(void);

unsigned long __cdecl TMR_PC_fn_ulReadCpuVendorString(void);

int           __cdecl TMR_PC_fn_bIsTscUsableForVendor(void);

void __cdecl TMR_PC_fn_vReadTSC(unsigned __int64 *p_uOut);

void __cdecl TMR_PC_fn_vSetupTimerPeriod(void);

unsigned long __cdecl TMR_PC_fn_ulCalibrateTscFreq(void);

#endif
