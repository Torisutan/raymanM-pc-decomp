#ifndef RAYMAN2_GAM_MSWAY_H
#define RAYMAN2_GAM_MSWAY_H

typedef struct tdstMSWay_ * MS_tdxHandleToMSWay;

#ifdef D_MSWay_StructureDefine
typedef struct tdstMSWay_
{
 WP_tdHandleOfGraph m_hPath ;
 long m_lIndex ;
 char m_bIsCircular;
} tdstMSWay;
#endif

#define MSWAY_M_hInvalidMsWayHandle ((MS_tdxHandleToMSWay)NULL)

#define MSWAY_M_hGetMSWayFromEngineObject(_EngineObject)\
 ((_EngineObject)->h_MSWay)

struct WP_tdstWayPoint_;
long __cdecl MSWay_fn_lGetNumberWayPointInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lGetCurrentIndexInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lGetLastIndexInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lGetFirstIndexInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lSetCurrentIndexInPath(MS_tdxHandleToMSWay hWay, long _lIndex);
long __cdecl MSWay_fn_lIncrementCurrentIndexInPath(MS_tdxHandleToMSWay hWay, int iStep);
struct WP_tdstWayPoint_ * __cdecl MSWay_fn_hGetWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
long  __cdecl MSWay_fn_lLookForWPInMSWay(MS_tdxHandleToMSWay _hWay, struct WP_tdstWayPoint_ * _hWayPoint);
unsigned long __cdecl MSWay_fn_ulGetCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
long __cdecl MSWay_fn_lGetWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
long __cdecl MSWay_fn_lChangeWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, long lWeight);
long __cdecl MSWay_fn_lChangeCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, unsigned long ulNewCaps, long lValue);

#include "cpa_expt.h"
#include "GAM/InitEnum.h"
struct tdstEngineObject_;

extern CPA_EXPORT unsigned long fn_ulMSWaySizeOf();
extern CPA_EXPORT void fn_vMSWayAlloc(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT MS_tdxHandleToMSWay fn_h_MSWayRealAlloc();
extern CPA_EXPORT void fn_vMSWayFree(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT void fn_vMSWayInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSWayDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSWayCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);

CPA_EXPORT void MSWay_fn_vDesinitPath(MS_tdxHandleToMSWay hWay) ;

CPA_EXPORT void MSWay_fn_vSetPath(MS_tdxHandleToMSWay hWay, struct WP_tdstGraph_ *hPath, char _bIsCircular);

#endif
