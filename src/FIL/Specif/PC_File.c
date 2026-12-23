#include "FIL/Specif/PC_File.h"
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

unsigned char g_stInternalGeneral;
#define FIL_g_aucRiffHeaderScratch ((char *)&FIL_g_stRiffHeaderScratch)
#define FIL_g_aucRiffTypeScratch   ((char *)FIL_g_stRiffHeaderScratch.aucType)
#define FIL_g_aucRiffChunkScratch  ((char *)&FIL_g_stRiffChunkScratch)

#include "FIL/FIL_Pub.h"

unsigned char g_ucFILModuleId = 0xFF;

#include "FIL/Specif/PC_Directory.h"
#include "FIL/Specif/PC_Directory.h"
#include <windows.h>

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

char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];
#include "FIL/Specif/PC_Ini.h"

FIL_tdxHandleToFileNameList FIL_fn_hSearchFile(char *_szFileName, unsigned long ulAttrib)
{
    FIL_tdxHandleToFileNameList hFileNameList;

    hFileNameList = (FIL_tdxHandleToFileNameList)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameList_), 1);
    LST2_M_DynamicInitAnchor(&hFileNameList->hFileNameListAnchor);

    FIL_PC_fn_vSearchOneDirectory(hFileNameList, _szFileName, ulAttrib);
    return hFileNameList;
}

extern void FUN_0044D740(FIL_tdxHandleToFileNameList, char *, char *, unsigned long);

FIL_tdxHandleToFileNameList FUN_0044D1F0(char *_szFileName, unsigned long ulAttrib)
{
    FIL_tdxHandleToFileNameList hFileNameList;

    hFileNameList = (FIL_tdxHandleToFileNameList)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameList_), 1);
    LST2_M_DynamicInitAnchor(&hFileNameList->hFileNameListAnchor);
    FUN_0044D740(hFileNameList, "", _szFileName, ulAttrib);
    return hFileNameList;
}

void FUN_0044D230(char *_szFileName, unsigned long ulAttrib, FIL_tdxHandleToFileNameList hFileNameList)
{
    FUN_0044D740(hFileNameList, "", _szFileName, ulAttrib);
}

void FIL_fn_vDestroySearchedFile(FIL_tdxHandleToFileNameList _hFileNameList)
{
    FIL_tdxHandleToFileNameListElement hElement, hNextElement;
    long i;

    LST2_M_DynamicForEachMovingElementOf(&_hFileNameList->hFileNameListAnchor, hElement, hNextElement, i)
    {
        FIL_fn_vDestroyOnElementInFileNameList(hElement);
    }
    HMU_fn_vFree(&_hFileNameList, 1);
}

void __cdecl FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement)
{
    LST2_M_DynamicIsolate(hFileNameListElement);

    HMU_fn_vFree((void **)&hFileNameListElement->szFileName, 1);
    HMU_fn_vFree((void **)&hFileNameListElement, 1);
}

/* 0x0050CA20 */
void __cdecl fn_vSetEngineDLLPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(1), szDirectory);
}

char *fn_szGetEngineDLLPath(void)
{
    return FIL_PATH_BUFFER(1);
}

void fn_vSetGameDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(0), szDirectory);
    _strlwr(FIL_PATH_BUFFER(0));
}

char *fn_szGetGameDataPath(void)
{
    return FIL_PATH_BUFFER(0);
}

void fn_vSetSaveGameDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(2), szDirectory);
}

char *FUN_0050cab0(void)
{
    static char szDefaultSaveDir[260];
    static char szSaveDir[260];
    char szIniFile[260];

    if (szDefaultSaveDir[0] == 0)
        strcpy(szDefaultSaveDir, "SaveGame");
    GetWindowsDirectory(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileString("RaymanM", "SaveDir", szDefaultSaveDir, szSaveDir, sizeof(szSaveDir), szIniFile);
    return szSaveDir;
}

char FIL_g_szVideosPath[260];

void FUN_0050CB60(char *p_szPath)
{
    strcpy(FIL_g_szVideosPath, p_szPath);
}

char *FUN_0050CB80(void)
{
    return FIL_g_szVideosPath;
}

void fn_vSetWorldDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(3), szDirectory);
}

void fn_vSetLevelsDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(4), szDirectory);
}

char *fn_szGetLevelsDataPath(void)
{
    return FIL_PATH_BUFFER(4);
}

