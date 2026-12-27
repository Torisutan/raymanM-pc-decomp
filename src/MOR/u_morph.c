#include <string.h>
#include <stdlib.h>
#include "COL/CollGO.h"
#include "PO/POProto.h"
#include "MOR/MOR.h"
#include "SPO.h"
#include "GEO.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH3D.h"
#include "TMP/Tmp_Ext.h"
#include "GAM.h"
#include "GAM/ChanList.h"

MOR_tdstMorphStruct g_MorphTasksList[MAX_MORPH_TASKS];

int MaxMorphTask = -1;

#include "PO/POStruc.h"
#include "GLI/VisuS_st.h"

#include "GLI/VisuSet.h"

#include "GAM/PlayAnim.h"

#include "GLI/VisuSet.h"

extern void FUN_00412C10(GEO_tdstGeometricObject *p_stObj);
extern long FUN_00412AC0(ACP_tdxHandleOfObject hObject, void *p_v);
extern void FUN_00413000(ACP_tdxHandleOfObject hObject, void *p_v);

ACP_tdxIndex __cdecl MOR_fn_xPrepareMorph(HIE_tdxHandleToSuperObject _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex *_axEndIndexInObjectTable, unsigned char _ucNbTarget, int _iNbMillisecond, float *_axStart, float *_axEnd, unsigned char _ucMorphType, ACP_tdxIndex _xChannelIndex)
{
    ACP_tdxIndex xMorphListIndex;
    ACP_tdxIndex xFreePosition = -1;
    MOR_tdstMorphStruct *mp;
    PO_tdstPhysicalObject *pStartPhysicalObject;
    PO_tdstPhysicalObject *pEndPhysicalObject;
    PO_tdstPhysicalObject *pNewPhysicalObject;
    short j;
    unsigned char uc;

    _xStartIndexInObjectTable--;
    for (uc = 0; uc < _ucNbTarget; uc++)
        _axEndIndexInObjectTable[uc]--;

    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    if (xMorphListIndex != -1 && g_MorphTasksList[xMorphListIndex].bInUse == TRUE)
        return -1;

    for (j = 0; j < MAX_MORPH_TASKS; j++)
    {
        if (g_MorphTasksList[j].bInUse == FALSE)
        {
            xFreePosition = j;
            break;
        }
    }
    if (xFreePosition == -1)
        return -1;

    pStartPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xStartIndexInObjectTable].h_Target;
    for (uc = 0; uc < _ucNbTarget; uc++)
    {
        pEndPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_axEndIndexInObjectTable[uc]].h_Target;
        if (GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet) != GLI_lGetVisualSetNumbertOfLOD(pEndPhysicalObject->_hVisualSet))
            return -1;
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet); j++)
        {
            if (GLI_hGetVisualSetGeometricForADistance(pStartPhysicalObject->_hVisualSet, (float)j)->xNbPoints !=
                GLI_hGetVisualSetGeometricForADistance(pEndPhysicalObject->_hVisualSet, (float)j)->xNbPoints)
                return -1;
        }
    }

    mp = g_MorphTasksList + xFreePosition;
    mp->bInUse = TRUE;
    mp->xChannelIndex = _xChannelIndex;
    mp->hActorSuperObject = _hActorSuperObject;
    mp->xStartIndexInObjectTable = _xStartIndexInObjectTable;
    mp->iNbMillisecond = _iNbMillisecond;
    mp->ucNbTarget = _ucNbTarget;
    for (uc = 0; uc < mp->ucNbTarget; uc++)
    {
        mp->axEndIndexInObjectTable[uc] = _axEndIndexInObjectTable[uc];
        mp->axStart[uc] = _axStart[uc];
        mp->axEnd[uc] = _axEnd[uc];
        mp->axCurrent[uc] = _axStart[uc];
    }
    mp->ucMorphType = _ucMorphType;
    mp->pOriginalPhysicalObject = pStartPhysicalObject;
    pNewPhysicalObject = (PO_tdstPhysicalObject *)TMP_M_p_Malloc(sizeof(PO_tdstPhysicalObject));
    mp->pMorphedPhysicalObject = pNewPhysicalObject;
    pNewPhysicalObject->_hVisualSet = GLI_p_stCreateTMPVisualSet(GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet));
    pNewPhysicalObject->_hVisualSet->xLastDistance = pStartPhysicalObject->_hVisualSet->xLastDistance;
    pNewPhysicalObject->_hVisualSet->xNbLodDefinitions = (ACP_tdxIndex)GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet);
    pNewPhysicalObject->_hCollideSet = pStartPhysicalObject->_hCollideSet;
    pEndPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_axEndIndexInObjectTable[0]].h_Target;
    if (pEndPhysicalObject->_hCollideBoundingVolume != NULL && pStartPhysicalObject->_hCollideBoundingVolume != NULL)
    {
        if (pEndPhysicalObject->_hCollideBoundingVolume->xRadius < pStartPhysicalObject->_hCollideBoundingVolume->xRadius)
            pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
        else
            pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;
    }
    else if (pStartPhysicalObject->_hCollideBoundingVolume != NULL)
        pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
    else if (pEndPhysicalObject->_hCollideBoundingVolume != NULL)
        pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;

    if (pEndPhysicalObject->_hBoundingVolume->xRadius < pStartPhysicalObject->_hBoundingVolume->xRadius)
        pNewPhysicalObject->_hBoundingVolume = pStartPhysicalObject->_hBoundingVolume;
    else
        pNewPhysicalObject->_hBoundingVolume = pEndPhysicalObject->_hBoundingVolume;
    for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pNewPhysicalObject->_hVisualSet); j++)
    {
        pNewPhysicalObject->_hVisualSet->d_xThresholdsTable[j] = mp->pOriginalPhysicalObject->_hVisualSet->d_xThresholdsTable[j];
        pNewPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j] = MOR_fn_xCopyGeometricObjectForMorph(mp->pOriginalPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j]);
    }
    fn_vPutMorphElementInChannel(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex, xFreePosition);

    if (xFreePosition > MaxMorphTask)
        MaxMorphTask = xFreePosition;

    return xFreePosition;
}

