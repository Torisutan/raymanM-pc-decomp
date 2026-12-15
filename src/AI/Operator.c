#include "AI/AI_types.h"
#include "AI/ProtOper.h"
#include "AI/EnumType.h"
#include "GAM/GAM_types.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "AI/DsgVarTable.h"
#include "AI/Getset.h"
#include <math.h>
#include "AI/AITools.h"
#include "AI/StrIntel.h"
#include "AI/EnumFild.h"
#include <stddef.h>
#include "GAM/GAM_types.h"
#include <stddef.h>
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "AI/EnumOper.h"
#include "AI/StrIntel.h"
#include "AI/ActConst.h"
#include "AI/AI_Erm.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/Brain.h"

/* 0x004EC020 */
tdstNodeInterpret *__cdecl fn_p_stOperatorGetPerso(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, HIE_tdstSuperObject **hSuperObjPersoFound)
{
  HIE_tdstSuperObject *hSuperObjPerso;
  AI_tdstGetSetParam stValue;

	M_EvalNextParameter(&stValue);

  hSuperObjPerso = M_GetSetParam_p_stSupObjValue(&stValue);
	*hSuperObjPersoFound=hSuperObjPerso;
	return(p_stTree);
}

/* 0x004EC180 */
void __cdecl fn_vOperatorGetField(tdeFieldId eFieldId, HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stValue)
{
   if (fn_ucGetFieldValue(eFieldId, hSuperObjPerso, p_stValue) == C_INVALID_GET)
   {
	  M_AIFatalError(E_uwAIFatalInvalidAccessToField);
   }
}

/* 0x004EC960 */
void __cdecl fn_vOperatorSetField(unsigned long ulFieldId, void *p_stContext,
                                  void *p_stGetSetParam)
{
    if (fn_ucSetFieldValue(ulFieldId, p_stContext, (AI_tdstGetSetParam *)p_stGetSetParam) == 0)
        fn_vOnAIErm_M_UpdateLastError(0x22, (char *)0);
}

/* 0x004EC990 */
void __cdecl fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, MTH3D_tdstVector *p_stVector,
                                                     MTH_tdxReal xReal)
{
	switch(ucXYZflag)
	{
	  case 1:
		MTH3D_M_vSetXofVector(p_stVector,xReal);
		break;
	  case 2:
		MTH3D_M_vSetYofVector(p_stVector,xReal);
		break;
	  case 3:
  	    MTH3D_M_vSetZofVector(p_stVector,xReal);
	    break;
	}
}

/* 0x004EC9D0 */
void __cdecl fn_vBuildVectorForAffectOperator(unsigned char ucXYZflag, AI_tdstGetSetParam *p_stParam,
                                              MTH_tdxReal xReal)
{
	MTH3D_tdstVector *p_stVector=&M_GetSetParam_stVertexValue(p_stParam);
	MTH3D_M_vNullVector(p_stVector);
	fn_vSetVectorComponentForAffectOperator(ucXYZflag,p_stVector,xReal);
	M_GetSetParam_Type(p_stParam)=E_vt_Vector;
}

/* 0x004ECA20 */
void __cdecl fn_vGetUltraOperatorPerso(
    unsigned char         bYouHaveRightToUseThisFunction,
    HIE_tdstSuperObject  *hCurrentSuperObjPerso,
    HIE_tdstSuperObject **hNewSuperObjPerso)
{
    if (g_hCurrentSuperObjPerso  )
    {
        if (bYouHaveRightToUseThisFunction)
        {
            *hNewSuperObjPerso = g_hCurrentSuperObjPerso;
            g_hCurrentSuperObjPerso = NULL;
        }

    }
    else
        *hNewSuperObjPerso = hCurrentSuperObjPerso;
}

/* 0x004ECA00 */
void __cdecl fn_vSetUltraOperatorPerso(HIE_tdstSuperObject *hCurrentSuperObjPerso, HIE_tdstSuperObject *hNewCurrentSuperObjPerso)
{
  if (hCurrentSuperObjPerso==hNewCurrentSuperObjPerso)
  {
    g_hCurrentSuperObjPerso=NULL;
  }
  else
  {
    g_hCurrentSuperObjPerso=hNewCurrentSuperObjPerso;
  }
}

/* 0x004EC0C0 */
void __cdecl fn_vOperatorGetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                   HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stValue)
{
   if (fn_ucGetDsgVar(ucVarId, ucIndex, AI_M_stGetMindOfSuperObj(hSuperObjPerso), p_stValue)==C_INVALID_GET)
   {
   }
}

/* 0x004EC8C0 */
void __cdecl fn_vGetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,tdeTypeInterpret eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,tdeFieldId eFieldId,AI_tdstGetSetParam *p_stValue)
{
	if (eTypeInterpret==E_ti_DsgVarRef)
	{

        fn_vOperatorGetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
	}
	else if (eTypeInterpret==E_ti_Field)
	{

		fn_vOperatorGetField(eFieldId,hSuperObjPerso,p_stValue);
	}
}

/* 0x004EC890 */
void __cdecl fn_vOperatorSetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                   HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stValue)
{
   if (fn_ucSetDsgVar(ucVarId, ucIndex, AI_M_stGetMindOfSuperObj(hSuperObjPerso), p_stValue)==C_INVALID_SET)
   {

   }
}

/* 0x004EC910 */
void __cdecl fn_vSetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,tdeTypeInterpret eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,tdeFieldId eFieldId,AI_tdstGetSetParam *p_stValue)
{
  if (eTypeInterpret==E_ti_DsgVarRef)
  {

    fn_vOperatorSetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
  }
  else if (eTypeInterpret==E_ti_Field)
  {

	fn_vOperatorSetField(eFieldId,hSuperObjPerso,p_stValue);
  }
}
