#include "SPO.h"
#include "GMT/GmtVProt.h"
#include "SPO/HieExt.h"
#include "HIE/Specif/PC_HieSpObj.h"
#include "POS.h"

#include <stdlib.h>
#include <string.h>

#include "GEO/GeoMem.h"
#include "GLI/Specif/PC_Globals.h"

POS_tdstCompletePosition HIE_g_a_stCameraMatrixStack[HIE_C_lMaxMatrixInStack + 1];

HIE_tdxHandleToSuperObject	gd_hFixSPO[HIE_C_MaxNumberOfSPOInTheFix] ;
HIE_tdxHandleToSuperObject	gd_hFixSPOSave[HIE_C_MaxNumberOfSPOInTheFix] ;
unsigned char gd_ucContextOfSPOSave[HIE_C_MaxNumberOfSPOInTheFix] ;
unsigned char g_ucContext = 0 ;

long HIE_gs_lCurrentFrame;

void *HIE_g_a_hMatrixStack_backing[1 + HIE_C_lMaxMatrixInStack];
#define HIE_g_a_hMatrixStack        (HIE_g_a_hMatrixStack_backing + 1)

unsigned char __cdecl fn_ucStdGameCheckValidity(struct HIE_tdstSuperObject_ *_h_SprObj);

#include "SPO/Specif/HieFunc.h"

#include "GLI.h"
#include "MMG/CpaMmg.h"
#include "MMG/ErrMmg.h"
#include "ERM/CpaError.h"

#include "GEO/GeoMem.h"
#include <stdlib.h>
#include <string.h>
#include "LST/LstDef2.h"
#include "SPO/HieDef.h"

#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "SPO/HieMtStk.h"

#undef HIE_fn_bIsSuperObjectValid
unsigned char __cdecl HIE_fn_bIsSuperObjectValid(HIE_tdstSuperObject *_hSprObj);

#undef HIE_fn_vSetSuperObjectObjectAndType

long FUN_0040A8F0(HIE_tdxHandleToSuperObject _hSprObj)
{
    return _hSprObj != NULL;
}

/* 0x0040A900 */
void HIE_fn_vSetSuperObjectObjectAndType(HIE_tdstSuperObject *_hSprObj,
                                         void *_hObj,
                                         unsigned long _ulType)
{

    if (_hObj == NULL)
        _ulType = HIE_C_ulSuperObject;

    HIE_M_vSetSuperObjectMember(_hSprObj, ulTypeOfLinkedObject, _ulType);
    HIE_M_vSetSuperObjectMember(_hSprObj, hLinkedObject.p_Void, _hObj);
}

extern ACP_tdxIndex g_xFixIndexSave;

/* 0x0040A930 */
void SPO_ReinitSuperimposedArray(void)
{
    short xIndex;

    for (xIndex = 0; xIndex < g_xFixIndex; xIndex++)
    {
        gd_hFixSPO[xIndex]->ulFlags &= ~(HIE_C_Flag_ulSuperimposed | HIE_C_Flag_ulNotPickable);
    }

    g_xFixIndex = 0;
    g_ucContext = 0;
    g_xFixIndexSave = 0;
}

/* 0x0040A980 */
HIE_tdstSuperObject * HIE_fn_hGetElementFormFixViewport(short xIndex)
{
    if (xIndex < g_xFixIndex)
    {
        return gd_hFixSPO[xIndex];
    }

    return NULL;
}

/* 0x0040A9A0 */
void HIE_fn_SO_vSetSuperimposedFlag(HIE_tdstSuperObject *_hSO)
{
    if ((_hSO->ulFlags & HIE_C_Flag_ulSuperimposed) == HIE_C_Flag_ulSuperimposed)
    {
        return;
    }

    _hSO->ulFlags |= (HIE_C_Flag_ulSuperimposed | HIE_C_Flag_ulNotPickable);

    if (g_xFixIndex < HIE_C_MaxNumberOfSPOInTheFix)
    {
        gd_hFixSPO[g_xFixIndex] = _hSO;
        g_xFixIndex++;
    }
}

