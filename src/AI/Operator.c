#include "AI.h"
#include "AI/ProtOper.h"
#include "AI/EnumType.h"
#include "GAM.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "AI/ConvVar.h"

#include "AI/Getset.h"

#include <math.h>

static const unsigned long AI_OPER_xDivEpsilon_bits = 0x00800005u;
static const unsigned long AI_OPER_xOne_bits        = 0x3F800000u;
#define AI_OPER_xDivEpsilon  (*(const float *)&AI_OPER_xDivEpsilon_bits)
#define AI_OPER_xOne         (*(const float *)&AI_OPER_xOne_bits)

#include "AI/AITools.h"
#include "AI/StrIntel.h"

extern void __cdecl fn_vOperatorGetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                          HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stValue);
#include "AI/EnumFild.h"

extern void __cdecl fn_vOperatorGetField(tdeFieldId eFieldId, HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stValue);

extern void __cdecl fn_vGetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,
        tdeTypeInterpret eTypeInterpret, unsigned char ucVarId, unsigned char ucIndex, tdeFieldId eFieldId,
        tdstGetSetParam *p_stValue);

extern void __cdecl fn_vSetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,
        tdeTypeInterpret eTypeInterpret, unsigned char ucVarId, unsigned char ucIndex, tdeFieldId eFieldId,
        tdstGetSetParam *p_stValue);

extern void __cdecl fn_vOperatorSetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                          HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stValue);

extern void __cdecl fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, MTH3D_tdstVector *p_stVector, MTH_tdxReal xReal);
extern void __cdecl fn_vBuildVectorForAffectOperator(unsigned char ucXYZflag, tdstGetSetParam *p_stParam, MTH_tdxReal xReal);

static const unsigned long AI_OPER_xZero_bits = 0x00000000u;
#define AI_OPER_xZero        (*(const float *)&AI_OPER_xZero_bits)

#include <stddef.h>

#include <stddef.h>
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"

#include "AI/EnumOper.h"

#include "AI/StrIntel.h"

#include "AI/ActConst.h"
#include "AI/AI_Erm.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"

#define AI_MTH_M_lAdd(A,B) ( (A)+(B) )
#define AI_MTH_M_lSub(A,B) ( (A)-(B) )
#define AI_MTH_M_lMul(A,B) ( (A)*(B) )
#define AI_MTH_M_lDiv(A,B) ( (A)/(B) )
#define AI_MTH_M_xAdd(A,B) MTH_M_xAdd(A,B)
#define AI_MTH_M_xSub(A,B) MTH_M_xSub(A,B)
#define AI_MTH_M_xMul(A,B) MTH_M_xMul(A,B)
#define AI_MTH_M_xDiv(A,B) MTH_M_xDiv(A,B)
#define M_Operator_Arith(ucIsThereFloat,Func,p_stParam1,p_stParam2,p_stValue) \
if ((ucIsThereFloat)) \
{ \
    M_Full_GetSetParam_Float(p_stValue, \
      AI_MTH_M_x##Func( \
      M_GetSetParam_xValue(p_stParam1), \
      M_GetSetParam_xValue(p_stParam2)  \
      ) \
    ); \
} \
else \
{ \
    M_Full_GetSetParam_Integer(p_stValue, \
      AI_MTH_M_l##Func(  \
      M_GetSetParam_lValue(p_stParam1), \
      M_GetSetParam_lValue(p_stParam2)  \
      ) \
    ); \
}

void fn_vOperatorSetDsgVar(unsigned char ucVarId,unsigned char ucIndex,HIE_tdstSuperObject *hSuperObjPerso,tdstGetSetParam *p_stValue);
void fn_vGetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,tdeTypeInterpret eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,tdeFieldId eFieldId,tdstGetSetParam *p_stValue);
void fn_vSetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,tdeTypeInterpret eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,tdeFieldId eFieldId,tdstGetSetParam *p_stValue);
void fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag,MTH3D_tdstVector *p_stVector,MTH_tdxReal xReal);
void fn_vBuildVectorForAffectOperator(unsigned char ucXYZflag,tdstGetSetParam *p_stParam,MTH_tdxReal xReal);
void __cdecl fn_vOperatorSetField(enum tdeFieldId_ eFieldId,HIE_tdstSuperObject *hSuperObjPerso,tdstGetSetParam *p_stValue);

/* 0x004EC020 */
tdstNodeInterpret *__cdecl fn_p_stOperatorGetPerso(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, HIE_tdstSuperObject **hSuperObjPersoFound)
{
  HIE_tdstSuperObject *hSuperObjPerso;
  tdstGetSetParam stValue;

	M_EvalNextParameter(&stValue);

  hSuperObjPerso = M_GetSetParam_p_stSupObjValue(&stValue);
	*hSuperObjPersoFound=hSuperObjPerso;
	return(p_stTree);
}

/* 0x004EC060 */
tdstNodeInterpret *__cdecl fn_p_stArrayOperator(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	unsigned char ucVarId=0;
	unsigned char ucIndex=0;
	HIE_tdstSuperObject *hSuperObjPerso=p_SuperObjPerso;
	tdeTypeInterpret eTypeInterpret = M_GetTypeInterpret(p_stTree);

	if (eTypeInterpret==E_ti_Operator)
	{
		p_stTree++;
		p_stTree=fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree,&hSuperObjPerso);
	}

	ucVarId= (unsigned char) M_ucVarIdInterpret(p_stTree);
	p_stTree++;

	M_EvalNextParameter(p_stValue);
	ucIndex=(unsigned char) M_lValueInterpret(p_stValue);

	fn_vOperatorGetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);

	return(p_stTree);
}

