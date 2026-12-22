#include <string.h>
#include "POS.h"
#include "GLI/light.h"
#include "GLI/Specif/PC_Light.h"

GEO_tdstColor GLI_stFogColor;
MTH_tdxReal GLI_xFogNear;
MTH_tdxReal GLI_xFogFar;
MTH_tdxReal GLI_xFogInfinite;
MTH_tdxReal GLI_xFogBlendNear;
MTH_tdxReal GLI_xFogBlendFar;
ACP_tdxBool	GLI_g_bSaveFog;
tdstFogParams	GLI_g_stSaveFog;

#include "GLI/light_st.h"

#include <math.h>
#include <string.h>
#include "GLI.h"
#include "GAM.h"
#include "SAI/SAI.h"
#include "GEO/GeoMem.h"

struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[C_lMaxLightInViewport];
long gs_CurrentNumberOfLightInViewport;

unsigned char g_ucTableOfActiveLightsForChar[C_lMaxLightInViewport];

#include "GLI/Object.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLI_BigGlobals.h"

#include "GLI/light_st.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"

void        (*GLI_PC_g_pfnBlendLightColour)(void) = NULL;
MTH3D_tdstVector GLI_PC_g_stLocalOrigin = { 0 };
float        *GLI_PC_g_pxLightColour = NULL;
float        *GLI_PC_g_pxAccumCursor = NULL;
float         GLI_PC_g_xLightFactor = 0.0f;

#include "MTH/MTH_fopt.h"

void __cdecl GLI_PC_fn_vBlendLightColorRGBA(void);

void __cdecl GLI_PC_fn_vBlendLightColorRGB(void);

void __cdecl GLI_PC_fn_vBlendLightAlpha(void);

#include "GLI/Proj.h"
#include "GLI/Specif/PC_Proj.h"

#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "GLI/Texture.h"
#include "ISI/ISI_Ext.h"
#include "ISI/Specif/PC_Func.h"

#include "GLI/GLI_BigGlobals.h"

/* 0x00416A00 */
void __cdecl GLI_vResetTableOfActiveLightsForChar(char _cValue)
{
    memset((void *)g_ucTableOfActiveLightsForChar, (int)_cValue, C_lMaxLightInViewport);
}

/* 0x00416A20 */
void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState)
{
    g_ucTableOfActiveLightsForChar[iNum] = ucState;
}

#include "GLI/light_st.h"

/* 0x00416B40 */
void __cdecl GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt,
                                     struct GLI_tdstLight_ *p_stLight)
{
	if( gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport )
	{

		return;
	}
	gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = p_stLight;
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

/* 0x00416B80 */
void __cdecl GLI_vClearListOfLightInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    gs_CurrentNumberOfLightInViewport = 0;
}
