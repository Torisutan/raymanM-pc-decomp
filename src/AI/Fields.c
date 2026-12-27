#include <string.h>
#include "acp_base.h"
#include "MTH/MTH_flt.h"
#include "AI.h"
#include "AI/AI_Struc.h"
#include "GAM/PlayAnim.h"
#include "AI/ConvFild.h"
#include "AI/Getset.h"
#include "POS.h"

#include "AI/AITools.h"

#include "MEC.h"

#include "MTH/MTH3D.h"
#include "AI/Procedur.h"

#include "AI/ProtFild.h"

extern unsigned char AI_g_ucLastMarioPadUsed;
extern short IPT_fn_vGetHAxisForPadNumber(unsigned char);
extern void IPT_fn_vSetHAxisForPadNumber(unsigned char, short);
extern short IPT_fn_wGetVAxisForPadNumber(unsigned char);
extern void IPT_fn_vSetVAxisForPadNumber(unsigned char, short);

extern void IPT_fn_vSetAnalogForceForPadNumber(unsigned char, float);
extern void IPT_fn_vSetTrueAnalogForceForPadNumber(unsigned char, float);
extern void IPT_fn_vSetRotationAngleForPadNumber(unsigned char, float);

extern float IPT_fn_xGetAnalogForceForPadNumber(unsigned char);
extern float IPT_fn_xGetTrueAnalogForceForPadNumber(unsigned char);
extern float IPT_fn_xGetRotationAngleForPadNumber(unsigned char);

/* 0x00506CC0 */
unsigned char fn_ucSetFieldDefaultFunction(void)
{
    return 0;
}

/* 0x00506CD0 */
unsigned char __cdecl fn_ucGetFieldPrevComportIntell(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                     tdstGetSetParam *p_stGetSetParam)
{
    tdstComport *p_stComport;

    p_stComport = M_GetPrevComport(AI_M_p_stGetIntelligence(M_pstGetMindOfBrain(M_GetMSHandle(hSuperObjPerso, Brain))));
    M_Full_GetSetParam_pComport(p_stGetSetParam, p_stComport);
    return(C_VALID_GET);
}

/* 0x00506D00 */
unsigned char __cdecl fn_ucGetFieldPrevComportReflex(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                     tdstGetSetParam *p_stGetSetParam)
{
    tdstComport *p_stComport;

    p_stComport = M_GetPrevComport(AI_M_p_stGetReflex(M_pstGetMindOfBrain(M_GetMSHandle(hSuperObjPerso, Brain))));
    M_Full_GetSetParam_pComport(p_stGetSetParam, p_stComport);
    return(C_VALID_GET);
}

#include "GAM/Actions/3dData.h"

unsigned char fn_ucGetFieldShadowScaleX(HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stGetSetParam)
{
	M_Full_GetSetParam_Float(p_stGetSetParam, fn_x3dDataGetShadowScaleXFromSO(hSuperObjPerso));

    return(C_VALID_GET);
}

unsigned char fn_ucSetFieldShadowScaleX(HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stGetSetParam)
{
	fn_v3dDataSetShadowScaleXInSO(hSuperObjPerso, M_GetSetParam_xValue(p_stGetSetParam));

    return(C_VALID_SET);
}

unsigned char fn_ucGetFieldShadowScaleY(HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stGetSetParam)
{
	M_Full_GetSetParam_Float(p_stGetSetParam, fn_x3dDataGetShadowScaleYFromSO(hSuperObjPerso));

    return(C_VALID_GET);
}

unsigned char fn_ucSetFieldShadowScaleY(HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stGetSetParam)
{
	fn_v3dDataSetShadowScaleYInSO(hSuperObjPerso, M_GetSetParam_xValue(p_stGetSetParam));

    return(C_VALID_SET);
}

/* 0x00506DB0 */
unsigned char __cdecl fn_ucGetFieldPosition(HIE_tdstSuperObject *hSuperObjPerso,
                                            tdstGetSetParam *p_stGetSetParam)
{

	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,POS_fn_vGetTranslationVectorReadOnly(hSuperObjPerso->hGlobalMatrix));
	return(C_VALID_GET);
}

unsigned char fn_ucSetFieldOrientation(HIE_tdxHandleToSuperObject hSuperObjPerso, tdstGetSetParam *p_stGetSetParam)
{
    hSuperObjPerso=hSuperObjPerso;
    p_stGetSetParam=p_stGetSetParam;
    return(C_INVALID_SET);
}

