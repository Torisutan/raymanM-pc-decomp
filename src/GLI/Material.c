#include "GLI/Material.h"
#include "GLI.h"
#include "GLI/mater_st.h"
#include "GLI/GLI_Defn.h"
#include "GLI/Texture.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoMem.h"

MTH_tdxReal gs_fCoefOfMultiplicationForScolledTextures;
MTH_tdxReal gs_fCoefOfMultiplicationForAnimatedTexture = MTH_C_ZERO;
unsigned long  gs_lActualRefreshNumberForScolledTextures = 0;
#define GLI_g_ulDefaultHandle70     (*(unsigned long *)&gs_fCoefOfMultiplicationForAnimatedTexture)

#include "GLI/light.h"

#include "GLI/Specif/PC_DevInfo.h"

unsigned char g_bHasTextureAnimationFinished = 0;
unsigned char g_bTakeCareOfAnimationCoordination = 0;
unsigned char g_bOneShotAnim = 0;
float         g_BaseTimeForParticleAnimation;
struct tdstEngineObject_ *g_AlphabetCharacterPointer = NULL;

#include "GAM/PlayAnim.h"
#include "GEO.h"
#include "PO/POStruc.h"
#include "GLI/VisuS_st.h"

#include "GLI/Object.h"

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

/* 0x00415120 */
void __cdecl GLI_vRefreshAllCyclingTextures(MTH_tdxReal fCoef)
{
    gs_fCoefOfMultiplicationForScolledTextures  = fCoef;
    gs_fCoefOfMultiplicationForAnimatedTexture  = gs_fCoefOfMultiplicationForAnimatedTexture + fCoef;
    gs_lActualRefreshNumberForScolledTextures = gs_lActualRefreshNumberForScolledTextures + 1;
}
