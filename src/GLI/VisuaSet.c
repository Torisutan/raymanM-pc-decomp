#include <stddef.h>
#include "GLI/VisuSet.h"
#include "ISI/Specif/PC_Func.h"
#include "SPO/HieDraw.h"
#include "TMP/Tmp_Ext.h"

#include "acp_base.h"
#include "GLI/VisuS_st.h"

#include "GLI/Vpt3D.h"
#include "GLI/matstack.h"
#include "SPO.h"
#include "GLI/Object.h"
#include "POS.h"
#include "GAM.h"
#include "ISI/ISI_Func.h"
#include "HIE/HieSpObj.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"

GEO_tdxHandleToVisualSet GLI_p_stCreateTMPVisualSet(long lNbLOD)
{
    GEO_tdstVisualSet *p_stLocalVS;
    ACP_tdxIndex xLodCounter;

    p_stLocalVS = (GEO_tdstVisualSet *)TMP_M_p_Malloc(sizeof(GEO_tdstVisualSet));
    if (p_stLocalVS == NULL) return(NULL);

    p_stLocalVS->lNumberOfRLI = 0;
    p_stLocalVS->d_hRLI = NULL;

    p_stLocalVS->d_xThresholdsTable = (MTH_tdxReal *)TMP_M_p_Malloc(sizeof(MTH_tdxReal) * lNbLOD);
    if (p_stLocalVS->d_xThresholdsTable == NULL) return(NULL);

    p_stLocalVS->d_p_stLodDefinitions = (struct GEO_tdstGeometricObject_ **)TMP_M_p_Malloc(sizeof(struct GEO_tdstGeometricObject_ *) * lNbLOD);
    if (p_stLocalVS->d_p_stLodDefinitions == NULL) return(NULL);

    p_stLocalVS->xNbLodDefinitions = lNbLOD;

    for (xLodCounter = 0;
    xLodCounter < lNbLOD;
    xLodCounter ++)
    {
      p_stLocalVS->d_xThresholdsTable[xLodCounter] = 0.0;
      p_stLocalVS->d_p_stLodDefinitions[xLodCounter] = NULL;
    }

    p_stLocalVS->xType = 0;

    return (p_stLocalVS);
}

long GLI_lGetVisualSetNumbertOfLOD ( GEO_tdxHandleToVisualSet p_stVisualSet )
{
    return p_stVisualSet->xNbLodDefinitions;
}

GEO_tdstGeometricObject *GLI_hGetVisualSetGeometricForADistance( GEO_tdxHandleToVisualSet p_stVSE, MTH_tdxReal xThreshold )
{
    long i;

    if (p_stVSE->xType == 0)
    {
    for (i = 0; i < p_stVSE->xNbLodDefinitions - 1; i++)
    {
        if (p_stVSE->d_xThresholdsTable[i + 1] > xThreshold)
            break;
    }
    return p_stVSE->d_p_stLodDefinitions[i];
    }
    return NULL;
}

void GLI_vGetVisualSetLOD ( GEO_tdxHandleToVisualSet p_stVisualSet, long lNumberOfLodToGet, MTH_tdxReal *p_xThreshold, GEO_tdstGeometricObject **h_stObject )
{
    if (lNumberOfLodToGet < p_stVisualSet->xNbLodDefinitions)
    {
        if (p_stVisualSet->xType == 0)
        {
            *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
            *h_stObject = p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet];
        }
        else
        {
            *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
            *h_stObject = *(GEO_tdstGeometricObject **)p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet];
        }
    }
}

extern void FUN_00413240(void *p_v);
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *_p_stDest, POS_tdstCompletePosition *_hTransform, MTH3D_tdstVector *_p_stVertex);
extern void *ISI_fn_dGetVertexRLILODLightMapU(ACP_tdxHandleToRadiosity hRLI, short xLOD);
extern void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned long ulSuperObjectFlag);

void FUN_00416870(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask)
{
    MTH3D_tdstVector stVector;
    float fDistance;
    long sIndex;

    MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, _p_stCenter);
    fDistance = MTH3D_M_xNormVector(&stVector);
    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00413240(NULL);
    for (sIndex = 0; sIndex < _hVS->xNbLodDefinitions - 1; sIndex++)
    {
        if (_hVS->d_xThresholdsTable[sIndex + 1] > fDistance)
            break;
    }
    if (_hVS->d_p_stLodDefinitions[sIndex] != NULL)
        GLI_xSendObjectToViewportWithLights(_hVpt, _hVS->d_p_stLodDefinitions[sIndex], _lDrawMask);
}

void GLI_lSendVisualSetToViewportWithRLI2(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask, ACP_tdxHandleToRadiosity hISI)
{
    MTH3D_tdstVector stVector;
    float fDistance;
    short sIndex;

    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00413240(NULL);
    if (_hVS->xNbLodDefinitions == 1 &&
        (GLI_BIG_GLOBALS->xFogIsOn == 0 ||
         (GLI_BIG_GLOBALS->p_stActiveFog != NULL && GLI_BIG_GLOBALS->p_stActiveFog->xInfinite >= 50000.0f)))
        sIndex = 0;
    else
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, _p_stCenter);
        MAT_fn_vApplyOnVertex(&stVector, &((GLI_tdstSpecificAttributesFor3D *)_hVpt->p_vSpecificToXD)->p_stCam->stMatrix, &stVector);
        fDistance = MTH3D_M_xNormVector(&stVector);
        if (GLI_BIG_GLOBALS->xFogIsOn != 0 && GLI_BIG_GLOBALS->p_stActiveFog != NULL &&
            fDistance >= GLI_BIG_GLOBALS->p_stActiveFog->xInfinite)
            return;
        for (sIndex = 0; sIndex < _hVS->xNbLodDefinitions - 1; sIndex++)
        {
            if (_hVS->d_xThresholdsTable[sIndex + 1] > fDistance)
                break;
        }
    }
    if ((hISI != NULL) && (sIndex <= ISI_fn_xGetNbLOD(hISI)))
    {
        GLI_xSetRLIForNextObjectToDraw(ISI_fn_dGetVertexRLILOD(hISI, sIndex), _hVS->d_p_stLodDefinitions[sIndex]);
        FUN_00413240(ISI_fn_dGetVertexRLILODLightMapU(hISI, sIndex));
    }
    if (_hVS->d_p_stLodDefinitions[sIndex] != NULL)
        GLI_xSendObjectToViewportWithLights(_hVpt, _hVS->d_p_stLodDefinitions[sIndex], _lDrawMask);
}

