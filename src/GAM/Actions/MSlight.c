#define D_MSLight_StructureDefine
#include <string.h>
#include "GAM/GAM_types.h"
#include "GAM/GAM_globals.h"
#include "HIE/HieSpObj.h"
#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoObj.h"
#include "GLI/light.h"
#include "DNM/DNM.h"
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GEO/Element.h"
#include "GLI/Material.h"
#include "GAM/MSlight.h"
#include "GAM/ZeMem.h"
#include "GAM/Actions/MSlight.h"

/* 0x004312A0 */
MTH_tdxReal __cdecl fn_xMSLightGetFar(void *h)
{
    MTH_tdxReal xFar,xNear;

    GLI_vGetLightNearFar(fn_p_stMSLightGetLight(h), &xNear, &xFar);
    return xFar;
}

/* 0x004316C0 */
void __cdecl fn_vLightAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (p_stObject->h_MSLight != NULL)
    {
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);
    }
    p_stObject->h_MSLight = fn_h_LightRealAlloc();
    fn_vLightInitValueSAI(p_stObject->h_MSLight);
}

/* 0x00431A80 */
void __cdecl fn_vLightDesinit(struct tdstEngineObject_ *p_stObject, int eObjectInit)
{
    if (p_stObject == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (p_stObject->h_MSLight == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructNull);
    }
}

/* 0x00431B90 */
void __cdecl fn_vMSLightSetTypeOfLight(void *h, long lTypeOfLight)     { GLI_vSetLightType(fn_p_stMSLightGetLight(h), lTypeOfLight); }
unsigned char __cdecl fn_ucMSLightGetOnOff(void *h)
{

    GLI_xGetLightState(fn_p_stMSLightGetLight(h), (long *)(void *)&h);
    return (unsigned char)(unsigned long)h;
}

/* 0x00431C00 */
void __cdecl fn_vMSLightSetNearFar(void *h, MTH_tdxReal xNear, MTH_tdxReal xFar)
{
    GLI_vSetLightNearFar(fn_p_stMSLightGetLight(h), xNear, xFar);
}

/* 0x00431C30 */
void __cdecl fn_vMSLightSetLittleAlpha(void *h, MTH_tdxReal xAlpha)
{
    MTH_tdxReal xLittleIni, xBigIni;
    GLI_vGetLightAlphas(fn_p_stMSLightGetLight(h), &xLittleIni, &xBigIni);
    GLI_vSetLightAlphas(fn_p_stMSLightGetLight(h), xAlpha, xBigIni);
}

/* 0x00431C80 */
void __cdecl fn_vMSLightSetBigAlpha(void *h, MTH_tdxReal xAlpha)
{
    MTH_tdxReal xLittleIni, xBigIni;
    GLI_vGetLightAlphas(fn_p_stMSLightGetLight(h), &xLittleIni, &xBigIni);
    GLI_vSetLightAlphas(fn_p_stMSLightGetLight(h), xLittleIni, xAlpha);
}

/* 0x00431CD0 */
void __cdecl fn_vMSLightSetColor(void *h, GEO_tdstColor *p_stColor)   { GLI_xSetLightColor(fn_p_stMSLightGetLight(h), p_stColor); }
void __cdecl fn_vMSLightSetColorRGBA(void *h, float xR, float xG, float xB, float xA)
{
    GEO_tdstColor stColor;

    stColor.xR = xR;
    stColor.xG = xG;
    stColor.xB = xB;
    stColor.xA = xA;
    fn_vMSLightSetColor(h, &stColor);
}

/* 0x00431280 */
void __cdecl fn_vMSCreateLightWithType(void *h_MSLight, long lTypeOfLight)
{
    GLI_xCreateLight((struct GLI_tdstLight_ **)fn_pp_stMSLightGetLight(h_MSLight), lTypeOfLight);
}

/* 0x00431B70 */
SECT_tdxHandleOfElementLstDNMLights fn_hMSLightGetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight)
{
   return _hMSLight->hLightInSector;
}

/* 0x00431B80 */
void fn_vMSLightSetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight,SECT_tdxHandleOfElementLstDNMLights _hLightNode)
{
   _hMSLight->hLightInSector = _hLightNode;
}

void fn_vMSLightSetOffset(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xX,MTH_tdxReal xY,MTH_tdxReal xZ)
{
	MTH3D_M_vSetXofVector(&h_MSLight->stOffsetVect,xX);
	MTH3D_M_vSetYofVector(&h_MSLight->stOffsetVect,xY);
	MTH3D_M_vSetZofVector(&h_MSLight->stOffsetVect,xZ);
}

void fn_vMSLightGetDirection(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal *p_xX,MTH_tdxReal *p_xY,MTH_tdxReal *p_xZ)
{
	*p_xX=MTH3D_M_xGetXofVector(&h_MSLight->stAngle);
	*p_xY=MTH3D_M_xGetYofVector(&h_MSLight->stAngle);
	*p_xZ=MTH3D_M_xGetZofVector(&h_MSLight->stAngle);
}
