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

extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Tail;
extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Head;
extern unsigned short SECT_g_uwActiveSectorList_NumberOfElements;

void SECT_fn_vAddSectorInList(HIE_tdstSuperObject* _hSectorSO)
{
    SECT_tdstSector* hSector = _hSectorSO->hLinkedObject.p_stSector;

    if (!hSector->ucInList)
    {

        if (SECT_g_hActiveSectorList_Tail)
        {

            SECT_g_hActiveSectorList_Tail->hLinkedObject.p_stSector->h_NextSectorInList = _hSectorSO;
            hSector->h_PreviousSectorInList = SECT_g_hActiveSectorList_Tail;

            SECT_g_hActiveSectorList_Tail = _hSectorSO;
        }
        else
        {
            SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = _hSectorSO;
            hSector->h_PreviousSectorInList = NULL;
        }

        hSector->h_NextSectorInList = NULL;
        hSector->ucInList = 1;
        SECT_g_uwActiveSectorList_NumberOfElements++;
    }
}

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

short SECT_fn_xSendStaticLightsToViewportForChar(struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdstSuperObject *_hSprObjSector)
{
    short xNotAdd = 0;
    SECT_tdxHandleOfSectorObject hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    struct GLI_tdstLight_ *hStaticLight;
    unsigned char ucLighted;
    ACP_tdxIndex xI;

    LST2_M_StaticForEachElementOf(&hSectorObject->stListOfStaticLights, hStaticLightsElement, xI)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        ucLighted = GLI_ucGetObjectLighted(hStaticLight);
        if (ucLighted & 2)
        {
            GLI_vAddLightToViewport(_p_stVpt, hStaticLight);
            xNotAdd++;
        }
        if (ucLighted & 4)
            FUN_00402ea0(hStaticLight);
    }
    return xNotAdd;
}

extern short FUN_00417000(struct GLI_tdstLight_ *p_stLight);
void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdstSuperObject *_hSprObjSector)
{
    SECT_tdxHandleOfSectorObject hSectorObject;
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    GEO_tdstColor stColor;
    ACP_tdxIndex xI;
    struct GLI_tdstLight_ *hStaticLight;

    if (GLI_cGlobalFogIsOn)
    {
        GLI_vFogOn();
        return;
    }
    hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    LST2_M_StaticForEachElementOf(&hSectorObject->stListOfStaticLights, hStaticLightsElement, xI)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        if (FUN_00417000(hStaticLight) == 6)
        {
            GLI_xGetLightColor(hStaticLight, &stColor);
            GLI_vSetFog2(GLI_fn_xFogGetBlendNear(hStaticLight), GLI_fn_xFogGetNear(hStaticLight), GLI_fn_xFogGetBlendFar(hStaticLight), GLI_fn_xFogGetFar(hStaticLight), GLI_fn_xFogGetInfinite(hStaticLight), &stColor);
            GLI_vFogOn();
            return;
        }
    }
    GLI_vFogOff();
}
