#ifndef __VIG_PC_VIGNETTE_H__
#define __VIG_PC_VIGNETTE_H__

#define VIG_PC_C_lVignetteWidth     0x280
#define VIG_PC_C_lVignetteHeight    0x1e0

extern unsigned short VIG_g_hGLDDevice;

extern unsigned short VIG_g_hGLDViewport;

extern void          *GLI_PC_g_hOverlaySemaphore;

extern unsigned char *VIG_g_p_ucTmpBuffer;

extern struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile;

void __cdecl VIG_fn_vSetPointToMemoryBuffer(int x, int y, float *p_xBlendDesc);

void __cdecl VIG_fn_vRefreshBarToVignette(unsigned long ulOldProgress, unsigned long ulNewProgress);

void __cdecl VIG_fn_vAddBarToVignette(void);

void __cdecl VIG_fn_vDisplayBarToVignette(void);

void __cdecl GLI_RefreshUiSurfaceUnsynchronized(struct GLI_PC_stProgressUi *p_stUi);

char *        __cdecl GLI_PC_fn_szStristr(char *szHaystack, char *szNeedle);

extern unsigned char g_ucVIGModuleId;

void __cdecl VIG_fn_vFirstInit(void);

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1,
                              unsigned short p_uArg2,
                              void *h_pGdiHandle);

void __cdecl VIG_fn_vRefreshActualVignette(void);

void __cdecl VIG_fn_vInitVignette(void);

void __cdecl VIG_fn_vDisplayVignette(unsigned char bFade);

void __cdecl VIG_fn_vLoadBMPVignette(char *p_szName);

void __cdecl VIG_fn_vFreeVignette(void);

void __cdecl VIG_fn_vPreLoadVignetteInStructure(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, long lMode);

void __cdecl VIG_fn_vLoadVignetteInStructure(char *p_szName);

void __cdecl VIG_fn_vOpenBigFileVignette(char *path);

void __cdecl VIG_fn_vCloseBigFileVignette(void);

unsigned char __cdecl FUN_00423F90(struct IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixel);
void __cdecl GLI_fn_vFreeSurfaceForBlit(struct IDirect3DSurface8 **pp_stSurface);
unsigned char *__cdecl FUN_00424080(struct IDirect3DSurface8 *p_stSurface);
void __cdecl FUN_004240B0(struct IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer);
void __cdecl FUN_004240D0(struct IDirect3DSurface8 *p_stSurface, struct GLD_tdstPixelFormat_ *p_stPixelFormat);
void __cdecl GLI_fn_vBlitSurfaceForBlitInBackBuffer(struct IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam);

#endif
