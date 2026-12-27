#include <string.h>
#include "acp_base.h"
#include "MTH/MTH_flt.h"
#include "AI.h"
#include "AI/ConvFild.h"
#include "AI/Getset.h"
#include "AI/AITools.h"
#include "AI/ProtFild.h"
#include "AI/EnumVar.h"

/* 0x004EB570 */
unsigned int fn_ulSizeOfDsgVar(tdeDsgVarTypeId eDsgVarTypeId, unsigned char ucNbElt)
{
    switch (eDsgVarTypeId) {
    case eDsgVarType_Caps: return 4;
    case eDsgVarType_Graph: return 4;
    case eDsgVarType_Boolean: return 1;
    case eDsgVarType__128To127: return 1;
    case eDsgVarType_0To255: return 1;
    case eDsgVarType__32768To32767: return 2;
    case eDsgVarType_0To65535: return 2;
    case eDsgVarType_Integer: return 4;
    case eDsgVarType_PositiveInteger: return 4;
    case eDsgVarType_Float: return 4;
    case eDsgVarType_WayPoint: return 4;
    case eDsgVarType_Perso: return 4;
    case eDsgVarType_Input: return 4;
    case eDsgVarType_SoundEvent: return 4;
    case eDsgVarType_Light: return 4;
    case eDsgVarType_SuperObject: return 4;
    case eDsgVarType_SOLinks: return 4;
    case eDsgVarType_Text: return 4;
    case eDsgVarType_List: return 8;
    case eDsgVarType_Vector: return 12;
    case eDsgVarType_Action: return 4;
    case eDsgVarType_Comport: return 4;
    case eDsgVarType_GameMaterial: return 4;
    case eDsgVarType_VisualMaterial: return 4;
    case eDsgVarType_VectorArray:
        return (unsigned int)ucNbElt * 12 + 8;
    case eDsgVarType_IntegerArray:
    case eDsgVarType_FloatArray:
    case eDsgVarType_PersoArray:
    case eDsgVarType_WayPointArray:
    case eDsgVarType_GraphArray:
    case eDsgVarType_TextArray:
    case eDsgVarType_SuperObjectArray:
    case eDsgVarType_SOLinksArray:
    case eDsgVarType_SoundEventArray:
        return ((unsigned int)ucNbElt - 1) * 4 + 12;
    default:
        return 0;
    }
}

/* 0x004F1E50 */
void __cdecl fn_vSetFieldTypeInteger(struct tdstGetSetParam_ *p_stGetSetParam)
{
  fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
}

void fn_vSetFieldTypeComport(struct tdstGetSetParam_ *p_stGetSetParam)
{
#if defined(__DEBUG_AI__)
	M_VerifyTypeOfParamAction(p_stGetSetParam,E_vt_Comport);
#endif
}

void fn_vSetFieldTypeVector(struct tdstGetSetParam_ *p_stGetSetParam)
{
#if defined(__DEBUG_AI__)
	M_VerifyTypeOfParamAction(p_stGetSetParam,E_vt_Vector);
#endif
	p_stGetSetParam=p_stGetSetParam;
}

/* 0x004F1E60 */
unsigned char fn_ucSetFieldValue(enum tdeFieldId_ eFieldId, HIE_tdstSuperObject *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
    enum tdeFieldTypeId_ eFieldType=fn_eGetEngineFieldType(eFieldId);
	tdp_fn_cSetFunctionPtr p_fn_cSetFieldFunction=fn_p_fn_pGetFieldSetFunctionPtr(eFieldId);
    tdp_fn_vSetTypeFunctionPtr p_fn_vSetFieldTypeFunction=fn_p_fn_pGetFieldTypeSetFunctionPtr(eFieldType);

    p_fn_vSetFieldTypeFunction(p_stGetSetParam);

    return(p_fn_cSetFieldFunction(hSuperObjPerso,p_stGetSetParam));
}

/* 0x004F1EA0 */
void __cdecl fn_vGetFieldTypeFloat(tdstGetSetParam *p_stGetSetParam)
{
  if (!M_IsFloatType(p_stGetSetParam))
  {
	M_Full_GetSetParam_Float(p_stGetSetParam,MTH_M_xLongToReal(M_GetSetParam_lValue(p_stGetSetParam)));
  }
}

/* 0x004F1EC0 */
void __cdecl fn_vGetFieldTypeInteger(tdstGetSetParam *p_stGetSetParam)
{
  if (M_IsFloatType(p_stGetSetParam))
  {
	M_Full_GetSetParam_Integer(p_stGetSetParam,MTH_M_xRealToLong(M_GetSetParam_xValue(p_stGetSetParam)));
  }
}

void fn_vGetFieldTypeComport(struct tdstGetSetParam_ *p_stGetSetParam)
{
#if defined(__DEBUG_AI__)
	M_VerifyTypeOfParamAction(p_stGetSetParam,E_vt_Comport);
#endif
}

void fn_vGetFieldTypeVector(struct tdstGetSetParam_ *p_stGetSetParam)
{
#if defined(__DEBUG_AI__)
	M_VerifyTypeOfParamAction(p_stGetSetParam,E_vt_Vector);
#endif
	p_stGetSetParam=p_stGetSetParam;
}

/* 0x004F1EE0 */
unsigned char fn_ucGetFieldValue(enum tdeFieldId_ eFieldId, HIE_tdstSuperObject *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
    enum tdeFieldTypeId_ eFieldType=fn_eGetEngineFieldType(eFieldId);
	tdp_fn_cGetFunctionPtr p_fn_cGetFieldFunction=fn_p_fn_pGetFieldGetFunctionPtr(eFieldId);
    tdp_fn_vGetTypeFunctionPtr p_fn_vGetFieldTypeFunction=fn_p_fn_pGetFieldTypeGetFunctionPtr(eFieldType);
    char                  ret                        = C_INVALID_SET;

    M_GetSetParam_Clear(p_stGetSetParam);

    ret = p_fn_cGetFieldFunction(hSuperObjPerso,p_stGetSetParam);

    if (ret == C_VALID_GET)
    {

        p_fn_vGetFieldTypeFunction(p_stGetSetParam);
    }
    return(ret);
}
