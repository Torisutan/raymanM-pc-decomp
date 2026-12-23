#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"

#ifdef WIN32
#include <direct.h>
#include <io.h>
#endif
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    unsigned int   attrib;
    unsigned int   time_create;
    unsigned int   time_access;
    unsigned int   time_write;
    unsigned int   size;
    char           name[260];
} FIL_tdstFindData32;

#define s_fseek       fseek
#define s_fread       fread
#define s_ftell       ftell
#define s_fclose      fclose
#define s_fopen       fopen

typedef struct {
    char     aucFourCc[4];
    uint32_t ulPayloadSize;
    char     aucType[4];
} FIL_tdstRiffHeaderScratch;
typedef struct {
    char     aucFourCc[4];
    uint32_t ulChunkSize;
} FIL_tdstRiffChunkScratch;
typedef char FIL_RiffScratch_size_check[
    (sizeof(FIL_tdstRiffHeaderScratch) == 0x0C &&
     sizeof(FIL_tdstRiffChunkScratch)  == 0x08) ? 1 : -1];

FIL_tdstRiffHeaderScratch FIL_g_stRiffHeaderScratch;
FIL_tdstRiffChunkScratch  FIL_g_stRiffChunkScratch;
#define FIL_g_aucRiffHeaderScratch ((char *)&FIL_g_stRiffHeaderScratch)
#define FIL_g_aucRiffTypeScratch   ((char *)FIL_g_stRiffHeaderScratch.aucType)
#define FIL_g_aucRiffChunkScratch  ((char *)&FIL_g_stRiffChunkScratch)

#include "FIL/FIL_Pub.h"

FIL_tdxHandleToFileInConcatFile FIL_g_hHandleToFileInConcatFile = NULL;

#define FIL_g_szSearchPathPrefix ("")

#pragma pack(push, 1)
typedef struct
{
    unsigned short usType;
    unsigned long  ulSize;
    unsigned long  ulReserved;
    unsigned long  ulOffBits;
} FIL_tdstPcBmpFileHeader;

typedef struct
{
    unsigned long  ulSize;
    long           lWidth;
    long           lHeight;
    unsigned short usPlanes;
    unsigned short usBitCount;
    unsigned long  ulCompression;
    unsigned long  ulSizeImage;
    unsigned long  ulXPelsPerMeter;
    unsigned long  ulYPelsPerMeter;
    unsigned long  ulClrUsed;
    unsigned long  ulClrImportant;
} FIL_tdstPcBmpInfoHeader;

typedef struct
{
    FIL_tdstPcBmpFileHeader stFileHeader;
    FIL_tdstPcBmpInfoHeader stInfoHeader;
} FIL_tdstPcBmpHeader;
#pragma pack(pop)

typedef struct
{
    FIL_tdstPcBmpHeader stHeader;
    unsigned char      *p_ucPixels;
} FIL_tdstPcBmp;
#include "FIL/Specif/PC_Ini.h"

void __cdecl fn_vDestroyConcatFileHandle(FIL_tdxHandleToConcatFile hConcatFile)
{
    unsigned long i;

    if (hConcatFile->d_szPathList != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfPath; ++i) {
            HMU_fn_vFree((void **)&hConcatFile->d_szPathList[i], 1);
        }
        HMU_fn_vFree((void **)&hConcatFile->d_szPathList, 1);
    }

    if (hConcatFile->d_stConcatFileElement != NULL) {
        for (i = 0; i < hConcatFile->ulNumberOfFile; ++i) {
            HMU_fn_vFree((void **)&hConcatFile->d_stConcatFileElement[i].p_szFileName, 1);
        }
        HMU_fn_vFree((void **)&hConcatFile->d_stConcatFileElement, 1);
    }

    HMU_fn_vFree((void **)&hConcatFile, 1);
}

unsigned char __cdecl FIL_fn_bSetConcatPathElement(FIL_tdxHandleToConcatFile hConcatFile,
                                                    unsigned long ulPathNumber,
                                                    char *p_szPathName)
{
    unsigned char bResult;

    bResult = 0;
    if (ulPathNumber < hConcatFile->ulNumberOfPath) {
        hConcatFile->d_szPathList[ulPathNumber] = (char *)HMU_fn_p_vMalloc(strlen(p_szPathName) + 1, 1);
        strcpy(hConcatFile->d_szPathList[ulPathNumber], p_szPathName);
        bResult = 1;
    }
    return bResult;
}

