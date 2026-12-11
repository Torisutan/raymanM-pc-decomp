#include "GAM/GAM_types.h"
#include "SCT/Sector.h"
#include "MTH/MTH3D.h"
#include "POS/POS_types.h"
#include "GAM/Always.h"
#include "GAM/InitEnum.h"
#include "ERM/CpaError.h"
#include "GAM/MSlight.h"
#include "GAM/Actions/SectInfo.h"

/* 0x00437270 */
void __cdecl fn_vInsertLightInSectorList(HIE_tdstSuperObject *hSector, HIE_tdstSuperObject *hCharacter)
{
    MS_tdxHandleToMSLight hMSLight;

    hMSLight = M_GetMSHandle(hCharacter,MSLight);

    if (fn_bMSLightGetLocalLight(hMSLight))
    {

        if (fn_bMSLightGetOnlyLocalLight(hMSLight))
            hCharacter->ulFlags |= HIE_C_Flag_ExcluLight;
        else
            hCharacter->ulFlags &= ~HIE_C_Flag_ExcluLight;
        return;
    }
    SECT_fn_vIsolateCharListNode(fn_hMSLightGetLightNodeInSector(hMSLight));
    SECT_fn_vAddTailDNMLightsListNode(hSector, fn_hMSLightGetLightNodeInSector(hMSLight));
}
