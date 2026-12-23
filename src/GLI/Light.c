#include <string.h>
#include "POS.h"
#include "GLI/light.h"
#include "GLI/Specif/PC_Light.h"

GEO_tdstColor GLI_stFogColor;
MTH_tdxReal GLI_xFogNear;
MTH_tdxReal GLI_xFogFar;
MTH_tdxReal GLI_xFogInfinite;
MTH_tdxReal GLI_xFogBlendNear;
MTH_tdxReal GLI_xFogBlendFar;
ACP_tdxBool	GLI_g_bSaveFog;
tdstFogParams	GLI_g_stSaveFog;

#include "GLI/light_st.h"

#include <math.h>
#include <string.h>
#include "GLI.h"
#include "GAM.h"
#include "SAI/SAI.h"
#include "GEO/GeoMem.h"

struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[C_lMaxLightInViewport];
long gs_CurrentNumberOfLightInViewport;

unsigned char g_ucTableOfActiveLightsForChar[C_lMaxLightInViewport];

#include "GLI/Object.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLI_BigGlobals.h"

#include "GLI/light_st.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"

void        (*GLI_PC_g_pfnBlendLightColour)(void) = NULL;
MTH3D_tdstVector GLI_PC_g_stLocalOrigin = { 0 };
float        *GLI_PC_g_pxLightColour = NULL;
float        *GLI_PC_g_pxAccumCursor = NULL;
float         GLI_PC_g_xLightFactor = 0.0f;

#include "MTH/MTH_fopt.h"

void __cdecl GLI_PC_fn_vBlendLightColorRGBA(void);

void __cdecl GLI_PC_fn_vBlendLightColorRGB(void);

void __cdecl GLI_PC_fn_vBlendLightAlpha(void);

#include "GLI/Proj.h"
#include "GLI/Specif/PC_Proj.h"

#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "GLI/Texture.h"
#include "ISI/ISI_Ext.h"
#include "ISI/Specif/PC_Func.h"

#include "GLI/GLI_BigGlobals.h"
#include "SAI/SAI.h"
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation* p_stMatrix);
void *HMU_fn_p_vMalloc(unsigned long ulSize, long lHeap);

/* 0x00416A00 */
void __cdecl GLI_vResetTableOfActiveLightsForChar(char _cValue)
{
    memset((void *)g_ucTableOfActiveLightsForChar, (int)_cValue, C_lMaxLightInViewport);
}

/* 0x00416A20 */
void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState)
{
    g_ucTableOfActiveLightsForChar[iNum] = ucState;
}

#include "GLI/light_st.h"

unsigned char GLI_bDoesLightAffectBV(struct GLI_tdstLight_ *p_stLight, MTH3D_tdstVector *p_stCenter, MTH_tdxReal xRadius)
{
    switch (p_stLight->lTypeOfLight)
    {
    case GLI_C_lParallelLight:
    case GLI_C_lAmbientLight:
        return TRUE;

    case GLI_C_lSphericalLight:
    case GLI_C_lHotSpotLight:
    case 7:
        {
            MTH3D_tdstVector stDist;
            MTH3D_tdstVector *p_stPos;
            MTH_tdxReal xReach;

            p_stPos = ((MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3);
            xReach = MTH_M_xAdd(p_stLight->xFar, xRadius);
            MTH3D_M_vSubVector(&stDist, p_stCenter, p_stPos);
            return MTH_M_bLess(MTH3D_M_xSqrVector(&stDist), MTH_M_xSqr(xReach));
        }

    case GLI_C_lParallelLight_With_Limit:
        {
            MTH3D_tdstVector stDist;
            MTH3D_tdstVector *p_stPos;
            MTH_tdxReal xReach;

            p_stPos = ((MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3);
            xReach = MTH_M_xAdd(p_stLight->xRadius, xRadius);
            MTH3D_M_vSubVector(&stDist, p_stCenter, p_stPos);
            return MTH_M_bLess(MTH3D_M_xSqrVector(&stDist), MTH_M_xSqr(xReach));
        }

    default:
        return TRUE;
    }
}

/* 0x00416B40 */
void __cdecl GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt,
                                     struct GLI_tdstLight_ *p_stLight)
{
	if( gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport )
	{

		return;
	}
	gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = p_stLight;
}

/* 0x00416B60 */
void GLI_vPopLightsInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , unsigned long lNbLightsToPop)
{
    gs_CurrentNumberOfLightInViewport -= lNbLightsToPop;
    if (gs_CurrentNumberOfLightInViewport < 0)
    {
        gs_CurrentNumberOfLightInViewport = 0;
    }
}

