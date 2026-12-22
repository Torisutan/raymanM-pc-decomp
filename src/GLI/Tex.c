#include "GLI/Material.h"
#include "GLI/Cache.h"
#include "MTH/MTH3D.h"
#include "GLI/Texture.h"
#include "GLI/Specif/PC_Texture.h"
#include "FIL/FIL_Pub.h"
#include "GLI/Specif/PC_Globals.h"
#include "acp_opfi.h"
#include <string.h>
#include <stdio.h>

#include "ERM/CpaError.h"
#include "GLI/Init_Gli.h"
#include "GLI/Specif/PC_InitGli.h"
#include "GAM/Specif/PC_GameITF.h"

long g_lTextureMode = 6;

#include "GLI/Texture.h"
#include "GLI/Memory.h"
#include "GLI/load.h"
#include "GLI/GLD.h"
#include "GEO/MMGGEO.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"
#include <string.h>

#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"

#define GLI_HALF_SUM_MASK_32 0x7f7f7f7fu

void                 *GLI_gs_p_ConvertBufferMipMapping;
unsigned long         GLI_g_ulNumberOfLoadedTexture;
long                  GLI_gs_lNumberOfTextureToCreate;
struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
unsigned long         GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
unsigned long         GLI_gsCurrentMemoryChannel;

struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile = NULL;

/* 0x0040E910 */
void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!_stricmp(szValue, "Vram"))
        g_lTextureMode = 0;
    else if (!_stricmp(szValue, "Vram+"))
        g_lTextureMode = 1;
    else if (!_stricmp(szValue, "Vram4"))
        g_lTextureMode = 2;
    else if (!_stricmp(szValue, "Vram8"))
        g_lTextureMode = 3;
    else if (!_stricmp(szValue, "Agp"))
        g_lTextureMode = 6;
    else if (!_stricmp(szValue, "Agp4"))
        g_lTextureMode = 4;
    else if (!_stricmp(szValue, "Agp8"))
        g_lTextureMode = 5;
    else
        g_lTextureMode = 6;
}

/* 0x0040EA30 */
long __cdecl GLI_lGetLog2n(long lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}

#define GLI_M_vAveragePair32Chroma(Dst, ulA, ulB, ulChroma)                 \
    if ((((ulA) ^ (ulChroma)) & 0x00ffffffu) != 0) {   \
        if ((((ulB) ^ (ulChroma)) & 0x00ffffffu) != 0) {   \
            (Dst) = GLI_AveragePair32((ulA), (ulB));                        \
            if ((((ulChroma) ^ (Dst)) & 0x00ffffffu) == 0) (Dst) ^= 0x100u;   \
        }                                                                   \
        else (Dst) = (ulA);                                                 \
    }                                                                       \
    else (Dst) = (ulB);

#define GLI_PC_C_ulColorMask  0x00ffffffUL
#define GLI_PC_C_ulAlphaMask  0xff000000UL
#define GLI_PC_C_ulRedMask    0x00ff0000UL
#define GLI_PC_C_ulGreenMask  0x0000ff00UL
#define GLI_PC_C_ulBlueMask   0x000000ffUL

#define GLI_PC_M_AddNeighbourColor(_ulPixel)                                    \
    if ((_ulPixel) & GLI_PC_C_ulAlphaMask)                                      \
    {                                                                           \
        xR += (float)(((_ulPixel) & GLI_PC_C_ulRedMask) >> 16) / 9.0f;          \
        xG += (float)(((_ulPixel) & GLI_PC_C_ulGreenMask) >> 8) / 9.0f;         \
        xB += (float)((_ulPixel) & GLI_PC_C_ulBlueMask) / 9.0f;                 \
    }

#include "GLI.h"
#include "GLI/Specif/PC_DevInfo.h"

#define GLI_PC_C_ulEvenChannelMask  0xfefefefeUL

#define GLI_PC_M_MixNeighbourColor(_ulPixel)                                    \
    if ((_ulPixel) & GLI_PC_C_ulAlphaMask)                                      \
        ulColor = (((_ulPixel) & GLI_PC_C_ulEvenChannelMask) >> 1) + ((ulColor & GLI_PC_C_ulEvenChannelMask) >> 1);

#include "GLI/Cache.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "TEX.H"
#include "GLI/Specif/PC_TextureCompression.h"
#include "GLI/Init_Gli.h"

long GLI_gs_lConvertBufferMipMappingSizeInBytes;

#include "GLI/mater_st.h"
