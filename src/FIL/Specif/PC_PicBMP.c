#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include <stdio.h>
#include <string.h>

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

typedef struct tdstUnknown0044B760_
{
    FIL_tdstPcBmpHeader stHeader;
    unsigned char *p_ucBitMap;
} tdstUnknown0044B760;

void FUN_0044B760(char *p_szFileName, FIL_tdstGF *p_stGF)
{
    tdstUnknown0044B760 stBmp;
    FILE *p_stFile;
    long x, y;

    stBmp.stHeader.stFileHeader.usType = 0x4D42;
    stBmp.stHeader.stFileHeader.ulSize = p_stGF->ucBytesPerPixel * p_stGF->lWidth * p_stGF->lHeight + sizeof(FIL_tdstPcBmpHeader);
    stBmp.stHeader.stFileHeader.ulReserved = 0;
    stBmp.stHeader.stFileHeader.ulOffBits = sizeof(FIL_tdstPcBmpHeader);
    stBmp.stHeader.stInfoHeader.ulSize = sizeof(FIL_tdstPcBmpInfoHeader);
    stBmp.stHeader.stInfoHeader.lWidth = p_stGF->lWidth;
    stBmp.stHeader.stInfoHeader.lHeight = p_stGF->lHeight;
    stBmp.stHeader.stInfoHeader.usPlanes = 1;
    stBmp.stHeader.stInfoHeader.usBitCount = p_stGF->ucBytesPerPixel * 8;
    stBmp.stHeader.stInfoHeader.ulCompression = 0;
    stBmp.stHeader.stInfoHeader.ulSizeImage = p_stGF->ucBytesPerPixel * p_stGF->lWidth * p_stGF->lHeight;
    stBmp.stHeader.stInfoHeader.ulXPelsPerMeter = 0;
    stBmp.stHeader.stInfoHeader.ulYPelsPerMeter = 0;
    stBmp.stHeader.stInfoHeader.ulClrUsed = 0;
    stBmp.stHeader.stInfoHeader.ulClrImportant = 0;
    stBmp.p_ucBitMap = p_stGF->p_ucBitMap;
    FIL_fn_bValidatePath("", p_szFileName);
    p_stFile = fopen(p_szFileName, "wb");
    if (p_stFile)
    {
        fwrite(&stBmp.stHeader.stFileHeader, sizeof(FIL_tdstPcBmpFileHeader), 1, p_stFile);
        fwrite(&stBmp.stHeader.stInfoHeader, sizeof(FIL_tdstPcBmpInfoHeader), 1, p_stFile);
        for (y = p_stGF->lHeight - 1; y >= 0; y--)
            for (x = 0; x < p_stGF->lWidth; x++)
                fwrite(&stBmp.p_ucBitMap[(y * p_stGF->lWidth + x) * p_stGF->ucBytesPerPixel], 1, p_stGF->ucBytesPerPixel, p_stFile);
        fclose(p_stFile);
    }
}

extern void FUN_0044B8B0(char *, char *, FIL_tdstGF *);

void FUN_0044B880(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FUN_0044B8B0(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0044ADA0(p_stGF);
}

void FUN_0044B8B0(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    tdstUnknown0044B760 stBmp;
    FIL_tdstMemFile stFile;
    unsigned long ulPaletteSize;

    if (p_szFileName)
    {
        if (p_szPath && *p_szPath)
            sprintf(szFileName, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szFileName, "%s", p_szFileName);
        FUN_0044DAD0(&stFile, szFileName, "rb", 0);
    }
    else
        FUN_0044DAD0(&stFile, p_szPath, "", 1);
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucUnknown4 = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->lWidth = 0;
    p_stGF->lHeight = 0;
    p_stGF->lUnknown10 = 0;
    if (stFile.p_vCurrent)
    {
        FUN_0044DB30(&stBmp.stHeader.stFileHeader, sizeof(FIL_tdstPcBmpFileHeader), 1, &stFile);
        FUN_0044DB30(&stBmp.stHeader.stInfoHeader, sizeof(FIL_tdstPcBmpInfoHeader), 1, &stFile);
        if (stBmp.stHeader.stFileHeader.usType != 0x4D42 || stBmp.stHeader.stInfoHeader.usPlanes != 1
            || (stBmp.stHeader.stInfoHeader.usBitCount != 24 && stBmp.stHeader.stInfoHeader.usBitCount != 8)
            || stBmp.stHeader.stInfoHeader.ulCompression != 0)
        {
            FUN_0044DB10(&stFile);
            return;
        }
        {
            p_stGF->ucBytesPerPixel = stBmp.stHeader.stInfoHeader.usBitCount >> 3;
            p_stGF->lWidth = stBmp.stHeader.stInfoHeader.lWidth;
            p_stGF->lHeight = stBmp.stHeader.stInfoHeader.lHeight;
            if (stBmp.stHeader.stInfoHeader.usBitCount == 8)
            {
                p_stGF->lUnknown10 = 8;
                ulPaletteSize = 0x400;
            }
            else
            {
                if (stBmp.stHeader.stInfoHeader.usBitCount == 24)
                    p_stGF->lUnknown10 = 0x378;
                ulPaletteSize = 0;
            }
            stBmp.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->lHeight * p_stGF->lWidth + ulPaletteSize, 1);
            p_stGF->p_ucBitMap = stBmp.p_ucBitMap;
            FUN_0044DB30(stBmp.p_ucBitMap, 1, p_stGF->ucBytesPerPixel * p_stGF->lWidth * p_stGF->lHeight + ulPaletteSize, &stFile);
        }
        FUN_0044DB10(&stFile);
    }
}
