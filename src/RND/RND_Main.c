#define D_RND_Input_StructureDefine
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "RND/RND.h"
#include "ERM/CpaError.h"
#include "MTH/MTH_flt.h"
#include "MMG/MMG_alloc.h"
#include "MMG/CpaMmg.h"
#include "RND/RND_Str.h"

/* 0x0053BAF0 */
RND_tdxHandleToRandomIndex __cdecl RND_fn_hReserveANewHandleIndex(void)
{
    if (RND_g_stRandomStructure.hLastUsedIndex > RND_C_MaxIndex) {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(7, g_ucRNDModuleId, 0, 5,
                                -1, 0xff, 0xff, (char *)0);
    }
    RND_g_stRandomStructure.hLastUsedIndex++;
    return (RND_g_stRandomStructure.hLastUsedIndex - 1);
}

/* 0x0053BB30 */
void RDN_fn_vSetRandomSeed(RND_tdxHandleToRandomIndex _lIndexNumber, long _lNewSeed)
{
    unsigned long ulValue;

    if (_lNewSeed < 0)
        ulValue = 0;
    else
        ulValue = (unsigned long)_lNewSeed % RND_g_stRandomStructure.ulSizeOfTable;
    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = ulValue;
}
