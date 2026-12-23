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

int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((MTH3D_tdstVector*)arg2)->xZ -
        ((MTH3D_tdstVector*)arg1)->xZ;
    return x;
}
