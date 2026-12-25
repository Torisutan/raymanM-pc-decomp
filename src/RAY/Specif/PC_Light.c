#include "AI.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieConst.h"
#include "SPO/HieExt.h"
#include "SCT/SectHand.h"
#include "SCT/Sector.h"
#include "GLI/light.h"
#include "GLI/VisuSet.h"
#include "ISI/Specif/PC_Func.h"
#include "GLI/Object.h"
#include "ISI/ISI_Ext.h"
#include "IPO/IPOHandl.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "RAY/Specif/PC_Light.h"

extern void FUN_0053B750(HIE_tdstSuperObject *p_stNode, long bLightMap);

/* 0x0053B9E0 */
void RAY_vComputeAllSectorRec(HIE_tdstSuperObject *p_stSuperObj, long bShadows)
{
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    struct GLI_tdstLight_ *hLight;
    HIE_tdstSuperObject *p_stChild;
    ACP_tdxIndex xNbLights;
    ACP_tdxIndex i;

    HIE_fn_vPushMatrix(p_stSuperObj);
    if (HIE_fn_ulGetSuperObjectType(p_stSuperObj) == HIE_C_ulSector)
    {
        GLI_vClearListOfLightInViewport(NULL);
        xNbLights = (ACP_tdxIndex)LST2_M_StaticGetNumberOfElements(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        hStaticLightsElement = LST2_M_StaticGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        for (i = 0; i < xNbLights; i++)
        {
            hLight = hStaticLightsElement->hStaticLights;
            if ((GLI_ucGetObjectLighted(hLight) & 1) != 0)
                GLI_vAddLightToViewport(NULL, hLight);
            hStaticLightsElement = LST2_M_StaticGetNextElement(hStaticLightsElement);
        }
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        {
            RAY_vComputeAllIPOInSector(p_stChild, bShadows);
            FUN_0053B750(p_stChild, 1);
        }
    }
    else
    {
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
            RAY_vComputeAllSector(p_stChild, bShadows);
    }
    HIE_fn_vPopMatrix();
}

/* 0x0053BAA0 */
void RAY_vComputeAllSector(HIE_tdstSuperObject *p_stSuperObj, long bShadows)
{
    HIE_fn_bLoadIdentity();
    HIE_fn_vInvalidateAllGlobalMatrices();
    GLI_vResetTableOfActiveLightsForChar(1);
    RAY_vComputeAllSectorRec(p_stSuperObj, bShadows);
    HIE_fn_vPopMatrix();
}
