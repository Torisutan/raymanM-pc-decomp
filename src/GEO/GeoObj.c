#include "GEO/GEO_types.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "GEO/GeoMem.h"
#include "TMP/Tmp_Ext.h"
#include "MTH/MTH3D.h"
#include "GMT/GmtFunct.h"
#include <string.h>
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
