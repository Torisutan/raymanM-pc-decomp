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
