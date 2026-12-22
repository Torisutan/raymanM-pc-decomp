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

/* 0x0050CA20 */
void __cdecl fn_vSetEngineDLLPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(1), szDirectory);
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
