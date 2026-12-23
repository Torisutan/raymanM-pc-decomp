#include "CPA_std.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "HMU.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieExt.h"
#include "MEC/dnmdynam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/SOL.h"
#include "AI/WPWayPt.h"

extern void MAT_fn_vSetRotationVectors(MAT_tdstTransformation*, MTH3D_tdstVector*, MTH3D_tdstVector*, MTH3D_tdstVector*);
extern unsigned char GAM_g_ucNbMovedOnes;
extern int GAM_a_hSolTableOfMovedOnesInTrame[150];
extern MTH3D_tdstVector GAM_a_stSolTableOfMoves[150];
extern void MAT_fn_vCompose(MAT_tdstTransformation*, MAT_tdstTransformation*, MAT_tdstTransformation*);
extern void MAT_fn_vNormalize(MAT_tdstTransformation*);
extern void fn_vReinitSOLTranslation(struct tdstSuperObjectLinks_* _hSOL);
extern void fn_vReinitSOLRotation(struct tdstSuperObjectLinks_* _hSOL);

extern void MAT_M_vCopyMatrix(MAT_tdstTransformation* _hDst, MAT_tdstTransformation* _hSrc);
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation*, MTH3D_tdstVector*, MTH3D_tdstVector*, MTH3D_tdstVector*);

void GAM_fn_vAddMovedOneToTable(HIE_tdstSuperObject* _hSpo, MTH3D_tdstVector* _p_stMove)
{
        GAM_a_hSolTableOfMovedOnesInTrame[GAM_g_ucNbMovedOnes] = (int)_hSpo;
        MTH3D_M_vCopyVector(&GAM_a_stSolTableOfMoves[GAM_g_ucNbMovedOnes], _p_stMove);
        GAM_g_ucNbMovedOnes++;
}

unsigned char GAM_fn_bIsMovedOne(HIE_tdstSuperObject* _hSpo, MTH3D_tdstVector* _p_stMove)
{
    unsigned char i;
    for (i = 0; i < GAM_g_ucNbMovedOnes; i++) {
        if ((int)_hSpo == GAM_a_hSolTableOfMovedOnesInTrame[i]) {
            MTH3D_M_vCopyVector(_p_stMove, &GAM_a_stSolTableOfMoves[i]);
            return 1;
        }
    }
    return 0;
}

void GAM_fn_vReAllocSOL(tdstSuperObjectLinks* _hSOL, unsigned int Increment)
{
    unsigned int* p_ulNbLinkedObjects;
    void** NewLinkedObj;
    tdeSOL_ObjType* eTypeOfNewLinkedObj;
    tdeSOL_ObjPersistence* ePersistenceOfNewLinkedObj;
    MAT_tdstTransformation* POS_NewInitOfLinkedObj;
    unsigned int ul;
    unsigned int* p_ulNbLinksAllocated;
    p_ulNbLinkedObjects = &_hSOL->ulNbLinkedObjects;
    p_ulNbLinksAllocated = &_hSOL->ulNbLinksAllocated;
    NewLinkedObj = (void**)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(void*), 0);
    eTypeOfNewLinkedObj = (tdeSOL_ObjType*)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(tdeSOL_ObjType), 0);
    ePersistenceOfNewLinkedObj = (tdeSOL_ObjPersistence*)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(tdeSOL_ObjPersistence), 0);
    POS_NewInitOfLinkedObj = (MAT_tdstTransformation*)HMU_fn_p_vMalloc((*p_ulNbLinksAllocated + Increment) * sizeof(MAT_tdstTransformation), 0);
    for (ul = 0; ul < *p_ulNbLinkedObjects; ul++) {
        NewLinkedObj[ul] = ((void**)_hSOL->LinkedObj)[ul];
        eTypeOfNewLinkedObj[ul] = _hSOL->eTypeOfLinkedObj[ul];
        ePersistenceOfNewLinkedObj[ul] = _hSOL->ePersistenceOfLinkedObj[ul];
        POS_NewInitOfLinkedObj[ul] = _hSOL->POS_InitOfLinkedObj[ul];
    }
    HMU_fn_vFree((void**)&_hSOL->LinkedObj, 0);
    HMU_fn_vFree((void**)&_hSOL->eTypeOfLinkedObj, 0);
    HMU_fn_vFree((void**)&_hSOL->ePersistenceOfLinkedObj, 0);
    HMU_fn_vFree((void**)&_hSOL->POS_InitOfLinkedObj, 0);
    _hSOL->LinkedObj = (int)NewLinkedObj;
    _hSOL->eTypeOfLinkedObj = eTypeOfNewLinkedObj;
    _hSOL->ePersistenceOfLinkedObj = ePersistenceOfNewLinkedObj;
    _hSOL->POS_InitOfLinkedObj = POS_NewInitOfLinkedObj;
    *p_ulNbLinkedObjects += Increment;
    *p_ulNbLinksAllocated += Increment;
}

