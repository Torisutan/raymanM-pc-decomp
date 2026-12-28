

#define D_MSLight_StructureDefine
#include <string.h>
#include "GAM.h"
#include "HIE/HieSpObj.h"
#include "SPO.h"
#include "POS.h"
#include "GAM/ToolMatr.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoObj.h"
#include "GLI/light.h"
#include "MEC.h"
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GEO/Element.h"
#include "GLI/Material.h"

#include "GAM/ZeMem.h"













#include "GAM/Actions/MSlight.h"




#define C_Light_SAIInitFlags ((SAI_tdeFlags)0x32)



#include "GLI/light_st.h"




#include "GEO/color.h"








#include "SCT/SectExt.h"





#include "GLI/Object.h"


static unsigned char g_bShowLight;



struct GLI_tdstLight_ **fn_pp_stMSLightGetLight(MS_tdxHandleToMSLight h_MSLight)
{
    return &h_MSLight->p_stLight;
}

/* 0x00431280 */
void __cdecl fn_vMSCreateLightWithType(void *h_MSLight, long lTypeOfLight)
{
    GLI_xCreateLight((struct GLI_tdstLight_ **)fn_pp_stMSLightGetLight(h_MSLight), lTypeOfLight);
}

/* 0x004312A0 */
MTH_tdxReal __cdecl fn_xMSLightGetFar(void *h)
{
    MTH_tdxReal xFar,xNear;

    GLI_vGetLightNearFar(fn_p_stMSLightGetLight(h), &xNear, &xFar);
    return xFar;
}


void __cdecl fn_vMSLightSetLight(MS_tdxHandleToMSLight h_MSLight, struct GLI_tdstLight_ *p_stLight)
{
    h_MSLight->p_stLight = p_stLight;
}


MTH_tdxReal   __cdecl fn_xMSLightGetGiroStep(MS_tdxHandleToMSLight h_MSLight)                  { return(h_MSLight->xStepGiro); }


void          __cdecl fn_vMSLightSetGiroAngle(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal xAngle)  { h_MSLight->xGiroAngle=xAngle; }


MTH_tdxReal   __cdecl fn_xMSLightGetGiroAngle(MS_tdxHandleToMSLight h_MSLight)                 { return(h_MSLight->xGiroAngle); }


MTH_tdxReal   __cdecl fn_xMSLightGetPulseStep(MS_tdxHandleToMSLight h_MSLight)                 { return(h_MSLight->xStepPulse); }


void          __cdecl fn_xMSLightSetPulseStep(MS_tdxHandleToMSLight h_MSLight, MTH_tdxReal xStep)  { h_MSLight->xStepPulse=xStep; }


MTH_tdxReal   __cdecl fn_xMSLightGetPulseMaxRange(MS_tdxHandleToMSLight h_MSLight)             { return(h_MSLight->xMaxRangePulse); }


void fn_vMSLightSetOffset(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xX,MTH_tdxReal xY,MTH_tdxReal xZ)
{
	MTH3D_M_vSetXofVector(&h_MSLight->stOffsetVect,xX);
	MTH3D_M_vSetYofVector(&h_MSLight->stOffsetVect,xY);
	MTH3D_M_vSetZofVector(&h_MSLight->stOffsetVect,xZ);
}


MTH3D_tdstVector *fn_p_stMSLightGetOffset(MS_tdxHandleToMSLight h_MSLight)
{
    return &h_MSLight->stOffsetVect;
}


MTH_tdxReal fn_xMSLightGetOffsetX(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->stOffsetVect.xX;
}


MTH_tdxReal fn_xMSLightGetOffsetY(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->stOffsetVect.xY;
}


