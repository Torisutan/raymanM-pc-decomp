#include "CPA_std.h"
#define D_AlwAct_StructureDefine
#include "GAM.h"
#include "SPO.h"
#include "GAM/AlwAct.h"


ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(HIE_tdxHandleToSuperObject hCharacter)
{

    return (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)));

}


ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(HIE_tdxHandleToSuperObject hCharacter)
{
    tdstAlwaysActiveCharacter *hCharNode;
    ACP_tdxBool bReturn;

    bReturn = FALSE;
    if (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)))
    {
        for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        {
            if (hCharNode->hAlwActSuperObject == hCharacter && hCharNode->bDynamicAlwaysActive == 1)
                bReturn = TRUE;
        }
    }
    return bReturn;
}


tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void)
{
    return g_stEngineStructure.hAlwaysActiveCharactersList.hFirstElementDyn;
}


tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode, unsigned char bTestDynamicAlwaysActive)
{
    tdstAlwaysActiveCharacter* hNextCharNode;

    hNextCharNode = hCharNode->hNextBrotherDyn;
    if (bTestDynamicAlwaysActive)
        while (hNextCharNode && !hNextCharNode->bDynamicAlwaysActive)
            hNextCharNode = hNextCharNode->hNextBrotherDyn;
    return hNextCharNode;
}


#include "GAM/Macros.h"
#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
void fn_vChangeDynamicAlwaysActiveState(HIE_tdxHandleToSuperObject hCharacter, unsigned char bNewState)
{
    tdstAlwaysActiveCharacter *hCharNode;
    unsigned char bFound;

    bFound = 0;
    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
    {
        if (hCharNode->hAlwActSuperObject == hCharacter)
        {
            bFound = 1;
            hCharNode->bDynamicAlwaysActive = bNewState;
        }
    }
    if (!bFound)
        M_GameInformationError(E_uwGameScriptCallBackDescriptionUnknownAction);
}


void fn_vReInitAllDynamicAlwaysActiveState(void)
{
    tdstAlwaysActiveCharacter* hCharNode;

    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        hCharNode->bDynamicAlwaysActive = 1;
}


HIE_tdxHandleToSuperObject fn_hGetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode)
{
    tdstAlwaysActiveCharacter *p_stCharNode;

    p_stCharNode = (tdstAlwaysActiveCharacter *)hCharNode;
    return p_stCharNode->hAlwActSuperObject;
}
