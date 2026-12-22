#ifndef GLI_SPECIF_PC_TEXTURE_H
#define GLI_SPECIF_PC_TEXTURE_H

#include <stdint.h>
#include "FIL/FIL_Pub.h"
#include "GLI/Specif/PC_Globals.h"

extern struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile;

void __cdecl GLI_vDownLoadTexture(int bReload);

void __cdecl GLI_vDivideBitmapSurfaceBy2(unsigned long *p_ulSrc,
                                        long *p_lDst,
                                        int lWidth,
                                        int lHeight);

void __cdecl GLI_vDivideBitmapSurfaceBy2NonZero(uint32_t *pSrc,
                                               uint32_t *pDst,
                                               int lWidth,
                                               int lHeight,
                                               uint32_t ulChroma);

void __cdecl GLI_vDivideBitmapBy2InXNonZero(uint32_t *pSrc,
                              uint32_t *pDst,
                              int lWidth,
                              int lHeight,
                              uint32_t ulChroma);

void __cdecl GLI_vDivideBitmapBy2InYNonZero(uint32_t *pSrc,
                              uint32_t *pDst,
                              int lWidth,
                              int lHeight,
                              uint32_t ulChroma);

void __cdecl TEX_vMirrorX(uint32_t *pBuffer, int lHeight, int lWidth);

void __cdecl TEX_vMirrorY_WithInversion(uint32_t *pBuffer, int lHeight, int lWidth);

void __cdecl TEX_vMirrorY(uint32_t *pBuffer, int lHeight, int lWidth);

void __cdecl GLI_vResetNZProperties(uint32_t *pPixels,
                              int lHeight,
                              int lWidth,
                              uint32_t ulReplacement);

void __cdecl GLI_vComputeAlphaChannelForNZ(uint32_t *pPixels,
                              int lHeight,
                              int lWidth,
                              uint32_t ulKey);

void __cdecl GLI_fn_vFilterNZForAlphaTest(uint32_t *pPixels,
                              uint32_t  ulWidth,
                              int       lHeight,
                              uint32_t  ulKey);

void __cdecl GLI_vComputeNZFiltering(struct GLI_tdstTexture_ *p_stTexture, uint32_t *p_ulBuffer);

void __cdecl GLI_xLoadTextureTGA(struct GLI_tdstTexture_ *p_stTexture, char *p_szFileName, uint32_t *pBuffer);

void __cdecl GLI_xLoadTextureBMP(struct GLI_tdstTexture_ *p_stTexture, char *p_szFileName, uint32_t *pBuffer);

void __cdecl GLI_vDivideBitmapSurfaceBy2Palette(unsigned char *pIndexBuffer,
                                               unsigned char *pPalette,
                                               int            lStride,
                                               int            lHeight);

void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue);

extern long g_lTextureMode;

long __cdecl GLI_lGetLog2n(long lSize);

void __cdecl GLI_vReloadTextures(void);

void __cdecl VIG_fn_vAddToProgressBar(long lIncrement);

#endif
