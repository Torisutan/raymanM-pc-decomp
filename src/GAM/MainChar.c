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
