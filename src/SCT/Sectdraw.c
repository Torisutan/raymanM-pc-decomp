#include <malloc.h>
#include "GLI/light.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "MTH/MTH3D.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GMT/GMT_types.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "HIE/HieSpObj.h"
#include "GLI/Object.h"
#include "SPO/HieMtStk.h"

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