unsigned char fn_ucGetFieldOrientation(HIE_tdstSuperObject *hSuperObjPerso, tdstGetSetParam *p_stGetSetParam)
{
	MTH3D_tdstVector stVertexDirection, stVertex;

	MTH3D_M_vSetVectorElements(&stVertexDirection, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
	MAT_fn_vApplyOnVertex(&stVertexDirection,HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso),&stVertexDirection);

	    {
        MTH3D_tdstVector *p_stTrans = (MTH3D_tdstVector *)&hSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        MTH3D_M_vCopyVector(&stVertex, p_stTrans);
    }

	MTH3D_M_vSubVector(&stVertexDirection, &stVertexDirection, &stVertex);
	MTH3D_M_vNormalizeVector(&stVertexDirection,&stVertexDirection);

	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,&stVertexDirection);
	return(C_VALID_GET);
}

/* 0x00506EE0 */
unsigned char __cdecl fn_ucGetFieldSpeed(HIE_tdstSuperObject *hSuperObjPerso,
                                         tdstGetSetParam *p_stGetSetParam)
{
	MS_tdxHandleToDynam h_Dynam;

	MTH3D_tdstVector *p_stDest = &(M_GetSetParam_stVertexValue(p_stGetSetParam));
	h_Dynam = M_GetMSHandle(hSuperObjPerso,Dynam);

	M_GetSetParam_Type(p_stGetSetParam) = E_vt_Vector;
	if ( h_Dynam )
	{
		DNM_tdstDynamics *p_stDynamic;
		p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
		if ( p_stDynamic )
		{
			*p_stDest = *DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
			return(C_VALID_GET);
		}
	}
	MTH3D_M_vNullVector(p_stDest);
	return(C_VALID_GET);
}

/* 0x00506F40 */
unsigned char __cdecl fn_ucGetFieldNormSpeed(HIE_tdstSuperObject *hSuperObjPerso,
                                             tdstGetSetParam *p_stGetSetParam)
{
	MS_tdxHandleToDynam h_Dynam;

	h_Dynam = M_GetMSHandle(hSuperObjPerso,Dynam);

	M_GetSetParam_Type(p_stGetSetParam) = E_vt_Float;

	if (h_Dynam!=NULL)
	{
		DNM_tdstDynamics* pstDynamic;
		pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
		if ( pstDynamic )
		{
			MTH3D_tdstVector *p_stCurrSpeed = DNM_M_pDynamicsGetPreviousSpeed (pstDynamic);
			M_GetSetParam_xValue(p_stGetSetParam) = MTH3D_M_xNormVector(p_stCurrSpeed);
			return(C_VALID_GET);
		}
	}

	M_GetSetParam_xValue(p_stGetSetParam) = MTH_C_ZERO;
	return(C_VALID_GET);
}

/* 0x00506FA0 */
unsigned char __cdecl fn_ucGetFieldAbsoluteAxisX(HIE_tdstSuperObject *hSuperObjPerso,
                                                 tdstGetSetParam *p_stGetSetParam)
{
	POS_tdstCompletePosition *p_stAbsolutePosition = NULL;
	MTH3D_tdstVector *p_stI = NULL,*p_stJ = NULL,*p_stK = NULL;

	p_stAbsolutePosition  =  HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso);
	MAT_fn_vGetRotationVectors(p_stAbsolutePosition ,p_stI,p_stJ,p_stK);
	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,p_stI);

    return(C_VALID_GET);
}

unsigned char __cdecl fn_ucGetFieldAbsoluteAxisY(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                 tdstGetSetParam *p_stGetSetParam)
{
	POS_tdstCompletePosition *p_stAbsolutePosition = NULL;
	MTH3D_tdstVector *p_stI = NULL,*p_stJ = NULL,*p_stK = NULL;

	p_stAbsolutePosition  =  HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso);
	MAT_fn_vGetRotationVectors(p_stAbsolutePosition ,p_stI,p_stJ,p_stK);
	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,p_stI);

    return(C_VALID_GET);
}

unsigned char __cdecl fn_ucGetFieldAbsoluteAxisZ(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                 tdstGetSetParam *p_stGetSetParam)
{
	POS_tdstCompletePosition *p_stAbsolutePosition = NULL;
	MTH3D_tdstVector *p_stI = NULL,*p_stJ = NULL,*p_stK = NULL;

	p_stAbsolutePosition  =  HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso);
	MAT_fn_vGetRotationVectors(p_stAbsolutePosition ,p_stI,p_stJ,p_stK);
	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,p_stI);

    return(C_VALID_GET);
}

