#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "SCT/Sector.h"

extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Head;
extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Tail;

HIE_tdstSuperObject* SECT_fn_hGetActiveSectorListHead(void)
{
    return (HIE_tdstSuperObject *)SECT_g_hActiveSectorList_Head;
}

void SECT_fnvInitGlobalsForActivity(void)
{
    SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = 0;
}
