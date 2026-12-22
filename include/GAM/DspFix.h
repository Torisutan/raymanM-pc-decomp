#if !defined(__DspFix_h__)
#define __DspFix_h__

extern struct GLI_PC_stProgressUi g_stDisplayVignetteDuringPlaying;

#if _MSC_VER >= 1000
#pragma once
#endif

extern void fn_vAskToDisplayVignette(char *szName);

extern void fn_vDisplayFix(void);

#endif
