#ifndef __VIG_PC_VIGNETTE_H__
#define __VIG_PC_VIGNETTE_H__

#define VIG_PC_C_lVignetteWidth     0x280
#define VIG_PC_C_lVignetteHeight    0x1e0

extern unsigned short VIG_g_hGLDDevice;

extern unsigned short VIG_g_hGLDViewport;

extern void          *GLI_PC_g_hOverlaySemaphore;

extern unsigned char *VIG_g_p_ucTmpBuffer;

extern struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile;

void __cdecl VIG_fn_vSetPointToMemoryBuffer(struct GLI_PC_stProgressUi *p_stUi,
                                         int x,
                                         int y,
                                         float *p_xBlendDesc);

void __cdecl VIG_fn_vRefreshBarToVignette(struct GLI_PC_stProgressUi *p_stUi,
                                     unsigned int old_progress,
                                     unsigned int new_progress);

void __cdecl VIG_fn_vAddBarToVignette(struct GLI_PC_stProgressUi *p_stUi);

void __cdecl VIG_fn_vDisplayBarToVignette(struct GLI_PC_stProgressUi *p_stUi);

void __cdecl GLI_RefreshUiSurfaceUnsynchronized(struct GLI_PC_stProgressUi *p_stUi);

char *        __cdecl GLI_PC_fn_szStristr(char *szHaystack, char *szNeedle);

extern unsigned char g_ucVIGModuleId;

void __cdecl VIG_fn_vFirstInit(void);

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1,
                              unsigned short p_uArg2,
                              void *h_pGdiHandle);

void __cdecl VIG_fn_vRefreshActualVignette(void);

void __cdecl VIG_fn_vInitVignette(void);

void __cdecl VIG_fn_vDisplayVignette(struct GLI_PC_stProgressUi *p_stUiObject);

void __cdecl VIG_fn_vLoadBMPVignette(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt);

void __cdecl VIG_fn_vFreeVignette(struct GLI_PC_stProgressUi *p_stUiObject);

void __cdecl VIG_fn_vPreLoadVignetteInStructure(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, long lMode);

void __cdecl VIG_fn_vLoadVignetteInStructure(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt);

void __cdecl VIG_fn_vOpenBigFileVignette(char *path);

void __cdecl VIG_fn_vCloseBigFileVignette(void);

#endif
