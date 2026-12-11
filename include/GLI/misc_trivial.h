#pragma once

#include "MTH/MTH_types.h"
struct GLD_tdstViewportAttributes_;
struct GLI_tdstInternalGlobalValuesFor3dEngine_;
struct ISI_tdstColor_;

void          __cdecl GLI_PC_fn_vBeginScene(unsigned short hDevice);
void          __cdecl GLI_PC_fn_vEndScene(unsigned short hDevice);
int           __cdecl GLI_fn_cWindowedModeIsOptimized(void);
void          __cdecl GLI_fn_vOptimizedWindowedMode(void);
void          __cdecl GLI_fn_vNonOptimizedWindowedMode(void);
void          __cdecl GLI_PC_fn_vLoadColorsRLID(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals,
                                                struct ISI_tdstColor_ *d_stColor, long lIndex, long lCount);
void          __cdecl GLI_vSetLensFlareRef(void *p_vRef);

void          __cdecl GLI_PC_fn_vSetTexArchiveFileName(const char *name);

extern MTH_tdxReal GLI_PC_g_a3_xMirrorPlaneNormal[3];
extern MTH_tdxReal GLI_PC_g_xMirrorPlaneDistance;

void          __cdecl GLI_fnv_SetDllName(const char *name);

void GLI_fnv_SetDriverName( char *);
void GLI_fnv_SetDeviceName( char *);
void GLI_fnv_SetModeByString( char *);
void          __cdecl GLI_xClearViewingList(void);
void          __cdecl GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt);
void          __cdecl GLI_ClearZBufferRegion(long lXStart,long lXEnd,long lYStart,long lYEnd);
void          __cdecl GLI_PC_fn_vSetAMirrorIsDetected(int bDetected);
char          __cdecl GLI_cRegisterLensFlare(void *p_vRef);
void          __cdecl GLI_vUnregisterLensFlare(void *p_vRef);

int           __cdecl GLI_lGetVisualSetNumbertOfLOD(void *p);
struct ISI_tdstRLI_;
struct ISI_tdstRLI_ *__cdecl GLI_hGetRLI(void *p, unsigned int idx);

#define C_lMaxLightInViewport 300
struct GLD_tdstViewportAttributes_;
struct GLI_tdstLight_;
extern struct GLI_tdstLight_ *GLI_gs_aDEF_p_CurrentListOfLight[C_lMaxLightInViewport];
#define gs_CurrentNumberOfLightInViewport g_lActiveLightCount

void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState);

void __cdecl GLI_PC_fn_vWrite16bBitmapToBackBuffer(void *p_vBuffer, long lPitch, long lHeight,
                                                   long lArg4, long lArg5, long lArg6, long lArg7);

void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue);

void __cdecl GLI_PC_fn_vSetCurrentTextureMemoryChannel(unsigned char ucChannel);
