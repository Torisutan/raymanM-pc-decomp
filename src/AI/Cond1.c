#include "CPA_std.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/Operator.h"
#include "AI/ConvCond.h"
#include "AI/Intell.h"
#include "GAM/STRUCTUR/State.h"
#include "AI/AIMacros.h"
#include "IPT/IPT_Main.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/Actions/3dData.h"

extern tdstEngineStructure g_stEngineStructure;

tdstNodeInterpret* fn_p_stCheckAnimSmooth(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    HIE_tdstSuperObject* hNewSuperObjPerso;
    tdeCondId eCondId;
    eCondId = (p_stTree - 1)->uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_CheckAnimSmooth:
        *p_lValue = PLA_fn_bTestIfActorIsInSmoothAnim(hNewSuperObjPerso);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

tdstNodeInterpret* fn_p_stAKeyJustPressed(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    *p_lValue = IPT_fn_bAKeyJustPressed();
    return p_stTree;
}

tdstNodeInterpret* fn_p_stAButtonPadJustPressed(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    *p_lValue = IPT_fn_bAButtonPadJustPressed();
    return p_stTree;
}

tdstNodeInterpret* fn_p_stDemoCondition(void* p_unknown, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    *p_lValue = g_stEngineStructure.xDemoMode;
    return p_stTree;
}
