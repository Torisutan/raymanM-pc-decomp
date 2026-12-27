#include "CPA_std.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "HMU.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieExt.h"
#include "MEC/dnmdynam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/SOL.h"
#define _WP_D_WAYPOINT_FRIEND_
#include "AI/WPWayPt.h"

extern void MAT_fn_vSetRotationVectors(MAT_tdstTransformation*, MTH3D_tdstVector*, MTH3D_tdstVector*, MTH3D_tdstVector*);
unsigned char GAM_g_ucNbMovedOnes;
int GAM_a_hSolTableOfMovedOnesInTrame[50];
MTH3D_tdstVector GAM_a_stSolTableOfMoves[50];
extern void MAT_fn_vCompose(MAT_tdstTransformation*, MAT_tdstTransformation*, MAT_tdstTransformation*);
extern void MAT_fn_vNormalize(MAT_tdstTransformation*);
extern void fn_vReinitSOLTranslation(struct tdstSuperObjectLinks_* _hSOL);
extern void fn_vReinitSOLRotation(struct tdstSuperObjectLinks_* _hSOL);

extern void MAT_M_vCopyMatrix(MAT_tdstTransformation* _hDst, MAT_tdstTransformation* _hSrc);
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation*, MTH3D_tdstVector*, MTH3D_tdstVector*, MTH3D_tdstVector*);

void GAM_fn_vInitTableOfMovedOnes(void)
{
    GAM_g_ucNbMovedOnes = 0;
}

void GAM_fn_vAddMovedOneToTable(HIE_tdstSuperObject* _hSpo, MTH3D_tdstVector* _p_stMove)
{
        GAM_a_hSolTableOfMovedOnesInTrame[GAM_g_ucNbMovedOnes] = (int)_hSpo;
        MTH3D_M_vCopyVector(&GAM_a_stSolTableOfMoves[GAM_g_ucNbMovedOnes], _p_stMove);
        GAM_g_ucNbMovedOnes++;
}

/* 0x00448F50 */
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

/* 0x00448FC0 */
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

/* 0x00449100 */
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

/* 0x004491C0 */
void GAM_fn_vDeleteObjetFromSOLinks(tdstSuperObjectLinks* _hSOL, unsigned int ulPos)
{
    unsigned int ul;
    unsigned int* p_ulNbLinkedObjects;
    p_ulNbLinkedObjects = &_hSOL->ulNbLinkedObjects;
    if (ulPos) {
        for (ul = ulPos; ul < *p_ulNbLinkedObjects; ul++) {
            ((void**)_hSOL->LinkedObj)[ul - 1] = ((void**)_hSOL->LinkedObj)[ul];
            _hSOL->eTypeOfLinkedObj[ul - 1] = _hSOL->eTypeOfLinkedObj[ul];
            _hSOL->ePersistenceOfLinkedObj[ul - 1] = _hSOL->ePersistenceOfLinkedObj[ul];
            _hSOL->POS_InitOfLinkedObj[ul - 1] = _hSOL->POS_InitOfLinkedObj[ul];
        }
        (*p_ulNbLinkedObjects)--;
    }
}

/* 0x00449230 */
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

/* 0x00449260 */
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

void fn_v_TranslateOneSpoImmediateTeleportation(HIE_tdstSuperObject* _hLinkedSpo, MTH3D_tdstVector* _p_stTranslation);
void FUN_004492E0(WP_tdstWayPoint* _hWP, MTH3D_tdstVector* _p_stPosition);
void FUN_00449480(HIE_tdstSuperObject* _hSpo, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK);
void MAT_fn_vInvert(MAT_tdstTransformation* _hDst, MAT_tdstTransformation* _hSrc);
void MAT_fn_vApplyOnVertex(MTH3D_tdstVector* VectDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* VectA);
void FUN_004492E0(WP_tdstWayPoint* _hWP, MTH3D_tdstVector* _p_stPosition)
{
    if (_hWP->m_hSuperObject)
    {
        MAT_tdstTransformation stInverse;
        MTH3D_tdstVector stLocal;

        MAT_fn_vInvert(&stInverse, _hWP->m_hSuperObject->hGlobalMatrix);
        MAT_fn_vApplyOnVertex(&stLocal, &stInverse, _p_stPosition);
        _hWP->m_stVertex = stLocal;
    }
    else
        _hWP->m_stVertex = *_p_stPosition;
}

