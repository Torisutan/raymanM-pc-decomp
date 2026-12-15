#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/3dData.h"
#include "GAM/STRUCTUR/State.h"
#include "AI/AI_types.h"
#include "AI/AI_globals.h"
#include "ACP/ACP_types.h"
#include "DNM/DNM.h"
#include "MTH/MTH3D.h"
#include "MEC/MEC.h"
#include "GMT/GmtFunct.h"
#include "GLI/VisuSet.h"
#include "PO/POProto.h"
#include "IPO/IPOProto.h"
#include "POS/POS_types.h"
#include "GLI/GLI_types.h"
#include "GAM/GAM_globals.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/DNMRepor.h"
#include "MEC/DNMSurSt.h"
#include "MEC/dnmdynam.h"
#include "HIE/HieSpObj.h"
#include "GAM/ia_dnm.h"
#include "MEC/MecBase.h"
#include "GLI/Material.h"
#include "INT/IntersGO.h"

/* 0x00441F40 */
void *__cdecl fn_h_GetCurrentDNMIdCard(HIE_tdstSuperObject *p_SuperObjPerso)
{
    tdxHandleToState hCurrentState =
        fn_h3dDataGetCurrentState(M_GetMSHandle(p_SuperObjPerso, 3dData));

    if (hCurrentState == NULL)
        return NULL;
    return fn_hGetStateMechanicsIdCard(hCurrentState);
}

/* 0x00442050 */
void __cdecl fn_vMakeCharacterMechanicallyReact(HIE_tdstSuperObject *p_stSuperObj)
{
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics *p_stDynamics;
    void *h_IdentityCard;

    if ((h_Dynam = M_GetMSHandle(p_stSuperObj, Dynam)) == NULL)
        return;
    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    h_IdentityCard = fn_h_GetCurrentDNMIdCard(p_stSuperObj);

    if (DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != h_IdentityCard)
        DNM_fn_vChangeIdCard(p_stDynamics, h_IdentityCard);

    if (h_IdentityCard != NULL)
    {
        g_a_pfnDynamicFunction[DNM_fn_eIdentityCardGetType(h_IdentityCard)]
        (
            p_stDynamics,
            p_stSuperObj,
            fn_p_stDynamGetParsingDatas(M_GetMSHandle(p_stSuperObj, Dynam)),
            h_IdentityCard,
            M_xGetUsefulDeltaTimeInSeconds(g_stEngineStructure.stEngineTimer)
        );

        if (DNM_M_bDynamicsIsCollisionReport(p_stDynamics)) DNM_M_ReportStateTranslate(DNM_M_p_stDynamicsGetReport(p_stDynamics));
        fn_vDynamSetUsedMechanics(h_Dynam, DNM_fn_eIdentityCardGetType(h_IdentityCard));
    }
}
