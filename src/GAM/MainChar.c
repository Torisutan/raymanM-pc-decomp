#define D_MainChar_StructureDefine
#include "CPA_std.h"
#include "GAM.h"
#include "GAM/GameEng.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/MainChar.h"

unsigned char MC_fn_ucIsCharacterInMainCharacterList(HIE_tdxHandleToSuperObject hCharacter)
{
    MC_tdxHandleToMainCharacterNode hMainCharNode;

    for (hMainCharNode = LST2_M_DynamicGetFirstElement(&g_stEngineStructure.hMainCharacterList); hMainCharNode != NULL; hMainCharNode = LST2_M_DynamicGetNextElement(hMainCharNode))
    {
        if (MC_fn_hGetCharacterInMainCharacterNode(hMainCharNode) == hCharacter)
            return TRUE;
    }
    return FALSE;
}

MC_tdxHandleToMainCharacterNode MC_fn_hGetFirstMainCharNode()
{
   return( LST2_M_DynamicGetFirstElement(&g_stEngineStructure.hMainCharacterList) );
}

HIE_tdxHandleToSuperObject MC_fn_hGetNewMainCharacter(MC_tdxHandleToMainCharacterNode hMainCharNode)
{
    return ((tdstNodeMainCharacter *)hMainCharNode)->hNewCharacterForTheNextFrame;
}

HIE_tdxHandleToSuperObject MC_fn_hGetCharacterInMainCharacterNode(MC_tdxHandleToMainCharacterNode hMainCharNode)
{
    return ((tdstNodeMainCharacter *)hMainCharNode)->hCharacter;
}

MC_tdxHandleToMainCharacterNode MC_fn_hGetNextMainCharNode(MC_tdxHandleToMainCharacterNode hMainCharNode)
{
    return LST2_M_DynamicGetNextElement(hMainCharNode);
}

void MC_fn_vSetNewMainCharacter(MC_tdxHandleToMainCharacterNode hMainCharNode, HIE_tdxHandleToSuperObject hCharacter)
{
    ((tdstNodeMainCharacter *)hMainCharNode)->hNewCharacterForTheNextFrame = hCharacter;
}

void MC_fn_vSetCharacterInMainCharacterNode(MC_tdxHandleToMainCharacterNode hMainCharNode, HIE_tdxHandleToSuperObject hCharacter)
{
    ((tdstNodeMainCharacter *)hMainCharNode)->hCharacter = hCharacter;
}
