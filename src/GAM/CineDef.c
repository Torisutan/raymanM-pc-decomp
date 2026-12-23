#include "CPA_std.h"
#include <string.h>
#include "GAM.h"
#include "AI/FuncRay2.h"

struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn
{
    CINE_tdstCine *hFirstElementDyn;
    CINE_tdstCine *hLastElementDyn;
    long lNumberOfElementsDyn;
};

struct CINE_Manager_
{
    struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn hCineList;
};

extern unsigned char fn_ucChangeComportIntell(struct tdstMind_ *hMind, struct tdstComport_ *hComport);

unsigned char FUN_004421C0(CINE_tdstCine *hCine)
{
    CINE_tdstCineActor *hActor;

    for (hActor = hCine->hActorList.hFirstElementDyn; hActor != NULL; hActor = hActor->hNextBrotherDyn)
    {
        if (hActor->bPlayingAnim)
            return TRUE;
    }
    return FALSE;
}

CINE_tdstCine *CINE_fn_pFindCine(char *szName)
{
    CINE_tdstCine *hElement;

    hElement = g_stEngineStructure.stCineManager->hCineList.hFirstElementDyn;
    while (hElement != NULL)
    {
        if (_stricmp(szName, hElement->szName) == 0)
            return hElement;
        hElement = hElement->hNextBrotherDyn;
    }
    return NULL;
}

void CINE_fn_pResetCineList(void)
{
    g_stEngineStructure.stCineManager = NULL;
}
