#include "GAM/GAM_pc.h"
#include <pbt.h>
#include "GAM/GAM_globals.h"
#include "GAM/GAM_types.h"
#include "GLI/misc_trivial.h"
#include "GLI/Camera.h"
#include "POS/POS_types.h"
#include "MTH/MTH3D.h"
#include "ERM/CpaError.h"
#include "SND/SND.h"

#include "GLI/GLD.h"

#include <mmsystem.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GLI/ui_state.h"
#include "SND/sound3D.h"
#include "GAM/GameEng.h"
#include "IPT/IPT_Main.h"
#include "GLD/Specif/DevVpt.h"
#include "GLD/GLD_Pub.h"
#include "MMG/CpaMmg.h"

static unsigned long GAM_PC_g_ulDisplayWidth, GAM_PC_g_ulDisplayHeight;

/* 0x00401390 */
void __cdecl GAM_PC_fn_vSetDisplaySize(unsigned long ulWidth,
                                        unsigned long ulHeight)
{
    GAM_PC_g_ulDisplayWidth  = ulWidth;
    GAM_PC_g_ulDisplayHeight = ulHeight;
}

/* 0x00401600 */
int GAM_PC_fn_bInitDisplayAndSync(void)
{
    if (GAM_PC_fn_vProbeDisplayBpp() == 0)
    {
        return 0;
    }
    GAM_PC_fn_vCreateSyncObjects();
    return 1;
}
