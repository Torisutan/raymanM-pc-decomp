#include <string.h>
#include "POS.h"
#include "GLI/light.h"
#include "GLI/Specif/PC_Fog.h"
#include "GLI/light_st.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLI_BigGlobals.h"

tdstFogParams GLI_ga_stFogTable[ GLI_C_lMaxFog ];
tdstFogParams *GLI_gp_stCurrentFog = GLI_ga_stFogTable;
tdstFogParams *GLI_gp_stLastFog    = GLI_ga_stFogTable + GLI_C_lMaxFog;

char			GLI_cGlobalFogIsOn = 0;

#include "GLI/light_st.h"

/* 0x00417A20 */
void __cdecl GLI_vFogOff(void)
{

    GLI_BIG_GLOBALS->p_stLastComputedFog = 0;

    GLI_BIG_GLOBALS->p_stActiveFog = 0;

    GLI_BIG_GLOBALS->xFogIsOn = 0;
}
