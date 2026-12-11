#include <string.h>
#include "GLI/GLI_globals.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Vpt3D.h"
#include "GLI/mater_st.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/u_Draw.h"
#include "POS/POS_types.h"
#include "MTH/MTH3D.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Object.h"
#include "GLI/GLI_globals.h"
#include "GLI/mater_st.h"
#include "GLI/Material.h"
#include "GEO/color.h"
#include "GLI/GLI_Defn.h"

/* 0x0041CCF0 */
void GLI_vDisplayFrame(MTH3D_tdstVector *pPosition,
                       MTH3D_tdstVector *pDirection,
                       MTH_tdxReal Transparency,
                       GLD_tdstViewportAttributes *_p_stViewport)
{
    MTH_tdxReal xSavedAlpha;

    xSavedAlpha = GLI_vGetGlobalAlpha();
    GLI_vSetGlobalAlpha(Transparency);

    gs_hDefaultMaterial->stAmbient.xB = 0.0f;
    gs_hDefaultMaterial->stAmbient.xG = 0.0f;
    gs_hDefaultMaterial->stAmbient.xR = 0.0f;

    GLI_vDraw2DSpriteWithPercent(
        _p_stViewport,
        pPosition->xX,  pPosition->xY,
        pDirection->xX, pDirection->xY,
        gs_hDefaultMaterial);

    GLI_vSetGlobalAlpha(xSavedAlpha);
}
