#include <math.h>
#include "MTH/MTH_flt.h"
#include "MTH/MTH_globals.h"

/* 0x0053B480 */
void MTH_fn_vInit(void)
{

    MTH_gs_dDecal = pow(2.0, 51.0) * 3.0;

    if (MTH_g_bTablesInitialised == 0) {
        MTH_PC_vBuildSquareRootTable();
        MTH_PC_vBuildInverseTable();
        MTH_PC_vBuildInvSquareRootTable();
        MTH_g_bTablesInitialised = 1;
    }
}
