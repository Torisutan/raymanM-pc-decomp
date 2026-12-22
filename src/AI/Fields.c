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

/* 0x00506DB0 */
unsigned char __cdecl fn_ucGetFieldPosition(HIE_tdstSuperObject *hSuperObjPerso,
                                            tdstGetSetParam *p_stGetSetParam)
{

	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,POS_fn_vGetTranslationVectorReadOnly(hSuperObjPerso->hGlobalMatrix));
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
	POS_fn_vGetRotationMatrix(p_stAbsolutePosition ,p_stI,p_stJ,p_stK);
	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,p_stI);

    return(C_VALID_GET);
}

#include "IPT/IPT.h"
