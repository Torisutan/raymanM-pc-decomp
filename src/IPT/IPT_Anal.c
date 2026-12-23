#define IPT_ANAL_DEFINES_PREDICATES
#include "IPT/IPT.h"
#include "IPT/Specif/PC_Kwan.h"
#include "IPT/IPT_Anal.h"
#include "IPT/Specif/PC_Anal.h"
#include "IPT/IPT_Hist.h"
#include "GAM.h"
#include "ERM/CpaError.h"

IPT_tdstEntryElement   *IPT_g_h_ActualEntryInput;
IPT_tdstKeyWordElement *IPT_g_hNextParameter;

#include "INO/INO.h"

#define IPT_PC_wPollDevice(hDevice) INO_M_wReadDevice((INO_tdstDevice *)(hDevice))

#include <stdio.h>
#include <stdlib.h>
#include "GLI/GLD.h"
#include "FIL/FIL_Pub.h"

long __cdecl IPT_fn_bIsJustValidated(IPT_tdstEntryElement *_hEntryElement);

long __cdecl IPT_fn_bIsJustValidated(IPT_tdstEntryElement *_hEntryElement)
{
    if (_hEntryElement != NULL && _hEntryElement->lState == 1)
        return IPT_C_TRUE;
    return IPT_C_FALSE;
}

unsigned char IPT_fn_bIsJustInvalidated(IPT_tdstEntryElement* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState == -1)) ?
        (unsigned char)1 : (unsigned char)0;
}

float IPT_fn_xGetAnalogicValue(IPT_tdstEntryElement* _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->xAnalogicValue;
    return 0.0f;
}

#include "GAM/STRUCTUR/Engmode.h"
#include <limits.h>

long __cdecl IPT_fn_bIsValidated(IPT_tdstEntryElement *_hEntryElement);
long __cdecl IPT_fn_bIsInvalidated(IPT_tdstEntryElement *_hEntryElement);

unsigned char __cdecl IPT_fn_bIsEntryActionValid(IPT_tdstEntryElement *_hEntryElement);

long __cdecl IPT_fn_bIsValidated(IPT_tdstEntryElement *_hEntryElement)
{
    if (_hEntryElement != NULL && _hEntryElement->lState > 0)
        return IPT_C_TRUE;
    return IPT_C_FALSE;
}

long __cdecl IPT_fn_bIsInvalidated(IPT_tdstEntryElement *_hEntryElement)
{

    if (_hEntryElement != NULL && _hEntryElement->lState >= 0)
        return IPT_C_FALSE;
    return IPT_C_TRUE;
}
