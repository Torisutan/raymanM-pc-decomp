#ifdef WIN32
#include <windows.h>
#endif
#include <stdlib.h>
#include <string.h>

#include "ERM/CpaError.h"

#define D_RND_Input_StructureDefine
#define D_RND_Input_VariableDefine
#include "RND/RND.h"
#undef D_RND_Input_StructureDefine
#undef D_RND_Input_VariableDefine
#include "MTH/MTH_flt.h"

#include "MMG/CpaMmg.h"

#include "RND/MemRND.h"

#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"

unsigned int RND_BaseSeed = 0;

void RND_fn_vFirstInitRandom(void)
{
    if (g_ucRNDModuleId == 0xFF)
        g_ucRNDModuleId = Erm_fn_ucInitErrMsg();
    RND_g_stRandomStructure.hLastUsedIndex = 0;
}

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

unsigned long RND_fn_ulGetUnsignedLongRandomValue(RND_tdxHandleToRandomIndex _lIndexNumber, unsigned long _ulMin, unsigned long _ulMax)
{
    unsigned long ulValue = _ulMin + ((_ulMax + 1 - _ulMin) * RND_g_stRandomStructure.p_ulTable[RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]]) / (RND_g_stRandomStructure.ulMaxValueInTable + 1);

    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]++; RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] += RND_BaseSeed % 255; if (RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] >= RND_g_stRandomStructure.ulSizeOfTable) RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = 0;

    return ulValue;
}

/* 0x0053BBD0 */
float RND_fn_xGetRealRandomValue(unsigned int _lIndexNumber, float _xMin, float _xMax)
{
    float xValue = _xMin + RND_g_stRandomStructure.xInverseMaxValueInTable * ((_xMax - _xMin) * (float)((unsigned int*)RND_g_stRandomStructure.p_ulTable)[RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]]);
    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]++; RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] += RND_BaseSeed % 255; if (RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] >= RND_g_stRandomStructure.ulSizeOfTable) RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = 0;

    return xValue;
}

long RND_fn_lGetLongRandomValue(RND_tdxHandleToRandomIndex _lIndexNumber, long _lMin, long _lMax)
{
    long lValue = _lMin + ((_lMax + 1 - _lMin) * (long)RND_g_stRandomStructure.p_ulTable[RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]]) / (RND_g_stRandomStructure.ulMaxValueInTable + 1);

    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]++; RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] += RND_BaseSeed % 255; if (RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] >= RND_g_stRandomStructure.ulSizeOfTable) RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = 0;

    return lValue;
}