#include "IPT/IPT.h"

extern void IPT_fn_vSetGlobalVectorForPadNumber(unsigned char _ucPadNumber, MTH3D_tdstVector *_p_stVector);

extern void IPT_fn_vGetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector);

unsigned char fn_ucGetFieldPadGlobalVector(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    union { MTH3D_tdstVector stVector; unsigned int a3_ulWord[3]; } uVector;

    IPT_fn_vGetGlobalVectorForPadNumber(AI_g_ucLastMarioPadUsed, &uVector.stVector);
    ((unsigned int*)p_stGetSetParam)[0] = uVector.a3_ulWord[0]; ((unsigned int*)p_stGetSetParam)[1] = uVector.a3_ulWord[1]; ((unsigned int*)p_stGetSetParam)[2] = uVector.a3_ulWord[2]; p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

/* 0x00507020 */
unsigned char fn_ucSetFieldPadGlobalVector(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetGlobalVectorForPadNumber(AI_g_ucLastMarioPadUsed, (MTH3D_tdstVector*)p_stGetSetParam);
    return 1;
}

/* 0x00507040 */
unsigned char fn_ucGetFieldPadHorizontalAxis(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    p_stGetSetParam->uParam.lValue = IPT_fn_vGetHAxisForPadNumber(AI_g_ucLastMarioPadUsed); p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

/* 0x00507070 */
unsigned char fn_ucSetFieldPadHorizontalAxis(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetHAxisForPadNumber(AI_g_ucLastMarioPadUsed, (short)p_stGetSetParam->uParam.lValue);
    return 1;
}

/* 0x00507090 */
unsigned char fn_ucGetFieldPadVerticalAxis(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    p_stGetSetParam->uParam.lValue = IPT_fn_wGetVAxisForPadNumber(AI_g_ucLastMarioPadUsed); p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

/* 0x005070C0 */
unsigned char fn_ucSetFieldPadVerticalAxis(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetVAxisForPadNumber(AI_g_ucLastMarioPadUsed, (short)p_stGetSetParam->uParam.lValue);
    return 1;
}

/* 0x005070E0 */
unsigned char fn_ucGetFieldPadAnalogForce(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

/* 0x00507100 */
unsigned char fn_ucSetFieldPadAnalogForce(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed, *(float*)p_stGetSetParam);
    return 1;
}

/* 0x00507120 */
unsigned char fn_ucGetFieldPadTrueAnalogForce(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetTrueAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

/* 0x00507140 */
unsigned char fn_ucSetFieldPadTrueAnalogForce(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetTrueAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed, *(float*)p_stGetSetParam);
    return 1;
}

/* 0x00507160 */
unsigned char fn_ucGetFieldPadRotationAngle(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetRotationAngleForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

/* 0x00507180 */
unsigned char fn_ucSetFieldPadRotationAngle(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetRotationAngleForPadNumber(AI_g_ucLastMarioPadUsed, *(float*)p_stGetSetParam);
    return 1;
}

extern void IPT_fn_vSetSectorForPadNumber(unsigned char ucPadNumber, int lSector);

extern int IPT_fn_xGetSectorForPadNumber(unsigned char ucPadNumber);

/* 0x005071A0 */
unsigned char fn_ucGetFieldPadSector(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    *(int*)p_stGetSetParam = IPT_fn_xGetSectorForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucSetFieldPadSector(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    IPT_fn_vSetSectorForPadNumber(AI_g_ucLastMarioPadUsed, *(int*)p_stGetSetParam);
    return 1;
}

#include <windows.h>
unsigned char fn_ucGetFieldSystemDate(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    SYSTEMTIME stTime;

    GetLocalTime(&stTime);
    p_stGetSetParam->uParam.lValue = (stTime.wYear * 12 + stTime.wMonth) * 31 + stTime.wDay;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

#include <windows.h>
unsigned char fn_ucGetFieldSystemTime(void* p_stContext, tdstGetSetParam* p_stGetSetParam)
{
    SYSTEMTIME stTime;

    GetLocalTime(&stTime);
    p_stGetSetParam->uParam.lValue = ((stTime.wHour * 60 + stTime.wMinute) * 60 + stTime.wSecond) * 1000 + stTime.wMilliseconds;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucSetFieldSystemDate(void)
{
    return 1;
}

unsigned char fn_ucSetFieldSystemTime(void)
{
    return 1;
}