GEO_tdstGeometricObject *__cdecl fn_pCreateSphere(MTH_tdxReal x, MTH_tdxReal y, MTH_tdxReal z, MTH_tdxReal xRadius)
{
    GEO_tdstGeometricObject *p_stSphere;
    MTH3D_tdstVector         stCenter;
    short                    hElement;
    ACP_tdxHandleOfMaterial  hMaterial;
    GEO_tdstColor            stColor;

    GEO_vCreateGeometricObject(&p_stSphere, 1, 1);
    MTH3D_M_vSetVectorElements(&stCenter, x, y, z);
    GEO_vSetPointOfObject(p_stSphere, &stCenter, 0);

    GEO_vCreateElementSpheres(p_stSphere, &hElement, 1);
    GEO_vSetCenterPointOfIndexedSphere(p_stSphere, hElement, 0, 0);
    GEO_vSetRadiusOfIndexedSphere(p_stSphere, hElement, 0, xRadius);

    GLI_xCreateMaterial(&hMaterial);

    stColor.xR = (float)0.100000;
    stColor.xG = (float)0.100000;
    stColor.xB = (float)0.100000;
    stColor.xA = (float)0;
    GLI_xSetMaterialAmbientCoef(hMaterial, &stColor);
    stColor.xR = (float)0.700000;
    stColor.xG = (float)0.700000;
    stColor.xB = (float)0.700000;
    stColor.xA = (float)0;
    GLI_xSetMaterialDiffuseCoef(hMaterial, &stColor);
    stColor.xR = (float)0.7;
    stColor.xG = (float)0.7;
    stColor.xB = (float)0.7;
    stColor.xA = (float)0;
    GLI_xSetMaterialSpecularCoef(hMaterial, 0, &stColor);
    stColor.xR = (float)0.8;
    stColor.xG = (float)0.8;
    stColor.xB = (float)0.8;
    stColor.xA = (float)-4e+8;
    GLI_xSetMaterialColor(hMaterial, &stColor);

    GLI_xSetMaterialType(hMaterial, 2042);
    GEO_vSetGameMaterialOfIndexedSphere(p_stSphere, hElement, 0, hMaterial);
    GEO_vEndModifyObject(p_stSphere);
    return p_stSphere;
}


GEO_tdstGeometricObject *__cdecl fn_pCreateCone(MTH_tdxReal xS, MTH_tdxReal yS, MTH_tdxReal zS, MTH_tdxReal xRadius)
{
    GEO_tdstGeometricObject *p_stSphere;
    MTH3D_tdstVector         stCenter;
    short                    hElement;
    ACP_tdxHandleOfMaterial  hMaterial;
    GEO_tdstColor            stColor;

    GEO_vCreateGeometricObject(&p_stSphere, 2, 1);
    MTH3D_M_vSetVectorElements(&stCenter, xS, yS, zS);
    GEO_vSetPointOfObject(p_stSphere, &stCenter, 0);
    MTH3D_M_vSetVectorElements(&stCenter,xS-MTH_M_xConstFloatToReal(0.1f),yS,zS);
    GEO_vSetPointOfObject(p_stSphere, &stCenter, 1);
    GEO_vCreateElementCones(p_stSphere, &hElement, 1);
    GEO_vSetPointsOfIndexedCone(p_stSphere, hElement, 0, 1, 0);
    GEO_vSetRadiusOfIndexedCone(p_stSphere, hElement, 0, xRadius);
    GLI_xCreateMaterial(&hMaterial);

    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialAmbientCoef(hMaterial, &stColor);
    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialDiffuseCoef(hMaterial, &stColor);
    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialSpecularCoef(hMaterial, 0, &stColor);
    stColor.xR = (float)0;
    stColor.xG = (float)0;
    stColor.xB = (float)0;
    stColor.xA = (float)0;
    GLI_xSetMaterialColor(hMaterial, &stColor);

    GLI_xSetMaterialType(hMaterial, 2042);
    GEO_vSetGameMaterialOfIndexedCone(p_stSphere, hElement, 0, hMaterial);
    GEO_vEndModifyObject(p_stSphere);
    return p_stSphere;
}

