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
#include "GAM/MainChar.h"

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

tdstNodeInterpret* fn_p_stCheckCustomBitSubAnim(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    tdeCondId eCondId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    tdstGetSetParam stParam;
    unsigned int ulSubAnimNumber;
    eCondId = (p_stTree - 1)->uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_CheckCustomBitSubAnim:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulSubAnimNumber = stParam.uParam.ulValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = fn_bTestCustomBitSubAnim(hNewSuperObjPerso, ulSubAnimNumber, stParam.uParam.lValue);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

tdstNodeInterpret* fn_p_stCheckSAV2LastError(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    tdeCondId eCondId;
    eCondId = (p_stTree - 1)->uId.eCondId;
    switch (eCondId) {
    case eCond_SAV2_LastError:
        *p_lValue = SAV2_LastError();
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}