unsigned char __cdecl FIL_fn_bSetConcatFileElement(FIL_tdxHandleToConcatFile hConcatFile,
                                                    unsigned long ulFileNumber,
                                                    char *p_szFileName)
{
    unsigned char bResult;

    bResult = 0;
    if (ulFileNumber < hConcatFile->ulNumberOfFile) {
        hConcatFile->d_stConcatFileElement[ulFileNumber].p_szFileName = (char *)HMU_fn_p_vMalloc(strlen(p_szFileName) + 1, 1);
        strcpy(hConcatFile->d_stConcatFileElement[ulFileNumber].p_szFileName, p_szFileName);
        bResult = 1;
    }
    return bResult;
}

/* 0x0044A300 */
void __cdecl FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,
                                                  FIL_tdxHandleToConcatFile hConcatFile,
                                                  unsigned long ulIndex)
{
    FIL_tdstConcatFile *pConcatFile = (FIL_tdstConcatFile *)hConcatFile;
    FIL_tdstConcatFileElement *pEntry = &pConcatFile->d_stConcatFileElement[ulIndex];

    if (pEntry->lPathNumber == -1L) {
        strcpy(szCompleteFilename, pEntry->p_szFileName);
    } else {
        sprintf(szCompleteFilename, "%s\\%s",
                pConcatFile->d_szPathList[pEntry->lPathNumber],
                pEntry->p_szFileName);
    }
}

/* 0x0044A350 */
long __cdecl fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension)
{
    long lResult;
    long lScanEnd;
    long lPos;
    unsigned char ucNameLength;
    char szRecordName[260];

    lResult = -1;
    if ((s_fseek(pFile, 0, SEEK_SET) == 0) &&
        (s_fread(FIL_g_aucRiffHeaderScratch, 1, sizeof(FIL_g_stRiffHeaderScratch), pFile) == sizeof(FIL_g_stRiffHeaderScratch)) &&
        (strncmp(FIL_g_aucRiffHeaderScratch, "RIFF", 4) == 0) &&
        (strncmp(FIL_g_aucRiffTypeScratch, "AVI ", 4) == 0))
    {
        lScanEnd = (long)(FIL_g_stRiffHeaderScratch.ulPayloadSize + 8);
        ucNameLength = 0;
        lPos = s_ftell(pFile);
        while ((lPos != -1) && (lPos < lScanEnd))
        {
            if (s_fread(FIL_g_aucRiffChunkScratch, 1, 8, pFile) != 8)
                break;
            if ((strncmp(FIL_g_aucRiffChunkScratch, szExtension, 4) == 0) &&
                (s_fread(&ucNameLength, 1, 1, pFile) == 1) &&
                (s_fread(szRecordName, 1, ucNameLength, pFile) == ucNameLength) &&
                ((strlen(szSectionName) == 0) || (_stricmp(szRecordName, szSectionName) == 0)))
            {
                lResult = s_ftell(pFile);
                break;
            }
            if (s_fseek(pFile, (long)((FIL_g_stRiffChunkScratch.ulChunkSize & 1) + FIL_g_stRiffChunkScratch.ulChunkSize), SEEK_CUR) != 0)
                break;
            lPos = s_ftell(pFile);
        }
    }
    return lResult;
}

/* 0x0044A4F0 */
FILE * __cdecl fn_p_stExtendedFopenForCNTinAVI(char *szSectionAtPath, long *p_lOffset)
{
    char *pcAt;
    char *pcDot;
    FILE *pFile;
    long  lOffset;

    char szSection[260];
    char szFilePath[260];
    char szExtension[8];

    *p_lOffset = 0;

    pcAt = strrchr(szSectionAtPath, '@');
    if (pcAt != NULL) {

        strcpy(szFilePath, pcAt + 1);
        strcpy(szSection, szSectionAtPath);
        szSection[pcAt - szSectionAtPath] = '\0';

        pcDot = strrchr(szSection, '.');
        if (pcDot != NULL) {

            memset(szExtension, 0, 5);
            strncpy(szExtension, pcDot, 4);
            *pcDot = '\0';
        } else {

            memcpy(szExtension, ".CNT", 5);
        }
    } else {

        strcpy(szFilePath, szSectionAtPath);
        szSection[0] = '\0';
        memcpy(szExtension, ".CNT", 5);
    }

    _strupr(szSection);
    _strupr(szExtension);

    pFile = s_fopen(szFilePath, "rb");
    if (pFile != NULL) {
        lOffset = fn_lCheckForFileinAVI(pFile, szSection, szExtension);
        *p_lOffset = lOffset;
        if (lOffset == -1) {

            *p_lOffset = 0;
            rewind(pFile);
        }
    }
    return pFile;
}