/* 0x004316B0 */
unsigned int fn_ulLightSizeOf(void)
{
    return 0x40;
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


MS_tdxHandleToMSLight __cdecl fn_h_LightRealAlloc(void)
{
    MS_tdxHandleToMSLight h_MSLight;

    h_MSLight = M_p_GameMallocInHLM(fn_ulLightSizeOf());
    fn_vMSLightSetGiroAngle(h_MSLight, 0.0f);
    fn_vMSLightSetOffset(h_MSLight, 0.0f, 0.0f, 0.0f);
    fn_vMSCreateLightWithType(h_MSLight, 1);
    h_MSLight->hLightInSector = SECT_fn_hCreateElementLstDNMLights();
    return h_MSLight;
}


void __cdecl fn_vLightFreeInitValueSAI(MS_tdxHandleToMSLight _h_MSLight);
void __cdecl fn_vLightFree(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (p_stObject->h_MSLight == NULL)
    {
        M_GameFatalError(E_uwGameMiniStructNull);
    }
    fn_vLightFreeInitValueSAI(p_stObject->h_MSLight);
}



MTH_tdxReal fn_xMSLightGetOffsetZ(MS_tdxHandleToMSLight h_MSLight)
{
    return h_MSLight->stOffsetVect.xZ;
}
void __cdecl fn_vLightInitValueSAI(MS_tdxHandleToMSLight _h_MSLight);
void __cdecl fn_vLightSavedValueSAI(MS_tdxHandleToMSLight _h_MSLight);
void MAT_fn_vInvertRotation(MAT_tdstTransformation* _hDst, MAT_tdstTransformation* _hSrc);
void MAT_fn_vNormalize(MAT_tdstTransformation* _hMatrix);
void __cdecl fn_vLightInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
	POS_tdstCompletePosition *p_stMatrix,stMatrix2;
	HIE_tdstSuperObject *  hSuperObjFather;

	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_MSLight==NULL)
		M_GameFatalError(E_uwGameMiniStructNull);

	switch(eObjectInit)
	{
	case OTI_MapLoaded:
		fn_vLightInitValueSAI(p_stObject->h_MSLight);
		fn_vLightSavedValueSAI(p_stObject->h_MSLight);
	case OTI_WhenGameStart:
		if ((ACP_tdxIndex)GLI_lGetLightType(fn_p_stMSLightGetLight(p_stObject->h_MSLight))!=GLI_C_lHotSpotLight)
		{
			p_stObject->h_MSLight->p_stVisuLight=fn_pCreateSphere(fn_xMSLightGetOffsetX(p_stObject->h_MSLight),fn_xMSLightGetOffsetY(p_stObject->h_MSLight),fn_xMSLightGetOffsetZ(p_stObject->h_MSLight),MTH_M_xConstFloatToReal(0.2f));
		}
		else
		{
			p_stObject->h_MSLight->p_stVisuLight=fn_pCreateCone(fn_xMSLightGetOffsetX(p_stObject->h_MSLight),fn_xMSLightGetOffsetY(p_stObject->h_MSLight),fn_xMSLightGetOffsetZ(p_stObject->h_MSLight),MTH_C_ONE);
		}

	case OTI_AlwaysCreated:
	case OTI_PlayerDead:
	case OTI_ReinitTheMap:
	case OTI_LoadSavedGame:


		hSuperObjFather=M_GetSuperObject(p_stObject);
		if (hSuperObjFather!=NULL)
		{
			p_stMatrix=HIE_fn_hGetSuperObjectMatrix(hSuperObjFather);
			MAT_fn_vInvertRotation(&stMatrix2,p_stMatrix);
			MAT_fn_vNormalize(&stMatrix2);
			GLI_xSetLightMatrix ( fn_p_stMSLightGetLight(p_stObject->h_MSLight) , &stMatrix2);
		}
		break;
	}
}


