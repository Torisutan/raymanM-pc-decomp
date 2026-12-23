#include "CPA_std.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "HIE/HieSpObj.h"
#include "SPO/HiePick.h"

extern char HIE_cDetectObjectIntersectSegmentWithSuperObject(MTH3D_tdstVector* p_stVertexA, MTH3D_tdstVector* p_stVectAB, HIE_tdstSuperObject* _hSprObj, char cTypeOfSearch, int* a_lHandleOnResult, short* p_NbOfObjectsFound);

MAT_tdstTransformation* GEO_fn_hCreateMatrix(void)
{
    MAT_tdstTransformation* hReturn;

    hReturn = (MAT_tdstTransformation *)HMU_fn_p_vMalloc(sizeof(MAT_tdstTransformation), 0);
    MAT_fn_vSetIdentity(hReturn);
    return hReturn;
}
