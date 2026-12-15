#include "GAM/Actions/cineinfo.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "GAM/GAM_globals.h"
#include "AI/AI_types.h"
#include "AI/StrIntel.h"
#include "AI/GSParam.h"
#include "GAM/GAM_types.h"
#include "AI/CAM_Base.h"
#include "AI/CAM_Tool.h"
#include "AI/WPWayPt.h"
#include "GAM/Actions/MSWay.h"
#include "MEC/MecBase.h"
#include "GAM/STRUCTUR/Engmode.h"

/* 0x004E88F0 */
void CAM_fn_vChangeARealParameter
(
	MS_tdxHandleToCineinfo		_hCineInfo,
	MTH_tdxReal					*_p_xInitialValue,
	MTH_tdxReal					*_p_xCurrentValue,
	MTH_tdxReal					*_p_xVisibilityValue,
	MTH_tdxReal					*_p_xWorkValue,
	long						_lTypeOfChange,
	long						_lChangingMode,
	MTH_tdxReal					_xValue
)
{

	MTH_tdxReal			xActualValue = MTH_C_ZERO;

	if (_lTypeOfChange == 1)
	{
		CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
		_p_xCurrentValue = _p_xWorkValue;
	}

	switch(_lChangingMode)
	{
	case -1:
		xActualValue = *_p_xInitialValue;
		break;
	case 0:
		if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
			xActualValue = MTH_M_xAdd(*_p_xWorkValue, _xValue);
		else
			xActualValue = MTH_M_xAdd(*_p_xCurrentValue, _xValue);
		break;
	case 1:
		xActualValue = _xValue;
		break;
	}

	*_p_xCurrentValue = xActualValue;

	if (_lTypeOfChange != 1)
	{
		*_p_xVisibilityValue = xActualValue;
		*_p_xWorkValue = xActualValue;
	}
}