void GLI_lSendVisualSetToViewportWithRLI2Flag(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask, ACP_tdxHandleToRadiosity hISI, unsigned long ulSuperObjectFlag)
{
    MTH3D_tdstVector stVector;
    float fDistance;
    short sIndex;

    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00413240(NULL);
    if (_hVS->xNbLodDefinitions == 1 &&
        (GLI_BIG_GLOBALS->xFogIsOn == 0 ||
         (GLI_BIG_GLOBALS->p_stActiveFog != NULL && GLI_BIG_GLOBALS->p_stActiveFog->xInfinite >= 50000.0f)))
        sIndex = 0;
    else
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, _p_stCenter);
        MAT_fn_vApplyOnVertex(&stVector, &((GLI_tdstSpecificAttributesFor3D *)_hVpt->p_vSpecificToXD)->p_stCam->stMatrix, &stVector);
        fDistance = MTH3D_M_xNormVector(&stVector);
        if (GLI_BIG_GLOBALS->xFogIsOn != 0 && GLI_BIG_GLOBALS->p_stActiveFog != NULL &&
            fDistance >= GLI_BIG_GLOBALS->p_stActiveFog->xInfinite)
            return;
        for (sIndex = 0; sIndex < _hVS->xNbLodDefinitions - 1; sIndex++)
        {
            if (_hVS->d_xThresholdsTable[sIndex + 1] > fDistance)
                break;
        }
    }
    if ((hISI != NULL) && (sIndex <= ISI_fn_xGetNbLOD(hISI)))
    {
        GLI_xSetRLIForNextObjectToDraw(ISI_fn_dGetVertexRLILOD(hISI, sIndex), _hVS->d_p_stLodDefinitions[sIndex]);
        FUN_00413240(ISI_fn_dGetVertexRLILODLightMapU(hISI, sIndex));
    }
    if (_hVS->d_p_stLodDefinitions[sIndex] != NULL)
        GLI_xSendObjectToViewportWithLightsFlag(_hVpt, _hVS->d_p_stLodDefinitions[sIndex], _lDrawMask, ulSuperObjectFlag);
}

void GLI_lSendVisualSetToViewportBV2(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, MTH_tdxReal _xRadiusOfSphere, long _lDrawMask)
{
    MTH3D_tdstVector stVector;
    float fDistance;
    long sIndex;

    GLI_xSetRLIForNextObjectToDraw(NULL, NULL);
    FUN_00413240(NULL);
    if (_hVS->xNbLodDefinitions == 1 &&
        (GLI_BIG_GLOBALS->xFogIsOn == 0 ||
         (GLI_BIG_GLOBALS->p_stActiveFog != NULL && GLI_BIG_GLOBALS->p_stActiveFog->xInfinite >= 50000.0f)))
        sIndex = 0;
    else
    {
        MAT_fn_vApplyOnVertex(&stVector, g_p_stCurrentMatrix, _p_stCenter);
        MAT_fn_vApplyOnVertex(&stVector, &((GLI_tdstSpecificAttributesFor3D *)_hVpt->p_vSpecificToXD)->p_stCam->stMatrix, &stVector);
        fDistance = MTH3D_M_xNormVector(&stVector);
        if (GLI_BIG_GLOBALS->xFogIsOn != 0 && GLI_BIG_GLOBALS->p_stActiveFog != NULL &&
            fDistance >= GLI_BIG_GLOBALS->p_stActiveFog->xInfinite)
            return;
        for (sIndex = 0; sIndex < _hVS->xNbLodDefinitions - 1; sIndex++)
        {
            if (_hVS->d_xThresholdsTable[sIndex + 1] > fDistance)
                break;
        }
    }
    if (_hVS->d_p_stLodDefinitions[sIndex] != NULL)
        GLI_xSendObjectToViewportWithLights(_hVpt, _hVS->d_p_stLodDefinitions[sIndex], _lDrawMask);
}

/* 0x00416920 */
ACP_tdxHandleToRadiosity __cdecl GLI_hGetRLI(void *p, unsigned int idx)
{
    GEO_tdstVisualSet *hVisualSet = p;
    int iIdx = (int)(idx & 0xff);
    int iCount = hVisualSet->lNumberOfRLI;
    if (iIdx < iCount)
        return hVisualSet->d_hRLI[iIdx];
    return NULL;
}

#include "ISI/ISI_Ext.h"
#include "GLI/Specif/PC_Globals.h"

/* 0x00416940 */
void* GLI_hComputeBlendRLI(GEO_tdstVisualSet* hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, short xNumISILOD, float xPercent)
{
    if ((ucIndex1 < hVisualSet->lNumberOfRLI) && (ucIndex2 < hVisualSet->lNumberOfRLI))
        return ISI_hComputeBlendRLI(((void**)hVisualSet->d_hRLI)[ucIndex1], ((void**)hVisualSet->d_hRLI)[ucIndex2], xNumISILOD, xPercent);
    return NULL;
}
