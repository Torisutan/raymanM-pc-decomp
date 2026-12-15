#include "AI/AI_types.h"
#include "AI/ProtCond.h"
#include "AI/AI_Erm.h"
#include "GAM/GAM_types.h"
#include "AI/AI_globals.h"
#include "AI/MetaAction.h"
#include "AI/StrIntel.h"
#include "AI/AI_Struc.h"
#include "AI/ActTable.h"
#include "AI/Action.h"
#include "AI/Intell.h"
#include "AI/Getset.h"
#include "AI/DsgMem.h"

/* 0x004EAD70 */
void fn_vSetProcedureActionReturn(tducActionReturn ucActionReturn)
{
    AI_g_ucProcedureActionReturn = ucActionReturn;
}

/* 0x004EADE0 */
tdstNodeInterpret *__cdecl fn_p_stSwapNextParameter(tdstNodeInterpret *p_stTree)
{
    unsigned char ucDepth = M_DepthInterpret(p_stTree);

    p_stTree++;
    while ((M_DepthInterpret(p_stTree) >= ucDepth) && (!M_IsTheEndOfTree(p_stTree)))
        p_stTree++;
    return p_stTree;
}

/* 0x004EAE10 */
tdstNodeInterpret *fn_p_stSwapNextParameter2(tdstNodeInterpret *p_stTree)
{
    unsigned char ucDepth = M_DepthInterpret(p_stTree - 1);

    while ((M_DepthInterpret(p_stTree) > ucDepth) && (!M_IsTheEndOfTree(p_stTree)))
        p_stTree++;
    return p_stTree;
}

/* 0x004EAE40 */
tdstNodeInterpret *__cdecl fn_p_stSkipThisArgument(tdstNodeInterpret *p_stTree)
{
    unsigned char ucDepth = p_stTree->ucDepth;

    p_stTree++;

    while ( (M_DepthInterpret(p_stTree) > ucDepth) && (!M_IsTheEndOfTree(p_stTree)))
        p_stTree++;

    return p_stTree;
}

unsigned char fn_ucIsThereAnotherCommand(tdstNodeInterpret *p_stTree, unsigned char ucDepth)
{
	return (M_DepthInterpret(p_stTree) == ucDepth);
}

/* 0x004EB050 */
tdstNodeInterpret *__cdecl fn_p_stIntelligenceEvalTreeEngine(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue)
{
    unsigned char ucActionReturn;
    unsigned char ucDepthInit;

ComputeActionReturn:
    ucDepthInit = p_stTree->ucDepth;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    ucActionReturn = fn_ucGetActionReturn(p_stValue, p_stTree, ucDepthInit);

    if (M_TestActionReturn(ucActionReturn, C_TREE_FINISHED)
        || M_TestActionReturn(ucActionReturn, C_ACTION_CHANGE_COMPORT))
    {
        M_Full_GetSetParam_ActionReturn(p_stValue, ucActionReturn);
        return p_stTree;
    }

    if (M_TestActionReturn(ucActionReturn, C_ACTION_FINISHED))
        fn_vUnuseCurrentActionTableEntry(g_p_stIntelligence);

    if (M_TestActionReturn(ucActionReturn, C_ACTION_ENGINE_STOP))
    {
        fn_vUnuseAllRulesWhichHaveGreaterNumRule(g_p_stIntelligence, g_ucNRule);
    }
    else
    {

        if (M_IsTheEndOfTree(p_stTree))
            ucActionReturn = C_TREE_FINISHED;
        else if (!M_TestActionReturn(ucActionReturn, C_ACTION_ENGINE_STOP_RULE))
        {
            if (ucIsInSchedule)
                AI_M_GetCurrentSchedule(g_p_stIntelligence) = p_stTree;
            goto ComputeActionReturn;
        }
    }

    M_Full_GetSetParam_ActionReturn(p_stValue, ucActionReturn);
    return p_stTree;
}

/* 0x004EB190 */
unsigned char __cdecl fn_ucGetActionReturn(AI_tdstGetSetParam *p_stValue,
                                           tdstNodeInterpret *p_stTree, unsigned char ucDepth)
{
    unsigned char ucActionReturn = (unsigned char)M_GetSetParam_ActionReturnValue(p_stValue);

    if (!M_TestActionReturn(g_ucNewActionReturn, C_ACTION_ENGINE_NOTDEFINED))
    {
        if (!g_ucUseDefaultActionReturn)
        {

            if (!(M_TestActionReturn(ucActionReturn, C_ACTION_FINISHED)
                  && fn_ucIsThereAnotherCommand(p_stTree, ucDepth)))
            {
                ucActionReturn &= (C_ACTION_CHANGE_COMPORT | C_TREE_FINISHED | C_ACTION_FINISHED);
                ucActionReturn |= g_ucNewActionReturn;
            }
            g_ucNewActionReturn = C_ACTION_ENGINE_NOTDEFINED;
            g_ucUseDefaultActionReturn = TRUE;
        }
        else
            g_ucUseDefaultActionReturn = FALSE;
    }
    return ucActionReturn;
}