void __cdecl fn_vLightInitValueSAI(MS_tdxHandleToMSLight _h_MSLight)
{
    GLI_vStoreLightForInit(_h_MSLight->p_stLight, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHVectorInTable((void *)&_h_MSLight->stOffsetVect, C_Light_SAIInitFlags);
    SAI_fn_bInsertMTHVectorInTable((void *)&_h_MSLight->stAngle, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bPulsing, C_Light_SAIInitFlags);
    SAI_fn_bInsertFloatInTable((void *)&_h_MSLight->xStepPulse, C_Light_SAIInitFlags);
    SAI_fn_bInsertFloatInTable((void *)&_h_MSLight->xMaxRangePulse, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bOnlyLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&_h_MSLight->bGiroPhare, C_Light_SAIInitFlags);
    SAI_fn_bInsertFloatInTable((void *)&_h_MSLight->xStepGiro, C_Light_SAIInitFlags);
    SAI_fn_bInsertFloatInTable((void *)&_h_MSLight->xGiroAngle, C_Light_SAIInitFlags);
}


void __cdecl fn_vLightFreeInitValueSAI(MS_tdxHandleToMSLight _h_MSLight)
{
    GLI_vRemoveLightForInit(_h_MSLight->p_stLight, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->stOffsetVect, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->stAngle, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bPulsing, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xStepPulse, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xMaxRangePulse, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bOnlyLocalLight, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->bGiroPhare, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xStepGiro, C_Light_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&_h_MSLight->xGiroAngle, C_Light_SAIInitFlags);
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


void __cdecl fn_vLightCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    void *p_stLight;
    void *hLightInSector;

    p_stLight      = fn_p_stMSLightGetLight(_p_stObjectDest->h_MSLight);
    hLightInSector = fn_hMSLightGetLightNodeInSector(_p_stObjectDest->h_MSLight);

    memcpy(_p_stObjectDest->h_MSLight, _p_stObjectSrc->h_MSLight, fn_ulLightSizeOf());

    fn_vMSLightSetLight(_p_stObjectDest->h_MSLight, p_stLight);
    GLI_vCopyLight(fn_p_stMSLightGetLight(_p_stObjectDest->h_MSLight),
                   fn_p_stMSLightGetLight(_p_stObjectSrc->h_MSLight));
    fn_vMSLightSetLightNodeInSector(_p_stObjectDest->h_MSLight, hLightInSector);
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

/* 0x00431B90 */
void __cdecl fn_vMSLightSetTypeOfLight(void *h, long lTypeOfLight)     { GLI_vSetLightType(fn_p_stMSLightGetLight(h), lTypeOfLight); }
unsigned char __cdecl fn_ucMSLightGetOnOff(void *h)
{
    GLI_xGetLightState(fn_p_stMSLightGetLight(h), (long *)(void *)&h);
    return (unsigned char)(unsigned long)h;
}


void fn_vMSLightSetOnOff(MS_tdxHandleToMSLight h_MSLight,unsigned char ucOnOff)
{
 GLI_xSetLightState(fn_p_stMSLightGetLight(h_MSLight),ucOnOff);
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





/* 0x00431D30 */
struct GLI_tdstLight_* fn_p_stMSLightGetLight(struct tdstMSLight_* h_MSLight)
{
    return h_MSLight->p_stLight;
}

/* 0x00431D40 */
void fn_vMSLightSetLocalLight(MS_tdxHandleToMSLight h_MSLight,unsigned char bLocalLight) {
 h_MSLight->bLocalLight=bLocalLight;
}

/* 0x00431D50 */
unsigned char fn_bMSLightGetLocalLight(struct tdstMSLight_* h_MSLight)
{
    return h_MSLight->bLocalLight;
}

/* 0x00431D60 */
void fn_vMSLightSetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight,unsigned char bOnlyLocalLight) {
 h_MSLight->bOnlyLocalLight=bOnlyLocalLight;
}

/* 0x00431D70 */
unsigned char fn_bMSLightGetOnlyLocalLight(struct tdstMSLight_* h_MSLight)
{
    return h_MSLight->bOnlyLocalLight;
}

/* 0x00431D80 */
void fn_vMSLightSetGiroPhare(struct tdstMSLight_* h_MSLight, unsigned char bOnOff, float xStep)
{
    h_MSLight->bGiroPhare = bOnOff;
    h_MSLight->xStepGiro = xStep;
}

/* 0x00431DA0 */
unsigned char fn_bMSLightGetGiroPhare(struct tdstMSLight_* h_MSLight)
{
    return h_MSLight->bGiroPhare;
}


void fn_vMSLightSetPulse(MS_tdxHandleToMSLight h_MSLight,unsigned char bOnOff,MTH_tdxReal xStep,MTH_tdxReal xMaxRange)
{
 h_MSLight->bPulsing=bOnOff;
 h_MSLight->xStepPulse=xStep;
 h_MSLight->xMaxRangePulse=xMaxRange;
}

/* 0x00431DD0 */
unsigned char fn_bMSLightGetPulse(struct tdstMSLight_* h_MSLight)
{
    return h_MSLight->bPulsing;
}


void fn_vMSLightGetDirection(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal *p_xX,MTH_tdxReal *p_xY,MTH_tdxReal *p_xZ)
{
	*p_xX=MTH3D_M_xGetXofVector(&h_MSLight->stAngle);
	*p_xY=MTH3D_M_xGetYofVector(&h_MSLight->stAngle);
	*p_xZ=MTH3D_M_xGetZofVector(&h_MSLight->stAngle);
}


extern void GEO_vSetVisualMaterialOfIndexedCone(GEO_tdstGeometricObject* hObject, short hElement, short xNumberOfCone, struct GLI_tdstMaterial_* hVisualMaterial);
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation* p_stTransform, MTH3D_tdstVector* p_stVecI, MTH3D_tdstVector* p_stVecJ, MTH3D_tdstVector* p_stVecK);
extern float atanf(float);


float fn_xComputeAngleOfPerso(HIE_tdstSuperObject* p_SuperObjPerso)
{
    MTH3D_tdstVector p_stI;
    MTH3D_tdstVector p_stJ;
    MTH3D_tdstVector p_stK;
    float xAngle;
    float xSin;
    float xCos;
    float xHalfPi = 1.57079632679489661923f;

    MAT_fn_vGetRotationVectors(p_SuperObjPerso->hLocalMatrix, &p_stI, &p_stJ, &p_stK);
    xCos = p_stI.xX;
    xSin = p_stI.xY;
    if ((xCos > 1.175495e-38f) && (xCos < 1.175495e-38f))
    {
        xAngle = atanf(xSin / xCos);
        if (xCos < 0.0f)
        {
            xAngle = 3.14159265358979323846f + xAngle; }
        if (xAngle < 0.0f)
        {
            xAngle = 6.28318530717958647692f + xAngle; }
        else if (!(xAngle < 6.28318530717958647692f))
        {
            xAngle = xAngle - 6.28318530717958647692f; }
    }
    else
    {
        if (xSin >= 0.0f)
        {
            xAngle = xHalfPi; }
        else
        {
            xAngle = MTH_M_xNeg(1.57079632679489661923f); }
    }
    return xAngle;
}

extern void FUN_004323c0(MTH3D_tdstVector* p_stDest, MTH3D_tdstVector* p_stSrc);


void __cdecl fn_vUpdateLight(HIE_tdxHandleToSuperObject hSupObject)
{
    if ((M_GetEngineObject(hSupObject)->h_MSLight) && (fn_ucMSLightGetOnOff(M_GetEngineObject(hSupObject)->h_MSLight)))
    {
        POS_tdstCompletePosition *p_stMatrix, stMatrix2, stMatrix3;
        POS_tdstCompletePosition stMatrixD;
        MTH3D_tdstVector stDirection;
        MTH3D_tdstVector stTransVect, stOffsetVect;
        static MTH_tdxReal x = 0, y = 0, z = 0;
        static MTH_tdxReal step = MTH_C_Inv5;
        MTH_tdxReal xAnglePerso;

        xAnglePerso = fn_xComputeAngleOfPerso(hSupObject);
        p_stMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObject);
        GEO_M_vCopyMatrix(&stMatrix2, p_stMatrix);


        memcpy(&stOffsetVect, fn_p_stMSLightGetOffset(M_GetEngineObject(hSupObject)->h_MSLight), sizeof(MTH3D_tdstVector));

        MAT_fn_vSetIdentity(&stMatrix3);
        POS_fn_vSetTranslationVector(&stMatrix3, &stOffsetVect);
        fn_vTurnMatrixZ(&stMatrix3, xAnglePerso);
        FUN_004323c0(&stOffsetVect, POS_fn_p_stGetTranslationVector(&stMatrix3));

        FUN_004323c0(&stTransVect, POS_fn_p_stGetTranslationVector(p_stMatrix));
        MTH3D_M_vAddVector(&stTransVect, &stTransVect, &stOffsetVect);

        fn_vMSLightGetDirection(M_GetEngineObject(hSupObject)->h_MSLight, &x, &y, &z);
        fn_vTurnMatrixZ(&stMatrix2, z);

        fn_vTurnMatrixX(&stMatrix2, x);
        if (y)
            fn_vTurnMatrixY(&stMatrix2, y);

        POS_fn_vSetTranslationVector(&stMatrix2, &stTransVect);


        if (g_bShowLight)
        {
            MTH3D_M_vSetVectorElements(&stDirection, -1, 0, 0);
            MAT_fn_vSetIdentity(&stMatrixD);
            POS_fn_vSetTranslationVector(&stMatrixD, &stDirection);
            fn_vTurnMatrixX(&stMatrixD, x);
            fn_vTurnMatrixY(&stMatrixD, y);
            fn_vTurnMatrixZ(&stMatrixD, z);
        }



        if (fn_bMSLightGetGiroPhare(M_GetEngineObject(hSupObject)->h_MSLight))
        {
            y = fn_xMSLightGetGiroAngle(M_GetEngineObject(hSupObject)->h_MSLight);
            fn_vTurnMatrixZ(&stMatrix2, y);


            if (g_bShowLight)
                fn_vTurnMatrixZ(&stMatrixD, y);


            POS_fn_vSetTranslationVector(&stMatrix2, &stTransVect);
            y += fn_xMSLightGetGiroStep(M_GetEngineObject(hSupObject)->h_MSLight);
            if (y > MTH_C_2Pi)
            {
                y = 0;
            }
            fn_vMSLightSetGiroAngle(M_GetEngineObject(hSupObject)->h_MSLight, y);
        }


        if (fn_bMSLightGetPulse(M_GetEngineObject(hSupObject)->h_MSLight))
        {
            x = fn_xMSLightGetFar(M_GetEngineObject(hSupObject)->h_MSLight);
            step = fn_xMSLightGetPulseStep(M_GetEngineObject(hSupObject)->h_MSLight);
            x += step;
            if ((x > fn_xMSLightGetPulseMaxRange(M_GetEngineObject(hSupObject)->h_MSLight)) || (x < 0))
            {
                step = -step;
                x += 2 * step;
            }
            fn_xMSLightSetPulseStep(M_GetEngineObject(hSupObject)->h_MSLight, step);
            GLI_vSetLightNearFar(fn_p_stMSLightGetLight(M_GetEngineObject(hSupObject)->h_MSLight), 0, x);
        }

        GLI_xSetLightMatrix(fn_p_stMSLightGetLight(M_GetEngineObject(hSupObject)->h_MSLight), &stMatrix2);


        if (g_bShowLight)
        {
            POS_fn_vGetTranslationVector(&stMatrixD, &stDirection);
            MTH3D_M_vAddVector(&stDirection, &stDirection, fn_p_stMSLightGetOffset(M_GetEngineObject(hSupObject)->h_MSLight));
            GEO_vSetPointOfObject(M_GetEngineObject(hSupObject)->h_MSLight->p_stVisuLight, &stDirection, 1);
        }
    }
}


