#ifndef __PC_PICTURE_H__
#define __PC_PICTURE_H__

#include "FIL/FIL_Pub.h"

typedef struct tdstUnknown0044AF50_
{
    long lType;
    union
    {
        struct { unsigned long ulR, ulG, ulB, ulA; } stInt;
        struct { float fR, fG, fB, fA; } stFloat;
    } u;
} tdstUnknown0044AF50;

unsigned long FUN_0044AD20(FIL_tdstGF *p_stGF);
void FUN_0044AD70(FIL_tdstGF *p_stGF);
void FUN_0044ADA0(FIL_tdstGF *p_stGF);
void FUN_0044AF00(FIL_tdstGF *p_stGF);
void FUN_0044AF50(tdstUnknown0044AF50 *p_stDst, tdstUnknown0044AF50 *p_stSrc);
void FUN_0044AFC0(tdstUnknown0044AF50 *p_stColor, float fDiv);

#endif