ACP_tdxIndex __cdecl MOR_fn_xMorphing(HIE_tdxHandleToSuperObject _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex *_xEndIndexInObjectTable, unsigned char _ucNbTargets, MTH_tdxReal *_xRatio, ACP_tdxIndex _xChannelIndex, unsigned char _ucMorphType)
{
    ACP_tdxIndex xMorphListIndex;
    short j;
    unsigned char uc;
    MOR_tdstMorphStruct *mp;
    PO_tdstPhysicalObject *pStartPhysicalObject;
    PO_tdstPhysicalObject *pEndPhysicalObject;
    PO_tdstPhysicalObject *pNewPhysicalObject;
    ACP_tdxBool bCreateObject;

    pStartPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xStartIndexInObjectTable].h_Target;
    for (uc = 0; uc < _ucNbTargets; uc++)
    {
        pEndPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xEndIndexInObjectTable[uc]].h_Target;
        if (GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet) != GLI_lGetVisualSetNumbertOfLOD(pEndPhysicalObject->_hVisualSet))
            return -1;
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet); j++)
        {
            if (pStartPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j]->xNbPoints != pEndPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j]->xNbPoints)
                return -1;
        }
    }
    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    if (xMorphListIndex == -1 || g_MorphTasksList[xMorphListIndex].bInUse == FALSE)
    {
        xMorphListIndex = -1;
        for (j = 0; j < MAX_MORPH_TASKS; j++)
        {
            if (g_MorphTasksList[j].bInUse == FALSE)
            {
                xMorphListIndex = j;
                break;
            }
        }
        if (xMorphListIndex == -1)
            return -1;
        bCreateObject = TRUE;
    }
    else
        bCreateObject = FALSE;

    mp = g_MorphTasksList + xMorphListIndex;
    mp->bInUse = TRUE;
    mp->xChannelIndex = _xChannelIndex;
    mp->hActorSuperObject = _hActorSuperObject;
    mp->xStartIndexInObjectTable = _xStartIndexInObjectTable;
    mp->iNbMillisecond = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    mp->ucNbTarget = _ucNbTargets;
    for (uc = 0; uc < _ucNbTargets; uc++)
    {
        mp->axEndIndexInObjectTable[uc] = _xEndIndexInObjectTable[uc];
        if (_xRatio[uc] <= 1.0f)
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = _xRatio[uc];
        }
        else
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = 1.0f;
        }
    }
    mp->ucMorphType = _ucMorphType;
    mp->pOriginalPhysicalObject = pStartPhysicalObject;
    if (bCreateObject)
    {
        pNewPhysicalObject = (PO_tdstPhysicalObject *)TMP_M_p_Malloc(sizeof(PO_tdstPhysicalObject));
        mp->pMorphedPhysicalObject = pNewPhysicalObject;
        pNewPhysicalObject->_hVisualSet = GLI_p_stCreateTMPVisualSet(GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet));
        pNewPhysicalObject->_hVisualSet->xLastDistance = pStartPhysicalObject->_hVisualSet->xLastDistance;
        pNewPhysicalObject->_hVisualSet->xNbLodDefinitions = (ACP_tdxIndex)GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet);
        pNewPhysicalObject->_hCollideSet = pStartPhysicalObject->_hCollideSet;
        for (uc = 0; uc < _ucNbTargets; uc++)
        {
            pEndPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xEndIndexInObjectTable[uc]].h_Target;
            if (pEndPhysicalObject->_hCollideBoundingVolume != NULL && pStartPhysicalObject->_hCollideBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hCollideBoundingVolume->xRadius < pStartPhysicalObject->_hCollideBoundingVolume->xRadius)
                    pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
                else
                    pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;
            }
            else
                pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
            if (pEndPhysicalObject->_hBoundingVolume != NULL && pStartPhysicalObject->_hBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hBoundingVolume->xRadius < pStartPhysicalObject->_hBoundingVolume->xRadius)
                    pNewPhysicalObject->_hBoundingVolume = pStartPhysicalObject->_hBoundingVolume;
                else
                    pNewPhysicalObject->_hBoundingVolume = pEndPhysicalObject->_hBoundingVolume;
            }
            else
                pNewPhysicalObject->_hBoundingVolume = pStartPhysicalObject->_hBoundingVolume;
        }
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pNewPhysicalObject->_hVisualSet); j++)
        {
            pNewPhysicalObject->_hVisualSet->d_xThresholdsTable[j] = mp->pOriginalPhysicalObject->_hVisualSet->d_xThresholdsTable[j];
            pNewPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j] = MOR_fn_xCopyGeometricObjectForMorph(mp->pOriginalPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j]);
        }
        fn_vPutMorphElementInChannel(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex, xMorphListIndex);
    }
    if (xMorphListIndex > MaxMorphTask)
        MaxMorphTask = xMorphListIndex;
    return xMorphListIndex;
}

