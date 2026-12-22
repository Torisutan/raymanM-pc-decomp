#include "MEC.h"
#include "GEO.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "GEO/GeoMem.h"
#include "TMP/Tmp_Ext.h"
#include "MTH/MTH3D.h"
#include "GMT/GmtFunct.h"
#include <string.h>
#pragma intrinsic(memcpy)

#include "GEO/Fmd.h"

#include "GLI/Material.h"

/* 0x0050D160 */
void GEO_xComputeNormalWeightedBySurf(
    MTH3D_tdstVector *p_stPResult,
    MTH3D_tdstVector *p_stPA,
    MTH3D_tdstVector *p_stPB,
    MTH3D_tdstVector *p_stPC)
{
    MTH3D_tdstVector stEdgeAB, stEdgeAC;

    MTH3D_M_vSubVector(&stEdgeAB, p_stPB, p_stPA);
    MTH3D_M_vSubVector(&stEdgeAC, p_stPC, p_stPA);

    MTH3D_M_vCrossProductVectorWithoutBuffer(p_stPResult, &stEdgeAB, &stEdgeAC);
}

/* 0x0050DB20 */
void GEO_vSetPointOfObject(
    ACP_tdxHandleOfObject hObject,
    MTH3D_tdstVector *p_stPoint,
    ACP_tdxIndex xIndexOfPoint)
{
    *(hObject->d_stListOfPoints + xIndexOfPoint) = *p_stPoint;
}

/* 0x0050DB50 */
void GEO_vGetPointOfObject(
    ACP_tdxHandleOfObject hObject,
    MTH3D_tdstVector *p_stPoint,
    ACP_tdxIndex xIndexOfPoint)
{
    *p_stPoint = *(hObject->d_stListOfPoints + xIndexOfPoint);
}

/* 0x0050E000 */
void GEO_vComputeObjectListOfParallelBox(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xIndex;
    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes == NULL)
        GEO_vCreateObjectListOfParallelBox(hObject, hObject->xNbParallelBoxes);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
        GEO_vComputeObjectParallelBox(hObject, xIndex);
}

/* 0x0050E040 */
GEO_tdxHandleToParallelBox GEO_hGetParallelBox(
    ACP_tdxHandleOfObject hObject,
    ACP_tdxIndex          xParallelBox)
{
    if (xParallelBox < hObject->xNbParallelBoxes)
        return hObject->d_stListOfParallelBoxes + xParallelBox;
    return NULL;
}

#include "GLI/Vpt3D.h"
#include "POS/PosProto.h"