/* 0x0040A9E0 */
void HIE_fn_SO_vClearSuperimposedFlag(HIE_tdstSuperObject *_hSO)
{
    short xIndex;

    if ((_hSO->ulFlags & HIE_C_Flag_ulSuperimposed) != HIE_C_Flag_ulSuperimposed)
    {
        return;
    }

    _hSO->ulFlags &= ~(HIE_C_Flag_ulSuperimposed | HIE_C_Flag_ulNotPickable);

    if (g_xFixIndex == 0)
    {
        return;
    }

    for (xIndex = 0; xIndex < HIE_C_MaxNumberOfSPOInTheFix; xIndex++)
    {
        if (gd_hFixSPO[xIndex] == _hSO)
        {
            g_xFixIndex--;
            if (g_xFixIndex != 0)
            {
                gd_hFixSPO[xIndex] = gd_hFixSPO[g_xFixIndex];
            }
            gd_hFixSPO[g_xFixIndex] = NULL;
            break;
        }
    }
}

/* 0x0040AAE0 */
void HIE_fn_SO_SwitchSuperImposedTab(long lParam)
{
    int i;

    if (lParam != 0)
    {
        if (g_xFixIndex != 0)
        {
            for (i = 0; i < g_xFixIndex; i++)
            {
                gd_hFixSPOSave[g_xFixIndexSave++] = gd_hFixSPO[i];
                gd_ucContextOfSPOSave[i] = g_ucContext;
            }
            g_xFixIndex = 0;
        }
        g_ucContext++;
        return;
    }

    g_ucContext--;
    if (g_xFixIndexSave != 0)
    {
        g_xFixIndex = 0;
        for (; (g_xFixIndexSave > 0) &&
               (gd_ucContextOfSPOSave[g_xFixIndexSave - 1] == g_ucContext);
             g_xFixIndexSave--)
        {
            if (fn_ucStdGameCheckValidity((struct HIE_tdstSuperObject_ *)gd_hFixSPOSave[g_xFixIndexSave - 1]) != 0)
            {
                gd_hFixSPO[g_xFixIndex++] = gd_hFixSPOSave[g_xFixIndexSave - 1];
            }
        }
    }
}

/* 0x0040ABF0 */
void HIE_fn_vSetSuperObjectExcluLight(HIE_tdstSuperObject *_hSprObj,
                                      unsigned char _bExcluLight)
{
    if (_bExcluLight != 0)
    {
        _hSprObj->ulFlags |= HIE_C_Flag_ExcluLight;
    }
    else
    {
        _hSprObj->ulFlags &= ~HIE_C_Flag_ExcluLight;
    }
}

/* 0x0040AC20 */
void HIE_fn_vIsolate(HIE_tdstSuperObject *_hSprObj)
{

    HIE_M_vIsolate(_hSprObj);
}

extern void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char ucAlign);

