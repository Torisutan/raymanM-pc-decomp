#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include <stdlib.h>
#include <string.h>
#include "HIE/HIE_globals.h"
#include "MMG/MMG_alloc.h"
#include "GEO/GeoMem.h"
#include "GLI/GLI_globals.h"
#include "SPO/SPO_types.h"
#include "GLI/GLI_types.h"
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_pubaccess.h"
#include "ERM/CpaError.h"
#include "LST/LstDef2.h"
#include "SPO/HieDef.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "SPO/HieMtStk.h"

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

/* 0x0040A930 */
void SPO_ReinitSuperimposedArray(void)
{
    short xIndex;

    for (xIndex = 0; xIndex < HIE_g_xFixIndex; xIndex++)
    {
        HIE_gd_hFixSPO[xIndex]->ulFlags &= ~(HIE_C_Flag_Superimposed | HIE_C_Flag_NotPickable);
    }

    HIE_g_xFixIndex = 0;
    HIE_g_ucContext = 0;
    HIE_g_xFixIndexSave = 0;
}

/* 0x0040A980 */
HIE_tdstSuperObject * HIE_fn_hGetElementFormFixViewport(short xIndex)
{
    if (xIndex < HIE_g_xFixIndex)
    {
        return HIE_gd_hFixSPO[xIndex];
    }

    return NULL;
}

/* 0x0040A9A0 */
void HIE_fn_SO_vSetSuperimposedFlag(HIE_tdstSuperObject *_hSO)
{
    if ((_hSO->ulFlags & HIE_C_Flag_Superimposed) == HIE_C_Flag_Superimposed)
    {
        return;
    }

    _hSO->ulFlags |= (HIE_C_Flag_Superimposed | HIE_C_Flag_NotPickable);

    if (HIE_g_xFixIndex < HIE_C_MaxNumberOfSPOInTheFix)
    {
        HIE_gd_hFixSPO[HIE_g_xFixIndex] = _hSO;
        HIE_g_xFixIndex++;
    }
}

/* 0x0040A9E0 */
void HIE_fn_SO_vClearSuperimposedFlag(HIE_tdstSuperObject *_hSO)
{
    short xIndex;

    if ((_hSO->ulFlags & HIE_C_Flag_Superimposed) != HIE_C_Flag_Superimposed)
    {
        return;
    }

    _hSO->ulFlags &= ~(HIE_C_Flag_Superimposed | HIE_C_Flag_NotPickable);

    if (HIE_g_xFixIndex == 0)
    {
        return;
    }

    for (xIndex = 0; xIndex < HIE_C_MaxNumberOfSPOInTheFix; xIndex++)
    {
        if (HIE_gd_hFixSPO[xIndex] == _hSO)
        {
            HIE_g_xFixIndex--;
            if (HIE_g_xFixIndex != 0)
            {
                HIE_gd_hFixSPO[xIndex] = HIE_gd_hFixSPO[HIE_g_xFixIndex];
            }
            HIE_gd_hFixSPO[HIE_g_xFixIndex] = NULL;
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
        if (HIE_g_xFixIndex != 0)
        {
            for (i = 0; i < HIE_g_xFixIndex; i++)
            {
                HIE_gd_hFixSPOSave[HIE_g_xFixIndexSave++] = HIE_gd_hFixSPO[i];
                HIE_gd_ucContextOfSPOSave[i] = HIE_g_ucContext;
            }
            HIE_g_xFixIndex = 0;
        }
        HIE_g_ucContext++;
        return;
    }

    HIE_g_ucContext--;
    if (HIE_g_xFixIndexSave != 0)
    {
        HIE_g_xFixIndex = 0;
        for (; (HIE_g_xFixIndexSave > 0) &&
               (HIE_gd_ucContextOfSPOSave[HIE_g_xFixIndexSave - 1] == HIE_g_ucContext);
             HIE_g_xFixIndexSave--)
        {
            if (fn_ucStdGameCheckValidity((struct HIE_tdstSuperObject_ *)HIE_gd_hFixSPOSave[HIE_g_xFixIndexSave - 1]) != 0)
            {
                HIE_gd_hFixSPO[HIE_g_xFixIndex++] = HIE_gd_hFixSPOSave[HIE_g_xFixIndexSave - 1];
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

#define HIE_g_a_hMatrixStack        (HIE_g_a_hMatrixStack_backing + 1)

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

/* 0x0040AE70 */
void HIE_fn_vInitGlobalMatrixFrameCounter(long lValue)
{
    if (lValue != HIE_C_lCounterNotValid)
        HIE_gs_lCurrentFrame = lValue;
    else
        HIE_gs_lCurrentFrame = lValue + 1;
}

/* 0x0040AEF0 */
void HIE_fn_vPushOnCameraMatrixStack(HIE_tdstSuperObject *_hSprObj)
{
    HIE_fn_bPushOnCameraMatrixStack(_hSprObj->hLocalMatrix);
}
