#include <stddef.h>
#include "MTH/MTH_flt.h"
#include "MTH/MTH_xNeg.h"
#include "AI/AI_types.h"
#include "FON/fontext.h"
#include "GAM/GAM_types.h"
#include "DNM/DNM_types.h"
#include "DNM/DNM.h"
#include "MEC/MEC.h"
#include "AI/AITools.h"
#include "PRT/PRT_types.h"
#include "AI/WPWayPt.h"
#include "GAM/Actions/cineinfo.h"

/* 0x004E7E10 */
char *__cdecl fn_szGetStringFromTextOrStringParam(AI_tdstGetSetParam *p_stValue)
{
    char *pszString = NULL;

    if (p_stValue->eType == E_vt_String)
    {
        pszString = p_stValue->uParam.szString;
    }
    else if (p_stValue->eType == E_vt_Text)
    {
        pszString = FON_fn_szGetTextPointerForHandle(
            (FON_tdxHandleOfText)p_stValue->uParam.lValue);
    }

    return pszString;
}

/* 0x004E82A0 */
unsigned char fn_ucIsThereFloatIfYesConvertItToInteger(AI_tdstGetSetParam *p_stParam)
{
	unsigned char ucIsThereFloat = (unsigned char) M_IsFloatType(p_stParam);

	if (ucIsThereFloat)
	{
		long lValue;

		if ((M_GetSetParam_xValue(p_stParam) < MTH_C_MAX_LONG) &&
			(M_GetSetParam_xValue(p_stParam) > (-MTH_C_MAX_LONG)))
			lValue = MTH_M_xRealToLong(M_GetSetParam_xValue(p_stParam));
		else if (M_GetSetParam_xValue(p_stParam) > 0)
			lValue = MTH_C_MAX_LONG;
		else
			lValue =- MTH_C_MAX_LONG;

		M_Full_GetSetParam_Integer(p_stParam, lValue);
	}
	return(ucIsThereFloat);
}

/* 0x004E8310 */
unsigned char __cdecl fn_ucAreThereFloatIfYesConvertThem(AI_tdstGetSetParam *p_stParam1,
                                                         AI_tdstGetSetParam *p_stParam2)
{
    unsigned char ucIsThereFloat = (unsigned char)(p_stParam1->eType == E_vt_Float);
    if (ucIsThereFloat)
    {
        if (p_stParam2->eType != E_vt_Float)
            p_stParam2->uParam.xValue = (float)(long)p_stParam2->uParam.lValue;
    }
    else
    {
        ucIsThereFloat = (unsigned char)(p_stParam2->eType == E_vt_Float);
        if (ucIsThereFloat)
            p_stParam1->uParam.xValue = (float)(long)p_stParam1->uParam.lValue;
    }
    return ucIsThereFloat;
}

/* 0x004E8220 */
DNM_tdstReport *fn_pstGetDNMReport(HIE_tdxHandleToSuperObject p_SuperObjPerso)
{
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics   *p_stDynamics;

    if ((h_Dynam = M_GetMSHandle(p_SuperObjPerso, Dynam)) == NULL)
        return NULL;
    if ((p_stDynamics = (DNM_tdstDynamics *)fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return NULL;
    return DNM_M_p_stDynamicsGetReport(p_stDynamics);
}

/* 0x004E8370 */
void fn_vConvertParamToColor(struct tdstGetSetParam_ *p_stParam,struct GEO_tdstColor_ *p_stColor)
{
	MTH_tdxReal lValue, fValue, fFactor = MTH_M_xConstFloatToReal(0.01f);

	lValue = MTH_M_xLongToReal(M_GetSetParam_RedValue(p_stParam));
	if (MTH_M_bLess(lValue, MTH_C_ZERO))
		fValue = MTH_C_ZERO;
	else if (MTH_M_bGreater(lValue, MTH_M_xLongToReal(100)))
		fValue = MTH_C_ONE;
	else
		fValue = MTH_M_xMul(lValue, fFactor);
	p_stColor->xR = fValue;

	lValue = MTH_M_xLongToReal(M_GetSetParam_GreenValue(p_stParam));
	if (MTH_M_bLess(lValue, MTH_C_ZERO))
		fValue = MTH_C_ZERO;
	else if (MTH_M_bGreater(lValue, MTH_M_xLongToReal(100)))
		fValue = MTH_C_ONE;
	else
		fValue = MTH_M_xMul(lValue, fFactor);
	p_stColor->xG = fValue;

	lValue = MTH_M_xLongToReal(M_GetSetParam_BlueValue(p_stParam));
	if (MTH_M_bLess(lValue, MTH_C_ZERO))
		fValue = MTH_C_ZERO;
	else if (MTH_M_bGreater(lValue, MTH_M_xLongToReal(100)))
		fValue = MTH_C_ONE;
	else
		fValue = MTH_M_xMul(lValue, fFactor);
	p_stColor->xB = fValue;

	lValue = MTH_M_xLongToReal(M_GetSetParam_AlphaValue(p_stParam));
	if (MTH_M_bLess(lValue, MTH_C_ZERO))
		fValue = MTH_C_ZERO;
	else if (MTH_M_bGreater(lValue, MTH_M_xLongToReal(100)))
		fValue = MTH_C_ONE;
	else
		fValue = MTH_M_xMul(lValue, fFactor);
	p_stColor->xA = fValue;
}
