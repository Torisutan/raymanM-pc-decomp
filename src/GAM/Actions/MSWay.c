#include <string.h>
#include "AI/WPgraphe.h"
#include "GAM/MSWay.h"
#include "GAM/GAM_globals.h"
#include "ERM/CpaError.h"
#include "GAM/GAM_types.h"

/* 0x00444090 */
void __cdecl fn_vMSWayCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    MSWay_fn_vDesinitPath(_p_stObjectDest->h_MSWay);

    memcpy(_p_stObjectDest->h_MSWay, _p_stObjectSrc->h_MSWay, fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(_p_stObjectDest->h_MSWay);
}