/* 0x0044A630 */
FIL_tdxHandleToConcatFile __cdecl FIL_fn_vOpenConcatFile(char *p_szFilename)
{
    FILE               *pFile;
    long                lSectionBase;
    unsigned long       ulNumberOfPath;
    unsigned long       ulNumberOfFile;
    FIL_tdxHandleToConcatFile hConcatFile;
    unsigned char       ucComputedCheckSum;
    unsigned long       i, j;
    unsigned long       ulNameLen;
    char                szNameBuf[260];

    hConcatFile = NULL;
    lSectionBase = 0;
    pFile = fn_p_stExtendedFopenForCNTinAVI(p_szFilename, &lSectionBase);
    if (pFile != NULL)
    {
        s_fread(&ulNumberOfPath, 4, 1, pFile);
        s_fread(&ulNumberOfFile, 4, 1, pFile);
        hConcatFile = FIL_fn_hCreateConcatFileHandle(ulNumberOfPath, ulNumberOfFile);
        s_fread(&hConcatFile->bUseXorCode,   1, 1, pFile);
        s_fread(&hConcatFile->bUseCheckSum,  1, 1, pFile);
        hConcatFile->p_stFile = pFile;
        s_fread(&hConcatFile->ucPathXorCode, 1, 1, pFile);

        ucComputedCheckSum = 0;
        for (i = 0; i < hConcatFile->ulNumberOfPath; i++)
        {
            s_fread(&ulNameLen, 4, 1, pFile);
            s_fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode || hConcatFile->bUseCheckSum)
            {
                for (j = 0; j < ulNameLen; j++)
                {
                    if (hConcatFile->bUseXorCode)
                        szNameBuf[j] ^= hConcatFile->ucPathXorCode;
                    if (hConcatFile->bUseCheckSum)
                        ucComputedCheckSum += szNameBuf[j];
                }
            }
            FIL_fn_bSetConcatPathElement(hConcatFile, i, szNameBuf);
        }

        s_fread(&hConcatFile->ucPathCheckSum, 1, 1, pFile);

        if (hConcatFile->ucPathCheckSum != ucComputedCheckSum)
        {
            Erm_fn_ClearLastError(0);
            Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 4,
                                    (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, p_szFilename);
        }

        for (i = 0; i < hConcatFile->ulNumberOfFile; i++)
        {
            s_fread(&hConcatFile->d_stConcatFileElement[i].lPathNumber, 4, 1, pFile);
            s_fread(&ulNameLen, 4, 1, pFile);
            s_fread(szNameBuf, 1, ulNameLen, pFile);
            szNameBuf[ulNameLen] = '\0';
            if (hConcatFile->bUseXorCode)
            {
                for (j = 0; j < ulNameLen; j++)
                    szNameBuf[j] ^= hConcatFile->ucPathXorCode;
            }
            FIL_fn_bSetConcatFileElement(hConcatFile, i, szNameBuf);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulXorCode,    4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulCheckSum,   4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].lOffset,      4, 1, pFile);
            s_fread(&hConcatFile->d_stConcatFileElement[i].ulFileLength, 4, 1, pFile);
            hConcatFile->d_stConcatFileElement[i].lOffset += lSectionBase;
        }
    }
    return hConcatFile;
}

/* 0x0044A880 */
void __cdecl FIL_fn_vCloseConcatFile(FIL_tdxHandleToConcatFile *hConcatFile)
{
    if (*hConcatFile != NULL) {
        fclose(((FIL_tdstConcatFile *)*hConcatFile)->p_stFile);
        fn_vDestroyConcatFileHandle(*hConcatFile);
        *hConcatFile = NULL;
    }
}

