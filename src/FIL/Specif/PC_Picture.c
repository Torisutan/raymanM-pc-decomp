#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include <stdio.h>
#include <string.h>

unsigned long FUN_0044AD20(FIL_tdstGF *p_stGF)
{
    unsigned long ulWidth, ulHeight, ulSize;
    unsigned long i;

    ulWidth = p_stGF->lWidth;
    ulHeight = p_stGF->lHeight;
    ulSize = ulHeight * ulWidth;
    if (ulWidth != 1)
        ulWidth >>= 1;
    if (ulHeight != 1)
        ulHeight >>= 1;
    for (i = 1; i < p_stGF->ucUnknown4; i++)
    {
        ulSize += ulHeight * ulWidth;
        if (ulWidth != 1)
            ulWidth >>= 1;
        if (ulHeight != 1)
            ulHeight >>= 1;
    }
    return ulSize;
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

void FUN_0044ADA0(FIL_tdstGF *p_stGF)
{
    unsigned long ulWidth, ulHeight, ulNbLevels, i, y;
    unsigned char *p_ucBitMap;
    unsigned char *p_ucLine;

    ulWidth = p_stGF->lWidth;
    ulHeight = p_stGF->lHeight;
    p_ucLine = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * ulWidth, 1);
    p_ucBitMap = p_stGF->p_ucBitMap;
    if (p_stGF->ucBytesPerPixel == 1)
        p_ucBitMap += 0x400;
    ulNbLevels = p_stGF->ucUnknown4 ? p_stGF->ucUnknown4 : 1;
    for (i = 0; i < ulNbLevels; i++)
    {
        for (y = 0; y < ulHeight / 2; y++)
        {
            memcpy(p_ucLine, p_ucBitMap + y * p_stGF->ucBytesPerPixel * ulWidth, p_stGF->ucBytesPerPixel * ulWidth);
            memcpy(p_ucBitMap + y * p_stGF->ucBytesPerPixel * ulWidth, p_ucBitMap + (ulHeight - 1 - y) * p_stGF->ucBytesPerPixel * ulWidth, p_stGF->ucBytesPerPixel * ulWidth);
            memcpy(p_ucBitMap + (ulHeight - 1 - y) * p_stGF->ucBytesPerPixel * ulWidth, p_ucLine, p_stGF->ucBytesPerPixel * ulWidth);
        }
        p_ucBitMap += p_stGF->ucBytesPerPixel * ulHeight * ulWidth;
        if (ulWidth != 1)
            ulWidth >>= 1;
        if (ulHeight != 1)
            ulHeight >>= 1;
    }
    HMU_fn_vFree(&p_ucLine, 1);
}

void FUN_0044AF00(FIL_tdstGF *p_stGF)
{
    unsigned long i;
    unsigned char ucTemp;

    if (p_stGF->ucBytesPerPixel == 3)
    {
        for (i = 0; i < (unsigned long)(p_stGF->lWidth * p_stGF->lHeight); i++)
        {
            ucTemp = p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel];
            p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel] = p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel + 2];
            p_stGF->p_ucBitMap[i * p_stGF->ucBytesPerPixel + 2] = ucTemp;
        }
    }
}

void FUN_0044AF50(tdstUnknown0044AF50 *p_stDst, tdstUnknown0044AF50 *p_stSrc)
{
    if (p_stDst->lType == p_stSrc->lType)
    {
        switch (p_stDst->lType)
        {
        case 0:
            p_stDst->u.stInt.ulB += p_stSrc->u.stInt.ulB;
            p_stDst->u.stInt.ulG += p_stSrc->u.stInt.ulG;
            p_stDst->u.stInt.ulR += p_stSrc->u.stInt.ulR;
            p_stDst->u.stInt.ulA += p_stSrc->u.stInt.ulA;
            break;
        case 1:
            p_stDst->u.stFloat.fR += p_stSrc->u.stFloat.fR;
            p_stDst->u.stFloat.fG += p_stSrc->u.stFloat.fG;
            p_stDst->u.stFloat.fB += p_stSrc->u.stFloat.fB;
            p_stDst->u.stFloat.fA += p_stSrc->u.stFloat.fA;
            break;
        }
    }
}

