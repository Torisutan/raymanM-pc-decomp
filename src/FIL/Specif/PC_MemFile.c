#include <stdio.h>
#include <string.h>
#include "FIL/Specif/PC_MemFile.h"

void FUN_0044DAD0(FIL_tdstMemFile *p_stFile, char *p_cNameOrData, char *szMode, char bInMemory)
{
    if (!bInMemory)
    {
        p_stFile->bInMemory = 0;
        p_stFile->p_vCurrent = fopen(p_cNameOrData, szMode);
        p_stFile->p_cStart = NULL;
    }
    else
    {
        p_stFile->bInMemory = 1;
        p_stFile->p_vCurrent = p_cNameOrData;
        p_stFile->p_cStart = p_cNameOrData;
    }
}

void FUN_0044DB10(FIL_tdstMemFile *p_stFile)
{
    if (!p_stFile->bInMemory)
        fclose((FILE *)p_stFile->p_vCurrent);
}

size_t FUN_0044DB30(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile)
{
    size_t ulLength;

    if (!p_stFile->bInMemory)
        return fread(p_vBuffer, ulSize, ulCount, (FILE *)p_stFile->p_vCurrent);
    ulLength = ulSize * ulCount;
    memcpy(p_vBuffer, p_stFile->p_vCurrent, ulLength);
    p_stFile->p_vCurrent = (char *)p_stFile->p_vCurrent + ulLength;
    return ulLength;
}

size_t FUN_0044DB80(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile)
{
    size_t ulLength;

    if (!p_stFile->bInMemory)
        return fwrite(p_vBuffer, ulSize, ulCount, (FILE *)p_stFile->p_vCurrent);
    ulLength = ulSize * ulCount;
    memcpy(p_stFile->p_vCurrent, p_vBuffer, ulLength);
    p_stFile->p_vCurrent = (char *)p_stFile->p_vCurrent + ulLength;
    return ulLength;
}

void FUN_0044DBD0(FIL_tdstMemFile *p_stFile, long lOffset)
{
    if (!p_stFile->bInMemory)
        fseek((FILE *)p_stFile->p_vCurrent, lOffset, SEEK_SET);
    else
        p_stFile->p_vCurrent = p_stFile->p_cStart + lOffset;
}
