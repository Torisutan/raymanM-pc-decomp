#include <stddef.h>

#include "HDL/GmtHandl.h"
#include "GMT/GmtProto.h"
#include "GMT/ErmGmt.h"
#include "GMT/GmtFunct.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "ERM/CpaError.h"

#include "GMT/GmtStruc.h"

unsigned char g_ucGmtModuleId = 0xFF;

#include "MEC/hMecMatC.h"

/* 0x00402F40 */
void __cdecl GMT_fn_vInitGameMaterialErrorAndMemory(void)
{
    if (g_ucGmtModuleId == C_ucModuleNotInitialized)
        g_ucGmtModuleId = Erm_fn_ucInitErrMsg();
}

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

GMT_tdxHandleToCollideMaterial __cdecl GMT_fn_hGetCollideMaterial(GMT_tdxHandleToGameMaterial _hGameMat)
{
    return GMT_M_hGetCollideMaterial(_hGameMat);
}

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

SND_tdxHandleToSoundMaterial GMT_fn_hGetSoundMaterial(GMT_tdxHandleToGameMaterial _hGameMat)
{
    return GMT_M_hGetSoundMaterial(_hGameMat);
}
