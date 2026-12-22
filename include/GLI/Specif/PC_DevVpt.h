#ifndef GLI_SPECIF_PC_DEVVPT_H
#define GLI_SPECIF_PC_DEVVPT_H
#include "GLD/Specif/DevVpt.h"

extern unsigned long GLI_g_ulFrameLength;

void          __cdecl GLI_PC_fn_vBeginScene(unsigned short hDevice);

void          __cdecl GLI_PC_fn_vEndScene(unsigned short hDevice);

long __cdecl GLD_PC_bRecreateDevice(GLD_tdhDevice hDev, struct GLD_stDevice *p_stDev);

long __cdecl GLD_PC_lFindFreeDeviceHandle(short *p_hDev);

void __cdecl GLD_PC_fn_vRestartFrameTimer(void);

extern    CPA_EXPORT BOOL GLD_fn_bChangeDeviceDisplayMode( GLD_tdhDevice );

#endif