FIL_tdxHandleToFileInConcatFile __cdecl FIL_fn_hOpenFileInConcatFile(
    FIL_tdxHandleToConcatFile hConcatFile,
    char *p_szPath,
    char *p_szFilename)
{
    unsigned char bFound;
    char *pcBasename;
    char *pcSlash;
    FIL_tdstFileInConcatFile *pHandle;
    unsigned long uLen;
    FILE *pFile;
    unsigned long ulIdx;
    char szCompleteName[260];

    pHandle = NULL;
    bFound  = 0;

    while ((pcSlash = strchr(p_szFilename, '/')) != NULL)
        *pcSlash = '\\';

    pcBasename = strrchr(p_szFilename, '\\');
    if (pcBasename == NULL)
        pcBasename = p_szFilename;
    else
        pcBasename++;

    if (hConcatFile != NULL)
    {
        for (ulIdx = 0; (ulIdx < hConcatFile->ulNumberOfFile) && !bFound; ulIdx++)
        {
            if (_stricmp(pcBasename, hConcatFile->d_stConcatFileElement[ulIdx].p_szFileName) == 0)
            {

                FIL_fn_vBuildConcatCompleteFileName(szCompleteName, hConcatFile, ulIdx);
                if (_stricmp(p_szFilename, szCompleteName) == 0)
                {
                    bFound  = 1;
                    pHandle = (FIL_tdstFileInConcatFile *)HMU_fn_p_vMalloc(sizeof(FIL_tdstFileInConcatFile), 1);
                    pHandle->bUseConcatFile   = 1;
                    pHandle->p_stFile         = hConcatFile->p_stFile;
                    pHandle->ulFileLength     = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    pHandle->ulFileActualSeek = hConcatFile->d_stConcatFileElement[ulIdx].lOffset;
                    pHandle->ulFileEndSeek    = hConcatFile->d_stConcatFileElement[ulIdx].lOffset + hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    if (hConcatFile->bUseXorCode == 0 && hConcatFile->bUseCheckSum == 0)
                    {
                        pHandle->ulFileXorCode  = 0;
                        pHandle->ulFileCheckSum = 0;
                    }
                    else
                    {
                        pHandle->ulFileXorCode  = hConcatFile->d_stConcatFileElement[ulIdx].ulXorCode;
                        pHandle->ulFileCheckSum = hConcatFile->d_stConcatFileElement[ulIdx].ulCheckSum;
                    }
                    pHandle->ulCacheCheckSum = 0;
                    if (hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength > 0x40000)
                    {
                        pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(0x40000, 1);
                        pHandle->ulCacheSize = 0x40000;
                    }
                    else
                    {
                        pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength, 1);
                        pHandle->ulCacheSize = hConcatFile->d_stConcatFileElement[ulIdx].ulFileLength;
                    }
                    pHandle->ulCacheSeek = pHandle->ulCacheSize;
                }
            }
        }
    }

    if (!bFound) {
        sprintf(szCompleteName, "%s\\%s", p_szPath, p_szFilename);
        uLen  = FIL_fn_ulGetFileSize(szCompleteName);
        pFile = fopen(szCompleteName, "rb");
        if (pFile != NULL) {
            pHandle = (FIL_tdstFileInConcatFile *)HMU_fn_p_vMalloc(sizeof(FIL_tdstFileInConcatFile), 1);
            pHandle->bUseConcatFile   = 0;
            pHandle->p_stFile         = pFile;
            pHandle->ulFileActualSeek = 0;
            pHandle->ulFileEndSeek    = uLen;
            pHandle->ulFileXorCode    = 0;
            pHandle->ulFileCheckSum   = 0;
            pHandle->ulCacheCheckSum  = 0;
            if (uLen > 0x40000)
            {
                pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(0x40000, 1);
                pHandle->ulCacheSize = 0x40000;
            }
            else
            {
                pHandle->p_ucCache   = (unsigned char *)HMU_fn_p_vMalloc(uLen, 1);
                pHandle->ulCacheSize = uLen;
            }
            pHandle->ulCacheSeek = pHandle->ulCacheSize;
        }
    }

    return pHandle;
}

unsigned long __cdecl FIL_vFillCacheFromFile(FIL_tdstFileInConcatFile *hHandleToFile)
{
    unsigned long ulBytesRead;
    unsigned long ulIdx;

    fseek(hHandleToFile->p_stFile, hHandleToFile->ulFileActualSeek, SEEK_SET);

    if (hHandleToFile->ulCacheSize + hHandleToFile->ulFileActualSeek > hHandleToFile->ulFileEndSeek)
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek, hHandleToFile->p_stFile);
    else
        ulBytesRead = fread(hHandleToFile->p_ucCache, 1, hHandleToFile->ulCacheSize, hHandleToFile->p_stFile);
    hHandleToFile->ulFileActualSeek += ulBytesRead;
    hHandleToFile->ulCacheSeek = 0;
    hHandleToFile->ulCacheSize = ulBytesRead;

    if (hHandleToFile->ulFileXorCode || hHandleToFile->ulFileCheckSum)
    {
        for (ulIdx = 0; ulIdx < (ulBytesRead >> 2); ulIdx++)
        {
            if (hHandleToFile->ulFileXorCode)
                ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx] ^= hHandleToFile->ulFileXorCode;
            if (hHandleToFile->ulFileCheckSum)
                hHandleToFile->ulCacheCheckSum += ((unsigned long *)hHandleToFile->p_ucCache)[ulIdx];
        }
    }
    return ulBytesRead;
}