HIE_tdstSuperObject *HIE_fn_p_stCreateSuperObjectTab(long _lSize)
{
    HIE_tdstSuperObject *p_stNewSuperObjectTab;
    HIE_tdstSuperObject *p_stNewSuperObject;
    long lIndex;

    p_stNewSuperObjectTab = (HIE_tdstSuperObject *)HMU_fn_p_vMalloc(sizeof(HIE_tdstSuperObject) * _lSize, 0);
    for (p_stNewSuperObject = p_stNewSuperObjectTab, lIndex = 0; lIndex < _lSize; p_stNewSuperObject++, lIndex++)
    {
        p_stNewSuperObject->hFirstElementDyn = NULL;
        p_stNewSuperObject->hLastElementDyn = NULL;
        p_stNewSuperObject->lNumberOfElementsDyn = 0;
        p_stNewSuperObject->hNextBrotherDyn = NULL;
        p_stNewSuperObject->hPrevBrotherDyn = NULL;
        p_stNewSuperObject->hFatherDyn = NULL;
        HIE_fn_vSetSuperObjectObjectAndType(p_stNewSuperObject, NULL, 0);
        p_stNewSuperObject->hVisualBoundingVolume = NULL;
        p_stNewSuperObject->hCollideBoundingVolume = NULL;
        p_stNewSuperObject->lDrawModeMask = 0xFFFFFFFF;
        p_stNewSuperObject->ulFlags = 0;
        p_stNewSuperObject->hGlobalMatrix = GEO_fn_hCreateMatrix();
        MAT_fn_vSetIdentity(p_stNewSuperObject->hGlobalMatrix);
        p_stNewSuperObject->lLastComputeFrame = 0;
        HIE_fn_vInvalidateOneGlobalMatrix(p_stNewSuperObject);
        MTH3D_M_vNullVector(&p_stNewSuperObject->stSemiLookAtVector);
        p_stNewSuperObject->fTransparenceLevel = 255.0f;
        HIE_fn_vSetSuperObjectExcluLight(p_stNewSuperObject, 0);
        p_stNewSuperObject->lDisplayPrioriry = 0;
        p_stNewSuperObject->ulOutlineColor = 0;
        p_stNewSuperObject->bIsSPO = 0;
        p_stNewSuperObject->lIL_Status = 0;
        MTH3D_M_vNullVector(&p_stNewSuperObject->stIL_AmbientColor);
        MTH3D_M_vNullVector(&p_stNewSuperObject->stIL_ParallelDirection);
        MTH3D_M_vNullVector(&p_stNewSuperObject->stIL_ParallelColor);
        p_stNewSuperObject->ucSuperImposedOnWhichViewport = 0;
    }
    return p_stNewSuperObjectTab;
}

extern MAT_tdstTransformation *g_pstMatrix;
void HIE_fn_vRecUpdateGlobalMatrix(HIE_tdxHandleToSuperObject hSO)
{
    HIE_tdxHandleToSuperObject hFather;

    hFather = hSO->hFatherDyn;
    if (hFather)
    {
        HIE_fn_vRecUpdateGlobalMatrix(hFather);
        MAT_fn_vCompose(hFather->hGlobalMatrix, g_pstMatrix, hFather->hLocalMatrix);
        g_pstMatrix = hFather->hGlobalMatrix;
    }
}

extern MAT_tdstTransformation *g_pstMatrix;
void HIE_fn_vRecUpdateGlobalMatrix(HIE_tdxHandleToSuperObject hSO);
void HIE_fn_vUpdateGlobalMatrix(HIE_tdxHandleToSuperObject hSO)
{
    g_pstMatrix = HIE_g_a_hMatrixStack[0];
    HIE_fn_vRecUpdateGlobalMatrix(hSO);
    MAT_fn_vCompose(hSO->hGlobalMatrix, g_pstMatrix, hSO->hLocalMatrix);
}

HIE_tdxHandleToSuperObject HIE_fn_hForceGetSuperObjectNextBrother(HIE_tdxHandleToSuperObject _hSprObj)
{
    if ((unsigned char)FUN_0040A8F0(_hSprObj))
        return _hSprObj->hNextBrotherDyn;
    return _hSprObj;
}

HIE_tdxHandleToSuperObject HIE_fn_hForceGetSuperObjectPrevBrother(HIE_tdxHandleToSuperObject _hSprObj)
{
    if ((unsigned char)FUN_0040A8F0(_hSprObj))
        return _hSprObj->hPrevBrotherDyn;
    return _hSprObj;
}

/* 0x0040AE00 */
HIE_tdstSuperObject *HIE_fn_hGetChildNumber(HIE_tdstSuperObject *_hParent, long _lNumber)
{
    HIE_tdstSuperObject *hChild;
    ACP_tdxIndex i;

    LST2_M_DynamicGetElementNumber(_hParent, hChild, _lNumber, i);
    return hChild;
}

/* 0x0040AE20 */
void HIE_fn_vInvalidateAllGlobalMatrices(void)
{
    HIE_gs_lCurrentFrame++;

    if (HIE_gs_lCurrentFrame == -1)
    {
        HIE_gs_lCurrentFrame = 0;
    }
}

