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

typedef struct MNC_tdstOldLink_
{
    unsigned long *pPtrAddress;
    unsigned long ulPtrOldValue;
} MNC_tdstOldLink;

typedef struct MNC_tdstOldLinks_
{
    MNC_tdstOldLink *pstOldLinks;
    unsigned long u32NbLinks;
} MNC_tdstOldLinks;

extern MNC_tdstOldLinks g_a_stOldLinkPointers[];
extern char *g_a_pcAreaBasePointers[];

void MNC_fn_pcUnLoadArea(long _lAreaId)
{
    MNC_tdstOldLink *pstOldLinkPointers;
    unsigned long u32NbLinks;
    unsigned long i;

    pstOldLinkPointers = g_a_stOldLinkPointers[_lAreaId].pstOldLinks;
    u32NbLinks = g_a_stOldLinkPointers[_lAreaId].u32NbLinks;
    for (i = 0; i < u32NbLinks; i++)
    {
        *pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->ulPtrOldValue;
        pstOldLinkPointers++;
    }
    HMU_fn_vSetMemoriesInBinaryMode();
    HMU_fn_vFree(&g_a_pcAreaBasePointers[_lAreaId], 0);
    if (g_a_stOldLinkPointers[_lAreaId].pstOldLinks != NULL)
        HMU_fn_vFree(&g_a_stOldLinkPointers[_lAreaId].pstOldLinks, 0);
    g_a_pcAreaBasePointers[_lAreaId] = NULL;
    g_a_stOldLinkPointers[_lAreaId].pstOldLinks = NULL;
}
