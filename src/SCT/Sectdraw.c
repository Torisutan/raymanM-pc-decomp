#include "SPO/HieExt.h"
#include <malloc.h>
#include "GLI/light.h"
#include "GLI/Specif/PC_Light.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "MTH/MTH3D.h"
#include "GAM.h"
#include "GAM/Actions/StdGame.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDraw.h"
#include "GLI/Object.h"
#include "SPO/HieMtStk.h"

#define GEO_C_lCullingOut_PC 0x00

static BOOL bNotCreateDefaultMaterial = TRUE;

/* 0x0053DF00 */
void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(
	struct GLD_tdstViewportAttributes_ *_p_stVpt,
	HIE_tdstSuperObject *_hSprObjSector)
{
	SECT_tdxHandleOfSectorObject					hSectorObject;
	SECT_tdxHandleOfElementLstGraphicInteraction	hGraphicInteractionChild;
	ACP_tdxIndex									xI;

	hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	SECT_fn_vSendDynamicLightsOfASector(_p_stVpt, hSectorObject, GEO_C_lCullingOut);

	LST2_M_StaticForEachElementOf(&hSectorObject->stListOfSectorsInGraphicInteraction, hGraphicInteractionChild, xI)
	{
		SECT_fn_vSendDynamicLightsOfASector(_p_stVpt,
			(SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(hGraphicInteractionChild->hPointerOfSectorSO),
			GEO_C_lCullingOut);
	}
}

#define SCT_PC_C_xBorderEpsilon 0.01f

#include "GLI/light.h"
#include "GEO/Culling.h"
#include "SHW/ShwFunct.h"

#include "GLI/GLI_Defn.h"

extern ACP_tdxBool g_bInGameMenu;
