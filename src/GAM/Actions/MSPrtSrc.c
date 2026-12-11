#include "GAM/MSPrtSrc.h"
#include "SAI/SAI.h"
#include "GAM/GAM_types.h"
#include "ERM/CpaError.h"
#include "GAM/effect.h"
#include "POS/POS_types.h"
#include "HIE/HIE_types.h"
#include "PRT/PRT_types.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/Actions/SectInfo.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

/* 0x00443C70 */
void __cdecl fn_vMSPrtSrcAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSPrtSrc != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_MSPrtSrc = fn_h_MSPrtSrcRealAlloc();
    fn_vMSPrtSrcInitValueSAI(p_stObject->h_MSPrtSrc);
}

/* 0x00443E30 */
void __cdecl fn_vMSPrtSrcDesinit(struct tdstEngineObject_ *p_stObject, int eObjectInit)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSPrtSrc==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
        break;
    case OTI_PlayerDead:
        break;
    default:
        break;
    }
}