ACP_tdxIndex __cdecl MOR_fn_xMorphing2(HIE_tdxHandleToSuperObject _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, ACP_tdxIndex *_xEndIndexInObjectTable, unsigned char _ucNbTargets, MTH_tdxReal *_xRatio, ACP_tdxIndex _xChannelIndex, unsigned char _ucMorphType)
{
    ACP_tdxIndex xMorphListIndex;
    short j;
    unsigned char uc;
    MOR_tdstMorphStruct *mp;
    PO_tdstPhysicalObject *pStartPhysicalObject;
    PO_tdstPhysicalObject *pEndPhysicalObject;
    PO_tdstPhysicalObject *pNewPhysicalObject;
    ACP_tdxBool bCreateObject;

    pStartPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xStartIndexInObjectTable].h_Target;
    xMorphListIndex = fn_hMorphListIndex(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    if (xMorphListIndex == -1 || g_MorphTasksList[xMorphListIndex].bInUse == FALSE)
    {
        xMorphListIndex = -1;
        for (j = 0; j < MAX_MORPH_TASKS; j++)
        {
            if (g_MorphTasksList[j].bInUse == FALSE)
            {
                xMorphListIndex = j;
                break;
            }
        }
        if (xMorphListIndex == -1)
            return -1;
        bCreateObject = TRUE;
    }
    else
        bCreateObject = FALSE;

    mp = g_MorphTasksList + xMorphListIndex;
    mp->bInUse = TRUE;
    mp->xChannelIndex = _xChannelIndex;
    mp->hActorSuperObject = _hActorSuperObject;
    mp->xStartIndexInObjectTable = _xStartIndexInObjectTable;
    mp->iNbMillisecond = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    mp->ucNbTarget = _ucNbTargets;
    for (uc = 0; uc < _ucNbTargets; uc++)
    {
        mp->axEndIndexInObjectTable[uc] = _xEndIndexInObjectTable[uc];
        if (_xRatio[uc] <= 1.0f)
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = _xRatio[uc];
        }
        else
        {
            mp->axCurrent[uc] = mp->axStart[uc] = mp->axEnd[uc] = 1.0f;
        }
    }
    mp->ucMorphType = _ucMorphType;
    mp->pOriginalPhysicalObject = pStartPhysicalObject;
    if (bCreateObject)
    {
        pNewPhysicalObject = (PO_tdstPhysicalObject *)TMP_M_p_Malloc(sizeof(PO_tdstPhysicalObject));
        mp->pMorphedPhysicalObject = pNewPhysicalObject;
        pNewPhysicalObject->_hVisualSet = GLI_p_stCreateTMPVisualSet(GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet));
        pNewPhysicalObject->_hVisualSet->xLastDistance = pStartPhysicalObject->_hVisualSet->xLastDistance;
        pNewPhysicalObject->_hVisualSet->xNbLodDefinitions = (ACP_tdxIndex)GLI_lGetVisualSetNumbertOfLOD(pStartPhysicalObject->_hVisualSet);
        pNewPhysicalObject->_hCollideSet = pStartPhysicalObject->_hCollideSet;
        for (uc = 0; uc < _ucNbTargets; uc++)
        {
            pEndPhysicalObject = (PO_tdxHandleToPhysicalObject)_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[_xEndIndexInObjectTable[uc]].h_Target;
            if (pEndPhysicalObject->_hCollideBoundingVolume != NULL && pStartPhysicalObject->_hCollideBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hCollideBoundingVolume->xRadius < pStartPhysicalObject->_hCollideBoundingVolume->xRadius)
                    pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
                else
                    pNewPhysicalObject->_hCollideBoundingVolume = pEndPhysicalObject->_hCollideBoundingVolume;
            }
            else
                pNewPhysicalObject->_hCollideBoundingVolume = pStartPhysicalObject->_hCollideBoundingVolume;
            if (pEndPhysicalObject->_hBoundingVolume != NULL && pStartPhysicalObject->_hBoundingVolume != NULL)
            {
                if (pEndPhysicalObject->_hBoundingVolume->xRadius < pStartPhysicalObject->_hBoundingVolume->xRadius)
                    pNewPhysicalObject->_hBoundingVolume = pStartPhysicalObject->_hBoundingVolume;
                else
                    pNewPhysicalObject->_hBoundingVolume = pEndPhysicalObject->_hBoundingVolume;
            }
            else
                pNewPhysicalObject->_hBoundingVolume = pStartPhysicalObject->_hBoundingVolume;
        }
        for (j = 0; j < GLI_lGetVisualSetNumbertOfLOD(pNewPhysicalObject->_hVisualSet); j++)
        {
            pNewPhysicalObject->_hVisualSet->d_xThresholdsTable[j] = mp->pOriginalPhysicalObject->_hVisualSet->d_xThresholdsTable[j];
            pNewPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j] = MOR_fn_xCopyGeometricObjectForMorph(mp->pOriginalPhysicalObject->_hVisualSet->d_p_stLodDefinitions[j]);
        }
        fn_vPutMorphElementInChannel(_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex, xMorphListIndex);
    }
    if (xMorphListIndex > MaxMorphTask)
        MaxMorphTask = xMorphListIndex;
    return xMorphListIndex;
}

