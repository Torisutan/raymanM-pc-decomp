#pragma once

#include "GLD/GLD_Pub.h"

struct GLD_stDevice;
struct GLD_stViewport;

struct GLD_stViewport * __cdecl GLD_pGetViewport(GLD_tdhDevice hDev, GLD_tdhViewport hOldVP);

struct GLD_stDevice * __cdecl GLD_PC_pGetDevice(GLD_tdhDevice hDev);

long __cdecl GLD_PC_bRecreateDevice(GLD_tdhDevice hDev, struct GLD_stDevice *p_stDev);

long __cdecl GLD_PC_lFindFreeDeviceHandle(short *p_hDev);

void __cdecl GLD_PC_fn_vRestartFrameTimer(void);

long __cdecl GLD_PC_lComputeWaitFrameForSmoothSynchro(long lMode);
void __cdecl GLD_vSimulateFlipSynchroWithoutVSync(long lFrameCount);

long __cdecl GLD_fn_bInitGLD(void);

void __cdecl GLD_vGetFrontBufferIn24BitsAA(short hGLDDevice,
                                            short hGLDViewport,
                                            unsigned long lWidth,
                                            unsigned long lHeight,
                                            unsigned char *p_lBufferDst);

void __cdecl fn_vChangeViewPortPercent(unsigned long _ulMode,
                                            unsigned long _ulWhat,
                                            unsigned long _ulWidth,
                                            unsigned long _ulHeight,
                                            unsigned long _ulClipTop,
                                            unsigned long _ulClipLeft,
                                            unsigned long _ulClipBottom,
                                            unsigned long _ulClipRight,
                                            int           _iPosX,
                                            int           _iPosY);
