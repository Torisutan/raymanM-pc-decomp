#ifndef FIL_SPECIF_PC_CONCATFILE_H
#define FIL_SPECIF_PC_CONCATFILE_H

#include <stdio.h>

long __cdecl fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

unsigned long __cdecl FIL_vFillCacheFromFile(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

#endif
