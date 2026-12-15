#include <stddef.h>
#include "GMT/GMT_types.h"
#include "GMT/GmtFunct.h"
#include "ACP/ACP_types.h"

/* 0x00403000 */
GMT_tdxMask __cdecl GMT_fn_hGetCollideMaterialIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat)
{
    return GMT_M_wGetCollideMaterialIdentifier(_hCollideMat);
}