void __cdecl FIL_fn_vCloseFileInConcatFile(FIL_tdxHandleToFileInConcatFile *hHandleToFile)
{

    if (((*hHandleToFile)->ulFileEndSeek == (*hHandleToFile)->ulFileActualSeek) &&
        ((*hHandleToFile)->ulFileCheckSum != 0) &&
        ((*hHandleToFile)->ulCacheCheckSum != (*hHandleToFile)->ulFileCheckSum)) {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 5,
                                (long)-1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }

    if ((*hHandleToFile)->bUseConcatFile == 0) {
        fclose((*hHandleToFile)->p_stFile);
    }

    if (hHandleToFile != NULL) {
        if ((*hHandleToFile)->p_ucCache != NULL) {
            HMU_fn_vFree((void **)&(*hHandleToFile)->p_ucCache, 1);
        }
        HMU_fn_vFree((void **)hHandleToFile, 1);
        *hHandleToFile = NULL;
    }
}

#define FIL_M_ulMin(a, b) (((a) <= (b)) ? (a) : (b))

long __cdecl FIL_fn_lReadFileInConcatFile(void *p_vBuffer, long lSize, long lNumber,
                                          FIL_tdxHandleToFileInConcatFile hHandleToFile)
{
    unsigned long ulBytesAsked;
    unsigned long ulBytesNeeded;
    long          lItemsRead;
    unsigned char *pOut;

    lItemsRead = 0;
    if (hHandleToFile != NULL)
    {
        ulBytesAsked = lSize * lNumber;
        if ((long)ulBytesAsked > 0)
        {

            ulBytesNeeded = FIL_M_ulMin(ulBytesAsked, hHandleToFile->ulFileEndSeek - hHandleToFile->ulFileActualSeek - hHandleToFile->ulCacheSeek + hHandleToFile->ulCacheSize);
            lItemsRead = (long)ulBytesNeeded / lSize;
            pOut = (unsigned char *)p_vBuffer;
            while (ulBytesNeeded)
            {
                if (ulBytesNeeded + hHandleToFile->ulCacheSeek <= hHandleToFile->ulCacheSize)
                {

                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, ulBytesNeeded);
                    hHandleToFile->ulCacheSeek += ulBytesNeeded;
                    pOut += ulBytesNeeded;
                    ulBytesNeeded = 0;
                }
                else if (hHandleToFile->ulCacheSeek < hHandleToFile->ulCacheSize)
                {

                    memcpy(pOut, hHandleToFile->p_ucCache + hHandleToFile->ulCacheSeek, hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek);
                    ulBytesNeeded -= hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    pOut += hHandleToFile->ulCacheSize - hHandleToFile->ulCacheSeek;
                    hHandleToFile->ulCacheSeek = hHandleToFile->ulCacheSize;
                }
                else
                    FIL_vFillCacheFromFile(hHandleToFile);
            }
        }
    }
    return lItemsRead;
}

void FUN_0044AD70(FIL_tdstGF *p_stGF)
{
    if (p_stGF->p_ucBitMap)
        HMU_fn_vFree(&p_stGF->p_ucBitMap, 1);
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->ucUnknown4 = 0;
    p_stGF->lUnknown10 = 0;
    p_stGF->lHeight = 0;
    p_stGF->lWidth = 0;
}

extern void FUN_0044B8B0(char *, char *, FIL_tdstGF *);
extern void FUN_0044ADA0(FIL_tdstGF *);

void FUN_0044B880(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FUN_0044B8B0(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0044ADA0(p_stGF);
}

extern void FUN_0044C330(char *, char *, FIL_tdstGF *);

void FUN_0044C300(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FUN_0044C330(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0044ADA0(p_stGF);
}

extern void FUN_0044CFD0(FIL_tdxHandleToConcatFile, char *, char *, FIL_tdstGF *);

void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FUN_0044CFD0(hConcatFile, p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0044ADA0(p_stGF);
}
