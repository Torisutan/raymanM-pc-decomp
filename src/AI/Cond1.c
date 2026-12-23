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

#include "AI/AI_Erm.h"

tdstNodeInterpret *__cdecl fn_p_stComparisonCondition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
    tdstGetSetParam    stParam1 = {0}, stParam2 = {0};
    enum tdeCondId_    eCondId = M_eCondIdInterpret(p_stTree - 1);
    long               lIsFloat;
    MTH_tdxReal        xParam1, xParam2;

    M_EvalNextTwoParameter();

    lIsFloat = (long)M_GetSetParam_Type(&stParam1);
    if (lIsFloat == (long)M_GetSetParam_Type(&stParam2))
    {
        if (lIsFloat == E_vt_Float)
        {

            xParam1 = M_GetSetParam_xValue(&stParam1);
            xParam2 = M_GetSetParam_xValue(&stParam2);
        }
        else if (lIsFloat == E_vt_Vector)
        {
            switch (eCondId)
            {
            case eCond_Equal :
                *p_lValue = MTH3D_M_bEqualVector(&M_GetSetParam_stVectorValue(&stParam1) , &M_GetSetParam_stVectorValue(&stParam2));
                break;

            case eCond_Different :
                *p_lValue = !MTH3D_M_bEqualVector(&M_GetSetParam_stVectorValue(&stParam1) , &M_GetSetParam_stVectorValue(&stParam2));
                break;

            default:

                *p_lValue=(long) FALSE;
                break;
            }
            return(p_stTree);
        }
        else
        {

            switch (eCondId)
            {
            case eCond_Equal :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) == M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_Different :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) != M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_Lesser :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) < M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_Greater :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) > M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_LesserOrEqual :
                *p_lValue = (M_GetSetParam_lValue(&stParam1) <= M_GetSetParam_lValue(&stParam2));
                break;

            case eCond_GreaterOrEqual:
                *p_lValue = (M_GetSetParam_lValue(&stParam1) >= M_GetSetParam_lValue(&stParam2));
                break;

            default:
                *p_lValue=(long) FALSE;
                break;
            }
            return(p_stTree);
        }
    }
    else
    {

        if (lIsFloat == E_vt_Float)
        {
            xParam1 = M_ReturnParam_xValue(&stParam1);
            xParam2 = MTH_M_xLongToReal(M_GetSetParam_lValue(&stParam2));
        }
        else
        {
            xParam1 = MTH_M_xLongToReal(M_GetSetParam_lValue(&stParam1));
            xParam2 = M_ReturnParam_xValue(&stParam2);
        }
    }

    switch (eCondId)
    {
    case eCond_Equal :
        *p_lValue = MTH_M_bEqual(xParam1, xParam2);
        break;

    case eCond_Different :
        *p_lValue = MTH_M_bDifferent(xParam1, xParam2);
        break;

    case eCond_Lesser :
        *p_lValue = MTH_M_bLess(xParam1, xParam2);
        break;

    case eCond_Greater :
        *p_lValue = MTH_M_bGreater(xParam1, xParam2);
        break;

    case eCond_LesserOrEqual :
        *p_lValue = MTH_M_bLessEqual(xParam1, xParam2);
        break;

    case eCond_GreaterOrEqual:
        *p_lValue = MTH_M_bGreaterEqual(xParam1, xParam2);
        break;

    default:
        *p_lValue=(long) FALSE;
        break;
    }
    return(p_stTree);
}

/* 0x00504A00 */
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

extern int TestStateCustomBits(tdstState* hState, unsigned int ulMask);

tdstNodeInterpret* fn_p_stAJoypadIsConnected(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    tdstGetSetParam stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *p_lValue = IPT_fn_bIsJoystickControlAvailable();
    return p_stTree;
}

/* 0x00504EC0 */
tdstNodeInterpret* fn_p_stAKeyJustPressed(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    *p_lValue = IPT_fn_bAKeyJustPressed();
    return p_stTree;
}

/* 0x00504EE0 */
tdstNodeInterpret* fn_p_stAButtonPadJustPressed(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    *p_lValue = IPT_fn_bAButtonPadJustPressed();
    return p_stTree;
}

/* 0x00504F00 */
tdstNodeInterpret* fn_p_stDemoCondition(void* p_unknown, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    *p_lValue = g_stEngineStructure.xDemoMode;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stCheckSubAnim(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    tdeCondId eCondId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    tdstGetSetParam stParam;
    eCondId = p_stTree[-1].uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_IsInSubAnim:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = fn_bTestSubAnim(hNewSuperObjPerso, stParam.uParam.lValue);
        return p_stTree;
    case eCond_CheckSubAnimEnd:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = !fn_bTestSubAnim(hNewSuperObjPerso, stParam.uParam.lValue);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

tdstNodeInterpret* fn_p_stTooFarCondition(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, int* p_lValue)
{
    tdeCondId eCondId;
    struct tdstStandardGame_* p_stStandardGame;
    HIE_tdstSuperObject* hNewSuperObjPerso;

    eCondId = p_stTree[-1].uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()))
        *p_lValue = 0;
    else {
        p_stStandardGame = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame;
        if (p_stStandardGame) {
            if (p_stStandardGame->ulCustomBits & 0x4c0000)
                *p_lValue = p_stStandardGame->ucMiscFlags >> 7;
            else
                *p_lValue = 0;
        }
    }
    return p_stTree;
}

/* 0x00505050 */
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

/* 0x005050E0 */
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

tdstNodeInterpret *fn_p_stCheckMCStatus(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, int *p_lValue)
{
	tdstGetSetParam stParam;

	switch (M_eCondIdInterpret(p_stTree-1))
	{
	case eCond_SAV2_CheckMCStatus:
		M_EvalNextParameter(&stParam);
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidCondition);
		return p_stTree;
	}
}