void MOR_fn_vMorphTo(MOR_tdstMorphStruct *mp)
{
    MTH_tdxReal xMorphRatio;
    short i;
    short j;
    short k;
    PO_tdstPhysicalObject *phy1;
    PO_tdstPhysicalObject *hMorphedPO;
    GEO_tdstGeometricObject *geo1;
    GEO_tdstGeometricObject *geo2;
    GEO_tdstGeometricObject *geo3;
    MTH3D_tdstVector stTmp;

    hMorphedPO = mp->pMorphedPhysicalObject;
    geo3 = NULL;
    phy1 = ((PO_tdxHandleToPhysicalObject)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->xStartIndexInObjectTable].h_Target);

    if (mp->ucNbTarget == 1 && mp->axCurrent[0] == 1.0f)
    {
        for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
        {
            geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i];
            memcpy(geo3->d_stListOfPoints, ((PO_tdxHandleToPhysicalObject)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->axEndIndexInObjectTable[0]].h_Target)->_hVisualSet->d_p_stLodDefinitions[i]->d_stListOfPoints, geo3->xNbPoints * sizeof(MTH3D_tdstVector));
        }
        return;
    }
    for (i = 0; i < mp->ucNbTarget;)
    {
        if (mp->axCurrent[i] != 0.0f)
            break;
        if (++i == mp->ucNbTarget)
        {
            for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
            {
                geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i];
                memcpy(geo3->d_stListOfPoints, phy1->_hVisualSet->d_p_stLodDefinitions[i]->d_stListOfPoints, geo3->xNbPoints * sizeof(MTH3D_tdstVector));
            }
            return;
        }
    }

    for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
    {
        geo1 = phy1->_hVisualSet->d_p_stLodDefinitions[i];
        geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i];
        memcpy(geo3->d_stListOfPoints, geo1->d_stListOfPoints, geo3->xNbPoints * sizeof(MTH3D_tdstVector));
        geo3->xBoudingSphereRadius = geo1->xBoudingSphereRadius;
        MTH3D_M_vCopyVector(&geo3->xBoudingSphereCenter, &geo1->xBoudingSphereCenter);
        for (k = 0; k < mp->ucNbTarget; k++)
        {
            geo2 = ((PO_tdxHandleToPhysicalObject)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->axEndIndexInObjectTable[k]].h_Target)->_hVisualSet->d_p_stLodDefinitions[i];
            xMorphRatio = mp->axCurrent[k];
            geo3->xBoudingSphereRadius += xMorphRatio * (geo2->xBoudingSphereRadius - geo1->xBoudingSphereRadius);
            MTH3D_M_vSubVector(&stTmp, &geo2->xBoudingSphereCenter, &geo1->xBoudingSphereCenter);
            MTH3D_M_vMulScalarVector(&stTmp, xMorphRatio, &stTmp);
            MTH3D_M_vAddVector(&geo3->xBoudingSphereCenter, &geo3->xBoudingSphereCenter, &stTmp);
            for (j = 0; j < geo3->xNbPoints; j++)
            {
                MTH3D_M_vInterpolAddVectorASM(&geo3->d_stListOfPoints[j], xMorphRatio, &geo1->d_stListOfPoints[j], &geo2->d_stListOfPoints[j]);
            }
        }
    }
    FUN_00413000(geo3, NULL);
}