/* 0x00416B80 */
void __cdecl GLI_vClearListOfLightInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    gs_CurrentNumberOfLightInViewport = 0;
}

void GLI_xCreateLight(struct GLI_tdstLight_ **h_stLight, long lTypeOfThis)
{
    *h_stLight = (struct GLI_tdstLight_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstLight_), 0);
    if (*h_stLight != NULL)
    {
        (*h_stLight)->lTypeOfLight = (short)lTypeOfThis;
        MAT_fn_vSetIdentity(&(*h_stLight)->stMatrix);
        (*h_stLight)->b_lOnOff = 1;
        (*h_stLight)->stColor.xR = 0.8f;
        (*h_stLight)->stColor.xG = 0.8f;
        (*h_stLight)->stColor.xB = 0.8f;
        (*h_stLight)->stColor.xA = 0.8f;
        (*h_stLight)->bValid = 1;
        (*h_stLight)->bIsPainting = 0;
        GLI_vSetObjectLighted(*h_stLight, 3);
        (*h_stLight)->stBackgroundColor.xR = 0.0f;
        (*h_stLight)->stBackgroundColor.xG = 0.0f;
        (*h_stLight)->stBackgroundColor.xB = 0.0f;
        (*h_stLight)->stBackgroundColor.xA = 0.0f;
        (*h_stLight)->a3_xAttenuation[0] = 1.0f;
        (*h_stLight)->a3_xAttenuation[2] = 0.0f;
        (*h_stLight)->a3_xAttenuation[1] = 0.0f;
    }
}

void __cdecl GLI_vCopyLight(struct GLI_tdstLight_ *p_stLightDst, struct GLI_tdstLight_ *p_stLightSrc)
{
    memcpy(p_stLightDst, p_stLightSrc, sizeof(struct GLI_tdstLight_));
}

void GLI_xSetLightState(struct GLI_tdstLight_* p_stLight, long lOnOff)
{
    p_stLight->b_lOnOff = (lOnOff != 0);
}

void GLI_xGetLightState(struct GLI_tdstLight_ *p_stLight, long *pb_lOnOff)
{
    *pb_lOnOff = (p_stLight->b_lOnOff != 0);
}

void GLI_xSetLightColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    p_stLight->stColor = *p_stColor;
}

void GLI_xGetLightColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    *p_stColor = p_stLight->stColor;
}

void GLI_xSetLightMatrix(struct GLI_tdstLight_ *p_stLight, struct MAT_tdstTransformation_ *p_stMatrix)
{
    p_stLight->stMatrix = *p_stMatrix;
}

void GLI_xSetViewportLightsOnOff(unsigned char bOnOff)
{
    long i;

    for (i = 0; i < gs_CurrentNumberOfLightInViewport; i++)
    {
        gs_aDEF_p_CurrentListOfLight[i]->bValid = bOnOff;
    }
}

void GLI_vStoreLightForInit(struct GLI_tdstLight_ *p_stLight, SAI_tdeFlags eUserFlags)
{
    SAI_fn_bInsertCharInTable(&p_stLight->b_lOnOff, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xFar, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xNear, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xLittleAlpha, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xBigAlpha, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xR, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xG, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xB, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xA, eUserFlags);
    SAI_fn_bInsertCharInTable(&p_stLight->ucObjectLighted, eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xInter_Min_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xInter_Max_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xExter_Min_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xExter_Max_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xIntensity_Min, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xIntensity_Max, eUserFlags);
}

void GLI_vRemoveLightForInit(struct GLI_tdstLight_ *p_stLight, SAI_tdeFlags eUserFlags)
{
    SAI_fn_bRemoveValueFromTable(&p_stLight->b_lOnOff, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xFar, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xNear, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xLittleAlpha, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xBigAlpha, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xR, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xG, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xB, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xA, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->ucObjectLighted, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xInter_Min_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xInter_Max_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xExter_Min_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xExter_Max_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xIntensity_Min, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xIntensity_Max, eUserFlags);
}

void GLI_vSetLightNearFar(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xNear, MTH_tdxReal xFar)
{
    p_stLight->xNear = xNear;
    p_stLight->xFar = xFar;
    if (p_stLight->lTypeOfLight == 2)
    {
        p_stLight->a3_xAttenuation[0] = 1.0f;
        if (xFar > 0.0f)
            p_stLight->a3_xAttenuation[2] = 40.0f / (xFar * xFar);
        else
            p_stLight->a3_xAttenuation[2] = 10000.0f;
        p_stLight->a3_xAttenuation[1] = (xFar - xNear) * p_stLight->a3_xAttenuation[2];
    }
}

