#include <stdio.h>
#include "AI.h"
#include "AI/CFast.h"
#include "AI/ProtKey.h"
#include "ERM/CpaError.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "GAM.h"
#include "AI/ActConst.h"
#include "AI/StrIntel.h"
#include "AI/EnumKey.h"
#include "AI/WP_Handl.h"
#include "FON/FonPub.h"

#include "GAM/Macros.h"

/* 0x005019C0 */
tdstNodeInterpret *__cdecl fn_p_stMeKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
  M_GetSetParam_p_stEngineObjValue(p_stValue) = M_GetEngineObject(p_SuperObjPerso);
  M_GetSetParam_Type(p_stValue) = E_vt_Perso;
  return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stSkipThenElseParameter(
    tdstNodeInterpret *p_stTree, tdstNodeInterpret *p_stTreeInit);

/* 0x00501BD0 */
tdstNodeInterpret *__cdecl fn_p_stSkipThenElseParameter(tdstNodeInterpret *p_stTree, tdstNodeInterpret *p_stTreeInit)
{
	if(M_NodeToSkip(p_stTreeInit))
	{
		return (p_stTreeInit+M_NodeToSkip(p_stTreeInit));
	}
	else
	{
		p_stTree = fn_p_stSwapNextParameter(p_stTree + 1);
		M_NodeToSkip(p_stTreeInit)=(unsigned short) (p_stTree-p_stTreeInit);
	}
	return p_stTree;
}

char gcSimulateRelease = 1;

char gcSimulateNotU64 = 0;

/* 0x00501C10 */
tdstNodeInterpret *__cdecl fn_p_stIfDebug(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeKeyWordId_	eKeyId=M_eKeyWordIdInterpret(p_stTree-1);
	p_SuperObjPerso=p_SuperObjPerso;
	p_stValue=p_stValue;
	if((eKeyId == eKeyWord_IfDebug) && (gcSimulateRelease))
	{
		p_stTree = fn_p_stSkipThenElseParameter(p_stTree-1, p_stTree-1);
	}
	M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

/* 0x00501C50 */
tdstNodeInterpret *__cdecl fn_p_stIfNotU64(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeKeyWordId_	eKeyId=M_eKeyWordIdInterpret(p_stTree-1);
	p_SuperObjPerso=p_SuperObjPerso;
	p_stValue=p_stValue;
	if((eKeyId == eKeyWord_IfNotU64) && (gcSimulateNotU64))
	{
		p_stTree = fn_p_stSkipThenElseParameter(p_stTree-1, p_stTree-1);
	}
	M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

#include "GAM/ObjType.h"
#include "GAM/Macros.h"
#include "AI/AI_Struc.h"