void MOR_fn_vMorphTo2(MOR_tdstMorphStruct *mp)
{
    MTH_tdxReal xMorphRatio;
    short i;
    short k;
    unsigned long j;
    PO_tdstPhysicalObject *phy1;
    PO_tdstPhysicalObject *hMorphedPO;
    GEO_tdstGeometricObject *geo1;
    GEO_tdstGeometricObject *geo3;
    MOR_tdstMorphObject *param0;

    hMorphedPO = mp->pMorphedPhysicalObject;
    geo3 = NULL;
    phy1 = (PO_tdxHandleToPhysicalObject)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->xStartIndexInObjectTable].h_Target;
    for (i = 0; i < GLI_lGetVisualSetNumbertOfLOD(phy1->_hVisualSet); i++)
    {
        geo1 = phy1->_hVisualSet->d_p_stLodDefinitions[i];
        geo3 = hMorphedPO->_hVisualSet->d_p_stLodDefinitions[i];
        memcpy(geo3->d_stListOfPoints, geo1->d_stListOfPoints, geo3->xNbPoints * sizeof(MTH3D_tdstVector));
        geo3->xBoudingSphereRadius = geo1->xBoudingSphereRadius;
        MTH3D_M_vCopyVector(&geo3->xBoudingSphereCenter, &geo1->xBoudingSphereCenter);
        for (k = 0; k < mp->ucNbTarget; k++)
        {
            param0 = (MOR_tdstMorphObject *)((PO_tdxHandleToPhysicalObject)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[mp->axEndIndexInObjectTable[k]].h_Target)->_hVisualSet->d_p_stLodDefinitions[i];
            xMorphRatio = mp->axCurrent[k];
            for (j = 0; j < param0->ulNbVectors; j++)
            {
                MTH3D_M_vMulAddVector(&geo3->d_stListOfPoints[param0->d_stMorphVector[j].xVertexIndex], xMorphRatio, &param0->d_stMorphVector[j].stDeformationVector, &geo3->d_stListOfPoints[param0->d_stMorphVector[j].xVertexIndex]);
            }
        }
    }
    FUN_00413000(geo3, NULL);
}

void MOR_fn_vCleanMorph (MOR_tdstMorphStruct * mp)
{
	if( mp -> bInUse == FALSE)
	{
		return;
	}

	memset(mp , 0 , sizeof (MOR_tdstMorphStruct));

	mp -> bInUse = FALSE;
}

