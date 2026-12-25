#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include <stdio.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct tdstUnknown0044C330_
{
    unsigned char ucIdLength;
    unsigned char ucColorMapType;
    unsigned char ucImageType;
    unsigned short uwColorMapStart;
    unsigned short uwColorMapLength;
    unsigned char ucColorMapDepth;
    unsigned short uwXOrigin;
    unsigned short uwYOrigin;
    unsigned short uwWidth;
    unsigned short uwHeight;
    unsigned char ucPixelDepth;
    unsigned char ucDescriptor;
} tdstUnknown0044C330;
#pragma pack(pop)
typedef struct tdstUnknown0044C3B0_
{
    tdstUnknown0044C330 stHeader;
    unsigned char *p_ucUnknown14;
    unsigned char *p_ucPalette;
    unsigned char *p_ucBitMap;
} tdstUnknown0044C3B0;
extern unsigned char g_ucFILModuleId;
extern unsigned char g_stInternalGeneral;

extern void FUN_0044C330(char *, char *, FIL_tdstGF *);

void FUN_0044C300(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FUN_0044C330(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FUN_0044ADA0(p_stGF);
}

void FUN_0044C330(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    FIL_tdstMemFile stFile;
    tdstUnknown0044C3B0 stTGA;
    unsigned long i, j;
    unsigned char ucCount;
    unsigned char a4_ucPixel[4];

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
    stTGA.p_ucBitMap = NULL;
    if (stFile.p_vCurrent)
    {
        FUN_0044DB30(&stTGA.stHeader, sizeof(stTGA.stHeader), 1, &stFile);
        if ((stTGA.stHeader.ucPixelDepth == 24 && stTGA.stHeader.ucDescriptor == 0) || (stTGA.stHeader.ucPixelDepth == 32 && (stTGA.stHeader.ucDescriptor == 0 || stTGA.stHeader.ucDescriptor == 8)) || (stTGA.stHeader.ucPixelDepth == 8 && (stTGA.stHeader.ucDescriptor == 0 || stTGA.stHeader.ucDescriptor == 8)))
        {
            if (stTGA.stHeader.ucImageType == 1 || stTGA.stHeader.ucImageType == 2 || stTGA.stHeader.ucImageType == 3 || stTGA.stHeader.ucImageType == 10)
            {
        p_stGF->ucBytesPerPixel = stTGA.stHeader.ucPixelDepth >> 3;
        p_stGF->lWidth = stTGA.stHeader.uwWidth;
        p_stGF->lHeight = stTGA.stHeader.uwHeight;
        if (stTGA.stHeader.ucPixelDepth == 8)
            p_stGF->lUnknown10 = 8;
        else if (stTGA.stHeader.ucPixelDepth == 24)
            p_stGF->lUnknown10 = 0x378;
        else if (stTGA.stHeader.ucPixelDepth == 32)
            p_stGF->lUnknown10 = 0x22B8;
        if (stTGA.stHeader.ucImageType == 1)
        {
            if (stTGA.stHeader.ucPixelDepth == 8 && stTGA.stHeader.ucColorMapDepth == 24)
            {
                stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->lHeight * p_stGF->lWidth + stTGA.stHeader.uwColorMapLength * 4, 1);
                FUN_0044DBD0(&stFile, stTGA.stHeader.ucIdLength + 18);
                stTGA.p_ucPalette = (unsigned char *)HMU_fn_p_vMalloc(stTGA.stHeader.uwColorMapLength * stTGA.stHeader.ucColorMapDepth / 8, 1);
                FUN_0044DB30(stTGA.p_ucPalette, stTGA.stHeader.ucColorMapDepth >> 3, stTGA.stHeader.uwColorMapLength, &stFile);
                for (i = 0; i < stTGA.stHeader.uwColorMapLength; i++)
                {
                    stTGA.p_ucBitMap[i * 4] = stTGA.p_ucPalette[i * stTGA.stHeader.ucColorMapDepth / 8];
                    stTGA.p_ucBitMap[i * 4 + 1] = stTGA.p_ucPalette[i * stTGA.stHeader.ucColorMapDepth / 8 + 1];
                    stTGA.p_ucBitMap[i * 4 + 2] = stTGA.p_ucPalette[i * stTGA.stHeader.ucColorMapDepth / 8 + 2];
                    stTGA.p_ucBitMap[i * 4 + 3] = 0;
                }
                FUN_0044DB30(stTGA.p_ucBitMap + stTGA.stHeader.uwColorMapLength * 4, p_stGF->ucBytesPerPixel, p_stGF->lWidth * p_stGF->lHeight, &stFile);
                HMU_fn_vFree(&stTGA.p_ucPalette, 1);
            }
            else
            {
                Erm_fn_v_UpdateLastError(6, g_ucFILModuleId, 0, 9, -1, g_stInternalGeneral, 0, szFileName);
                Erm_fn_ClearLastError(0);
                p_stGF->p_ucBitMap = NULL;
                p_stGF->ucUnknown4 = 0;
                p_stGF->ucBytesPerPixel = 0;
                p_stGF->lWidth = 0;
                p_stGF->lHeight = 0;
                p_stGF->lUnknown10 = 0;
                stTGA.p_ucBitMap = NULL;
            }
        }
        else if (stTGA.stHeader.ucImageType == 2)
        {
            stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->lHeight * p_stGF->lWidth, 1);
            FUN_0044DBD0(&stFile, stTGA.stHeader.ucIdLength + stTGA.stHeader.uwColorMapLength + 18);
            FUN_0044DB30(stTGA.p_ucBitMap, p_stGF->ucBytesPerPixel, p_stGF->lWidth * p_stGF->lHeight, &stFile);
        }
        else if (stTGA.stHeader.ucImageType == 3)
        {
            p_stGF->ucBytesPerPixel = 3;
            stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->lHeight * p_stGF->lWidth * 3, 1);
            FUN_0044DBD0(&stFile, stTGA.stHeader.ucIdLength + stTGA.stHeader.uwColorMapLength + 18);
            for (i = 0; i < (unsigned long)(p_stGF->lWidth * p_stGF->lHeight); i++)
            {
                FUN_0044DB30(&ucCount, 1, 1, &stFile);
                memset(stTGA.p_ucBitMap + i * p_stGF->ucBytesPerPixel, ucCount, p_stGF->ucBytesPerPixel);
            }
        }
        else if (stTGA.stHeader.ucImageType == 10)
        {
            stTGA.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->lHeight * p_stGF->lWidth, 1);
            FUN_0044DBD0(&stFile, stTGA.stHeader.ucIdLength + stTGA.stHeader.uwColorMapLength + 18);
            i = 0;
            while (i < (unsigned long)(p_stGF->lWidth * p_stGF->lHeight))
            {
                FUN_0044DB30(&ucCount, 1, 1, &stFile);
                if (ucCount & 0x80)
                {
                    ucCount = (ucCount & 0x7F) + 1;
                    FUN_0044DB30(a4_ucPixel, 1, p_stGF->ucBytesPerPixel, &stFile);
                    for (j = 0; j < ucCount; j++)
                    {
                        memcpy(stTGA.p_ucBitMap + i * p_stGF->ucBytesPerPixel, a4_ucPixel, p_stGF->ucBytesPerPixel);
                        i++;
                    }
                }
                else
                {
                    ucCount = (ucCount & 0x7F) + 1;
                    for (j = 0; j < ucCount; j++)
                    {
                        FUN_0044DB30(a4_ucPixel, 1, p_stGF->ucBytesPerPixel, &stFile);
                        memcpy(stTGA.p_ucBitMap + i * p_stGF->ucBytesPerPixel, a4_ucPixel, p_stGF->ucBytesPerPixel);
                        i++;
                    }
                }
            }
        }
        FUN_0044DB10(&stFile);
        p_stGF->p_ucBitMap = stTGA.p_ucBitMap;
            }
        }
    }
}
