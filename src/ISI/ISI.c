#include "CPA_std.h"
#include "ISI/ISI.h"
#include "HMU.h"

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