/* 0x0040AE40 */
void HIE_fn_vInvalidateOneGlobalMatrix(HIE_tdstSuperObject *_hSprObj)
{
    if (_hSprObj->lLastComputeFrame == HIE_C_lCounterNotValid)
    {
        return;
    }

    if (HIE_gs_lCurrentFrame != 0)
    {
        _hSprObj->lLastComputeFrame = HIE_gs_lCurrentFrame - 1;
    }
    else
    {
        _hSprObj->lLastComputeFrame = -2;
    }
}

/* 0x0040AE70 */
void HIE_fn_vInitGlobalMatrixFrameCounter(long lValue)
{
    if (lValue != HIE_C_lCounterNotValid)
        HIE_gs_lCurrentFrame = lValue;
    else
        HIE_gs_lCurrentFrame = lValue + 1;
}

/* 0x0040AE90 */
void HIE_fn_vPushMatrix(HIE_tdstSuperObject *hSprObj)
{
    if (HIE_fn_bIsGlobalMatrixValid(hSprObj))
    {
        HIE_fn_bStoreMatrix(hSprObj->hGlobalMatrix);
    }
    else
    {
        POS_fn_vMulMatrixMatrix(
            (POS_tdstCompletePosition *)hSprObj->hGlobalMatrix,
            (POS_tdstCompletePosition *)HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1],
            (POS_tdstCompletePosition *)hSprObj->hLocalMatrix);
        HIE_fn_bStoreMatrix(hSprObj->hGlobalMatrix);
        HIE_fn_vValidateGlobalMatrix(hSprObj);
    }
}

/* 0x0040AEF0 */
void HIE_fn_vPushOnCameraMatrixStack(HIE_tdstSuperObject *_hSprObj)
{
    HIE_fn_bPushOnCameraMatrixStack(_hSprObj->hLocalMatrix);
}

/* 0x0040AF00 */
void HIE_fn_vComputeNewRelativeMatrix(HIE_tdstSuperObject *_hSprObj)
{
    POS_tdstCompletePosition stTemp;

    POS_fn_vInvertMatrix(&stTemp, (POS_tdstCompletePosition *)_hSprObj->hFatherDyn->hGlobalMatrix);
    POS_fn_vMulMatrixMatrix((POS_tdstCompletePosition *)_hSprObj->hLocalMatrix,
                            &stTemp,
                            (POS_tdstCompletePosition *)_hSprObj->hGlobalMatrix);
}

/* 0x0040AF40 */
void HIE_fn_vChangeFather(HIE_tdstSuperObject *_hSprObj,
                          HIE_tdstSuperObject *_hNewFather,
                          unsigned char _bAtHead)
{

    HIE_M_vIsolate(_hSprObj);
    if (_bAtHead)
    {
        HIE_M_vAddHead(_hNewFather, _hSprObj);
    }
    else
    {
        HIE_M_vAddTail(_hNewFather, _hSprObj);
    }
    HIE_fn_vComputeNewRelativeScaleMatrix(_hSprObj);
}

/* 0x0040B020 */
void HIE_fn_vRefreshHierarchy(HIE_tdstSuperObject *_hSprObj)
{
    HIE_tdstSuperObject *hChild;

    HIE_fn_vPushMatrix(_hSprObj);
    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vRefreshHierarchy(hChild);
    HIE_fn_vPopMatrix();
}

/* 0x0040B050 */
void HIE_fn_vInvalidateHierarchy(HIE_tdstSuperObject *_hSprObj)
{
    HIE_tdstSuperObject *hChild;

    HIE_fn_vInvalidateOneGlobalMatrix(_hSprObj);

    for (hChild = _hSprObj->hFirstElementDyn;
         hChild != NULL;
         hChild = hChild->hNextBrotherDyn)
    {
        HIE_fn_vInvalidateHierarchy(hChild);
    }
}
