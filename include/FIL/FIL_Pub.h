#ifndef RAYMAN2_FIL_FIL_PUB_H
#define RAYMAN2_FIL_FIL_PUB_H

#include <stdio.h>
#include "LST/LstDef2.h"

typedef struct FIL_tdstFileNameListElement_ *FIL_tdxHandleToFileNameListElement;
typedef struct FIL_tdstFileNameList_ *FIL_tdxHandleToFileNameList;
typedef struct FIL_tdstConcatFileElement_ *FIL_tdxHandleToConcatFileElement;
typedef struct FIL_tdstConcatFile_ *FIL_tdxHandleToConcatFile;
typedef struct FIL_tdstFileInConcatFile_ *FIL_tdxHandleToFileInConcatFile;

LST2_M_DynamicUseListOf(FIL_tdxHandleToFileNameListElement);

typedef struct FIL_tdstFileNameListElement_
{
 LST2_M_DynamicElementDeclaration(FIL_tdxHandleToFileNameListElement)
 char *szFileName;
} FIL_tdstFileNameListElement_;

typedef struct FIL_tdstFileNameList_
{
 LST2_M_DynamicAnchorDeclaration(FIL_tdxHandleToFileNameListElement) hFileNameListAnchor;
} FIL_tdstFileNameList;

typedef struct FIL_tdstConcatFileElement_
{
    char *p_szFileName;
    long lPathNumber;
    long lOffset;
    unsigned long ulFileLength;
    unsigned long ulXorCode;
    unsigned long ulCheckSum;
} FIL_tdstConcatFileElement;

typedef struct FIL_tdstConcatFile_
{
    FILE *p_stFile;

    unsigned long ulNumberOfPath;
    unsigned long ulNumberOfFile;
    unsigned char bUseXorCode;
    unsigned char bUseCheckSum;

    unsigned char ucPathXorCode;
    unsigned char ucPathCheckSum;
    char **d_szPathList;

    FIL_tdstConcatFileElement *d_stConcatFileElement;
} FIL_tdstConcatFile;

typedef struct FIL_tdstFileInConcatFile_
{
    unsigned char bUseConcatFile;
    FILE *p_stFile;

    unsigned long ulFileLength;
    unsigned long ulFileActualSeek;
    unsigned long ulFileEndSeek;
    unsigned long ulFileXorCode;
    unsigned long ulFileCheckSum;

    unsigned long ulCacheSeek;
    unsigned long ulCacheSize;
    unsigned long ulCacheCheckSum;
    unsigned char *p_ucCache;
} FIL_tdstFileInConcatFile;

typedef struct FIL_tdstFileHeader_
{
    unsigned long	ulWidth;
    unsigned long	ulHeight;
    unsigned long	ulImageSize;
    long			lChromakeyIndex;
    unsigned short	uwNbColorInPalette;
    unsigned char	ucBpcInPalette;
    unsigned char	ucBpp;
    unsigned char	ucRLECode;
    unsigned char	ucRed;
    unsigned char	ucGreen;
    unsigned char	ucBlue;
    unsigned char	ucFormat;
    unsigned char	ucVersion;
} FIL_tdstFileHeader;

#if !defined(U64) && !defined(NITRO)
	#pragma pack(push,1)
#endif

typedef struct FIL_tdstRealGFFileHeader_
{
    unsigned long ulFormat;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned char ucBpp;
    unsigned char ucRLECode;
} FIL_tdstRealGFFileHeader;

#if !defined(U64) && !defined(NITRO)
	#pragma pack(pop)
#endif

typedef struct FIL_tdstGF_
{
 unsigned char *p_ucBitMap;
 unsigned char  ucUnknown4;
 unsigned char  ucBytesPerPixel;
 long           lWidth;
 long           lHeight;
 long           lUnknown10;
} FIL_tdstGF;

void FIL_fn_vFirstInit(void);

unsigned long FIL_fn_ulGetFileSize(char *_szFileName);
unsigned char FIL_fn_bDestroyFileOrDirectory(char *_szFileName);
FIL_tdxHandleToFileNameList FIL_fn_hSearchFile(char *_szFileName,unsigned long ulAttrib);

void FIL_fn_vDestroySearchedFile(FIL_tdxHandleToFileNameList _hFileNameList);
void FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement);

unsigned char FIL_fn_bIsFileExist(char *_szFileName);
unsigned char FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName);

FIL_tdxHandleToConcatFile FIL_fn_hCreateConcatFileHandle(unsigned long ulNumberOfPath,unsigned long ulNumberOfFiles);
void fn_vDestroyConcatFileHandle(FIL_tdxHandleToConcatFile hConcatFile);
unsigned char FIL_fn_bSetConcatPathElement(FIL_tdxHandleToConcatFile hConcatFile,unsigned long ulPathNumber,char *p_szPathName);
unsigned char FIL_fn_bSetConcatFileElement(FIL_tdxHandleToConcatFile hConcatFile,unsigned long ulFileNumber,char *p_szFileName);
void FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,FIL_tdxHandleToConcatFile hConcatFile,unsigned long ulIndex);
FIL_tdxHandleToConcatFile FIL_fn_vOpenConcatFile(char *p_szFilename);
void FIL_fn_vCloseConcatFile(FIL_tdxHandleToConcatFile *hConcatFile);
FIL_tdxHandleToFileInConcatFile FIL_fn_hOpenFileInConcatFile(FIL_tdxHandleToConcatFile hConcatFile,char *p_szPath,char *p_szFilename);
void FIL_fn_vCloseFileInConcatFile(FIL_tdxHandleToFileInConcatFile *hHandleToFile);
long FIL_fn_lReadFileInConcatFile(void *p_vBuffer,long lSize,long lNumber,FIL_tdxHandleToFileInConcatFile hHandleToFile);

void FIL_fn_vSaveBMPInFile(char *p_szFileName,unsigned char *p_ucSource,unsigned long ulWidth,unsigned long ulHeight,unsigned char ucNumberOfBytesInFile,unsigned char ucNumberOfBytesInSource);

void __cdecl FIL_fn_vFreeBMP(unsigned char **pp_ucMemory);

void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, FIL_tdstGF *_p_stGF);

void FIL_fn_vInitGlobalHandleToFileInConcatFile(void);
void FIL_fn_vFreeGlobalHandleToFileInConcatFile(void);

unsigned char FIL_fn_bIsValidPath(char *_szFileName);

#endif
