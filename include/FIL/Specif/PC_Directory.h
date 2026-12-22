#ifndef __FIL_SPECIF_PC_DIRECTORY_H__
#define __FIL_SPECIF_PC_DIRECTORY_H__

#include <io.h>

unsigned char __cdecl FIL_PC_fn_bDestroyFileOrDirectory(char *szPath);

void __cdecl FIL_PC_fn_vAddMatchToFileNameList(FIL_tdxHandleToFileNameList hFileNameList, char *szBase,
                                               struct _finddata_t *p_stFindData, unsigned long ulAttribMask);

void __cdecl FIL_PC_fn_vSearchOneDirectory(FIL_tdxHandleToFileNameList hFileNameList, char *szPattern,
                                           unsigned long ulAttrib);

#endif
