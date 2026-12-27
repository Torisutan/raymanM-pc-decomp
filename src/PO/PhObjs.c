#include "CPA_std.h"
#include "PO/POProto.h"
#include "PO/POStruc.h"

GEO_tdxHandleToVisualSet PO_fn_hGetVisualSet(PO_tdxHandleToPhysicalObject _hPhysicalObject)
{
    return _hPhysicalObject->_hVisualSet;
}

PCS_tdxHandleToPhysicalCollSet PO_fn_hGetCollideSet(PO_tdxHandleToPhysicalObject _hPhysicalObject)
{
    return _hPhysicalObject->_hCollideSet;
}

GEO_tdxHandleToBoundingSphere PO_fn_hGetBoundingVolume(PO_tdxHandleToPhysicalObject _hPhysicalObject)
{
    return _hPhysicalObject->_hBoundingVolume;
}
