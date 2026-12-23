#include "CPA_std.h"
#include "GAM.h"
#include "SPO.h"
#include "GAM/AlwAct.h"

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(HIE_tdxHandleToSuperObject hCharacter)
{

    return (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)));

}
