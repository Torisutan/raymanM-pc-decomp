






























#include "SAI/SaiCPA.h"
#include "SAI/MmgSai.h"
#include "SAI/ErmSai.h"
#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"
#include "SAI/Sai_str.h"
#include "SAI/Sai_Priv.h"


























void SAI_fn_vFirstInit(void)
{
    if (g_ucSAIModuleId == 0xFF)
        g_ucSAIModuleId = Erm_fn_ucInitErrMsg();
    SAI_g_stInternalStructure.p_stFirstEntry = 0;
    SAI_g_stInternalStructure.p_stLastEntry = 0;
}


void FUN_0053BE10(void)
{
    SAI_fn_vIsolateAllListEntryByMemoryLevel(&SAI_g_stInternalStructure, HMU_fn_ucGetLevelNormalMemoryBlock());
}


SAI_tdxHandleToListEntry __cdecl SAI_fn_hCreateAListEntry(void)
{
    SAI_tdxHandleToListEntry hListEntry;

    hListEntry = (SAI_tdxHandleToListEntry)HMU_fn_p_vMalloc(sizeof(struct SAI_tdstListEntry_), 1);
    if (hListEntry==NULL)
        M_SAIFatalError(E_uwSAI_CreateAListEntry);
    memset(hListEntry,0,sizeof(struct SAI_tdstListEntry_));

    hListEntry->ucMemoryLevel = HMU_fn_ucGetActualNormalMemoryBlockUsed();

    return(hListEntry);
}


void __cdecl SAI_fn_vIsolateAllListEntryByMemoryLevel(
    SAI_tdstInternalStructure *p_stInternalStructure, unsigned char ucMemoryLevel)
{
    SAI_tdstListEntry *p_stPreviousListEntry = NULL;
    SAI_tdstListEntry *p_stListEntry         = p_stInternalStructure->p_stFirstEntry;

    while (p_stListEntry)
    {
        if (p_stListEntry->ucMemoryLevel == ucMemoryLevel)
        {

            if (p_stPreviousListEntry)
                p_stPreviousListEntry->p_stNextEntry = p_stListEntry->p_stNextEntry;
            else
                p_stInternalStructure->p_stFirstEntry = p_stListEntry->p_stNextEntry;

            if (p_stListEntry->p_stNextEntry == NULL)
                p_stInternalStructure->p_stLastEntry = p_stPreviousListEntry;
        }
        else
            p_stPreviousListEntry = p_stListEntry;

        p_stListEntry = p_stListEntry->p_stNextEntry;
    }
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




















unsigned char __cdecl SAI_fn_bInsertAnElementInList(
    struct SAI_tdstInternalStructure_ *p_stInternalStructure,
    void *p_stData, unsigned long ulSizeOfData,
    SAI_tdeFlags eTypeOfData, SAI_tdeFlags eUserFlags)
{
    unsigned char bReturn = SAI_TRUE;
    SAI_tdxHandleToListEntry hListEntry;
    unsigned short uwBlocId;
    void *p_vBeginBloc;

    eUserFlags = SAI_fn_eVerifyFlags(eUserFlags);
    if ((hListEntry = fn_hSearchAnElementInList(p_stInternalStructure, p_stData, eUserFlags)) == NULL)
    {
        hListEntry = SAI_fn_hCreateAListEntry();

        if (eTypeOfData == SAI_eType1)
        {
            hListEntry->p_stNextEntry = NULL;
            if (p_stInternalStructure->p_stLastEntry != NULL)
                p_stInternalStructure->p_stLastEntry->p_stNextEntry = hListEntry;
            else
                p_stInternalStructure->p_stFirstEntry = hListEntry;
            p_stInternalStructure->p_stLastEntry = hListEntry;
        }
        else
        {
            hListEntry->p_stNextEntry = p_stInternalStructure->p_stFirstEntry;
            p_stInternalStructure->p_stFirstEntry = hListEntry;
            if (p_stInternalStructure->p_stLastEntry == NULL)
                p_stInternalStructure->p_stLastEntry = hListEntry;
        }
    }

    hListEntry->p_vDataPointer = p_stData;

    switch (eTypeOfData)
    {
     case SAI_eType8:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType8);
        hListEntry->uData.ucCharData = *(unsigned char *)p_stData;
        break;
     case SAI_eType16:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType16);
        hListEntry->uData.uwShortData = *(unsigned short *)p_stData;
        break;
     case SAI_eType32:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType32);
        hListEntry->uData.ulLongData = *(unsigned long *)p_stData;
        break;
     case SAI_eType64:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType64);
        hListEntry->uData.i64Long64Data = *(tdLong64 *)p_stData;
        break;
     case SAI_eTypePointer:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eTypePointer);
        if (*(void **)p_stData != NULL)
        {
            Mmg_fn_vWhereIs(*(void **)p_stData, &uwBlocId, &p_vBeginBloc);
            hListEntry->uData.stPointerData.uwBlocAndModuleID = uwBlocId;
            if (uwBlocId == 0xffff)
                hListEntry->uData.stPointerData.p_vPointer = (void *)*(long *)p_stData;
            else
                hListEntry->uData.stPointerData.p_vPointer =
                    (void *)((*(long *)p_stData) - (long)p_vBeginBloc);
        }
        else
        {
            hListEntry->uData.stPointerData.uwBlocAndModuleID = 0xffff;
            hListEntry->uData.stPointerData.p_vPointer = NULL;
        }
        break;
     case SAI_eTypeXX:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eTypeXX);
        if (hListEntry->uData.stArrayData.p_ucPointer == NULL)
        {
            hListEntry->uData.stArrayData.p_ucPointer = (unsigned char *)HMU_fn_p_vMalloc((ulSizeOfData + 15) / 16 * 16, 1);
            if (hListEntry->uData.stArrayData.p_ucPointer == NULL)
            {
                M_SAIFatalError(E_uwSAI_CreateAListEntry);
            }
            hListEntry->uData.stArrayData.ulArraySize = ulSizeOfData;
        }
        if (hListEntry->uData.stArrayData.ulArraySize == ulSizeOfData)
            memcpy(hListEntry->uData.stArrayData.p_ucPointer, (char *)p_stData, ulSizeOfData);
        else
        {
            M_SAIFatalError(E_uwSAI_ArrayCantChangeSize);
        }
        break;
     case SAI_eType1:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType1);
        hListEntry->uData.stBooleanData.ucBitPosition =
            SAI_fn_ucComputeBitPosition((unsigned char)ulSizeOfData);
        hListEntry->uData.stBooleanData.ucCharData =
            (unsigned char)((unsigned char)ulSizeOfData & *(unsigned char *)p_stData);
        break;
     default:
        bReturn = SAI_FALSE;
        break;
    }

    return bReturn;
}


