#include "SND/SND.h"
#include "GLI/light.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GLI.h"
#include "GLI/send.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GLI/Camera.h"
#include "GLI/Object.h"
#include "POS.h"
#include "AGO/AGO.h"
#include "SPO/HieMtStk.h"
#include "SPO/HieExt.h"
#include "GLD/GLD_Pub.h"
#include "SPO/HieDraw.h"
#include "GEO.h"
#include "SCT/Sector.h"
#include "SCT/Specif/PC_Sectmir.h"
#include "SCT/SectExt.h"
#include "MTH/MTH3D.h"
#include "GEO/GeoObj.h"
#include "GEO/Culling.h"
#include "GAM/GameEng.h"

void __cdecl SCT_fn_vGetSymMatrixOfCameraInMirror(POS_tdstCompletePosition *_p_stSourceMatrix,
                                            POS_tdstCompletePosition *_p_stMirrorMatrix,
                                            MTH3D_tdstVector         *_p_stReflectedPoint,
                                            MTH3D_tdstVector         *_p_stPlaneNormal,
                                            MTH3D_tdstVector         *_p_stPlanePoint)
{
    POS_tdstCompletePosition stInvSource;
    POS_tdstCompletePosition stReflection;
    POS_tdstCompletePosition stTmp;
    MTH3D_tdstVector         stReflected;
    MTH_tdxReal              t;
    MTH3D_tdstVector         stTrans;
    MTH3D_tdstMatrix         stSymmetry;
    MTH_tdxReal              xXX, xYY, xZZ, xXY, xXZ, xYZ;

    MAT_fn_vSetIdentity(&stInvSource);
    MAT_fn_vInvert(&stInvSource, _p_stSourceMatrix);
    MAT_fn_vSetIdentity(&stReflection);

    xXX = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xX)));
    xYY = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xY, _p_stPlaneNormal->xY)));
    xZZ = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xZ, _p_stPlaneNormal->xZ)));
    xXY = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xY), -2.0f);
    xXZ = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xZ), -2.0f);
    xYZ = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xY, _p_stPlaneNormal->xZ), -2.0f);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_0, xXX, xXY, xXZ);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_1, xXY, xYY, xYZ);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_2, xXZ, xYZ, xZZ);
    POS_fn_vSetRotationMatrix(&stReflection, &stSymmetry.stCol_0, &stSymmetry.stCol_1, &stSymmetry.stCol_2);

    MTH3D_M_vCopyVector(&stTrans, POS_fn_p_stGetTranslationVector(&stInvSource));
    MTH3D_M_vSubVector(&stReflected, &stTrans, _p_stPlanePoint);
    t = MTH_M_xMul(MTH3D_M_xDotProductVector(&stReflected, _p_stPlaneNormal), -2.0f);
    MTH3D_M_vMulScalarVector(&stReflected, t, _p_stPlaneNormal);
    MTH3D_M_vAddVector(&stReflected, &stReflected, &stTrans);

    stTmp = stInvSource;
    MAT_fn_vCompose(&stInvSource, &stReflection, &stTmp);
    POS_fn_vSetTranslationVector(&stInvSource, &stReflected);
    MTH3D_M_vCopyVector(_p_stReflectedPoint, &stReflected);

    MAT_fn_vSetIdentity(_p_stMirrorMatrix);
    MAT_fn_vInvert(_p_stMirrorMatrix, &stInvSource);
}

void FUN_0053ceb0(HIE_tdstSuperObject* _hCamera, float _xX, float _xY, float _xZ)
{
    MTH3D_tdstVector stPosition;

    fn_vReputCharacterSuperObjectAtTheWorld(_hCamera);
    MTH3D_M_vSetVectorElements(&stPosition, _xX, _xY, _xZ);
    {
        MAT_tdstTransformation* hMatrix = _hCamera->hLocalMatrix;

        if (hMatrix->eType == 1)
            hMatrix->eType = 2;
        MTH3D_M_vCopyVector((MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_3, &stPosition);
        hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    }
    MAT_fn_vCompose(_hCamera->hGlobalMatrix, _hCamera->hFatherDyn->hGlobalMatrix, _hCamera->hLocalMatrix);
}

void SCT_fn_vFindAllMirrorsInVisibleSector(GLD_tdstViewportAttributes* _p_stVpt, HIE_tdstSuperObject* _hSprObjSector, HIE_tdstSuperObject** p_hHandleOfMirror, GEO_tdstGeometricObject** p_hHandleOfGometricMirror, HIE_tdstSuperObject** p_hSectorOfMirror, short* p_shNbOfMirrors)
{
    SECT_tdstListOfSOSectorsInGraphicInteraction* hGraphicElement;
    short xI;
    short i;
    short shTempNbOfMirrors;
    SECT_tdstSector* p_stSector;

    *p_shNbOfMirrors = 0;

    if (!(_hSprObjSector->lDrawModeMask & 0x10000000))
        HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, _hSprObjSector, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

    for (i = 0; i < *p_shNbOfMirrors; i++)
        p_hSectorOfMirror[i] = _hSprObjSector;

    p_stSector = (SECT_tdstSector*)_hSprObjSector->hLinkedObject.p_stSector;
    xI = (short)LST2_M_StaticGetNumberOfElements(&p_stSector->stListOfSectorsInGraphicInteraction);
    for (hGraphicElement = LST2_M_StaticGetFirstElement(&p_stSector->stListOfSectorsInGraphicInteraction); xI > 0; xI--, hGraphicElement = LST2_M_StaticGetNextElement(hGraphicElement))
    {
        shTempNbOfMirrors = *p_shNbOfMirrors;
        if (!(hGraphicElement->hPointerOfSectorSO->lDrawModeMask & 0x10000000))
            HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, hGraphicElement->hPointerOfSectorSO, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

        for (i = shTempNbOfMirrors; i < *p_shNbOfMirrors; i++)
            p_hSectorOfMirror[i] = hGraphicElement->hPointerOfSectorSO;
    }
}

/* 0x0053CF20 */
int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((MTH3D_tdstVector*)arg2)->xZ -
        ((MTH3D_tdstVector*)arg1)->xZ;
    return x;
}
