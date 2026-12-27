#include <string.h>
#pragma intrinsic(memcpy)
#include "AI.h"
#include "AI/AI_Struc.h"
#include "AI/ConvVar.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GAM.h"
#include "HIE/HieSpObj.h"
#include "AI/DsgMem.h"
#include "AI/List.h"
#include "FON/FonPub.h"

#include "AI/AITools.h"

#define M_TEST_TRUNCATED(p_stGetSetParam,expression,a,b) (void) fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam)

#include "AI/ProtVar.h"

/* 0x004EB650 */
unsigned char fn_ucGetDsgVarFloat(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	MTH_tdxReal xValue=(C_TypeOfFloat) (*((C_TypeOfFloat *)pMyVarAddr));
    ucIndex=ucIndex;
	M_Full_GetSetParam_Float(p_stGetSetParam,xValue);
	return(C_VALID_GET);
}

/* 0x004EB670 */
unsigned char fn_ucGetDsgVarPerso(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfPerso hSuperObjectPerso =(C_TypeOfPerso) (*((C_TypeOfPerso *)pMyVarAddr));
    ucIndex=ucIndex;
	M_Full_GetSetParam_Perso(p_stGetSetParam,hSuperObjectPerso);
	if (hSuperObjectPerso==NULL)
		return(C_INVALID_GET);
	return(C_VALID_GET);
}

/* 0x004EB6C0 */
unsigned char fn_ucGetDsgVarInput(void* pMyVarAddr, void* p_vValue, tdstGetSetParam* p_stGetSetParam)
{
    IPT_tdstEntryElement* hEntryElement = *(IPT_tdstEntryElement**)pMyVarAddr;

    *(IPT_tdstEntryElement**)&p_stGetSetParam->uParam = hEntryElement; p_stGetSetParam->eType = E_vt_Button;

    if (hEntryElement == NULL) return 0; return 1;
}