unsigned char SAI_fn_bRestoreAnElementFromList(SAI_tdstListEntry* hListEntry)
{
    unsigned char bReturn;

    bReturn = 1;

    switch (hListEntry->eFlags & 0xFC00)
    {
    case 0x8000:
        *((signed char*)hListEntry->p_vDataPointer) &= ~hListEntry->uData.stBooleanData.ucCharData;
        *((signed char*)hListEntry->p_vDataPointer) |= hListEntry->uData.stBooleanData.ucCharData;
        break;
    case 0x1000:
        *((unsigned char*)hListEntry->p_vDataPointer) = hListEntry->uData.ucCharData;
        break;
    case 0x2000:
        *((unsigned short*)hListEntry->p_vDataPointer) = hListEntry->uData.uwShortData;
        break;
    case 0x3000:
        *((unsigned int*)hListEntry->p_vDataPointer) = hListEntry->uData.ulLongData;
        break;
    case 0x4000:
        *((tdLong64*)hListEntry->p_vDataPointer) = hListEntry->uData.i64Long64Data;
        break;
    case 0x7000:
        *((int*)hListEntry->p_vDataPointer) = hListEntry->uData.stPointerData.p_vPointer;
        break;
    case 0x5000:
        memcpy((void*)hListEntry->p_vDataPointer, (void*)hListEntry->uData.stArrayData.p_ucPointer, hListEntry->uData.stArrayData.ulArraySize);
        break;
    default:
        bReturn = 0;
        break;
    }

    return bReturn;
}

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
