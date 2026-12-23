#ifndef GAM_PLAYANIM_PLAYANIM_MIRROR_H
#define GAM_PLAYANIM_PLAYANIM_MIRROR_H

#define PLA_C_wRandomFrame	 -32768

#define __PLA_NB_MAX_SUPOBJ__		1024L
#define __PLA_LIM_SUPOBJ_ALLOC__	512L

#include "cpa_expt.h"
#include "acp_base.h"
#include "SPO/HieHand.h"
#include "GAM/GAMHandl.h"
#ifdef WIN32
#include <windows.h>
#endif

extern CPA_EXPORT ACP_tdxBool PLA_fn_bSetNewStateWithRandom(HIE_tdxHandleToSuperObject p_stSuperObject,tdxHandleToState  h_WantedState);

extern CPA_EXPORT void PLA_fn_vSetCurrFrame(HIE_tdxHandleToSuperObject p_stSuperObject,short _wFrame);

extern CPA_EXPORT BOOL PLA_fn_vInitNewState(HIE_tdxHandleToSuperObject p_stSuperObject,tdxHandleToState  h_State);

extern CPA_EXPORT BOOL PLA_fn_bTestNewState(HIE_tdxHandleToSuperObject p_stSuperObject,tdxHandleToState  h_WantedState);

extern CPA_EXPORT BOOL PLA_fn_bTestCurrentAction(HIE_tdxHandleToSuperObject p_stSuperObject,tdxHandleToState  h_FirsStateOfAction);

extern BOOL PLA_fn_bTestIfEndOfAction(HIE_tdxHandleToSuperObject p_stSuperObject);

BOOL PLA_fn_bTestIfEndOfAnim(HIE_tdxHandleToSuperObject p_stSuperObject);

struct MTH3D_tdstVector_ * PLA_fn_stGetLinearSpeedVector(HIE_tdxHandleToSuperObject p_stSuperObject,short sLastFrame);
struct MTH3D_tdstMatrix_ * PLA_fn_stGetAngularSpeedMatrix(HIE_tdxHandleToSuperObject p_stSuperObject,short sLastFrame);

ACP_tdxBool PLA_fn_bSkipCurrentFrame(HIE_tdxHandleToSuperObject p_stSuperObject);

extern CPA_EXPORT void PLA_fn_vUpdateTransparencyForModules(HIE_tdxHandleToSuperObject p_stSuperObject) ;

#include "GEO/GeoObj.h"
#include "GLI/VisuS_st.h"
#include "PO/POStruc.h"

typedef struct stSwapInfo_
{
	GEO_tdstGeometricObject stGeoObjTemp;
	GEO_tdstGeometricObject stGeoObjTempSHW;
	long ax_pstGeoObjTemp[2];
	struct PO_tdstPhysicalObject_ * * pp_stPhysicalObject;
	struct PO_tdstPhysicalObject_ * p_stPhysicalObject;
	PO_tdstPhysicalObject stPhysicalObject;
	GEO_tdstVisualSet stVisualSet;
	struct HIE_tdstSuperObject_ * p_stSuperObject;
} stSwapInfo;

#endif
