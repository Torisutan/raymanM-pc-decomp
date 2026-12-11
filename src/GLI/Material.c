#include "GLI/Material.h"
#include "GLI/GLI_types.h"
#include "GLI/mater_st.h"
#include "GLI/GLI_Defn.h"
#include "GLI/Texture.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoMem.h"

/* 0x00414D50 */
void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stAmbient;
}

/* 0x00414DB0 */
void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stColor;
}

/* 0x00414E10 */
void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stDiffuse;
}

/* 0x00414E60 */
void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed )
{
    if (bChromed != 0) {
        hMaterial->ulMaterialType &= (GLI_C_lAllIsEnable - GLI_C_lIsNotChromed);
    } else {
        hMaterial->ulMaterialType |= GLI_C_lIsNotChromed;
    }
}

#define GLI_M_gs_fCoefMulScrolledTex (gs_fCoefOfMultiplicationForScolledTextures)

static float gs_fCoefOfMultiplicationForScolledTextures;

#define GLI_M_gs_fCoefMulAnimatedTex   (gs_fCoefOfMultiplicationForAnimatedTexture)

float gs_fCoefOfMultiplicationForAnimatedTexture;

static unsigned long gs_lActualRefreshNumberForScolledTextures;

/* 0x00415120 */
void __cdecl GLI_vRefreshAllCyclingTextures(MTH_tdxReal fCoef)
{
    GLI_M_gs_fCoefMulScrolledTex  = fCoef;
    GLI_M_gs_fCoefMulAnimatedTex  = GLI_M_gs_fCoefMulAnimatedTex + fCoef;
    gs_lActualRefreshNumberForScolledTextures = gs_lActualRefreshNumberForScolledTextures + 1;
}