void FUN_0044AFC0(tdstUnknown0044AF50 *p_stColor, float fDiv)
{
    float fInv;

    switch (p_stColor->lType)
    {
    case 0:
        fInv = 1.0f / fDiv;
        p_stColor->u.stInt.ulB = (unsigned long)(p_stColor->u.stInt.ulB * fInv);
        p_stColor->u.stInt.ulG = (unsigned long)(p_stColor->u.stInt.ulG * fInv);
        p_stColor->u.stInt.ulR = (unsigned long)(p_stColor->u.stInt.ulR * fInv);
        p_stColor->u.stInt.ulA = (unsigned long)(p_stColor->u.stInt.ulA * fInv);
        break;
    case 1:
        fInv = 1.0f / fDiv;
        p_stColor->u.stFloat.fR *= fInv;
        p_stColor->u.stFloat.fG *= fInv;
        p_stColor->u.stFloat.fB *= fInv;
        p_stColor->u.stFloat.fA *= fInv;
        break;
    }
}

void FUN_0044B080(FIL_tdstGF *p_stDst, FIL_tdstGF *p_stSrc, long lFormat)
{
    unsigned long ulWidth, ulHeight;
    unsigned char *p_ucDst, *p_ucSrc, *p_ucEnd;
    unsigned long *p_ulDst, *p_ulSrc, *p_ulEnd, ulAlpha;
    unsigned short *p_uwDst, *p_uwSrc, *p_uwEnd;
    tdstUnknown0044AF50 stColor1, stColor2;

    ulWidth = (unsigned long)p_stSrc->lWidth >> 1;
    ulHeight = p_stSrc->lHeight;
    if ((unsigned long)p_stSrc->lWidth <= 1)
    {
        p_stDst->ucBytesPerPixel = p_stSrc->ucBytesPerPixel;
        p_stDst->lUnknown10 = p_stSrc->lUnknown10;
        p_stDst->lHeight = p_stSrc->lHeight;
        p_stDst->lWidth = p_stSrc->lWidth;
        p_stDst->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDst->ucBytesPerPixel * p_stDst->lHeight * p_stDst->lWidth, 1);
        memcpy(p_stDst->p_ucBitMap, p_stSrc->p_ucBitMap, p_stSrc->ucBytesPerPixel * p_stSrc->lHeight * p_stSrc->lWidth);
        return;
    }
    p_stDst->ucBytesPerPixel = p_stSrc->ucBytesPerPixel;
    p_stDst->lUnknown10 = p_stSrc->lUnknown10;
    p_stDst->lHeight = p_stSrc->lHeight;
    p_stDst->lWidth = (unsigned long)p_stSrc->lWidth >> 1;
    p_stDst->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDst->ucBytesPerPixel * p_stDst->lHeight * p_stDst->lWidth, 1);
    p_ulSrc = (unsigned long *)p_stSrc->p_ucBitMap;
    p_ulDst = (unsigned long *)p_stDst->p_ucBitMap;
    p_ulEnd = p_ulDst + ulWidth * ulHeight;
    p_uwSrc = (unsigned short *)p_ulSrc;
    p_uwDst = (unsigned short *)p_ulDst;
    p_uwEnd = p_uwDst + ulWidth * ulHeight;
    p_ucSrc = (unsigned char *)p_ulSrc;
    p_ucDst = (unsigned char *)p_ulDst;
    p_ucEnd = p_ucDst + p_stSrc->ucBytesPerPixel * ulHeight * ulWidth;
    if (p_stSrc->lUnknown10 == 0x378)
    {
        while (p_ucDst < p_ucEnd)
        {
            stColor1.lType = 0;
            stColor1.u.stInt.ulB = p_ucSrc[0];
            stColor1.u.stInt.ulG = p_ucSrc[1];
            stColor1.u.stInt.ulR = p_ucSrc[2];
            stColor1.u.stInt.ulA = 0;
            stColor2.lType = 0;
            stColor2.u.stInt.ulB = p_ucSrc[3];
            stColor2.u.stInt.ulG = p_ucSrc[4];
            stColor2.u.stInt.ulR = p_ucSrc[5];
            stColor2.u.stInt.ulA = 0;
            FUN_0044AF50(&stColor1, &stColor2);
            FUN_0044AFC0(&stColor1, 2.0f);
            p_ucDst[0] = (unsigned char)stColor1.u.stInt.ulB;
            p_ucDst[1] = (unsigned char)stColor1.u.stInt.ulG;
            p_ucDst[2] = (unsigned char)stColor1.u.stInt.ulR;
            p_ucDst += 3;
            p_ucSrc += 6;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x22B8)
    {
        while (p_ulDst < p_ulEnd)
        {
            if (lFormat == 0x613)
            {
                ulAlpha = ((p_ulSrc[0] & 0xFF000000) == 0xFF000000 && (p_ulSrc[1] & 0xFF000000) == 0xFF000000) ? 0xFF000000 : 0;
                *p_ulDst = (((p_ulSrc[1] >> 1) & 0x7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F)) | ulAlpha;
            }
            else
                *p_ulDst = ((p_ulSrc[1] >> 1) & 0x7F7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F7F);
            p_ulDst++;
            p_ulSrc += 2;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x235)
    {
        while (p_uwDst < p_uwEnd)
        {
            *p_uwDst = ((p_uwSrc[1] >> 1) & 0x7BEF) + ((p_uwSrc[0] >> 1) & 0x7BEF);
            p_uwDst++;
            p_uwSrc += 2;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x115C)
    {
        while (p_uwDst < p_uwEnd)
        {
            *p_uwDst = ((p_uwSrc[1] >> 1) & 0x7777) + ((p_uwSrc[0] >> 1) & 0x7777);
            p_uwDst++;
            p_uwSrc += 2;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x613)
    {
        while (p_uwDst < p_uwEnd)
        {
            *p_uwDst = (((p_uwSrc[1] >> 1) & 0x3DEF) + ((p_uwSrc[0] >> 1) & 0x3DEF)) | (p_uwSrc[0] & p_uwSrc[1] & 0x8000);
            p_uwDst++;
            p_uwSrc += 2;
        }
    }
}

void FUN_0044B370(FIL_tdstGF *p_stDst, FIL_tdstGF *p_stSrc, long lFormat)
{
    unsigned long ulWidth, ulHeight;
    long x, y;
    unsigned char *p_ucDst, *p_ucSrc;
    unsigned long *p_ulDst, *p_ulSrc, ulAlpha;
    unsigned short *p_uwDst, *p_uwSrc;
    tdstUnknown0044AF50 stColor1, stColor2;

    ulWidth = p_stSrc->lWidth;
    ulHeight = (unsigned long)p_stSrc->lHeight >> 1;
    if ((unsigned long)p_stSrc->lHeight <= 1)
    {
        p_stDst->ucBytesPerPixel = p_stSrc->ucBytesPerPixel;
        p_stDst->lUnknown10 = p_stSrc->lUnknown10;
        p_stDst->lHeight = p_stSrc->lHeight;
        p_stDst->lWidth = p_stSrc->lWidth;
        p_stDst->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDst->ucBytesPerPixel * p_stDst->lHeight * p_stDst->lWidth, 1);
        memcpy(p_stDst->p_ucBitMap, p_stSrc->p_ucBitMap, p_stSrc->ucBytesPerPixel * p_stSrc->lHeight * p_stSrc->lWidth);
        return;
    }
    p_stDst->ucBytesPerPixel = p_stSrc->ucBytesPerPixel;
    p_stDst->lUnknown10 = p_stSrc->lUnknown10;
    p_stDst->lHeight = (unsigned long)p_stSrc->lHeight >> 1;
    p_stDst->lWidth = p_stSrc->lWidth;
    p_stDst->p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stDst->ucBytesPerPixel * p_stDst->lHeight * p_stDst->lWidth, 1);
    p_ulSrc = (unsigned long *)p_stSrc->p_ucBitMap;
    p_ulDst = (unsigned long *)p_stDst->p_ucBitMap;
    p_uwSrc = (unsigned short *)p_ulSrc;
    p_uwDst = (unsigned short *)p_ulDst;
    p_ucSrc = (unsigned char *)p_ulSrc;
    p_ucDst = (unsigned char *)p_ulDst;
    if (p_stSrc->lUnknown10 == 0x378)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                stColor1.lType = 0;
                stColor1.u.stInt.ulB = p_ucSrc[0];
                stColor1.u.stInt.ulG = p_ucSrc[1];
                stColor1.u.stInt.ulR = p_ucSrc[2];
                stColor1.u.stInt.ulA = 0;
                stColor2.lType = 0;
                stColor2.u.stInt.ulB = p_ucSrc[p_stSrc->lWidth * 3];
                stColor2.u.stInt.ulG = p_ucSrc[p_stSrc->lWidth * 3 + 1];
                stColor2.u.stInt.ulR = p_ucSrc[p_stSrc->lWidth * 3 + 2];
                stColor2.u.stInt.ulA = 0;
                FUN_0044AF50(&stColor1, &stColor2);
                FUN_0044AFC0(&stColor1, 2.0f);
                p_ucDst[0] = (unsigned char)stColor1.u.stInt.ulB;
                p_ucDst[1] = (unsigned char)stColor1.u.stInt.ulG;
                p_ucDst[2] = (unsigned char)stColor1.u.stInt.ulR;
                p_ucDst += 3;
                p_ucSrc += 3;
            }
            p_ucSrc += p_stSrc->lWidth * 3;
        }
    }
    if (p_stSrc->lUnknown10 == 0x22B8)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                if (lFormat == 0x613)
                {
                    ulAlpha = ((p_ulSrc[0] & 0xFF000000) == 0xFF000000 && (p_ulSrc[p_stSrc->lWidth] & 0xFF000000) == 0xFF000000) ? 0xFF000000 : 0;
                    *p_ulDst = (((p_ulSrc[p_stSrc->lWidth] >> 1) & 0x7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F)) | ulAlpha;
                }
                else
                    *p_ulDst = ((p_ulSrc[p_stSrc->lWidth] >> 1) & 0x7F7F7F7F) + ((p_ulSrc[0] >> 1) & 0x7F7F7F7F);
                p_ulDst++;
                p_ulSrc++;
            }
            p_ulSrc += p_stSrc->lWidth;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x235)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                *p_uwDst = ((p_uwSrc[p_stSrc->lWidth] >> 1) & 0x7BEF) + ((p_uwSrc[0] >> 1) & 0x7BEF);
                p_uwDst++;
                p_uwSrc++;
            }
            p_uwSrc += p_stSrc->lWidth;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x115C)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                *p_uwDst = ((p_uwSrc[p_stSrc->lWidth] >> 1) & 0x7777) + ((p_uwSrc[0] >> 1) & 0x7777);
                p_uwDst++;
                p_uwSrc++;
            }
            p_uwSrc += p_stSrc->lWidth;
        }
    }
    else if (p_stSrc->lUnknown10 == 0x613)
    {
        for (y = 0; y < (long)ulHeight; y++)
        {
            for (x = 0; x < (long)ulWidth; x++)
            {
                *p_uwDst = (((p_uwSrc[p_stSrc->lWidth] >> 1) & 0x3DEF) + ((p_uwSrc[0] >> 1) & 0x3DEF)) | (p_uwSrc[0] & p_uwSrc[p_stSrc->lWidth] & 0x8000);
                p_uwDst++;
                p_uwSrc++;
            }
            p_uwSrc += p_stSrc->lWidth;
        }
    }
}

void FUN_0044B720(FIL_tdstGF *p_v, FIL_tdstGF *p_stGF, long lParam)
{
    FIL_tdstGF stTemp;

    FUN_0044B080(&stTemp, p_stGF, lParam);
    FUN_0044B370(p_v, &stTemp, lParam);
    FUN_0044AD70(&stTemp);
}
