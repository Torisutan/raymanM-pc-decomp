#include "CPA_std.h"
#include "HMU.h"

void* MNC_fn_pvDefaultAllocator(unsigned int u32Unused, unsigned int u32Size)
{
    return HMU_fn_p_vMalloc(u32Size, 1);
}

void MNC_fn_vDefaultDeallocator(unsigned int u32Unused, void* pvPointer)
{
    HMU_fn_vFree(&pvPointer, 1);
}
