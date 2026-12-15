#include "AI/ActParam.h"
#include "GAM/GAM_types.h"
#include "AI/AI_Struc.h"
#include "AI/ActTable.h"

void fn_vSetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, int lValue)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].lValue = lValue;
}

int fn_lGetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    return p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].lValue;
}
