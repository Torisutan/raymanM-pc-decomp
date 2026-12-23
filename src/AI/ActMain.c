#include "AI.h"
#include "AI/ActConst.h"
#include "AI/CFast.h"
#include "AI/ConvAct.h"
#include "AI/Action.h"
#include "AI/ProtAct.h"
#include "AI/ActParam.h"
#include "GAM.h"
#include "GAM/PlayAnim.h"

#include "GAM/PlayAnim/PlayAnim.h"
#include "AI/Specif/AIOption.h"
#include "AI/AIMacros.h"
#include "AI/AI_Erm.h"
#include "AI/Intell.h"
#include "AI/WPWayPt.h"
#include "AI/AITools.h"
#include "AI/Procedur.h"
#include "AI/EnumProc.h"
#include "Safe.h"

tdstNodeInterpret *fn_p_stExecuteActionInit(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    long lNbFrame;
    tdxHandleToState h_WantedState;
    enum tdeMetaActionId_ eMetaActionId = M_eMetaActionIdInterpret(p_stTree-1);

    p_stTree = fn_p_stDefaultActionInit(p_SuperObjPerso, p_stTree);
    h_WantedState = fn_xGetActionParamStateValue(0, p_SuperObjPerso);
    M_GetMSHandle(p_SuperObjPerso,3dData)->h_FirstStateOfAction = NULL;
    switch (eMetaActionId)
    {
    case eMetaAction_ExecuteAction:
        fn_vSetActionParamlValue(0, p_SuperObjPerso, PLA_fn_bSetNewState(p_SuperObjPerso, h_WantedState, 0, 0, 0, 0, 0));
        break;
    case eMetaAction_ExecuteActionSmooth:
        lNbFrame = fn_lGetActionParamlValue(1, p_SuperObjPerso);
        fn_vSetActionParamlValue(0, p_SuperObjPerso, PLA_fn_bSetNewState(p_SuperObjPerso, h_WantedState, 0, 0, 0, lNbFrame, 0));
        break;
    }
    fn_vSetActionParamStateValue(1, p_SuperObjPerso, h_WantedState);
    return(p_stTree);
}

/* 0x005062D0 */
unsigned char __cdecl fn_ucExecuteAction(HIE_tdstSuperObject *p_SuperObjPerso)
{
    struct tdstState_ *h_WantedState = fn_xGetActionParamStateValue(1, p_SuperObjPerso);

    if (fn_lGetActionParamlValue(0, p_SuperObjPerso) == 0)
        return C_DefaultMetaActionFinished;

    if (!PLA_fn_bTestCurrentAction(p_SuperObjPerso, h_WantedState))
        return C_DefaultMetaActionFinished;

    if (PLA_fn_bTestIfEndOfAction(p_SuperObjPerso))
        return C_DefaultMetaActionFinished;

    return C_DefaultMetaActionNotFinished;
}

tdstNodeInterpret *fn_p_stSpeakAndWaitEndInit(HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    p_stTree = fn_p_stDefaultActionInit(p_SuperObjPerso,p_stTree);
    if(fn_bIsDiscussionOver(p_SuperObjPerso))
    {
        fn_vStartLipsSynchro(p_SuperObjPerso,fn_p_stGetActionParamhLipsSynchro(0, p_SuperObjPerso));
    }
    return p_stTree;
}

tducActionReturn fn_ucSpeakAndWaitEnd(HIE_tdxHandleToSuperObject p_SuperObjPerso)
{
    if(fn_bIsDiscussionOver(p_SuperObjPerso))
        return C_DefaultMetaActionFinished;
    return C_DefaultMetaActionNotFinished;
}

/* 0x00506380 */
unsigned char __cdecl fn_ucWaitEndOfAction(HIE_tdstSuperObject *p_SuperObjPerso)
{
    if (PLA_fn_bTestIfEndOfAction(p_SuperObjPerso))
        return C_DefaultMetaActionFinished;
    return C_DefaultMetaActionNotFinished;
}

/* 0x005063A0 */
unsigned char __cdecl fn_ucWaitEndOfAnim(HIE_tdstSuperObject *p_SuperObjPerso)
{
    if (PLA_fn_bTestIfEndOfAnim(p_SuperObjPerso))
        return C_DefaultMetaActionFinished;
    return C_DefaultMetaActionNotFinished;
}

/* 0x005063C0 */
tdstNodeInterpret *__cdecl fn_p_stFrozenWaitInit(HIE_tdstSuperObject *p_SuperObjPerso,
                                                    tdstNodeInterpret *p_stTree)
{

    p_stTree = fn_p_stDefaultActionInit(p_SuperObjPerso, p_stTree);

    fn_vSetActionParamlValue(0, p_SuperObjPerso,
        g_stEngineStructure.stEngineTimer.ulCurrentTimerCount + fn_lGetActionParamlValue(0, p_SuperObjPerso));

    return p_stTree;
}

/* 0x00506400 */
unsigned char __cdecl fn_ucFrozenWait(HIE_tdstSuperObject *p_SuperObjPerso)
{
    unsigned char ucReturn;

    ucReturn = (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount
                < (unsigned long) fn_lGetActionParamlValue(0, p_SuperObjPerso))
        ? C_DefaultMetaActionNotFinished
        : C_DefaultMetaActionFinished;

    return ucReturn;
}
