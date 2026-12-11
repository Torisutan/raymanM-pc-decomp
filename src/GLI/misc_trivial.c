#include "GLI/misc_trivial.h"
#include "GLI/watrplan.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "GLI/GLI_globals.h"
#include "FIL/File.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "HIE/HIE_globals.h"
#include "MMG/SNA_reloc.h"
#include "GLI/texture_lifecycle.h"
#include "GLI/Init_Gli.h"
#include "MTH/MTH3D.h"
#include "GAM/GAM_types.h"
#include "GAM/GAM_globals.h"
#include "POS/POS_types.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/sprite.h"
#include "ISI/ISI_Ext.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/VisuS_st.h"

long GLI_PC_g_lTexturesMemMode = 6;

/* 0x0040E910 */
void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!_stricmp(szValue, "Vram"))
        GLI_PC_g_lTexturesMemMode = 0;
    else if (!_stricmp(szValue, "Vram+"))
        GLI_PC_g_lTexturesMemMode = 1;
    else if (!_stricmp(szValue, "Vram4"))
        GLI_PC_g_lTexturesMemMode = 2;
    else if (!_stricmp(szValue, "Vram8"))
        GLI_PC_g_lTexturesMemMode = 3;
    else if (!_stricmp(szValue, "Agp"))
        GLI_PC_g_lTexturesMemMode = 6;
    else if (!_stricmp(szValue, "Agp4"))
        GLI_PC_g_lTexturesMemMode = 4;
    else if (!_stricmp(szValue, "Agp8"))
        GLI_PC_g_lTexturesMemMode = 5;
    else
        GLI_PC_g_lTexturesMemMode = 6;
}

/* 0x00416920 */
ACP_tdxHandleToRadiosity __cdecl GLI_hGetRLI(void *p, unsigned int idx)
{
    GEO_tdstVisualSet *hVisualSet = p;
    int iIdx = (int)(idx & 0xff);
    int iCount = hVisualSet->lNumberOfRLI;
    if (iIdx < iCount)
        return hVisualSet->d_hRLI[iIdx];
    return NULL;
}