void FUN_004323c0(MTH3D_tdstVector* p_stDest, MTH3D_tdstVector* p_stSrc)
{
    p_stDest->xX = p_stSrc->xX;
    p_stDest->xY = p_stSrc->xY;
    p_stDest->xZ = p_stSrc->xZ;
}

/* 0x004323E0 */
unsigned char fn_ucGetNumberOfRLI(struct tdstMSLight_* hMSLight, unsigned char* ucIndex1, unsigned char* ucIndex2, float* xPercent)
{
    if (hMSLight)
    {
        *ucIndex1 = hMSLight->ucFirstRLI;
        *ucIndex2 = hMSLight->ucSecondRLI;
        *xPercent = (float)hMSLight->ucBlendPercent / 100.0f;
        return hMSLight->ucNbRLIUse;
    }
    return 0;
}

/* 0x00432410 */
unsigned char fn_ucGetNumberOfRLIFromCharacter (HIE_tdstSuperObject *hSprObj, unsigned char *p_ucIndex1, unsigned char *p_ucIndex2, MTH_tdxReal *p_xPercent) {
    unsigned char ucNbRLIUse=0 ;

    if ( hSprObj->ulTypeOfLinkedObject == HIE_C_ulActor ) {
        ucNbRLIUse = fn_ucGetNumberOfRLI (M_GetMSHandle(hSprObj, MSLight), p_ucIndex1, p_ucIndex2, p_xPercent) ;
    }
    return (ucNbRLIUse) ;

}

