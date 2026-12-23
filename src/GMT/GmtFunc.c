#include "CPA_std.h"
#include "GMT/GmtProto.h"
#include "HMU.h"

/* 0x00402EE0 */
GMT_tdstGameMaterial* GMT_fn_hCreateFor3DOS(void)
{
    GMT_tdstGameMaterial* hGameMat;

    hGameMat = (GMT_tdstGameMaterial*)HMU_fn_p_vMalloc(sizeof(GMT_tdstGameMaterial), 0);
    if (hGameMat != NULL) {
        hGameMat->hSoundMaterial = -1;
        hGameMat->hCollideMaterial = GMT_C_InvalidCollideMaterial;
        return hGameMat;
    }
    return NULL;
}

/* 0x00402F10 */
void GMT_fn_vCopyFor3DOS(GMT_tdstGameMaterial* hDst, GMT_tdstGameMaterial* hSrc)
{
    hDst->hSoundMaterial = hSrc->hSoundMaterial;
    hDst->hCollideMaterial = hSrc->hCollideMaterial;
}

/* 0x00402F30 */
void GMT_fn_vDestroyFor3DOS(GMT_tdstGameMaterial* hGameMat)
{
    HMU_fn_vFree((void**)&hGameMat, 0);
}

/* 0x00402F80 */
GMT_tdstCollideMaterial* GMT_fn_hGetCollideMaterial(GMT_tdstGameMaterial* hGameMat)
{
    return hGameMat->hCollideMaterial;
}

/* 0x00403010 */
MTH3D_tdstVector* GMT_fn_p_stGetCollideMaterialDirectionHandle(GMT_tdstCollideMaterial* hCollideMaterial)
{
    return &hCollideMaterial->stDirection;
}

/* 0x00403020 */
float GMT_fn_xGetCollideMaterialCoeff(GMT_tdstCollideMaterial* hCollideMaterial)
{
    return hCollideMaterial->xCoeff;
}

/* 0x00403030 */
unsigned short GMT_fn_wGetCollideMaterialTypeForAi(GMT_tdstCollideMaterial* hCollideMaterial)
{
    return hCollideMaterial->wTypeForAi;
}

/* 0x00403080 */
void GMT_fn_vResetEntireMask(unsigned short* p_xMask)
{
    *p_xMask = 0;
}
