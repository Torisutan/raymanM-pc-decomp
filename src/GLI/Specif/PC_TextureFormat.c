#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLD.h"
#include "GLI/PixFmt.h"
#include <string.h>

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define GLI_PC_C_lMaxDefinedPixelFormat 16

#define GLI_PC_M_ulPackTexel565(x) \
    ((((x) & 0xf80000) >> 3) + (((x) & 0xfc00) << 11) + (((x) & 0xf8) << 24))
#define GLI_PC_M_ulPackTexel4444(x) \
    (((x) & 0xf0000000) + (((x) & 0xf00000) >> 4) + (((x) & 0xf000) << 8) + (((x) & 0xf0) << 20))
#define GLI_PC_M_ulPackTexel1555(x) \
    (((x) & 0x80000000) + (((x) & 0xf80000) >> 3) + (((x) & 0xf800) << 10) + (((x) & 0xf8) << 23))

#include "GLI.h"
#include "GLI/Texture.h"

void TEX_vSetTextureCyclingMode(struct GLI_tdstTexture_ *_p_stTexture, unsigned char _ucNewCyclingMode)
{
    _p_stTexture->ucCyclingMode = _ucNewCyclingMode;
}

/* 0x00424C50 */
long __cdecl TEX_fn_lGetTextureRealHeight(GLI_tdstTexture *p_stTexture)
{
    return p_stTexture->uwRealHeight;
}

/* 0x00424C60 */
long __cdecl TEX_fn_lGetTextureRealWidth(GLI_tdstTexture *p_stTexture)
{
    return p_stTexture->uwRealWidth;
}

void TEX_vSetTextureTilingMode(GLI_tdstTexture *p_stTexture, BOOL bTilingX, BOOL bTilingY)
{
    p_stTexture->ucCyclingMode &= ~3;
    if (bTilingX)
    {
        if (bTilingY)
            p_stTexture->ucCyclingMode |= 3;
        else
            p_stTexture->ucCyclingMode |= 1;
    }
    else
    {
        if (bTilingY)
            p_stTexture->ucCyclingMode |= 2;
        else
            p_stTexture->ucCyclingMode |= 0;
    }
}

void __cdecl FUN_00424CC0(GLI_tdstTexture *p_stTexture, unsigned char ucValue)
{
    p_stTexture->ucUnknown5 = ucValue;
}

void __cdecl FUN_00424CD0(GLI_tdstTexture *p_stTexture, unsigned char ucValue)
{
    p_stTexture->ucUnknown6 = ucValue;
}

char g_szUnknown00847240[260];

struct GLI_tdstMaterial_ **GLI_g_pArrayOfVisualMaterial = NULL;
unsigned long GLI_g_ulNumberOfVisualMaterials = 0;

char *FUN_00424CE0(void)
{
    return g_szUnknown00847240;
}

struct GLI_tdstMaterial_ *fn_hGetVisualMaterialFromIndex(unsigned short uwIndex)
{
    return GLI_g_pArrayOfVisualMaterial[uwIndex];
}

/* 0x00424D10 */
void __cdecl GLI_fn_vUnallocTextureInChannel(unsigned char ucChannel)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel) {
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
            GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
        }
    }
}

/* 0x00424D50 */
void __cdecl GLI_fn_vUnallocAllTextures(void)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    }
    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
    }
}

long GLI_lGetBigestSizeOfTexture(void)
{
    int  i;
    long lSize, lBiggest = 0;

    for (i = 0; i < 0x400; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != 0xc0de0005 && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            lSize = GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealWidth * GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealHeight * 8;
            if (lBiggest < lSize)
                lBiggest = lSize;
        }
    }
    return lBiggest;
}
