#include <stdio.h>
#include <string.h>
#include "GAM/GAM_types.h"
#include "GAM/GAM_pc.h"
#include "GAM/A3d.h"
#include "COL/COL_types.h"
#include "AI/AI_globals.h"
#include "GAM/GAM_globals.h"
#include "GAM/GAM_PC_session.h"
#include "MMG/MMG_globals.h"
#include "AI/AI_types.h"
#include "GAM/PlayAnim.h"
#include "SAI/SAI.h"
#include "MMG/SNA_reloc.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "GLI/watrplan.h"
#include "GLI/ui_reset_redraw.h"
#include "GLI/GLI_globals.h"
#include "GLI/light.h"
#include "SND/SND.h"
#include "IPT/IPT.h"
#include "GAM/a3x_mem.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "GAM/Family.h"
#include "GAM/ObjType.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "FIL/File.h"
#include "GLI/misc_trivial.h"
#include "GAM/Actions/3dData.h"
#include "DNM/DNM_types.h"
#include "GAM/Micros.h"
#include "GLI/ui_state.h"
#include "AGO/AGO_pub.h"

/* 0x0043B530 */
POS_tdstCompletePosition *__cdecl GAM_PC_fn_p_stFindMapLinkPos(long lSubMap, long lEntry)
{
    long lSubMapNumber;
    GAM_PC_tdstMapLinkPos *p_stLink;

    lSubMapNumber = GAM_M_MakeSubMapNumber(lSubMap, lEntry);
    for (p_stLink = GAM_PC_g_p_stMapLinkPosList; p_stLink != NULL; p_stLink = p_stLink->p_stNext)
    {
        if (p_stLink->lSubMapNumber == lSubMapNumber)
            return p_stLink->p_stPosition;
    }
    return NULL;
}
