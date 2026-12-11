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

long __cdecl MSWay_fn_lGetNumberWayPointInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lGetCurrentIndexInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lGetLastIndexInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lGetFirstIndexInPath(MS_tdxHandleToMSWay hWay);
long __cdecl MSWay_fn_lSetCurrentIndexInPath(MS_tdxHandleToMSWay hWay, long _lIndex);
long __cdecl MSWay_fn_lIncrementCurrentIndexInPath(MS_tdxHandleToMSWay hWay, int iStep);
void *__cdecl MSWay_fn_hGetWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
long  __cdecl MSWay_fn_lLookForWPInMSWay(MS_tdxHandleToMSWay _hWay, void *_hWayPoint);
unsigned long __cdecl MSWay_fn_ulGetCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
long __cdecl MSWay_fn_lGetWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex);
long __cdecl MSWay_fn_lChangeWeightForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, long lWeight);
long __cdecl MSWay_fn_lChangeCapsForNextWayPointOfPath(MS_tdxHandleToMSWay hWay, int iIndex, unsigned long ulNewCaps, long lValue);

#include "cpa_expt.h"

CPA_EXPORT void MSWay_fn_vDesinitPath(MS_tdxHandleToMSWay hWay) ;

#endif
