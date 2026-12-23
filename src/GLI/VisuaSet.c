#include <stddef.h>
#include "GLI/VisuSet.h"
#include "ISI/Specif/PC_Func.h"
#include "SPO/HieDraw.h"
#include "TMP/Tmp_Ext.h"

#include "acp_base.h"
#include "GLI/VisuS_st.h"

#include "GLI/Vpt3D.h"
#include "GLI/matstack.h"
#include "SPO.h"
#include "GLI/Object.h"
#include "POS.h"
#include "GAM.h"
#include "ISI/ISI_Func.h"
#include "HIE/HieSpObj.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"

long GLI_lGetVisualSetNumbertOfLOD ( GEO_tdxHandleToVisualSet p_stVisualSet )
{
    return p_stVisualSet->xNbLodDefinitions;
}

GEO_tdstGeometricObject *GLI_hGetVisualSetGeometricForADistance( GEO_tdxHandleToVisualSet p_stVSE, MTH_tdxReal xThreshold )
{
    long i;

    if (p_stVSE->xType == 0)
    {
    for (i = 0; i < p_stVSE->xNbLodDefinitions - 1; i++)
    {
        if (p_stVSE->d_xThresholdsTable[i + 1] > xThreshold)
            break;
    }
    return p_stVSE->d_p_stLodDefinitions[i];
    }
    return NULL;
}

void GLI_vGetVisualSetLOD ( GEO_tdxHandleToVisualSet p_stVisualSet, long lNumberOfLodToGet, MTH_tdxReal *p_xThreshold, GEO_tdstGeometricObject **h_stObject )
{
    if (lNumberOfLodToGet < p_stVisualSet->xNbLodDefinitions)
    {
        if (p_stVisualSet->xType == 0)
        {
            *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
            *h_stObject = p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet];
        }
        else
        {
            *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
            *h_stObject = *(GEO_tdstGeometricObject **)p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet];
        }
    }
}

/* 0x00416920 */
ACP_tdxHandleToRadiosity __cdecl GLI_hGetRLI(void *p, unsigned int idx)
{
    GEO_tdstVisualSet *hVisualSet = p;
    int iIdx = (int)(idx & 0xff);
    int iCount = hVisualSet->lNumberOfRLI;
    if (iIdx < iCount)
        return hVisualSet->d_hRLI[iIdx];
    return NULL;
}

#include "ISI/ISI_Ext.h"
#include "GLI/Specif/PC_Globals.h"

void* GLI_hComputeBlendRLI(GEO_tdstVisualSet* hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, short xNumISILOD, float xPercent)
{
    if ((ucIndex1 < hVisualSet->lNumberOfRLI) && (ucIndex2 < hVisualSet->lNumberOfRLI))
        return ISI_hComputeBlendRLI(((void**)hVisualSet->d_hRLI)[ucIndex1], ((void**)hVisualSet->d_hRLI)[ucIndex2], xNumISILOD, xPercent);
    return NULL;
}
