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
