#include <string.h>
#include "POS/POS_types.h"
#include "GLI/light.h"
#include "GLI/light_st.h"
#include <math.h>
#include <string.h>
#include "GLI/misc_trivial.h"
#include "HIE/HIE_globals.h"
#include "SAI/SAI.h"
#include "GEO/GeoMem.h"
#include "GLI/Object.h"
#include "GLI/GLI_globals.h"
#include "GLI/GLI_BigGlobals.h"

unsigned char GLI_PC_g_aucActiveLightForChar[C_lMaxLightInViewport];

/* 0x00416A00 */
void __cdecl GLI_vResetTableOfActiveLightsForChar(char _cValue)
{
    memset((void *)GLI_PC_g_aucActiveLightForChar, (int)_cValue, C_lMaxLightInViewport);
}

/* 0x00416B40 */
void __cdecl GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt,
                                     struct GLI_tdstLight_ *p_stLight)
{
    long lNb = gs_CurrentNumberOfLightInViewport;
    if (lNb == C_lMaxLightInViewport)
    {
        return;
    }
    GLI_gs_aDEF_p_CurrentListOfLight[lNb] = p_stLight;
    gs_CurrentNumberOfLightInViewport = lNb + 1;
}

/* 0x00416B60 */
void GLI_vPopLightsInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , unsigned long lNbLightsToPop)
{
    gs_CurrentNumberOfLightInViewport -= lNbLightsToPop;
    if (gs_CurrentNumberOfLightInViewport < 0)
    {
        gs_CurrentNumberOfLightInViewport = 0;
    }
}

/* 0x00416A20 */
void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState)
{
    GLI_PC_g_aucActiveLightForChar[iNum] = ucState;
}

/* 0x00416B80 */
void __cdecl GLI_vClearListOfLightInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    gs_CurrentNumberOfLightInViewport = 0;
}