void __cdecl GEO_fn_vMorphAddInMainLoop(void)
{
    short i;
    short j;
    MOR_tdstMorphStruct *mp;
    MTH_tdxReal xDeltaTime;
    MTH_tdxReal axRate[10];
    MTH_tdxReal axTmp[10];

    for (i = 0; i <= MaxMorphTask; i++)
    {
        mp = g_MorphTasksList + i;

        if (mp->bInUse == FALSE)
            continue;
        if (mp->iNbMillisecond == 0)
            continue;
        if (mp->ucMorphType == 4)
            continue;

        for (j = 0; j < mp->ucNbTarget; j++)
        {
            axRate[j] = (mp->axEnd[j] - mp->axStart[j]) / mp->iNbMillisecond;
            xDeltaTime = (MTH_tdxReal)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
mp->axCurrent[j] += xDeltaTime * axRate[j];
        }

        switch (mp->ucMorphType)
        {
        case MORPH_STOPATEND:
            if (mp->axCurrent[0] * axRate[0] > mp->axEnd[0] * axRate[0])
            {
                fn_vRemoveChannelFromMorphList(mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, mp->xChannelIndex);
                MOR_fn_vCleanMorph(mp);
                if (i == MaxMorphTask)
                    MaxMorphTask--;
            }
            else
                MOR_fn_vMorphTo(mp);
            break;

        case MORPH_WAITATEND:
            if (mp->axCurrent[0] * axRate[0] > mp->axEnd[0] * axRate[0])
            {
                memcpy(mp->axCurrent, mp->axEnd, mp->ucNbTarget * sizeof(MTH_tdxReal));
                mp->iNbMillisecond = 0;
            }
            MOR_fn_vMorphTo(mp);
            break;

        case MORPH_ROLLBACKATEND:
            if (mp->axCurrent[0] * axRate[0] > mp->axEnd[0] * axRate[0])
            {
                memcpy(axTmp, mp->axStart, mp->ucNbTarget * sizeof(MTH_tdxReal));
                memcpy(mp->axStart, mp->axEnd, mp->ucNbTarget * sizeof(MTH_tdxReal));
                memcpy(mp->axCurrent, mp->axEnd, mp->ucNbTarget * sizeof(MTH_tdxReal));
                memcpy(mp->axEnd, axTmp, mp->ucNbTarget * sizeof(MTH_tdxReal));
                mp->ucMorphType = MORPH_WAITATEND;
            }
            MOR_fn_vMorphTo(mp);
            break;
        }
    }
}

/* 0x0053AB00 */
void  fn_vLastDeinitMorphTaskList()
{
	ACP_tdxIndex i;
	for(i=0 ; i<=MaxMorphTask ; i++)
	{

		if(g_MorphTasksList[i] . bInUse != FALSE )
		{
			MOR_fn_vCleanMorph (g_MorphTasksList + i);
		}
	}
}

ACP_tdxBool MOR_fn_bIsChannelMorphed (HIE_tdxHandleToSuperObject _hActorSuperObject , unsigned short _xChannelIndex)
{
    short i;
    MOR_tdstMorphStruct *mp;
    int bEveryTargetIsFinishedMorphing;
    unsigned char j;

    for (i = 0; i <= MaxMorphTask; i++)
    {
        mp = g_MorphTasksList + i;
        if (mp->bInUse && mp->hActorSuperObject == _hActorSuperObject && mp->xChannelIndex == (short)_xChannelIndex)
        {
            bEveryTargetIsFinishedMorphing = 1;
            for (j = 0; j < mp->ucNbTarget && bEveryTargetIsFinishedMorphing; j++)
            {
                if ((mp->axEnd[j] - mp->axCurrent[j]) * (mp->axEnd[j] - mp->axStart[j]) > 0.0f)
                    bEveryTargetIsFinishedMorphing = 0;
            }
            if (mp->ucMorphType == 3 || !bEveryTargetIsFinishedMorphing)
                return 1;
            return 0;
        }
    }
    return 0;
}

void MOR_fn_vRemoveAllMorphedObjects(void)
{
    short i;
    MOR_tdstMorphStruct *mp;

    for (i = 0; (int)i <= MaxMorphTask; i++) {
        mp = g_MorphTasksList + i;
        if (mp->bInUse != 0) {
            MOR_fn_bRemoveMorphedObjectFromHierarchy(mp->hActorSuperObject, mp->pMorphedPhysicalObject, mp->pOriginalPhysicalObject);
            if (mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_StandardGame) {
                fn_vRemoveChannelFromMorphList(
                    ((MS_tdxHandleTo3dData)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData)->hMorphChannelList,
                    (unsigned short)mp->xChannelIndex);
            }
            MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
            MOR_fn_vCleanMorph(mp);
        }
    }
    MaxMorphTask = -1;
}

/* 0x0053ACA0 */
unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy(
    HIE_tdstSuperObject *hSuperObject, PO_tdstPhysicalObject *p_stPhysicalObjectToRemove,
    PO_tdstPhysicalObject *p_stPhysicalObjectToPut)
{
    HIE_tdxHandleToSuperObject hChildSuperObject;
    ACP_tdxIndex i;

    if (HIE_fn_hGetSuperObjectObject(hSuperObject) == p_stPhysicalObjectToRemove)
    {
        HIE_fn_vSetSuperObjectObjectAndType(hSuperObject, p_stPhysicalObjectToPut, HIE_C_ulPO);
        return TRUE;
    }

    HIE_M_ForEachChildOf(hSuperObject, hChildSuperObject, i)
    {
        if (MOR_fn_bRemoveMorphedObjectFromHierarchy(hChildSuperObject,
                p_stPhysicalObjectToRemove, p_stPhysicalObjectToPut))
            return TRUE;
    }

    return FALSE;
}