void fn_vSetVignettesDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(8), szDirectory);
}

char *fn_szGetVignettesDataPath(void)
{
    return FIL_PATH_BUFFER(8);
}

void fn_vSetOptionsDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(9), szDirectory);
}

/* 0x0050CC30 */
void fn_vComputeTempDataPath(void)
{
    char  *szTemp = FIL_PATH_BUFFER(10);
    size_t ulLen;

    FIL_PC_M_ulGetTempPath(FIL_PATH_BUFFER_SIZE, szTemp);

    if (szTemp[strlen(szTemp) - 1] == '\\' || szTemp[strlen(szTemp) - 1] == '/')
        szTemp[strlen(szTemp) - 1] = '\0';
}

/* 0x0044D1A0 */
void FIL_fn_vFirstInit(void)
{
    if (g_ucFILModuleId == C_ucModuleNotInitialized)
        g_ucFILModuleId = Erm_fn_ucInitErrMsg();
    g_stInternalGeneral = 0xff;
}

/* 0x0044D320 */
unsigned char __cdecl FIL_fn_bIsFileExist(char *_szFileName)
{
    FILE *p_stFile;
    unsigned char bExists;

    bExists = 0;
    p_stFile = fopen(_szFileName, "rb");
    if (p_stFile != NULL) {
        fclose(p_stFile);
        bExists = 1;
    }
    return bExists;
}

/* 0x0044D350 */
unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName)
{
    char *pcPath;
    char *pcVar;
    char cSavedChar2;
    char cSavedChar3;
    unsigned char bResult = 1;
    char szFullPath[260];
    char szSavedCwd[260];

    while (strchr(_p_szStartPath, '/') != NULL) {
        *strchr(_p_szStartPath, '/') = '\\';
    }
    while (strchr(_p_szFileName, '/') != NULL) {
        *strchr(_p_szFileName, '/') = '\\';
    }

#if defined(RAYMAN2_USER_FOLDER)

    if ((_p_szFileName[0] == '\\') || ((_p_szFileName[0] != '\0') && (_p_szFileName[1] == ':'))) {
        strcpy(szFullPath, _p_szFileName);
    } else
#endif
    if ((_p_szStartPath[strlen(_p_szStartPath) - 1] == '\\') || (_p_szStartPath[0] == '\0')) {
        sprintf(szFullPath, "%s%s", _p_szStartPath, _p_szFileName);
    } else {
        sprintf(szFullPath, "%s\\%s", _p_szStartPath, _p_szFileName);
    }

    pcPath = strrchr(szFullPath, '\\');
    *pcPath = '\0';

    if (_access(szFullPath, 0) == -1) {

    *pcPath = '\\';
    pcPath = szFullPath;
    _getcwd(szSavedCwd, sizeof(szSavedCwd));

    if ((pcPath[0] != '\0') && (pcPath[1] == ':')) {
        cSavedChar2 = pcPath[2];
        pcPath[2] = '\\';
        cSavedChar3 = pcPath[3];
        pcPath[3] = '\0';
        if (_chdir(pcPath) == -1)
            bResult = 0;
        pcPath[2] = cSavedChar2;
        pcPath[3] = cSavedChar3;
    }

    while (bResult && (pcVar = strchr(pcPath, '\\')) != NULL) {
        *pcVar = '\0';
        if (*pcPath != '\0') {
            if (_chdir(pcPath) == -1) {
                _mkdir(pcPath);
                if (_chdir(pcPath) == -1) {
                    bResult = 0;
                }
            }

            pcPath += strlen(pcPath) + 1;
            *pcVar = '\\';
        } else {

            _chdir("\\");
#if defined(RAYMAN2_USER_FOLDER)

            *pcVar = '\\';
            pcPath = pcVar + 1;
#endif
        }
    }

    if (_chdir(szSavedCwd) == -1) {
        bResult = 0;
    }
    }

    return bResult;
}

/* 0x0044D530 */
unsigned long __cdecl FIL_fn_ulGetFileSize(char *szFileName)
{
    int iHandle;
    long lLength = 0;

    iHandle = _open(szFileName, _O_BINARY, _S_IREAD);
    if (iHandle != -1) {
        lLength = _filelength(iHandle);
        _close(iHandle);
    }

    return (unsigned long)lLength;
}
