#include "CPA_std.h"
#include "ISI/ISI.h"
#include "HMU.h"

typedef struct ISI_tdstColor_
{
    short xR;
    short xG;
    short xB;
    short xA;
} ISI_tdstColor;

ISI_tdstColor* ISI_fn_hCreateISILOD(void* _hISI, short _xNumISILOD, short _xNbVertexRLI)
{
    short xI;
    ISI_tdstColor* d_stColor;
    ISI_tdstISI* hISI = (ISI_tdstISI*)_hISI;

    hISI->d_stISILOD[_xNumISILOD].xNbVertexRLI = _xNbVertexRLI;
    d_stColor = (ISI_tdstColor*)HMU_fn_p_vMalloc(_xNbVertexRLI * sizeof(ISI_tdstColor), 0);
    hISI->d_stISILOD[_xNumISILOD].d_stVertexRLI = d_stColor;
    for (xI = 0; xI < _xNbVertexRLI; xI++)
    {
        d_stColor[xI].xR = 32000;
        d_stColor[xI].xG = 32000;
        d_stColor[xI].xB = 32000;
        d_stColor[xI].xA = 0;
    }
    return d_stColor;
}

float* FUN_005219b0(void* _hISI, short _xNumISILOD, short _xNbVertexRLI)
{
    short xI;
    float* d_fLightMapU;

    d_fLightMapU = (float*)HMU_fn_p_vMalloc(_xNbVertexRLI * sizeof(float), 0);
    ((ISI_tdstISI*)_hISI)->d_stISILOD[_xNumISILOD].d_fLightMapU = (long)d_fLightMapU;
    for (xI = 0; xI < _xNbVertexRLI; xI++)
        d_fLightMapU[xI] = 0.5f;
    return d_fLightMapU;
}

void* ISI_fn_hCreateISI(short _xNbISILOD)
{
    short xI;
    ISI_tdstISI* hISI;

    hISI = (ISI_tdstISI*)HMU_fn_p_vMalloc(sizeof(ISI_tdstISI), 0);
    hISI->xNbISILOD = _xNbISILOD;
    hISI->d_stISILOD = (ISI_tdstISILOD*)HMU_fn_p_vMalloc(_xNbISILOD * sizeof(ISI_tdstISILOD), 0);
    for (xI = 0; xI < _xNbISILOD; xI++)
    {
        hISI->d_stISILOD[xI].xNbVertexRLI = 0;
        hISI->d_stISILOD[xI].d_stVertexRLI = 0;
        hISI->d_stISILOD[xI].d_fLightMapU = 0;
    }
    return hISI;
}

/* 0x005223A0 */
void ISI_fn_vFreeISI(void* _hISI)
{
    short xI;
    ISI_tdstISI* hCpyISI;
    hCpyISI = (ISI_tdstISI*)_hISI;
    for (xI = 0; xI < hCpyISI->xNbISILOD; xI++) {
        if (hCpyISI->d_stISILOD[xI].d_stVertexRLI != 0) {
            HMU_fn_vFree((void**)&hCpyISI->d_stISILOD[xI].d_stVertexRLI, 0);
        }
        if (hCpyISI->d_stISILOD[xI].d_fLightMapU != 0) {
            HMU_fn_vFree((void**)&hCpyISI->d_stISILOD[xI].d_fLightMapU, 0);
        }
    }
    HMU_fn_vFree((void**)&hCpyISI->d_stISILOD, 0);
    HMU_fn_vFree((void**)&hCpyISI, 0);
}

/* 0x00522420 */
short ISI_fn_xGetNbVertexRLILOD(void* _hISI, short _xNumISILOD)
{
    ISI_tdstISI* hISI;

    hISI = (ISI_tdstISI*)_hISI;
    return hISI->d_stISILOD[_xNumISILOD].xNbVertexRLI;
}

struct ISI_tdstColor_* ISI_fn_dGetVertexRLILOD(void* _hISI, short _xNumISILOD)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD[_xNumISILOD].d_stVertexRLI;
}

/* 0x00522460 */
int ISI_fn_dGetVertexRLILODLightMapU(void* _hISI, short _xNumISILOD)
{
    char* pcLOD;
    int iIndex;
    ISI_tdstISI* hISI;

    hISI = (ISI_tdstISI*)_hISI;
    pcLOD = (char*)hISI->d_stISILOD;
    pcLOD = pcLOD + 8;
    return ((int*)pcLOD)[iIndex = (int)_xNumISILOD * 3];
}

short ISI_fn_xGetNbVertexRLI(void* _hISI)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD->xNbVertexRLI;
}

struct ISI_tdstColor_* ISI_fn_dGetVertexRLI(void* _hISI)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD->d_stVertexRLI;
}