/* 0x004EB200 */
ACP_tdxBool __cdecl fn_bIntelligenceEngine(HIE_tdstSuperObject *p_SuperObjPerso,
                                           AI_tdstIntelligence *p_stIntelligence)
{
    ACP_tdxBool   ReturnValue = FALSE;
    unsigned char ucReturn;

    do
    {

        bSomethingDone = FALSE;
        ucReturn = fn_ucIntelligenceRulesEngine(p_SuperObjPerso, p_stIntelligence);
        if (!M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT))
        {

            if (M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP) || bSomethingDone)
                fn_vComputeScheduleInterrupt(p_stIntelligence);
            else

                ucReturn = fn_ucIntelligenceScheduleEngine(p_SuperObjPerso, p_stIntelligence);
        }
        ReturnValue |= bSomethingDone;
    }
    while (M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT)
           && !M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP));

    return ReturnValue;
}

/* 0x004EB280 */
unsigned char __cdecl fn_ucIntelligenceRulesEngine(HIE_tdstSuperObject *p_SuperObjPerso,
                                                    AI_tdstIntelligence *p_stIntelligence)
{
    char                  cNRule;
    unsigned char         ucIndTabAction;
    AI_tdstGetSetParam    stValue;
    unsigned char         ucReturn;
    tdstNodeInterpret *p_stTree;
    char                  cNIntelligenceRule;
    unsigned char         ucTableNbEntries;

    g_p_stIntelligence = p_stIntelligence;
    ucIsInSchedule = FALSE;

BeginComport:
    cNIntelligenceRule = (char)(AI_M_GetNbRules(p_stIntelligence) - 1);
    ucTableNbEntries   = M_ActionTableNbEntries(p_stIntelligence);

    for (cNRule = 0; cNRule <= cNIntelligenceRule; cNRule++)
    {
        g_ucNRule = (unsigned char)(cNRule + 1);

        ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, g_ucNRule);
        if (ucIndTabAction < ucTableNbEntries)
            p_stTree = fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);
        else
            p_stTree = AI_M_GetNodeInterpretN(AI_M_GetRuleN(p_stIntelligence, cNRule), 0);

        p_stTree = fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, &stValue);
        ucReturn = (unsigned char)M_GetSetParam_ActionReturnValue(&stValue);

        if (M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP))
            return C_ACTION_ENGINE_STOP;

        if (M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT))
        {
            bSomethingDone = FALSE;
            goto BeginComport;
        }
        if (!M_TestActionReturn(ucReturn, C_TREE_FINISHED))
            return C_ACTION_ENGINE_CONTINUE;

    }
    return C_ACTION_ENGINE_CONTINUE;
}

/* 0x004EB350 */
unsigned char __cdecl fn_ucIntelligenceScheduleEngine(HIE_tdstSuperObject *p_SuperObjPerso,
                                                       AI_tdstIntelligence *p_stIntelligence)
{
    tdstNodeInterpret *p_stTree;
    unsigned char         ucIndTabAction;
    AI_tdstGetSetParam    stValue;
    unsigned char         ucReturn;

    g_p_stIntelligence = p_stIntelligence;
    ucIsInSchedule = TRUE;

    p_stTree = AI_M_GetCurrentSchedule(p_stIntelligence);
    if (p_stTree == NULL)
        return C_TREE_FINISHED;

    g_ucNRule = 0;
    ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, g_ucNRule);
    if (ucIndTabAction < M_ActionTableNbEntries(p_stIntelligence))
        p_stTree = fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);

    if (M_IsTheEndOfTree(p_stTree))
        p_stTree = AI_M_GetTreeComportSchedule((AI_tdstComport *)AI_M_GetCurrentComport(p_stIntelligence));

    p_stTree = fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, &stValue);
    ucReturn = (unsigned char)M_GetSetParam_ActionReturnValue(&stValue);

    if ((!M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT))
        && (!M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP_RULE)))
        AI_M_GetCurrentSchedule(p_stIntelligence) = p_stTree;

    return ucReturn;
}

/* 0x004EB3F0 */
void __cdecl fn_vComputeScheduleInterrupt(AI_tdstIntelligence *p_stIntelligence)
{
    unsigned char ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, 0);

    if (ucIndTabAction < M_ActionTableNbEntries(p_stIntelligence))
    {

        AI_M_GetCurrentSchedule(p_stIntelligence) =
            fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);

        fn_vUnuseAllRulesFromSchedule(p_stIntelligence);
    }
}

/* 0x004EAC90 */
tdstNodeInterpret *__cdecl fn_p_stEvalKeyWord(
    HIE_tdstSuperObject  *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam   *p_stValue)
{

    enum tdeKeyWordId_ eKeyWordId = M_eKeyWordIdInterpret(p_stTree++);
    tdp_fn_p_stKeyWordFunctionPtr p_fn_p_stKeyWordFunctionPtr =
        fn_p_fn_pGetKeyWordFunctionPtr(eKeyWordId);

    return p_fn_p_stKeyWordFunctionPtr(p_SuperObjPerso, p_stTree, p_stValue);
}
