#pragma once

#include <stdint.h>
#include <stdio.h>
#include "FIL/FIL_Pub.h"

#define FIL_PC_tdhFind                              HANDLE
#define FIL_PC_tdstFindData                         WIN32_FIND_DATAA
#define FIL_PC_C_hInvalidFind                       INVALID_HANDLE_VALUE
#define FIL_PC_M_hFindFirstFile(szPattern, p_stData) FindFirstFileA((szPattern), (p_stData))
#define FIL_PC_M_bFindNextFile(hFind, p_stData)     FindNextFileA((hFind), (p_stData))
#define FIL_PC_M_bFindClose(hFind)                  FindClose(hFind)
#define FIL_PC_M_bFindIsDirectory(p_stData)         (((p_stData)->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
#define FIL_PC_M_szFindName(p_stData)               ((p_stData)->cFileName)
#define FIL_PC_M_bCopyFile(szSrc, szDst, bFailIfExists) CopyFileA((szSrc), (szDst), (bFailIfExists))
#define FIL_PC_M_bDeleteFile(szPath)                DeleteFileA(szPath)
#define FIL_PC_M_bRemoveDirectory(szPath)           RemoveDirectoryA(szPath)
#define FIL_PC_M_ulGetCurrentDirectory(ulSize, szOut) GetCurrentDirectoryA((ulSize), (szOut))
#define FIL_PC_M_bSetCurrentDirectory(szPath)       SetCurrentDirectoryA(szPath)

unsigned long __cdecl FIL_fn_ulGetFileSize(char *szFileName);

void *__cdecl FIL_fn_hCreateConcatFileHandle(unsigned long ulNumberOfPath,
                                             unsigned long ulNumberOfFiles);

struct FIL_tdstConcatFile_;
void __cdecl fn_vDestroyConcatFileHandle(struct FIL_tdstConcatFile_ *hConcatFile);

long __cdecl fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

unsigned char __cdecl FIL_fn_bIsFileExist(char *_szFileName);

void __cdecl FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,
                                                  void *hConcatFile,
                                                  unsigned long ulIndex);

struct FIL_tdstFileInConcatFile_;
void __cdecl FIL_fn_vCloseFileInConcatFile(struct FIL_tdstFileInConcatFile_ **hHandleToFile);

void __cdecl FIL_fn_vInitGlobalHandleToFileInConcatFile(void);

void __cdecl FIL_fn_vFreeGlobalHandleToFileInConcatFile(void);

unsigned char __cdecl FIL_fn_bIsValidPath(char *_szFileName);

void __cdecl FIL_vFillCacheFromFile(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

void __cdecl FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement);

long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber,
                                          struct FIL_tdstFileInConcatFile_ *hHandleToFile);

unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName);

unsigned char __cdecl FIL_fn_bSetConcatPathElement(FIL_tdxHandleToConcatFile hConcatFile,
                                                    unsigned long ulPathNumber,
                                                    char *p_szPathName);

unsigned char __cdecl FIL_fn_bSetConcatFileElement(void *hConcatFile,
                                                    unsigned long ulFileNumber,
                                                    char *p_szFileName);

void __cdecl FIL_fn_vCloseConcatFile(void **hConcatFile);

void *__cdecl FIL_fn_hOpenFileInConcatFile(
    void *hConcatFile, char *p_szPath, char *p_szFilename);

void *__cdecl FIL_fn_vOpenConcatFile(char *p_szFilename);

unsigned char __cdecl FIL_fn_bDestroyFileOrDirectory(char *_szFileName);

FIL_tdxHandleToFileNameList __cdecl FIL_fn_hSearchFile(char *_szFileName, unsigned long ulAttrib);

#define FIL_PATH_BUFFER_SIZE  0x104
#define FIL_PATH_BUFFER_COUNT 11
extern char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];
#define FIL_PATH_BUFFER(i) (FIL_g_aaszPathRegistry[i])

extern unsigned char FIL_g_ucFILModuleId;

void FIL_fn_vFirstInit(void);

void FIL_PC_fn_vInitTempPath(void);

void  __cdecl FIL_PC_fn_vSetSoundDir(char *szDirectory);
char *__cdecl FIL_PC_fn_szGetSoundDir(void);
void  __cdecl FIL_PC_fn_vSetDataDir(char *szDirectory);
char *__cdecl FIL_PC_fn_szGetDataDir(void);

void  __cdecl FIL_PC_fn_vSetDirectoryOfSaveGame(char *szDirectory);  char *__cdecl FIL_PC_fn_szGetDirectoryOfSaveGame(void);
void  __cdecl FIL_PC_fn_vSetDirectoryOfWorld(char *szDirectory);
void  __cdecl FIL_PC_fn_vSetDirectoryOfLevels(char *szDirectory);    char *__cdecl fn_szGetLevelsDataPath(void);
void  __cdecl FIL_PC_fn_vSetSecondDirectoryOfSound(char *szDirectory);
void  __cdecl FIL_PC_fn_vSetDirectoryOfSound(char *szDirectory);
void  __cdecl FIL_PC_fn_vSetDirectoryOfVignettes(char *szDirectory); char *__cdecl FIL_PC_fn_szGetDirectoryOfVignettes(void);
void  __cdecl FIL_PC_fn_vSetDirectoryOfOptions(char *szDirectory);   char *__cdecl FIL_PC_fn_szGetDirectoryOfOptions(void);
char *__cdecl FIL_PC_fn_szGetTempPath(void);
