#ifndef IPO_IPOSTRUC_H
#define IPO_IPOSTRUC_H

#include "IPO/IPOHandl.h"
#include "ISI/ISI_Ext.h"

struct PO_tdstPhysicalObject_;

typedef struct IPO_tdstInstanciatedPhysicalObject_
{
    struct PO_tdstPhysicalObject_ *hPhysicalObject;
    ACP_tdxHandleToRadiosity       hReceivedLightIntensity;

    ACP_tdxHandleToRadiosity       *a_hRadiosity;
    struct HIE_tdstSuperObject_    *hPortalCamera;
    unsigned long                  ulLastTransitionID;
    float                          fLastRatioUsed;
} IPO_tdstInstanciatedPhysicalObject;

#endif
