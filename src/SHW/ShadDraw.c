#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "SCT/Specif/PC_Sector.h"
#include "SHW/ShwFunct.h"
#include "GLI/Material.h"
#include "GEO/color.h"
#include "GEO/Culling.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"

#include "GLI/GLD.h"
#include "SHW/ShwConst.h"

GLD_tdstDeviceAttributes    g_stDevAttrib;
ACP_tdxHandleOfMaterial     g_hShadowPolygonVisualMaterial;
GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterial;
GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterialInit;
short                       g_xIndexOfShadow;

ACP_tdxHandleOfObject       p_hHandleOfGeometricShadowObject[SHW_C_xNbMaxOfShadows];
ACP_tdxHandleOfElement      g_p_hHandleOfElementForShadow[SHW_C_xNbMaxOfShadows];

GLI_tdstTexture             *g_p_stTextureOfTextureShadow;

#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "GLI/watrplan.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/Object.h"
#include "GLI/GLI_Defn.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieExt.h"
#include "COL/Inters.h"

#define SHW_C_xMinZValueForShadowedFace  MTH_M_xConstFloatToReal(0.5f)

#include "AI.h"
#include "GLI/mater_st.h"

extern int p_hHandleOfShadowedSuperObject[10];

void SHW_fn_vInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

/* 0x00408520 */
MTH_tdxReal SHW_fn_vComputeZofShadowPoint (MTH3D_tdstVector	*_p_stPickedPoint,
										   MTH3D_tdstVector	*_p_stGlobalNormalOfPickedFace,
										   MTH_tdxReal		_xInvGlobalNormalxZ,
										   MTH_tdxReal		_xOffsetX,
										   MTH_tdxReal		_xOffsetY)
{
	return (MTH_M_xSub (_p_stPickedPoint->xZ,
		MTH_M_xMul(_xInvGlobalNormalxZ,
			   MTH_M_xAdd(
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xX, MTH_M_xSub(_xOffsetX, _p_stPickedPoint->xX)),
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xY, MTH_M_xSub(_xOffsetY, _p_stPickedPoint->xY))
											 )
								  )
						)
		   );
}

extern unsigned long g_ulSpoMask;

unsigned char SHW_bDidCharacterHaveAShadowLastFrame(HIE_tdstSuperObject* _hHandleOfCharacter)
{
    int i;
    i = 0;
    while (i < g_xIndexOfShadow) {
        if ((HIE_tdstSuperObject*)p_hHandleOfShadowedSuperObject[i] == _hHandleOfCharacter) {
            return 1;
        }
        i++;
    }
    return 0;
}
