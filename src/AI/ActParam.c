#include "AI/ActParam.h"
#include "GAM.h"
#include "AI/AI_Struc.h"
#include "AI/ActTable.h"

#ifndef D_THROW_COMPLEX_ACTION_TABLE

#define M_ActionParam(n) M_ActionTableParam((n),M_ActionTableCurrentEntry(n))

#else

#define M_ActionParam(n) M_ActionTableParam0((n))

#endif

#define M_InternalSetActionParam(p_SuperObjPerso, ucN, Value, AccesMacro) \
  tdstIntelligence *p_stIntellOrReflex = M_GetIntellOrReflex(AI_M_stGetMindOfSuperObj((p_SuperObjPerso))); \
	AccesMacro(&M_ActionParam(p_stIntellOrReflex).a_uParam[(ucN)]) = (Value);

#define M_SetActionParam(p_SuperObjPerso, ucN, Value, AccesMacro) M_InternalSetActionParam(p_SuperObjPerso, ucN, Value, AccesMacro);

#define M_InternalGetActionParam(p_SuperObjPerso, ucN, AccesMacro) \
  tdstIntelligence *p_stIntellOrReflex = M_GetIntellOrReflex(AI_M_stGetMindOfSuperObj((p_SuperObjPerso))); \
return(AccesMacro(&M_ActionParam(p_stIntellOrReflex).a_uParam[(ucN)]));

#define M_GetActionParam(p_SuperObjPerso, ucN, DefaultReturnValue, AccesMacro) M_InternalGetActionParam(p_SuperObjPerso, ucN, AccesMacro);

/* 0x004F1FA0 */
void __cdecl fn_vSetActionParamxValue(unsigned char ucN,
                                      HIE_tdstSuperObject *p_SuperObjPerso, float xValue)
{
  M_SetActionParam(p_SuperObjPerso, ucN, xValue, M_tduGetSetParam_xValue);
}

/* 0x004F1FF0 */
MTH_tdxReal __cdecl fn_xGetActionParamxValue(unsigned char ucN,
                                             HIE_tdstSuperObject *p_SuperObjPerso)
{
  M_GetActionParam(p_SuperObjPerso, ucN, MTH_M_xLongToReal(0), M_tduGetSetParam_xValue);
}

/* 0x004F2090 */
int fn_lGetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    return p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].lValue;
}

/* 0x004F2040 */
void fn_vSetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, int lValue)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].lValue = lValue;
}

/* 0x004F20E0 */
void __cdecl fn_vSetActionParamp_stVertex(unsigned char ucN,
                                          HIE_tdstSuperObject *p_SuperObjPerso,
                                          MTH3D_tdstVector *p_stVertex)
{
    tdstIntelligence *p_stIntellOrReflex = M_GetIntellOrReflex(AI_M_stGetMindOfSuperObj(p_SuperObjPerso));
    MTH3D_M_vCopyVector( &M_tduGetSetParam_stVertexValue(&M_ActionParam(p_stIntellOrReflex).a_uParam[ucN]), p_stVertex );
}

/* 0x004F2170 */
MTH3D_tdstVector *__cdecl fn_p_stGetActionParamp_stVertex(unsigned char ucN,
                                                          HIE_tdstSuperObject *p_SuperObjPerso)
{
  tdstIntelligence *p_stIntellOrReflex = M_GetIntellOrReflex(AI_M_stGetMindOfSuperObj(p_SuperObjPerso));
    return(&M_tduGetSetParam_stVertexValue(&M_ActionParam(p_stIntellOrReflex).a_uParam[ucN]) );
}

void __cdecl fn_vSetActionParamStateValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso, struct tdstState_ *hState)
{
  M_SetActionParam(p_SuperObjPerso, ucN, hState, M_tduGetSetParam_HandleToState);
}

struct tdstState_ *__cdecl fn_xGetActionParamStateValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso)
{
  M_GetActionParam(p_SuperObjPerso, ucN, NULL, M_tduGetSetParam_HandleToState);
}

struct tdstLipsSynchroTable_ *fn_p_stGetActionParamhLipsSynchro(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso)
{
  M_GetActionParam(p_SuperObjPerso, ucN, NULL, M_tduGetSetParam_hLipsSynchro);
}
