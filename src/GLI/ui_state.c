#include "GLI/ui_state.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_PC_DrawLock.h"
#include "TMP/Tmp_Ext.h"
#include "ERM/CpaError.h"
#include "FIL/File.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLD.h"
#include <string.h>
#include "GLI/ui_reset_redraw.h"
#include "GLI/misc_trivial.h"

/* 0x0040C170 */
void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle)
{
    GLI_PC_g_uwOverlayDevice   = p_uArg1;
    GLI_PC_g_uwOverlayViewport = p_uArg2;
    GLI_PC_g_hOverlaySemaphore = h_pGdiHandle;
}
