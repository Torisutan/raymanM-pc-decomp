#include <stddef.h>
#include "ACP/ACP_types.h"
#include "HIE/HIE_types.h"
#include "AI/AI_types.h"
#include "AI/AI_Proto.h"
#include "GAM/Actions/Brain.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/GAM_globals.h"
#include "GMT/GMT_types.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "GAM/InitEnum.h"
#include "AI/Brain.h"

/* 0x00444EF0 */
void __cdecl fn_vBrainAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Brain != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_Brain = fn_h_BrainRealAlloc();
}

/* 0x00444F80 */
void __cdecl fn_vFirstInitBrain(MS_tdxHandleToBrain h_Brain)
{
    AI_tdstMind *p_stMind = fn_pstAllocMind();
    h_Brain->p_stMind = p_stMind;
    h_Brain->hLastCollidedGoThroughMaterial = GMT_C_ulInvalidHandle;
    h_Brain->bWarnMechanicsFlag = 0;
}
