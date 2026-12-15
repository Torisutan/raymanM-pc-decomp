#include "IPT/IPT.h"
#include "GAM/GAM_types.h"
#include "ERM/CpaError.h"
#include "INO/INO.h"
#include <stdio.h>
#include <stdlib.h>
#include "GLI/GLD.h"
#include "FIL/File.h"
#include "GAM/STRUCTUR/Engmode.h"

/* 0x00404810 */
unsigned char __cdecl IPT_fn_bIsEntryActionValid(IPT_tdstEntryElement *_hEntryElement)
{
    unsigned char ucIsValid = IPT_C_FALSE;

    IPT_g_h_ActualEntryInput = _hEntryElement;
    _hEntryElement->xAnalogicValue = 0.0f;

    IPT_g_hNextParameter = _hEntryElement->d_stKeyWordElementArray;

    if (IPT_g_hNextParameter != NULL)
        ucIsValid = IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter);
    return ucIsValid;
}

unsigned char IPT_fn_bIsValidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState > 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

unsigned char IPT_fn_bIsInvalidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement == NULL) || (_hEntryElement->lState < 0)) ?
        (unsigned char)1 : (unsigned char)0;
}
