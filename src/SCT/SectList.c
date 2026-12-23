#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "SCT/Sector.h"

extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Head;
extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Tail;

extern unsigned short SECT_g_uwActiveSectorList_NumberOfElements;

/* 0x0053DD80 */
void SECT_fn_vActivateSector(HIE_tdstSuperObject* _hSectorSO)
{
    SECT_tdstSector* hSector;
    hSector = _hSectorSO->hLinkedObject.p_stSector;

    if (hSector->cCurrentActivity != 1)
    {
        hSector->cCurrentActivity = 1;
    }
}

/* 0x0053DDA0 */
void SECT_fn_vRemoveSectorFromList(HIE_tdstSuperObject* _hSectorSO)
{
    SECT_tdstSector* hSector;

    hSector = _hSectorSO->hLinkedObject.p_stSector;
    if (hSector->ucInList)
    {
        if (hSector->h_PreviousSectorInList)
            hSector->h_PreviousSectorInList->hLinkedObject.p_stSector->h_NextSectorInList = hSector->h_NextSectorInList;
        else
        {
            SECT_g_hActiveSectorList_Head = hSector->h_NextSectorInList;
            if (SECT_g_hActiveSectorList_Head)
                SECT_g_hActiveSectorList_Head->hLinkedObject.p_stSector->h_PreviousSectorInList = NULL;
        }
        if (hSector->h_NextSectorInList)
            hSector->h_NextSectorInList->hLinkedObject.p_stSector->h_PreviousSectorInList = hSector->h_PreviousSectorInList;
        else
        {
            SECT_g_hActiveSectorList_Tail = hSector->h_PreviousSectorInList;
            if (SECT_g_hActiveSectorList_Tail)
                SECT_g_hActiveSectorList_Tail->hLinkedObject.p_stSector->h_NextSectorInList = NULL;
        }
        hSector->h_NextSectorInList = NULL;
        hSector->h_PreviousSectorInList = NULL;
        hSector->ucInList = 0;
        SECT_g_uwActiveSectorList_NumberOfElements--;
    }
}

/* 0x0053DE40 */
void SECT_fn_vDesactivateSector(HIE_tdstSuperObject* _hSectorSO)
{
    SECT_tdstSector* p_stSectorTemp;
    p_stSectorTemp = _hSectorSO->hLinkedObject.p_stSector;

    if (p_stSectorTemp->cCurrentActivity != 0)
    {
        p_stSectorTemp->cCurrentActivity = 0;
    }
}

/* 0x0053DE60 */
HIE_tdstSuperObject* SECT_fn_hGetActiveSectorListHead(void)
{
    return (HIE_tdstSuperObject *)SECT_g_hActiveSectorList_Head;
}

/* 0x0053DE70 */
HIE_tdstSuperObject* SECT_fn_hGetActiveSectorListNext(HIE_tdstSuperObject* _hCurrentSO)
{
    return _hCurrentSO->hLinkedObject.p_stSector->h_NextSectorInList;
}

/* 0x0053DE80 */
void SECT_fnvInitGlobalsForActivity(void)
{
    SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = 0;
}
