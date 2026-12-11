#include "GLI/Cache.h"
#include "GLI/Texture.h"
#include "GLI/GLI_globals.h"
#include "FIL/File.h"
#include "GAM/GAM_globals.h"
#include <string.h>
#include <stdio.h>
#include "ERM/CpaError.h"
#include "GLI/Init_Gli.h"

/* 0x00424D10 */
void __cdecl GLI_PC_fn_vReleaseTextureSlotsOfKey(unsigned char ucChannel)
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
void __cdecl GLI_PC_fn_vResetTextureSlotTables(void)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    }
    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
    }
}
