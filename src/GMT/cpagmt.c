#include <stddef.h>
#include "GMT/GMT_types.h"
#include "GMT/GmtFunct.h"
#include "ACP/ACP_types.h"
#include "ERM/CpaError.h"
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_pubaccess.h"
#include "GEO/GEO_globals.h"
#include "GEO/GeoMem.h"

/* 0x00402F60 */
unsigned long __cdecl GMT_fn_b_ulIsValid(GMT_tdxHandleToGameMaterial _hMaterial)
{
    return (_hMaterial != (GMT_tdxHandleToGameMaterial)GMT_C_ulInvalidHandle) &&
           (_hMaterial != NULL);
}

/* 0x00402F90 */
ACP_tdxBool __cdecl GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
                                                                    unsigned short _uwType)
{
    GMT_tdxHandleToCollideMaterial hCollideMat;

    hCollideMat = GMT_fn_hGetCollideMaterial(_hGameMat);
    if (hCollideMat == (GMT_tdxHandleToCollideMaterial)GMT_C_InvalidCollideMaterial)
        return FALSE;
    return GMT_fn_xTestCollideMaterialTypeOfIdentifier(hCollideMat, _uwType);
}

/* 0x00402FC0 */
ACP_tdxBool __cdecl GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
                                                                          GMT_tdxMask _xType)
{
    GMT_tdxHandleToCollideMaterial hCollideMat;

    if (_xType == 0)
        return TRUE;

    hCollideMat = GMT_fn_hGetCollideMaterial(_hGameMat);
    if (!hCollideMat || hCollideMat == GMT_C_InvalidCollideMaterial)
        return FALSE;
    return GMT_fn_xMultipleTestCollideIdentifier(hCollideMat, _xType);
}

/* 0x00403040 */
ACP_tdxBool __cdecl GMT_fn_xTestCollideMaterialTypeOfIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat,
                                                                unsigned short _uwType)
{
    unsigned short uwMask;
    unsigned short uwIdentifier;

    uwMask = 0x0001;
    uwMask = (unsigned short)(uwMask << _uwType);

    uwIdentifier = (unsigned short)GMT_fn_hGetCollideMaterialIdentifier(_hCollideMat);
    uwMask = (unsigned short)(uwMask & uwIdentifier);

    if (uwMask == 0)
        return FALSE;
    else
        return TRUE;
}

/* 0x00403060 */
ACP_tdxBool __cdecl GMT_fn_xMultipleTestCollideIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat,
                                                          GMT_tdxMask _xType)
{
    GMT_tdxMask xIdentifier;

    xIdentifier = GMT_fn_hGetCollideMaterialIdentifier(_hCollideMat);
    xIdentifier = (GMT_tdxMask)(xIdentifier & _xType);

    if (xIdentifier == _xType)
        return TRUE;
    else
        return FALSE;
}
