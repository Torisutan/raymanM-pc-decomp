#ifndef __PC_MEMFILE_H__
#define __PC_MEMFILE_H__

#include <stddef.h>

typedef struct FIL_tdstMemFile_
{
    char  bInMemory;
    void *p_vCurrent;
    char *p_cStart;
} FIL_tdstMemFile;

void FUN_0044DAD0(FIL_tdstMemFile *p_stFile, char *p_cNameOrData, char *szMode, char bInMemory);
void FUN_0044DB10(FIL_tdstMemFile *p_stFile);
size_t FUN_0044DB30(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile);
size_t FUN_0044DB80(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile);
void FUN_0044DBD0(FIL_tdstMemFile *p_stFile, long lOffset);

#endif
