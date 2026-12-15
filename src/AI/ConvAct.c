#include "AI/MetaAction.h"

/* 0x004F1F70 */
char *__cdecl szGetMetaActionTypeInParamFromId(enum tdeMetaActionId_ eMetaActionId)
{
    return( a_stMetaActionTable[eMetaActionId].szMetaActionTypeParam);
}

/* 0x004F1F80 */
tdp_fn_p_stMetaActionInitFunctionPtr __cdecl fn_p_fn_pGetMetaActionInitFunctionPtr(enum tdeMetaActionId_ eMetaActionId)
{
  return(a_stMetaActionTable[eMetaActionId].p_fn_p_stMetaActionInitFunction);
}
