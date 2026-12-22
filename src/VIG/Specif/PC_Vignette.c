#include "cpa_std.h"
#include "GAM/Specif/PC_DrawLock.h"
#include "TMP/Tmp_Ext.h"
#include "ERM/CpaError.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLD.h"
#include <string.h>
#include "GLI.h"
#include "GLI/Specif/PC_DllInterface.h"

#include "GEO/color.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Memory.h"
#include "GLI/Specif/PC_Texture.h"
#include "GLI/Gli_Vig.h"
#include "VIG/Specif/PC_Vignette.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "GLI/Specif/PC_Globals.h"
#include "acp_opfi.h"
#include "GLI/Init_Gli.h"
#include "GAM/Specif/PC_GameITF.h"

unsigned char g_ucVIGModuleId = C_ucModuleNotInitialized;

GLI_PC_tdstProgressUi VIG_g_stActualVignette;
unsigned char VIG_g_bExtendedVignettesEnabled;

unsigned short VIG_g_hGLDDevice = 0;
unsigned short VIG_g_hGLDViewport = 0;
void          *GLI_PC_g_hOverlaySemaphore = NULL;
unsigned char *VIG_g_p_ucTmpBuffer = NULL;
struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile = NULL;

/* 0x0040C170 */
void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle)
{
    VIG_g_hGLDDevice   = p_uArg1;
    VIG_g_hGLDViewport = p_uArg2;
    GLI_PC_g_hOverlaySemaphore = h_pGdiHandle;
}
