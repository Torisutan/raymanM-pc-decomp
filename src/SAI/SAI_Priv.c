#include <string.h>
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "SAI/ErmSai.h"
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_pubaccess.h"
#include "MMG/MMG_globals.h"
#include "MMG/CpaMmg.h"
#include "SAI/MmgSai.h"
#include "AI/AI_Proto.h"
#include "SAI/SAI_Enum.h"

/* 0x0053C380 */
unsigned char __cdecl SAI_fn_bInitAllTableWhen(
    SAI_tdstInternalStructure *p_stInternalStructure, SAI_tdeFlags eUserFlags)
{
    SAI_tdxHandleToListEntry hListEntry = p_stInternalStructure->p_stFirstEntry;

    while (hListEntry)
    {
        if ((hListEntry->eFlags & eUserFlags) == eUserFlags)
            SAI_fn_bRestoreAnElementFromList(hListEntry);
        hListEntry = hListEntry->p_stNextEntry;
    }

    return SAI_TRUE;
}

/* 0x0053C3B0 */
unsigned char __cdecl SAI_fn_ucComputeBitPosition(unsigned char _ucMask)
{
    unsigned char ucPos = 0;

    for (ucPos = 0; ucPos < 8; ucPos++) {
        if (_ucMask & 1)
            return ucPos;
        _ucMask >>= 1;
    }

    return 10;
}

/* 0x0053BED0 */
SAI_tdeFlags __cdecl SAI_fn_eVerifyFlags(SAI_tdeFlags eFlags)
{

    eFlags &= C_UserFlags;

    if ((eFlags & SAI_ePlayerSaveTableValue && eFlags & SAI_ePlayerSaveCurrentValue)
     || (eFlags & SAI_eLevelSaveTableValue  && eFlags & SAI_eLevelSaveCurrentValue))
    {
        M_SAIFatalError(E_uwSAI_SaveTableAndCurrentValue);
    }

    if (eFlags & SAI_ePlayerSaveTableValue || eFlags & SAI_ePlayerSaveCurrentValue)
        eFlags |= SAI_eInitWhenPlayerGameSavedLoaded;

    if (eFlags & SAI_eLevelSaveTableValue || eFlags & SAI_eLevelSaveCurrentValue)
        eFlags |= SAI_eInitWhenLevelGameSavedLoaded;

    if (eFlags & SAI_ePlayerSaveCurrentValue || eFlags & SAI_eLevelSaveCurrentValue)
    {
        if (eFlags & (SAI_eInitWhenMapLoaded | SAI_eInitWhenReinitTheMap | SAI_eInitWhenPlayerDead))
        {
            M_SAIWarningError(E_uwSAI_SaveCurrentAndInitOther);
        }
    }

    return eFlags;
}

/* 0x0053BF70 */
SAI_tdxHandleToListEntry __cdecl fn_hSearchAnElementInList(
    SAI_tdstInternalStructure *p_stInternalStructure,
    void *p_vData, SAI_tdeFlags eUserFlags)
{
    SAI_tdxHandleToListEntry hListEntry = p_stInternalStructure->p_stFirstEntry;

    while (hListEntry)
    {
        if (hListEntry->p_vDataPointer == p_vData &&
            (hListEntry->eFlags & C_UserFlags) == eUserFlags)
            return hListEntry;

        hListEntry = hListEntry->p_stNextEntry;
    }

    return NULL;
}

/* 0x0053BFB0 */
unsigned char __cdecl SAI_fn_bFreeAnElementFromList(
    SAI_tdstInternalStructure *p_stInternalStructure, void *p_stData, SAI_tdeFlags eUserFlags)
{
    SAI_tdstListEntry *p_stPreviousListEntry = NULL;
    SAI_tdstListEntry *p_stListEntry         = p_stInternalStructure->p_stFirstEntry;
    unsigned char      bFound                = SAI_FALSE;

    eUserFlags = SAI_fn_eVerifyFlags(eUserFlags);

    while (p_stListEntry)
    {
        if (p_stListEntry->p_vDataPointer == p_stData &&
            (p_stListEntry->eFlags & C_UserFlags) == eUserFlags)
        {
            bFound = SAI_TRUE;
            break;
        }

        p_stPreviousListEntry = p_stListEntry;
        p_stListEntry         = p_stListEntry->p_stNextEntry;
    }

    if (bFound)
    {

        if (p_stPreviousListEntry)
            p_stPreviousListEntry->p_stNextEntry = p_stListEntry->p_stNextEntry;
        else
            p_stInternalStructure->p_stFirstEntry = p_stListEntry->p_stNextEntry;

        if (p_stListEntry->p_stNextEntry == NULL)
            p_stInternalStructure->p_stLastEntry = p_stPreviousListEntry;
    }

    return bFound;
}