/* 0x00416F80 */
void GLI_vGetLightNearFar(struct GLI_tdstLight_* p_stLight, float* p_xNear, float* p_xFar)
{

    *p_xNear = p_stLight->xNear;
    *p_xFar = p_stLight->xFar;
}

void __cdecl GLI_vSetLightAlphas(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xLittleAlpha, MTH_tdxReal xBigAlpha)
{
    p_stLight->xLittleAlpha = xLittleAlpha;
    p_stLight->xBigAlpha = xBigAlpha;
    p_stLight->xLittleTangent = (float)tan(xLittleAlpha * 0.5f);
    p_stLight->xBigTangent = (float)tan(xBigAlpha    * 0.5f);
}

/* 0x00416FE0 */
void GLI_vGetLightAlphas(struct GLI_tdstLight_* p_stLight, float* p_xLittleAlpha, float* p_xBigAlpha)
{

    *p_xLittleAlpha = p_stLight->xLittleAlpha;
    *p_xBigAlpha = p_stLight->xBigAlpha;
}

short FUN_00417000(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->lTypeOfLight;
}

void GLI_xGetLightBackgroundColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    *p_stColor = p_stLight->stBackgroundColor;
}

unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->ucObjectLighted;
}

void GLI_vSetObjectLighted(struct GLI_tdstLight_ *p_stLight, unsigned char ucObjectLighted)
{
    p_stLight->ucObjectLighted = ucObjectLighted;
}

/* 0x00417070 */
float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xLittleAlpha;
}

/* 0x00417080 */
float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xBigAlpha;
}

MTH_tdxReal GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->xIntensity_Min;
}

/* 0x00417010 */
void GLI_vSetLightType(struct GLI_tdstLight_* p_stLight, unsigned short lNewType)
{
    p_stLight->lTypeOfLight = lNewType;
}

void FUN_004173C0(struct GLI_tdstLight_ *p_stLight, void *p_vUnused, GEO_tdstColor *p_stColor)
{
    switch (p_stLight->ucIsAlpha)
    {
    case 1:
        p_stColor->xA += p_stLight->stColor.xA;
        break;
    case 0:
        p_stColor->xA += p_stLight->stColor.xA;
    case 2:
        p_stColor->xR += p_stLight->stColor.xR;
        p_stColor->xG += p_stLight->stColor.xG;
        p_stColor->xB += p_stLight->stColor.xB;
        break;
    }
}

void FUN_004176E0(struct GLD_tdstViewportAttributes_ *_p_stVpt, MTH3D_tdstVector *_p_stAmbientColor, MTH3D_tdstVector *_p_stDirection, MTH3D_tdstVector *_p_stColor)
{
    static struct GLI_tdstLight_ stAmbientLight;
    static struct GLI_tdstLight_ stParallelLight;

    stAmbientLight.lTypeOfLight = GLI_C_lAmbientLight;
    MAT_fn_vSetIdentity(&stAmbientLight.stMatrix);
    stAmbientLight.b_lOnOff = 1;
    stAmbientLight.stColor.xR = _p_stAmbientColor->xX;
    stAmbientLight.stColor.xG = _p_stAmbientColor->xY;
    stAmbientLight.stColor.xB = _p_stAmbientColor->xZ;
    stAmbientLight.stColor.xA = 0.0f;
    stAmbientLight.stZBuffer.p_xZBufferMap = NULL;
    stAmbientLight.bValid = 1;
    stAmbientLight.bIsPainting = 0;
    stAmbientLight.bCreatesShadows = 0;
    GLI_vSetObjectLighted(&stAmbientLight, 2);
    if (gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport)
        return;
    gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = &stAmbientLight;
    stParallelLight.lTypeOfLight = GLI_C_lParallelLight;
    MAT_fn_vSetIdentity(&stParallelLight.stMatrix);
    stParallelLight.stMatrix.stTransformMatrix.stCol_1.xX = _p_stDirection->xX;
    stParallelLight.stMatrix.stTransformMatrix.stCol_1.xY = _p_stDirection->xY;
    stParallelLight.stMatrix.stTransformMatrix.stCol_1.xZ = _p_stDirection->xZ;
    stParallelLight.b_lOnOff = 1;
    stParallelLight.stColor.xR = _p_stColor->xX;
    stParallelLight.stColor.xG = _p_stColor->xY;
    stParallelLight.stColor.xB = _p_stColor->xZ;
    stParallelLight.stColor.xA = 0.0f;
    stParallelLight.stZBuffer.p_xZBufferMap = NULL;
    stParallelLight.bValid = 1;
    stParallelLight.bIsPainting = 0;
    stParallelLight.bCreatesShadows = 0;
    GLI_vSetObjectLighted(&stParallelLight, 2);
    if (gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport)
        return;
    gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = &stParallelLight;
}