void FUN_004493C0(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation);
void FUN_00449420(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation);
void FUN_00449460(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        FUN_004493C0(_hPerso, _p_stTranslation);
    else
        FUN_00449420(_hPerso, _p_stTranslation);
}

void FUN_00449420(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation)
{
    POS_fn_vSetTranslationVectorInlined(_hPerso->hGlobalMatrix, _p_stTranslation);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void FUN_00449350(DNM_tdstDynamics* _p_stDynamic, HIE_tdstSuperObject* _p_stSpo, MTH3D_tdstVector* _p_stTranslation);
void FUN_004493C0(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation)
{
    DNM_tdstDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    POS_fn_vSetTranslationVectorInlined(_hPerso->hGlobalMatrix, _p_stTranslation);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    FUN_00449350(p_stDynamics, _hPerso, _p_stTranslation);
}

void fn_v_TranslateMechanicsImmediateTeleportation(DNM_tdstDynamics* _p_stDynamic, MTH3D_tdstVector* _p_stVector);
void FUN_00449350(DNM_tdstDynamics* _p_stDynamic, HIE_tdstSuperObject* _p_stSpo, MTH3D_tdstVector* _p_stTranslation)
{
    MTH3D_tdstVector stTranslation;

    MTH3D_M_vCopyVector(&stTranslation, (MTH3D_tdstVector *)&_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stTranslation, _p_stTranslation, &stTranslation);
    fn_v_TranslateMechanicsImmediateTeleportation(_p_stDynamic, &stTranslation);
}

void FUN_00449480(HIE_tdstSuperObject* _hSpo, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK)
{
    MAT_fn_vSetRotationVectors(_hSpo->hLocalMatrix, _p_stI, _p_stJ, _p_stK);
}

/* 0x00449490 */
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

void FUN_00449550(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK)
{
    MAT_fn_vSetRotationVectors(_hPerso->hGlobalMatrix, _p_stI, _p_stJ, _p_stK);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void FUN_00449500(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK);
void FUN_00449550(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK);
void fn_v_SetRotationOneCharacterImmediateTeleportation(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        FUN_00449500(_hPerso, _p_stI, _p_stJ, _p_stK);
    else
        FUN_00449550(_hPerso, _p_stI, _p_stJ, _p_stK);
}

void FUN_00449500(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK)
{
    DNM_tdstDynamics* p_stDynamics;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    MAT_fn_vSetRotationVectors(_hPerso->hGlobalMatrix, _p_stI, _p_stJ, _p_stK);
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_SetRotationMechanicsImmediateTeleportation(p_stDynamics, _hPerso, _p_stI, _p_stJ, _p_stK);
}

void fn_v_TranslateMechanicsImmediateTeleportation(DNM_tdstDynamics* _p_stDynamic, MTH3D_tdstVector* _p_stVector)
{
    MAT_tdstTransformation* hCurrentMatrix;
    MAT_tdstTransformation* hPreviousMatrix;
    MAT_tdstTransformation* hAbsolutePreviousMatrix;
    MAT_tdstTransformation* hPrevPreviousMatrix;
    MTH3D_tdstVector tmpVector;

    if (!((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        hCurrentMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MTH3D_M_vCopyVector(&tmpVector, (MTH3D_tdstVector *)&hCurrentMatrix->stTransformMatrix.stCol_3);
        MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
        POS_fn_vSetTranslationVectorInlined(hCurrentMatrix, &tmpVector);
        hPreviousMatrix = &_p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
        MTH3D_M_vCopyVector(&tmpVector, (MTH3D_tdstVector *)&hPreviousMatrix->stTransformMatrix.stCol_3);
        MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
        POS_fn_vSetTranslationVectorInlined(hPreviousMatrix, &tmpVector);
        if ((_p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0)
        {
            hAbsolutePreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            MTH3D_M_vCopyVector(&tmpVector, (MTH3D_tdstVector *)&hAbsolutePreviousMatrix->stTransformMatrix.stCol_3);
            MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
            POS_fn_vSetTranslationVectorInlined(hAbsolutePreviousMatrix, &tmpVector);
            hPrevPreviousMatrix = &_p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MTH3D_M_vCopyVector(&tmpVector, (MTH3D_tdstVector *)&hPrevPreviousMatrix->stTransformMatrix.stCol_3);
            MTH3D_M_vAddVector(&tmpVector, &tmpVector, _p_stVector);
            POS_fn_vSetTranslationVectorInlined(hPrevPreviousMatrix, &tmpVector);
        }
    }
}

void fn_v_TranslateOneWaypointImmediateTeleportation(WP_tdstWayPoint* _hWP, MTH3D_tdstVector* _p_stTranslation)
{
    MTH3D_tdstVector stV1;
    MTH3D_tdstVector stV2;

    WP_fnv_WayPoint_ComputeLocation(_hWP, &stV1);
    MTH3D_M_vAddVector(&stV2, &stV1, _p_stTranslation);
    FUN_004492E0(_hWP, &stV2);
}

void fn_v_TranslateOneSpoImmediateTeleportation(HIE_tdstSuperObject* _hLinkedSpo, MTH3D_tdstVector* _p_stTranslation)
{
    MTH3D_tdstVector stV1;
    MTH3D_tdstVector stV2;
    MTH3D_tdstVector *p_stTrans;

    p_stTrans = (MTH3D_tdstVector *)&_hLinkedSpo->hGlobalMatrix->stTransformMatrix.stCol_3;
    stV1.xX = p_stTrans->xX;
    stV1.xY = p_stTrans->xY;
    stV1.xZ = p_stTrans->xZ;
    MTH3D_M_vAddVector(&stV2, &stV1, _p_stTranslation);
    fn_v_SetOneSpoImmediateTeleportation(_hLinkedSpo, &stV2);
}

extern void MAT_fn_vSetIdentity(MAT_tdstTransformation*);
void fn_v_RotateOneWayPointLinkedToOneSPO(WP_tdstWayPoint* _hWP, MAT_tdstTransformation* p_Transformation)
{
    MAT_tdstTransformation stTemp;
    MTH3D_tdstVector stV1;

    WP_fnv_WayPoint_ComputeLocation(_hWP, &stV1);
    MAT_fn_vSetIdentity(&stTemp);
    POS_fn_vSetTranslationVectorInlined(&stTemp, &stV1);
    MAT_fn_vCompose(&stTemp, p_Transformation, &stTemp);
    stV1 = *(MTH3D_tdstVector *)&stTemp.stTransformMatrix.stCol_3;
    if (_hWP->m_hSuperObject)
    {
        MAT_tdstTransformation stInverse;

        MAT_fn_vInvert(&stInverse, _hWP->m_hSuperObject->hGlobalMatrix);
        MAT_fn_vApplyOnVertex(&stV1, &stInverse, &stV1);
        _hWP->m_stVertex = stV1;
    }
    else
        _hWP->m_stVertex = stV1;
}

/* 0x004499C0 */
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

void fn_v_RotateOneSpoLinkedToOneSPO(HIE_tdstSuperObject* _hLinkedSpo, MAT_tdstTransformation* p_Transformation)
{
    MAT_tdstTransformation* pGlobal = _hLinkedSpo->hGlobalMatrix;

    MAT_fn_vCompose(pGlobal, p_Transformation, pGlobal);
    MAT_fn_vNormalize(pGlobal);
    _hLinkedSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hLinkedSpo);
}

void fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation);
void FUN_00449B40(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation);
void fn_v_TranslateOneCharacterImmediateTeleportation(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(_hPerso, _p_stTranslation);
    else
        FUN_00449B40(_hPerso, _p_stTranslation);
}

void FUN_00449AF0(HIE_tdstSuperObject* _hPerso, MAT_tdstTransformation* _p_Transformation);
void fn_v_RotateOneSpoLinkedToOneSPO(HIE_tdstSuperObject* _hPerso, MAT_tdstTransformation* _p_Transformation);
void fn_v_RotateOneCharacterLinkedToOneSPO(HIE_tdstSuperObject* _hPerso, MAT_tdstTransformation* _p_Transformation)
{
    if (_hPerso->hLinkedObject.p_stCharacter->h_Dynam)
        FUN_00449AF0(_hPerso, _p_Transformation);
    else
        fn_v_RotateOneSpoLinkedToOneSPO(_hPerso, _p_Transformation);
}

void FUN_00449AF0(HIE_tdstSuperObject* _hPerso, MAT_tdstTransformation* _p_Transformation)
{
    DNM_tdstDynamics* p_stDynamics;
    MAT_tdstTransformation* pGlobal;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    pGlobal = _hPerso->hGlobalMatrix;
    MAT_fn_vCompose(pGlobal, _p_Transformation, pGlobal);
    MAT_fn_vNormalize(pGlobal);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_RotateMechanicsLinkedToOneSPO(p_stDynamics, _p_Transformation);
}

void FUN_00449B40(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation)
{
    MTH3D_tdstVector stCoordinatesBefore;
    MTH3D_tdstVector stCoordinatesAfter;
    MAT_tdstTransformation* pGlobal;

    pGlobal = _hPerso->hGlobalMatrix;
    MTH3D_M_vCopyVector(&stCoordinatesBefore, (MTH3D_tdstVector *)&pGlobal->stTransformMatrix.stCol_3);
    MTH3D_M_vAddVector(&stCoordinatesAfter, &stCoordinatesBefore, _p_stTranslation);
    POS_fn_vSetTranslationVectorInlined(pGlobal, &stCoordinatesAfter);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
}

void fn_v_TranslateMechanicsImmediateTeleportation(DNM_tdstDynamics* _p_stDynamic, MTH3D_tdstVector* _p_stVector);
void fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(HIE_tdstSuperObject* _hPerso, MTH3D_tdstVector* _p_stTranslation)
{
    DNM_tdstDynamics* p_stDynamics;
    MTH3D_tdstVector stCoordinatesBefore;
    MTH3D_tdstVector stCoordinatesAfter;
    MAT_tdstTransformation* pGlobal;

    p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle(_hPerso, Dynam));
    pGlobal = _hPerso->hGlobalMatrix;
    MTH3D_M_vCopyVector(&stCoordinatesBefore, (MTH3D_tdstVector *)&pGlobal->stTransformMatrix.stCol_3);
    MTH3D_M_vAddVector(&stCoordinatesAfter, &stCoordinatesBefore, _p_stTranslation);
    POS_fn_vSetTranslationVectorInlined(pGlobal, &stCoordinatesAfter);
    _hPerso->lLastComputeFrame = HIE_gs_lCurrentFrame;
    HIE_fn_vComputeNewRelativeMatrix(_hPerso);
    fn_v_TranslateMechanicsImmediateTeleportation(p_stDynamics, _p_stTranslation);
}

void fn_vReinitSOLRotation(struct tdstSuperObjectLinks_* _hSOL)
{
    MTH3D_tdstVector stI;
    MTH3D_tdstVector stJ;
    MTH3D_tdstVector stK;
    unsigned long ul;
    HIE_tdstSuperObject* hSuperObj;

    MAT_fn_vGetRotationVectors(&_hSOL->POS_SPO_Init, &stI, &stJ, &stK);
    FUN_00449480(_hSOL->h_SPORef, &stI, &stJ, &stK);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            MAT_fn_vGetRotationVectors(&_hSOL->POS_InitOfLinkedObj[ul], &stI, &stJ, &stK);
            FUN_00449480(((HIE_tdstSuperObject**)_hSOL->LinkedObj)[ul], &stI, &stJ, &stK);
            break;
        case eSOL_Character:
            hSuperObj = fn_h_StandardGameGetSuperObject(((tdstEngineObject**)_hSOL->LinkedObj)[ul]->h_StandardGame);
            if (hSuperObj)
            {
                MAT_fn_vGetRotationVectors(&_hSOL->POS_InitOfLinkedObj[ul], &stI, &stJ, &stK);
                fn_v_SetRotationOneCharacterImmediateTeleportation(hSuperObj, &stI, &stJ, &stK);
            }
            break;
        }
    }
}

