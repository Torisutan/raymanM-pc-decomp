#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "IPO/IPOStruc.h"
#include "IPO/IPOFunct.h"

PO_tdxHandleToPhysicalObject IPO_fn_hGetPhysicalObject(IPO_tdxHandleToInstanciatedPhysicalObject _hInstanciatedPhysicalObject)
{
    return _hInstanciatedPhysicalObject->hPhysicalObject;
}

ACP_tdxHandleToRadiosity IPO_fn_hGetRadiosity(IPO_tdxHandleToInstanciatedPhysicalObject _hInstanciatedPhysicalObject)
{
    return _hInstanciatedPhysicalObject->hReceivedLightIntensity;
}

void IPO_fn_vSetRadiosity(IPO_tdxHandleToInstanciatedPhysicalObject _hInstanciatedPhysicalObject, ACP_tdxHandleToRadiosity _hRadiosity)
{
    _hInstanciatedPhysicalObject->hReceivedLightIntensity = _hRadiosity;
}

HIE_tdstSuperObject *fn_hGetPortalCamera(IPO_tdxHandleToInstanciatedPhysicalObject _hIPO)
{
    return _hIPO->hPortalCamera;
}