/* 0x004EC0C0 */
void __cdecl fn_vOperatorGetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                   HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stValue)
{
   if (fn_ucGetDsgVar(ucVarId, ucIndex, AI_M_stGetMindOfSuperObj(hSuperObjPerso), p_stValue)==C_INVALID_GET)
   {
   }
}

/* 0x004EC0F0 */
tdstNodeInterpret *fn_p_stDotOperator(HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	HIE_tdxHandleToSuperObject hSuperObjPerso;
	tdeTypeInterpret eTypeInterpret;
	unsigned char ucIndex=0;

    p_stTree=fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree,&hSuperObjPerso);

	eTypeInterpret = M_GetTypeInterpret(p_stTree);

    if (eTypeInterpret==E_ti_DsgVarRef)
    {
       unsigned char ucVarId = (unsigned char) M_ucVarIdInterpret(p_stTree);
			 p_stTree ++;
       fn_vOperatorGetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
    }
	else if (eTypeInterpret==E_ti_Field)
    {
       enum tdeFieldId_ eFieldId = M_eFieldIdInterpret(p_stTree);
			 p_stTree ++;
       fn_vOperatorGetField(eFieldId,hSuperObjPerso,p_stValue);
	}
	else if ( (eTypeInterpret==E_ti_Operator) && (M_eOperatorIdInterpret(p_stTree)==eOperator_ModelCast) )
	{

		p_stTree=fn_p_stEvalTree(p_SuperObjPerso,p_stTree,p_stValue);
	}
    return(p_stTree);
}

/* 0x004EC180 */
void __cdecl fn_vOperatorGetField(tdeFieldId eFieldId, HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stValue)
{
   if (fn_ucGetFieldValue(eFieldId, hSuperObjPerso, p_stValue) == C_INVALID_GET)
   {
	  M_AIFatalError(E_uwAIFatalInvalidAccessToField);
   }
}

/* 0x004EC1B0 */
tdstNodeInterpret *__cdecl fn_p_stVectorDotOperator(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdeOperatorId eOperatorId=M_eOperatorIdInterpret(p_stTree-1);

    M_EvalNextParameter(p_stValue);
    if (M_IsVectorType(p_stValue))
	{
    	MTH3D_tdstVector *p_stVector=&M_GetSetParam_stVertexValue(p_stValue);

		switch(eOperatorId)
		{
			case eOperator_GetVectorX:
				M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xGetXofVector(p_stVector) );
				return(p_stTree);

			case eOperator_GetVectorY:
				M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xGetYofVector(p_stVector) );
				return(p_stTree);

			case eOperator_GetVectorZ:
				M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xGetZofVector(p_stVector) );
				return(p_stTree);
		default:
		  break;
		}
	}
    return(p_stTree);
}

/* 0x004EC890 */
void __cdecl fn_vOperatorSetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                   HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stValue)
{
   if (fn_ucSetDsgVar(ucVarId, ucIndex, AI_M_stGetMindOfSuperObj(hSuperObjPerso), p_stValue)==C_INVALID_SET)
   {

   }
}

/* 0x004EC8C0 */
void __cdecl fn_vGetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,tdeTypeInterpret eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,tdeFieldId eFieldId,tdstGetSetParam *p_stValue)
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

/* 0x004EC910 */
void __cdecl fn_vSetFieldOrDsgVarForAffectOperator(HIE_tdstSuperObject *hSuperObjPerso,tdeTypeInterpret eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,tdeFieldId eFieldId,tdstGetSetParam *p_stValue)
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

/* 0x004EC960 */
void __cdecl fn_vOperatorSetField(enum tdeFieldId_ eFieldId,HIE_tdstSuperObject *hSuperObjPerso,tdstGetSetParam *p_stValue)
{
   if (fn_ucSetFieldValue(eFieldId, hSuperObjPerso, p_stValue) == C_INVALID_SET)
   {
	  M_AIFatalError(E_uwAIFatalInvalidAccessToField);
   }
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
void __cdecl fn_vBuildVectorForAffectOperator(unsigned char ucXYZflag, tdstGetSetParam *p_stParam,
                                              MTH_tdxReal xReal)
{
	MTH3D_tdstVector *p_stVector=&M_GetSetParam_stVertexValue(p_stParam);
	MTH3D_M_vNullVector(p_stVector);
	fn_vSetVectorComponentForAffectOperator(ucXYZflag,p_stVector,xReal);
	M_GetSetParam_Type(p_stParam)=E_vt_Vector;
}

HIE_tdstSuperObject *g_hCurrentSuperObjPerso=NULL;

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

/* 0x004ECA50 */
tdstNodeInterpret *__cdecl fn_p_stUltraOperator(HIE_tdstSuperObject *hCurrentSuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hNewCurrentSuperObjPerso;

    p_stTree=fn_p_stOperatorGetPerso(hCurrentSuperObjPerso,p_stTree,&hNewCurrentSuperObjPerso);

	fn_vSetUltraOperatorPerso(hCurrentSuperObjPerso,hNewCurrentSuperObjPerso);
	M_EvalOneParameter(hCurrentSuperObjPerso,p_stTree,p_stTree,p_stValue);
   	return(p_stTree);
}

/* 0x004ECA90 */
tdstNodeInterpret *__cdecl fn_p_stModelCastOperator(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hSuperObjPersoToCast;
	struct AI_tdstAIModel_ *p_stCastedModel;

	M_EvalNextParameter(p_stValue);
	p_stCastedModel=M_GetSetParam_p_stModel(p_stValue);

    p_stTree=fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree,&hSuperObjPersoToCast);
	M_Full_GetSetParam_Perso(p_stValue,hSuperObjPersoToCast);
	return(p_stTree);
}