unsigned char fn_ucGetDsgVarSoundEvent(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    void * p_vSoundEvent = *(void * *)pMyVarAddr;
    ucIndex=ucIndex;
    *(void * *)&p_stGetSetParam->uParam = p_vSoundEvent;
    p_stGetSetParam->eType = E_vt_SoundEvent;
    if (p_vSoundEvent==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVarLight(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    struct GLI_tdstLight_ * p_stLight = *(struct GLI_tdstLight_ * *)pMyVarAddr;
    ucIndex=ucIndex;
    *(struct GLI_tdstLight_ * *)&p_stGetSetParam->uParam = p_stLight;
    p_stGetSetParam->eType = E_vt_Light;
    if (p_stLight==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

/* 0x004EB720 */
unsigned char fn_ucGetDsgVarSuperObject(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfSuperObject hSuperObject =(C_TypeOfSuperObject) (*((C_TypeOfSuperObject *)pMyVarAddr));
    ucIndex=ucIndex;
    M_Full_GetSetParam_SuperObject(p_stGetSetParam,hSuperObject);
    if (hSuperObject==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVarSOLinks(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    struct tdstSuperObjectLinks_ * hSOLinks = *(struct tdstSuperObjectLinks_ * *)pMyVarAddr;
    ucIndex=ucIndex;
    *(struct tdstSuperObjectLinks_ * *)&p_stGetSetParam->uParam = hSOLinks;
    p_stGetSetParam->eType = E_vt_SOLinks;
    if (hSOLinks==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

/* 0x004EB760 */
unsigned char fn_ucGetDsgVarVector(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	MTH3D_tdstVector *p_stVertex=(C_TypeOfVector *)pMyVarAddr;
    ucIndex=ucIndex;
	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,p_stVertex);
	return(C_VALID_GET);
}

/* 0x004EB790 */
unsigned char fn_ucGetDsgVarCaps(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfCaps ulCaps=(*((C_TypeOfCaps *)pMyVarAddr));
    ucIndex=ucIndex;
    M_Full_GetSetParam_Caps(p_stGetSetParam, ulCaps);

    return(C_VALID_GET);
}

/* 0x004EB7B0 */
unsigned char fn_ucGetDsgVarGraph(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfGraph hGraph=(*((C_TypeOfGraph *)pMyVarAddr));
    ucIndex=ucIndex;
    M_Full_GetSetParam_Graph(p_stGetSetParam, hGraph);

    return(C_VALID_GET);
}

/* 0x004EB7D0 */
unsigned char fn_ucGetDsgVarWayPoint(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfWayPoint hWayPoint=(*((C_TypeOfWayPoint *)pMyVarAddr));
    ucIndex=ucIndex;
    M_Full_GetSetParam_WayPoint(p_stGetSetParam,hWayPoint);

    return(C_VALID_GET);
}

/* 0x004EB7F0 */
unsigned char fn_ucGetDsgVarAction(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfAction hAction =(C_TypeOfAction) (*((C_TypeOfAction *)pMyVarAddr));
    M_Full_GetSetParam_Action(p_stGetSetParam,hAction);
    ucIndex=ucIndex;
    if (hAction==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

/* 0x004EB810 */
unsigned char fn_ucGetDsgVarComport(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfComport p_stComport =(C_TypeOfComport) (*((C_TypeOfComport *)pMyVarAddr));
    ucIndex=ucIndex;
	M_Full_GetSetParam_pComport(p_stGetSetParam,p_stComport);
   	if (p_stComport==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

/* 0x004EB830 */
unsigned char fn_ucGetDsgVarText(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    C_TypeOfText hText=(C_TypeOfText) (*((C_TypeOfText *)pMyVarAddr));
    ucIndex=ucIndex;
    M_Full_GetSetParam_hText(p_stGetSetParam,hText);
  if ( hText == FON_C_xInvalidTextHandle )
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

/* 0x004EB850 */
unsigned char fn_ucGetDsgVarList(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    ucIndex=ucIndex;
    M_Full_GetSetParam_List(p_stGetSetParam,((C_TypeOfList1 *)pMyVarAddr) );
    return(C_VALID_GET);
}

/* 0x004EB870 */
unsigned char fn_ucGetDsgVarBoolean(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    long lValue=( (long) (* ((C_TypeOfBoolean *)pMyVarAddr) ) );
    ucIndex=ucIndex;
    M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
    return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVar_128To127(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    long lValue=( (long) (* ((C_TypeOf_128To127 *)pMyVarAddr) ) );
    ucIndex=ucIndex;
    M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
    return(C_VALID_GET);
}

/* 0x004EB890 */
unsigned char fn_ucGetDsgVar0To255(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	long lValue=( (long) (* ((C_TypeOf0To255 *)pMyVarAddr) ) );
	ucIndex=ucIndex;
	M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
	return(C_VALID_GET);
}

/* 0x004EB8B0 */
unsigned char fn_ucGetDsgVar_32768To32767(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	long lValue=( (long) (* ((C_TypeOf_32768To32767 *)pMyVarAddr) ) );
	ucIndex=ucIndex;
	M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
	return(C_VALID_GET);
}

/* 0x004EB8D0 */
unsigned char fn_ucGetDsgVar0To65535(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	long lValue=( (long) (* ((C_TypeOf0To65535 *)pMyVarAddr) ) );
	ucIndex=ucIndex;
	M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
	return(C_VALID_GET);
}

/* 0x004EB8F0 */
unsigned char fn_ucGetDsgVarInteger(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	long lValue=( (long) (* ((C_TypeOfInteger *)pMyVarAddr) ) );
	ucIndex=ucIndex;
	M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
	return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVarPositiveInteger(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	long lValue=( (long) (* ((C_TypeOfPositiveInteger *)pMyVarAddr) ) );
	ucIndex=ucIndex;
	M_Full_GetSetParam_Integer(p_stGetSetParam,lValue);
	return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVarGameMaterial(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	C_TypeOfGameMaterial hGameMaterial=( (C_TypeOfGameMaterial) ( *((C_TypeOfGameMaterial *)pMyVarAddr) ) );
	ucIndex=ucIndex;
	M_Full_GetSetParam_hGameMaterial(p_stGetSetParam,hGameMaterial);
	if (!GMT_fn_b_ulIsValid(hGameMaterial))
		return(C_INVALID_GET);
	return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVarVisualMaterial(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
    struct tdstVisualMaterial_ * hVisualMaterial = *(struct tdstVisualMaterial_ * *)pMyVarAddr;
    ucIndex=ucIndex;
    *(struct tdstVisualMaterial_ * *)&p_stGetSetParam->uParam = hVisualMaterial;
    p_stGetSetParam->eType = E_vt_VisualMaterial;
    if (hVisualMaterial==NULL)
       return(C_INVALID_GET);
    return(C_VALID_GET);
}

/* 0x004EB960 */
unsigned char fn_ucGetDsgVarArray(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	unsigned char ret=C_INVALID_GET;
	tdstArray *p_stArray=(tdstArray*) pMyVarAddr;
	tdeDsgVarTypeId eDsgVarTypeId=M_ARRAY_TYPE(p_stArray);
	{
		tdp_fn_ucGetDsgVarFunctionPtr p_fn_ucGetDsgVar=fn_p_fn_pGetDsgVarGetFunctionPtr(eDsgVarTypeId);
		ret=p_fn_ucGetDsgVar((void *) M_ARRAY_ELEMENT(p_stArray,ucIndex),0,p_stGetSetParam);
	}
	return(ret);
}

/* 0x004EB9B0 */
unsigned char __cdecl fn_ucGetDsgVar(unsigned char ucId, unsigned char ucIndex,
                                     AI_tdstMind *p_stMind, tdstGetSetParam *p_stGetSetParam)
{
    return (fn_ucGetDsgVarValue((void *)M_GetDsgVarAddr(p_stMind, ucId), ucIndex,
                                M_GetDsgVarType(p_stMind, ucId), p_stGetSetParam));
}

/* 0x004EB9F0 */
unsigned char fn_ucGetDsgVarValue(void *pMyVarAddr,unsigned char ucIndex,tdeDsgVarTypeId eDsgVarTypeId,tdstGetSetParam *p_stGetSetParam)
{
	tdp_fn_ucGetDsgVarFunctionPtr p_fn_ucGetDsgVar=fn_p_fn_pGetDsgVarGetFunctionPtr(eDsgVarTypeId);
	return(p_fn_ucGetDsgVar(pMyVarAddr,ucIndex,p_stGetSetParam));
}

/* 0x004EBA10 */
unsigned char fn_ucSetDsgVarFloat(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
  ucIndex=ucIndex;
  *((C_TypeOfFloat *)pMyVarAddr) = (C_TypeOfFloat)  M_ReturnParam_xValue(p_stGetSetParam);
  return(C_VALID_SET);
}

/* 0x004EBA30 */
unsigned char fn_ucSetDsgVarPerso(void* pMyVarAddr, unsigned char ucValue, tdstGetSetParam* p_stGetSetParam)
{
    tdstEngineObject* p_stObject;
    p_stObject = p_stGetSetParam->uParam.p_stEngObjValue;
    if (p_stObject &&
        p_stObject->h_StandardGame) {
        *(HIE_tdstSuperObject**)pMyVarAddr = fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame);
        return 1;
    }
    *(HIE_tdstSuperObject**)pMyVarAddr = 0;
    return 1;
}

/* 0x004EBA60 */
unsigned char fn_ucSetDsgVarSuperObject(void* pMyVarAddr, unsigned char ucValue, tdstGetSetParam* p_stGetSetParam)
{
    HIE_tdstSuperObject* p_stObject;
    p_stObject = p_stGetSetParam->uParam.hSuperObject;

    if (p_stObject != NULL)
        *(HIE_tdstSuperObject**)pMyVarAddr = p_stObject;
    else
        *(HIE_tdstSuperObject**)pMyVarAddr = NULL;

    return 1;
}

unsigned char fn_ucSetDsgVarAction(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
   C_TypeOfAction hAction = M_GetSetParam_Dsg_Action(p_stGetSetParam);
   ucIndex=ucIndex;
   *((C_TypeOfAction *)pMyVarAddr)=(C_TypeOfAction) hAction;

   return(C_VALID_SET);
}

/* 0x004EBA80 */
unsigned char fn_ucSetDsgVarComport(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
   C_TypeOfComport p_stComport = M_GetSetParam_Dsg_Comport(p_stGetSetParam);
   ucIndex=ucIndex;
   *((C_TypeOfComport *)pMyVarAddr) = (C_TypeOfComport) p_stComport;
   if (p_stComport==NULL)
 	 return(C_INVALID_SET);
   return(C_VALID_SET);
}

/* 0x004EBAA0 */
unsigned char fn_ucSetDsgVarVector(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
   MTH3D_tdstVector *p_stVertex = &M_GetSetParam_stVertexValue(p_stGetSetParam);
   ucIndex=ucIndex;
   MTH3D_M_vCopyVector(((C_TypeOfVector *)pMyVarAddr),p_stVertex);
   return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVarText(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
  C_TypeOfText hText = M_GetSetParam_Dsg_Text(p_stGetSetParam);
  ucIndex=ucIndex;
  *((C_TypeOfText *)pMyVarAddr) = (C_TypeOfText) hText;

   return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVarCaps(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	C_TypeOfCaps ulCaps = M_GetSetParam_Dsg_Caps(p_stGetSetParam);
	ucIndex=ucIndex;
	*((C_TypeOfCaps *)pMyVarAddr) = (C_TypeOfCaps) ulCaps;

  return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVarGraph(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	C_TypeOfGraph hGraph = M_GetSetParam_Dsg_Graph(p_stGetSetParam);
	ucIndex=ucIndex;
	*((C_TypeOfGraph *)pMyVarAddr) = (C_TypeOfGraph) hGraph;

    return(C_VALID_SET);
}

/* 0x004EBA70 */
unsigned char fn_ucSetDsgVarWayPoint(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	C_TypeOfWayPoint hWayPoint = M_GetSetParam_Dsg_WayPoint(p_stGetSetParam);
	ucIndex=ucIndex;
	*((C_TypeOfWayPoint *)pMyVarAddr) = (C_TypeOfWayPoint) hWayPoint;

    return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVarList(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	tdstList *p_SrcList = (tdstList *) M_GetSetParam_Dsg_List(p_stGetSetParam);
	tdstList *p_TgtList = (tdstList *)pMyVarAddr;

	ucIndex=ucIndex;
	p_TgtList->ucNbElt = (unsigned char) M_Min(p_SrcList->ucNbElt, p_TgtList->ucMaxSize);
	memcpy((void*) p_TgtList->p_hTabElt,(void*) p_SrcList->p_hTabElt,p_TgtList->ucNbElt*C_SizeOfPersoInList);

  return(C_VALID_SET);
}

/* 0x004EBB10 */
unsigned char fn_ucSetDsgVarBoolean(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_INF_SUP, 0, 1);
	ucIndex=ucIndex;
	*((C_TypeOfBoolean *)pMyVarAddr) = (C_TypeOfBoolean) M_GetSetParam_Dsg_Boolean(p_stGetSetParam);
	return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVar_128To127(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_INF_SUP, -128, 127);
	ucIndex=ucIndex;
	*((C_TypeOf_128To127 *)pMyVarAddr) = (C_TypeOf_128To127) M_GetSetParam_Dsg__128To127(p_stGetSetParam);
	return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVar0To255(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_INF_SUP, 0, 255);
	ucIndex=ucIndex;
	*((C_TypeOf0To255 *)pMyVarAddr) = (C_TypeOf0To255) M_GetSetParam_Dsg_0To255(p_stGetSetParam);
	return(C_VALID_SET);
}

/* 0x004EBB30 */
unsigned char fn_ucSetDsgVar_32768To32767(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_INF_SUP, -32768, 32767);
	ucIndex=ucIndex;
	*((C_TypeOf_32768To32767 *)pMyVarAddr) = (C_TypeOf_32768To32767) M_GetSetParam_Dsg__32768To32767(p_stGetSetParam);
	return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVar0To65535(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_INF_SUP, 0, 65535);
	ucIndex=ucIndex;
	*((C_TypeOf0To65535 *)(pMyVarAddr)) = (C_TypeOf0To65535) M_GetSetParam_Dsg__32768To32767(p_stGetSetParam);
	return(C_VALID_SET);
}

/* 0x004EBB50 */
unsigned char fn_ucSetDsgVarInteger(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_NONE, 0, 0);
	ucIndex=ucIndex;
	*((C_TypeOfInteger *)(pMyVarAddr)) = (C_TypeOfInteger) M_GetSetParam_Dsg_Integer(p_stGetSetParam);
	return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVarPositiveInteger(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	M_TEST_TRUNCATED(p_stGetSetParam, M_INF, 0, 0);
	ucIndex=ucIndex;
	*((C_TypeOfPositiveInteger *)(pMyVarAddr)) = (C_TypeOfPositiveInteger) M_GetSetParam_Dsg_PositiveInteger(p_stGetSetParam);
	return(C_VALID_SET);
}

unsigned char fn_ucSetDsgVarGameMaterial(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	C_TypeOfGameMaterial hGameMaterial=M_GetSetParam_Dsg_GameMaterial(p_stGetSetParam);
	ucIndex=ucIndex;
	*((C_TypeOfGameMaterial *)pMyVarAddr) = (C_TypeOfGameMaterial) hGameMaterial;
	if (hGameMaterial==NULL)
 		 return(C_INVALID_SET);
	return(C_VALID_SET);
}

/* 0x004EBB70 */
unsigned char fn_ucSetDsgVarArray(void *pMyVarAddr,unsigned char ucIndex,tdstGetSetParam *p_stGetSetParam)
{
	unsigned char ret=C_INVALID_SET;
	tdstArray *p_stArray=(tdstArray*) pMyVarAddr;
	tdeDsgVarTypeId eDsgVarTypeId=M_ARRAY_TYPE(p_stArray);

		{
			tdp_fn_ucSetDsgVarFunctionPtr p_fn_ucSetDsgVar=fn_p_fn_pGetDsgVarSetFunctionPtr(eDsgVarTypeId);
			ret=p_fn_ucSetDsgVar((void *) M_ARRAY_ELEMENT(p_stArray,ucIndex),0,p_stGetSetParam);
		}

	return(ret);
}

/* 0x004EBBC0 */
unsigned char __cdecl fn_ucSetDsgVar(unsigned char ucId, unsigned char ucIndex,
                                     AI_tdstMind *p_stPerso, tdstGetSetParam *p_stGetSetParam)
{
	tdeDsgVarTypeId eDsgVarTypeId=M_GetDsgVarType(p_stPerso,ucId);
	tdp_fn_ucSetDsgVarFunctionPtr p_fn_ucSetDsgVar=fn_p_fn_pGetDsgVarSetFunctionPtr(eDsgVarTypeId);
    void *pMyVarAddr=(void*) M_GetDsgVarAddr(p_stPerso,ucId);

	return(p_fn_ucSetDsgVar(pMyVarAddr,ucIndex,p_stGetSetParam));
}

unsigned char FUN_004EBA60(void* pMyVarAddr, unsigned char ucValue, tdstGetSetParam* p_stGetSetParam)
{
    *(struct tdstSuperObjectLinks_**)pMyVarAddr = p_stGetSetParam->uParam.hSOLinks;
    return 1;
}
