#include "CPA_std.h"
#include "GAM.h"
#include "HMU.h"
#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"
#include "GAM/InitEnum.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Actions/MSUnk2C.h"

#define C_MSUnk2C_SAIInitFlags ((unsigned short)0x0032)

extern void FUN_00402ea0(long lCode, ...);
extern void FUN_0049c820(void *hUnknown, unsigned long ulRank);
extern void FUN_0049c940(HIE_tdstSuperObject *hSuperObject, long bUnknown);

#define C_MSUnk2C_SAIInitFlags ((unsigned short)0x0032)

extern void FUN_00402ea0(long lCode, ...);
extern void FUN_0049c820(void *hUnknown, unsigned long ulRank);
extern void FUN_0049c940(HIE_tdstSuperObject *hSuperObject, long bUnknown);

MS_tdxHandleToMSUnk2C FUN_004439e0(void);

unsigned long FUN_00443990(void)
{
    return sizeof(tdstMSUnk2C);
}

MS_tdxHandleToMSUnk2C FUN_004439e0(void)
{
    return (MS_tdxHandleToMSUnk2C)HMU_fn_p_vMalloc(sizeof(tdstMSUnk2C), 0);
}

MS_tdxHandleToMSUnk2C FUN_004439e0(void);
void FUN_004439a0(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        FUN_00402ea0(2);
    if (p_stObject->h_Unknown_2C != NULL)
        FUN_00402ea0(4);
    p_stObject->h_Unknown_2C = FUN_004439e0();
    FUN_00443b70(p_stObject->h_Unknown_2C);
}

void FUN_004439f0(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        FUN_00402ea0(2);
    if (p_stObject->h_Unknown_2C == NULL)
        FUN_00402ea0(3);
    FUN_00443bd0(p_stObject->h_Unknown_2C);
    HMU_fn_vFree((void **)&p_stObject->h_Unknown_2C, 0);
}

void FUN_00443a30(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        FUN_00402ea0(2);
    if (p_stObject->h_Unknown_2C == NULL)
        FUN_00402ea0(3);
    switch ((long)eObjectInit)
    {
    case 1:
        FUN_00443b70(p_stObject->h_Unknown_2C);
        FUN_00402ea0((long)p_stObject->h_Unknown_2C);
        if (p_stObject->h_StandardGame != NULL && p_stObject->h_StandardGame->h_SuperObject != NULL)
            FUN_0049c940(p_stObject->h_StandardGame->h_SuperObject, 0);
        break;
    case 2:
        if (p_stObject->h_Unknown_2C->hUnknown14 != NULL)
            FUN_00402ea0(6);
        break;
    case 5:
        FUN_0049c940(p_stObject->h_StandardGame->h_SuperObject, 1);
        break;
    }
    FUN_00443c30(p_stObject->h_Unknown_2C);
}

void FUN_00443b00(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc)
{
    *p_stObjectDest->h_Unknown_2C = *p_stObjectSrc->h_Unknown_2C;
    p_stObjectDest->h_Unknown_2C->hUnknown14 = NULL;
}

long FUN_00443b30(struct tdstEngineObject_ *p_stObject, unsigned long ulRank)
{
    if (p_stObject->h_Unknown_2C->hUnknown14 != NULL)
    {
        FUN_0049c820(p_stObject->h_Unknown_2C->hUnknown14, ulRank);
        p_stObject->h_Unknown_2C->hUnknown14 = NULL;
        return 1;
    }
    return 0;
}

void FUN_00443b70(MS_tdxHandleToMSUnk2C hMSUnk2C)
{
    SAI_fn_bInsertLongInTable(&hMSUnk2C->lUnknown00, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertLongInTable(&hMSUnk2C->cUnknown04, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown05, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown06, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown07, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown08, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertFloatInTable(&hMSUnk2C->xUnknown0C, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertFloatInTable(&hMSUnk2C->xUnknown10, C_MSUnk2C_SAIInitFlags);
}

void FUN_00443bd0(MS_tdxHandleToMSUnk2C hMSUnk2C)
{
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->lUnknown00, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown04, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown05, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown06, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown07, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown08, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->xUnknown0C, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->xUnknown10, C_MSUnk2C_SAIInitFlags);
}

void FUN_00443c30(MS_tdxHandleToMSUnk2C hMSUnk2C)
{
    int i;

    hMSUnk2C->lUnknown1C = 0;
    for (i = 0; i < 3; i++)
    {
        hMSUnk2C->a_stUnknown20[i].lUnknown00 = -1;
        hMSUnk2C->a_stUnknown20[i].lUnknown04 = -1;
    }
    hMSUnk2C->lUnknownD4 = 0;
}

void FUN_00443ad0(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        FUN_00402ea0(2);
    if (p_stObject->h_Unknown_2C == NULL)
        FUN_00402ea0(3);
}
