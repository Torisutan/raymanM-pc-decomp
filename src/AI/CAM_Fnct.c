#include <stddef.h>
#include "MTH/MTH3D.h"
#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include "AI/AI_types.h"
#include "AI/AI_globals.h"
#include "AI/CAM_Base.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/SectInfo.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "MEC/ParsData.h"
#include "SCT/SectExt.h"
#include "DNM/DNM_types.h"
#include "AI/CAM_Tool.h"
#include "AI/CAM_Vis.h"

/* 0x00500C60 */
MTH_tdxReal __cdecl CAM_fn_xGetARealParameter
(
    struct tdstCineinfo_       *_hCineInfo,
    MTH_tdxReal                *_p_xInitialValue,
    MTH_tdxReal                *_p_xCurrentValue,
    MTH_tdxReal                *_p_xWorkValue,
    MTH_tdxReal                *_p_xVisValue,
    long                        _lCurrentValue
)
{
    MTH_tdxReal         xValue = MTH_C_ZERO;

    if (_lCurrentValue == 1)
    {
        if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
            xValue = *_p_xWorkValue;
        else
            xValue = *_p_xCurrentValue;
    }
    else if (_lCurrentValue == -1)
    {
        xValue = *_p_xInitialValue;
    }
    else
    {
        if (_hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
            xValue = *_p_xVisValue;
        else
            xValue = *_p_xCurrentValue;
    }

    return xValue;
}