void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex)
{
    MOR_fn_vMorphTo(&g_MorphTasksList[_xIndex]);
}

void FUN_0053AD50(ACP_tdxIndex _xIndex)
{
    MOR_fn_vMorphTo2(&g_MorphTasksList[_xIndex]);
}

#define MOR_M_CopyElement(_type) \
        pNew->d_stListOfElements[i] = TMP_M_p_Malloc(sizeof(_type)); \
        if (pNew->d_stListOfElements[i] == NULL) \
            return NULL; \
        pNew->d_xListOfElementsTypes[i] = _pGeometricObjectToCopy->d_xListOfElementsTypes[i]; \
        *(_type *)pNew->d_stListOfElements[i] = *(_type *)_pGeometricObjectToCopy->d_stListOfElements[i]

ACP_tdxHandleOfObject __cdecl MOR_fn_xCopyGeometricObjectForMorph(GEO_tdstGeometricObject *_pGeometricObjectToCopy)
{
    GEO_tdstGeometricObject *pNew;
    short xNbPoints = _pGeometricObjectToCopy->xNbPoints;
    short xNbElements = _pGeometricObjectToCopy->xNbElements;
    short xNbEdges = _pGeometricObjectToCopy->xNbEdges;
    short i;

    if (xNbEdges == 0)
        GEO_vCreateTMPGeometricObject((ACP_tdxHandleOfObject *)&pNew, xNbPoints, xNbElements);
    else
        GEO_vCreateTMPGeometricObjectWithEdges((ACP_tdxHandleOfObject *)&pNew, xNbPoints, xNbElements, xNbEdges);
    if (pNew == NULL)
        return NULL;

    pNew->xBoudingSphereRadius = _pGeometricObjectToCopy->xBoudingSphereRadius;
    pNew->xBoudingSphereCenter = _pGeometricObjectToCopy->xBoudingSphereCenter;
    memcpy(pNew->d_stListOfPoints, _pGeometricObjectToCopy->d_stListOfPoints, xNbPoints * sizeof(MTH3D_tdstVector));
    memcpy(pNew->d_stListOfPointsNormals, _pGeometricObjectToCopy->d_stListOfPointsNormals, xNbPoints * sizeof(MTH3D_tdstVector));
    memcpy(pNew->d_xListOfElementsTypes, _pGeometricObjectToCopy->d_xListOfElementsTypes, xNbElements * sizeof(ACP_tdxIndex));
    pNew->d_stListOfEdgesDI = _pGeometricObjectToCopy->d_stListOfEdgesDI;
    pNew->xNbEdgesDI = _pGeometricObjectToCopy->xNbEdgesDI;
    if (xNbEdges != 0)
        memcpy(pNew->d_stListOfEdges, _pGeometricObjectToCopy->d_stListOfEdges, xNbEdges * sizeof(GEO_tdstEdge));

    for (i = 0; i < xNbElements; i++)
    {
        switch (_pGeometricObjectToCopy->d_xListOfElementsTypes[i])
        {
        case GEO_C_xElementNULL:
            break;
        case GEO_C_xElementPoints:
            MOR_M_CopyElement(GEO_tdstElementPoints);
            break;
        case GEO_C_xElementLines:
            MOR_M_CopyElement(GEO_tdstElementLines);
            break;
        case GEO_C_xElementFaceMapDescriptors:
            MOR_M_CopyElement(GEO_tdstElementFaceMapDescriptors);
            break;
        case GEO_C_xElementSprites:
            MOR_M_CopyElement(GEO_tdstElementSprite);
            break;
        case GEO_C_xElementSpheres:
            MOR_M_CopyElement(GEO_tdstElementSpheres);
            break;
        case GEO_C_xElementAlignedBoxes:
            MOR_M_CopyElement(GEO_tdstElementAlignedBoxes);
            break;
        case GEO_C_xElementCones:
            MOR_M_CopyElement(GEO_tdstIndexedCone);
            break;
        case GEO_C_xElementTMeshes:
            MOR_M_CopyElement(GEO_tdstElementTMeshes);
            break;
        case GEO_C_xElementIndexedTriangles:
            MOR_M_CopyElement(GEO_tdstElementIndexedTriangles);
            break;
        case 12:
            MOR_M_CopyElement(GEO_tdstElementTMeshes);
            break;
        case 13:
            MOR_M_CopyElement(GEO_tdstIndexedCone);
            break;
        default:
            pNew->d_stListOfElements[i] = NULL;
            break;
        }
        if (_pGeometricObjectToCopy->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
        {
            ((GEO_tdstElementIndexedTriangles *)pNew->d_stListOfElements[i])->ulUnknown2C = 0;
            ((GEO_tdstElementIndexedTriangles *)pNew->d_stListOfElements[i])->d_stListOfFacesEdges = ((GEO_tdstElementIndexedTriangles *)_pGeometricObjectToCopy->d_stListOfElements[i])->d_stListOfFacesEdges;
        }
    }
    FUN_00412AC0(pNew, NULL);

    return pNew;
}
#undef MOR_M_CopyElement

void __cdecl MOR_fn_vDeleteGeometricObject(ACP_tdxHandleOfObject *_ppGeometricObject)
{
    GEO_tdstGeometricObject **ppGeo = (GEO_tdstGeometricObject **)_ppGeometricObject;
    GEO_tdstGeometricObject  *pGeo  = *ppGeo;
    long i;

    pGeo->d_stListOfEdgesDI = NULL;
    pGeo->xNbEdgesDI = 0;
    FUN_00412C10(pGeo);

    for (i = 0; i < pGeo->xNbElements; i++)
    {
        switch (pGeo->d_xListOfElementsTypes[i])
        {
        case GEO_C_xElementPoints:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementLines:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementFaceMapDescriptors:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementSprites:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementSpheres:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementAlignedBoxes:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementCones:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementTMeshes:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case GEO_C_xElementIndexedTriangles:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        case 12:
            HMU_fn_vFree((void **)&pGeo->d_stListOfElements[i], 1);
            break;
        }
    }

    HMU_fn_vFree((void **)&pGeo->d_stListOfPoints, 1);
    HMU_fn_vFree((void **)&pGeo->d_stListOfPointsNormals, 1);
    HMU_fn_vFree((void **)&pGeo->d_xListOfElementsTypes, 1);
    HMU_fn_vFree((void **)&pGeo->d_stListOfElements, 1);
    if (pGeo->xNbEdges)
        HMU_fn_vFree((void **)&pGeo->d_stListOfEdges, 1);
    HMU_fn_vFree((void **)&pGeo, 1);
    *ppGeo = NULL;
}

/* 0x0053B2D0 */
void __cdecl MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_ *_pPhysicalObject)
{
    short i;

    for (i = 0; i < _pPhysicalObject->_hVisualSet->xNbLodDefinitions; i++)
        MOR_fn_vDeleteGeometricObject(&_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions[i]);

    TMP_M_Free(_pPhysicalObject->_hVisualSet->d_xThresholdsTable);

    TMP_M_Free(_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions);
    TMP_M_Free(_pPhysicalObject->_hVisualSet);
    TMP_M_Free(_pPhysicalObject);
}

