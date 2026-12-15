#include "ACP/ACP_types.h"
#include "DNM/DNM_types.h"
#include "POS/POS_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "MEC/MEC.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "MEC/MECDef.h"
#include "HIE/HieSpObj.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include <string.h>
#include "MEC/dnmdynam.h"
#include "MEC/mbase.h"

/* 0x0052CEE0 */
void DNM_fn_vChangeIdCard (DNM_tdstDynamics *_p_stDynamics,DNM_tdxHandleToMecIdentityCard _hNewIdCard)
{
    if (DNM_M_eBaseIdCardGetIdentity((DNM_tdstMecBaseIdCard*)(_hNewIdCard)) == DNM_eBase)
        DNM_fn_vInitDynamic (_p_stDynamics, _hNewIdCard);
    DNM_M_vDynamicsSetCurrentIdCard(_p_stDynamics,_hNewIdCard);
}