unsigned int GAM_AlreadyReferencedInSOLinks(tdstSuperObjectLinks* _hSOL, void* _pLinkedObj)
{
    unsigned int ul;
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++) {
        if (((void**)_hSOL->LinkedObj)[ul] == _pLinkedObj)
            return ul + 1;
    }
    return 0;
}

void GAM_fn_vAddObjetToSOLinks(tdstSuperObjectLinks* _hSOL, void* _pLinkedObj, tdeSOL_ObjType _eType, MAT_tdstTransformation* p_MatrixInit, tdeSOL_ObjPersistence _ePersistence)
{
    unsigned int* p_ulNbLinkedObjects;

    p_ulNbLinkedObjects = &_hSOL->ulNbLinkedObjects;
    if (GAM_AlreadyReferencedInSOLinks(_hSOL, _pLinkedObj))
        return;

    switch (_ePersistence)
    {
    case eSOL_Persistent:
        GAM_fn_vReAllocSOL(_hSOL, 1);
        break;
    case eSOL_NonPersistent:
        if (_hSOL->ulNbLinkedObjects < _hSOL->ulNbLinksAllocated) {
            (*p_ulNbLinkedObjects)++;
            break;
        }
        return;
    default:
        return;
    }

    (*(void***)&_hSOL->LinkedObj)[*p_ulNbLinkedObjects - 1] = _pLinkedObj;
    _hSOL->eTypeOfLinkedObj[*p_ulNbLinkedObjects - 1] = _eType;
    _hSOL->ePersistenceOfLinkedObj[*p_ulNbLinkedObjects - 1] = _ePersistence;
    _hSOL->POS_InitOfLinkedObj[*p_ulNbLinkedObjects - 1] = *p_MatrixInit;
}

tdstSuperObjectLinks* SOL_SearchSOLFromSPO(HIE_tdstSuperObject* _hSPO)
{
    tdstSuperObjectLinks* hSOL;
    unsigned int i;
    for (i = 0; i < g_stEngineStructure.ulNumberOfSOLLoaded; i++) {
        hSOL = g_stEngineStructure.p_hSOL[i];
        if (hSOL->h_SPORef == _hSPO)
            return hSOL;
    }
    return NULL;
}

int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void** _p_a_TreatedObjects, void* hObject)
{
    int n_obj;
    int bAlreadyDone;
    bAlreadyDone = 0;
    for (n_obj = 0; !bAlreadyDone && n_obj < _iNbOfTreatedObjects; n_obj++) {
        if (hObject == _p_a_TreatedObjects[n_obj]) {
            bAlreadyDone = 1;
        }
    }
    return bAlreadyDone;
}

void fn_v_SetOneSpoImmediateTeleportation(HIE_tdstSuperObject* _hLinkedSpo, MTH3D_tdstVector* _p_stTranslation)
{
    POS_fn_vSetTranslationVectorInlined(_hLinkedSpo->hGlobalMatrix, _p_stTranslation);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_SetRotationMechanicsImmediateTeleportation(DNM_tdstDynamics* _p_stDynamic, HIE_tdstSuperObject* _p_stSpo, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK)
{
    if (!((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)) {
        MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, _p_stI, _p_stJ, _p_stK);
        MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix, _p_stI, _p_stJ, _p_stK);
        if ((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) {
            MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix, _p_stI, _p_stJ, _p_stK);
            MAT_fn_vSetRotationVectors(&_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix, _p_stI, _p_stJ, _p_stK);
        }
    }
}

void fn_v_RotateMechanicsLinkedToOneSPO(DNM_tdstDynamics* _p_stDynamic, MAT_tdstTransformation* _p_Transformation)
{
    MAT_tdstTransformation* hCurrentMatrix;
    MAT_tdstTransformation* hAbsolutePreviousMatrix;
    MAT_tdstTransformation* hPrevPreviousMatrix;
    MAT_tdstTransformation* hPreviousMatrix;
    if (!((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)) {
        hCurrentMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_fn_vCompose(hCurrentMatrix, _p_Transformation, hCurrentMatrix);
        MAT_fn_vNormalize(hCurrentMatrix);
        hPreviousMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;

        if (1) {
        MAT_fn_vCompose(hPreviousMatrix, _p_Transformation, hPreviousMatrix);
        MAT_fn_vNormalize(hPreviousMatrix);
        hAbsolutePreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
        }
        if ((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) {
            hAbsolutePreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            MAT_fn_vCompose(hAbsolutePreviousMatrix, _p_Transformation, hAbsolutePreviousMatrix);
            MAT_fn_vNormalize(hAbsolutePreviousMatrix);
            hPrevPreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MAT_fn_vCompose(hPrevPreviousMatrix, _p_Transformation, hPrevPreviousMatrix);
            MAT_fn_vNormalize(hPrevPreviousMatrix);
        }
    }
}

void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL)
{
    fn_vReinitSOLTranslation(_hSOL);
    fn_vReinitSOLRotation(_hSOL);
}