/* 0x00539C10 */
ACP_tdxIndex __cdecl MOR_fn_xStopMorph(HIE_tdxHandleToSuperObject _hActorSuperObject,
                                       ACP_tdxIndex _xChannelIndex)
{
    ACP_tdxIndex          xMorphListIndex;
    short                 j;
    MOR_tdstMorphStruct * mp = NULL;
    xMorphListIndex = fn_hMorphListIndex (_hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList, _xChannelIndex);
    if (xMorphListIndex == -1 || g_MorphTasksList[xMorphListIndex].bInUse == FALSE)
        return -1;
    for (j = 0; j <= MaxMorphTask; j++)
    {
        mp = g_MorphTasksList + j;

        if ((mp->bInUse != FALSE) && mp->hActorSuperObject == _hActorSuperObject && mp->xChannelIndex == _xChannelIndex)
            break;
        else
            mp = NULL;
    }

    if (mp == NULL)
        return -1;
    MOR_fn_bRemoveMorphedObjectFromHierarchy(mp->hActorSuperObject,
        mp->pMorphedPhysicalObject,
        fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(mp->hActorSuperObject, 3dData))->d_stObjectsTable[mp->axEndIndexInObjectTable[0]].h_Target);
    MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
    mp->pMorphedPhysicalObject = NULL;
    MOR_fn_vCleanMorph(mp);
    if (j == MaxMorphTask)
        MaxMorphTask--;
    fn_vRemoveChannelFromMorphList(fn_h3dDataGetMorphList(M_GetMSHandle(_hActorSuperObject, 3dData)), _xChannelIndex);

    return 0;
}
