#pragma once

#include <stdint.h>
#include "FIL/File.h"

#define GLI_C_lTiledTexture             0x00000001
#define GLI_C_lNZTexture                0x00000002
#define GLI_C_lMipMapTexture            0x00000004
#define GLI_C_lAlphaTexture             0x00000008
#define GLI_C_lNZFilteredTexture        0x00000010
#define GLI_C_lAddTransparencyTexture   0x00000020
#define GLI_C_lNoZBufferWriteTexture    0x00000040
#define GLI_C_lPaletteTexture           0x00000080
#define GLI_C_lAlphaTest                0x00000100
#define GLI_C_lAAATexture				0x00000200
#define GLI_C_lMAATexture               0x00000400

#define GLI_C_lProceduralTexture        0x00000800

#define GLI_C_lTGATexture               0x80000000
#define GLI_C_lBMPTexture               0x40000000

#include "cpa_expt.h"

extern CPA_EXPORT void GLI_fn_vOpenBigFileTextures(char *p_szFileName);
extern CPA_EXPORT void GLI_fn_vCloseBigFileTextures(void);

void __cdecl GLI_DivideBitmapSurfaceBy2(uint32_t *pSrc,
                                        uint32_t *pDst,
                                        int lWidth,
                                        int lHeight);

void __cdecl GLI_DivideBitmapSurfaceBy2NonZero(uint32_t *pSrc,
                                               uint32_t *pDst,
                                               int lWidth,
                                               int lHeight,
                                               uint32_t ulChroma);

void __cdecl GLI_PC_fn_vDownscalePairs32_ChromaH(uint32_t *pSrc,
                              uint32_t *pDst,
                              int lWidth,
                              int lHeight,
                              uint32_t ulChroma);

void __cdecl GLI_PC_fn_vDownscaleRows32_ChromaV(uint32_t *pSrc,
                              uint32_t *pDst,
                              int lWidth,
                              int lHeight,
                              uint32_t ulChroma);

void __cdecl GLI_PC_fn_vExpandPixelsBy2_32(uint32_t *pBuffer, int lHeight, int lWidth);

void __cdecl GLI_PC_fn_vExpandRows32A(uint32_t *pBuffer, int lHeight, int lWidth);

void __cdecl GLI_PC_fn_vExpandRows32B(uint32_t *pBuffer, int lHeight, int lWidth);

void __cdecl GLI_PC_fn_vReplaceLowAlphaPixels(uint32_t *pPixels,
                              int lHeight,
                              int lWidth,
                              uint32_t ulReplacement);

void __cdecl GLI_PC_fn_vApplyColorKeyAlpha(uint32_t *pPixels,
                              int lHeight,
                              int lWidth,
                              uint32_t ulKey);

void __cdecl GLI_PC_fn_vColorKeyNeighborhoodPassA(uint32_t *pPixels,
                              uint32_t  ulWidth,
                              int       lHeight,
                              uint32_t  ulKey);

void __cdecl GLI_PC_fn_vColorKeyNeighborhoodPassB(int hTexture, uint32_t ulBuffer);

void __cdecl GLI_xLoadTextureBMP(void *p_stTexture, char *p_szFileName, uint32_t *pBuffer);

void __cdecl GLI_PC_fn_vLoadTextureSourceB(void *p_stTexture, char *p_szFileName, uint32_t *pBuffer);

void __cdecl GLI_vDivideBitmapSurfaceBy2NonZero(unsigned char *pIndexBuffer,
                                               unsigned char *pPalette,
                                               int            lStride,
                                               int            lHeight);

void __cdecl FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(void     *hConcatFile,
                                         char     *p_szPath,
                                         char     *p_szFilename,
                                         FIL_tdstGF *pGF);

struct GLI_PC_stProgressUi;
void __cdecl GLI_BlendPixelIntoUiSurface(struct GLI_PC_stProgressUi *p_stUi,
                                         int x,
                                         int y,
                                         float *p_xBlendDesc);

void __cdecl GLI_FillProgressBarSpan(struct GLI_PC_stProgressUi *p_stUi,
                                     unsigned int old_progress,
                                     unsigned int new_progress);

void __cdecl GLI_DrawProgressBarFrameAndFill(struct GLI_PC_stProgressUi *p_stUi);

unsigned int __cdecl GLI_AddToProgressBar(int lIncrement);

void __cdecl GLI_RefreshUiSurfaceIfVisible(struct GLI_PC_stProgressUi *p_stUi);

void __cdecl GLI_RefreshUiSurfaceUnsynchronized(struct GLI_PC_stProgressUi *p_stUi);

void __cdecl GLI_xLoadTextureInTexelField(void *p_stTexture,
                                          uint32_t *pBuffer,
                                          int bHideProgress);
