#include "AI/AI_types.h"
#include "HIE/HIE_types.h"
#include "GAM/GAM_types.h"
#include "AI/AI_globals.h"
#include "AI/AI_Proto.h"
#include "SPO/HieExt.h"

/* 0x004E75A0 */
void __cdecl AI_PC_fn_vReinitAIInDynamicWorlds(void)
{
    fn_vReinitActors(gp_stDynamicWorld);
    fn_vReinitActors(gp_stInactiveDynamicWorld);
}
