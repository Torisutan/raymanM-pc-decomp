#include "CPA_std.h"
#include "GLI/Camera.h"
#include "GLI/Vpt3D.h"
#include "GLI/Object.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/matstack.h"
#include "GLI/watrplan.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "GLI/Texture.h"
#include "GLI/Proj.h"
#include "GLI/Specif/PC_Proj.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_fopt.h"
#include "GLD/GLD_Pub.h"
#include "SCT/Sector.h"
#include "GLI/GLI_BigGlobals.h"
#include "GEO.h"
#include "GLI/light_st.h"
#include "GLI.h"
#include "GEO/GeoObj.h"
#include "GLI/light.h"
#include "GLI/Specif/PC_VertexColours.h"
#include "GLI/sprite.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Init_Gli.h"
#include "SPO/HieDrw.h"
#include "GLI/u_Draw.h"
#include "GLI/Specif/PC_Object.h"
#include "GLI/object.h"

struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

void __cdecl GLI_vSetGlobalAlpha(float xAlpha)
{
    if (xAlpha > 255.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha * (1.0f / 255.0f);
}

MTH_tdxReal GLI_vGetGlobalAlpha(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f;
}

void GLI_xComputeLightForObject(GEO_tdstGeometricObject *p_stObj, GEO_tdstColor *Tab_stColor, long bShadows)
{
}