void fn_v_TranslateSOL(struct tdstSuperObjectLinks_* _hSOL, MTH3D_tdstVector* _p_stTranslation)
{
    unsigned long ul;
    HIE_tdstSuperObject* hCharacter;

    fn_v_TranslateOneSpoImmediateTeleportation(_hSOL->h_SPORef, _p_stTranslation);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            fn_v_TranslateOneSpoImmediateTeleportation(((HIE_tdstSuperObject**)_hSOL->LinkedObj)[ul], _p_stTranslation);
            break;
        case eSOL_Character:
            hCharacter = fn_h_StandardGameGetSuperObject(((tdstEngineObject**)_hSOL->LinkedObj)[ul]->h_StandardGame);
            if (hCharacter)
                fn_v_TranslateOneCharacterImmediateTeleportation(hCharacter, _p_stTranslation);
            break;
        case eSOL_Waypoint:
            fn_v_TranslateOneWaypointImmediateTeleportation(((WP_tdstWayPoint**)_hSOL->LinkedObj)[ul], _p_stTranslation);
            break;
        default:
            return;
        }
    }
}

void fn_vReinitSOLTranslation(struct tdstSuperObjectLinks_* _hSOL)
{
    unsigned long ul;
    HIE_tdstSuperObject* hSuperObj;
    MTH3D_tdstVector stPosition;
    MTH3D_tdstVector *p_stTrans;

    MTH3D_M_vCopyVector(&stPosition, (MTH3D_tdstVector *)&_hSOL->POS_SPO_Init.stTransformMatrix.stCol_3);
    fn_v_SetOneSpoImmediateTeleportation(_hSOL->h_SPORef, &stPosition);
    for (ul = 0; ul < _hSOL->ulNbLinkedObjects; ul++)
    {
        switch (_hSOL->eTypeOfLinkedObj[ul])
        {
        case eSOL_SPO:
            p_stTrans = (MTH3D_tdstVector *)&_hSOL->POS_InitOfLinkedObj[ul].stTransformMatrix.stCol_3;
            MTH3D_M_vCopyVector(&stPosition, p_stTrans);
            fn_v_SetOneSpoImmediateTeleportation(((HIE_tdstSuperObject**)_hSOL->LinkedObj)[ul], &stPosition);
            break;
        case eSOL_Character:
            hSuperObj = fn_h_StandardGameGetSuperObject(((tdstEngineObject**)_hSOL->LinkedObj)[ul]->h_StandardGame);
            if (hSuperObj)
            {
                p_stTrans = (MTH3D_tdstVector *)&_hSOL->POS_InitOfLinkedObj[ul].stTransformMatrix.stCol_3;
            MTH3D_M_vCopyVector(&stPosition, p_stTrans);
                FUN_00449460(hSuperObj, &stPosition);
            }
            break;
        case eSOL_Waypoint:
            p_stTrans = (MTH3D_tdstVector *)&_hSOL->POS_InitOfLinkedObj[ul].stTransformMatrix.stCol_3;
            MTH3D_M_vCopyVector(&stPosition, p_stTrans);
            FUN_004492E0(((WP_tdstWayPoint**)_hSOL->LinkedObj)[ul], &stPosition);
            break;
        default:
            return;
        }
    }
}

/* 0x00449EE0 */
void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL)
{
    fn_vReinitSOLTranslation(_hSOL);
    fn_vReinitSOLRotation(_hSOL);
}
