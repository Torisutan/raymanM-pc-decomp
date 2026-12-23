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
