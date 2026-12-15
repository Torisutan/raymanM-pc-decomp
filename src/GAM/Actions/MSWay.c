#include <string.h>
#include "AI/WPgraphe.h"
#include "GAM/MSWay.h"
#include "GAM/GAM_globals.h"
#include "ERM/CpaError.h"
#include "GAM/GAM_types.h"
#include "GAM/ErrGame.h"

/* 0x00444090 */
void __cdecl fn_vMSWayCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    MSWay_fn_vDesinitPath(_p_stObjectDest->h_MSWay);

    memcpy(_p_stObjectDest->h_MSWay, _p_stObjectSrc->h_MSWay, fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(_p_stObjectDest->h_MSWay);
}

/* 0x00443F20 */
void fn_vMSWayAlloc(struct tdstEngineObject_ *p_stObject)
{
  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  if (MSWAY_M_hGetMSWayFromEngineObject(p_stObject)!=MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

  MSWAY_M_hGetMSWayFromEngineObject(p_stObject) = fn_h_MSWayRealAlloc();
}

/* 0x00443FB0 */
void fn_vMSWayDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
  MS_tdxHandleToMSWay hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}
