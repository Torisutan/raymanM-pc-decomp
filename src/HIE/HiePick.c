#include "HIE/HIE_types.h"
#include "MTH/MTH_flt.h"
#include "HIE/HIE_globals.h"
#include "AI/AI_types.h"
#include "INT/Inters.h"
#include "INT/IntersGO.h"
#include "PO/POProto.h"
#include "IPO/IPOProto.h"
#include "PCS/PCS_Prt.h"
#include "GLI/VisuSet.h"
#include "HIE/HieSpObj.h"

/* 0x00409070 */
short HIE_bIntersectSegmentWithSuperObject(
    MTH3D_tdstVector    *p_stVertexA,
    MTH3D_tdstVector    *p_stVectAB,
    HIE_tdstSuperObject *hSprObj,
    HIE_tdstPickInfo    *p_stPickInfo)
{
    short xNbPickInfo = 0, xReturnValue;

    HIE_fn_bLoadIdentity();
    xReturnValue = fn_xIntersectSegmentWithRepositioningSuperObject(
        p_stVertexA, p_stVectAB, hSprObj, p_stPickInfo, &xNbPickInfo);
    HIE_fn_bPopMatrix();
    return xReturnValue;
}