/* 0x00432430 */
void __cdecl fn_vMSLightSetRLIParameter(MS_tdxHandleToMSLight hMSLight, long lNbRLI, long lIndex1, long lIndex2, long lPercent)
{
    if (hMSLight)
    {
        hMSLight->ucNbRLIUse = (unsigned char)lNbRLI;
        hMSLight->ucFirstRLI = (unsigned char)lIndex1;
        hMSLight->ucSecondRLI = (unsigned char)lIndex2;
        hMSLight->ucBlendPercent = (unsigned char)lPercent;
    }
}





/* 0x00432470 */
struct GLI_tdstLight_* HIE_fn_hGetSuperObjectLight(HIE_tdstSuperObject* p_SuperObjPerso)
{
    struct tdstMSLight_* hMSLight;

    if (p_SuperObjPerso->ulTypeOfLinkedObject == 2)
    {
        hMSLight = ((p_SuperObjPerso->ulTypeOfLinkedObject != 2) ? NULL : p_SuperObjPerso->hLinkedObject.p_stCharacter)->h_MSLight;

        return (hMSLight && fn_bMSLightGetLocalLight(hMSLight) ? fn_p_stMSLightGetLight(hMSLight) : NULL);
    }
    return NULL;
}


void __cdecl fn_vLightSavedValueSAI(MS_tdxHandleToMSLight _h_MSLight)
{
}
