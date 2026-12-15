#pragma once

#include "POS/POS_types.h"

static __inline ACP_tdxBool POS_fn_ulIsNotScaledMatrix(POS_tdstCompletePosition *_hPosition)
{

    return (ACP_tdxBool)((_hPosition->eType <= MAT_eTransform_Translation || _hPosition->eType == MAT_eTransform_Rotation) ? TRUE : FALSE);
}
