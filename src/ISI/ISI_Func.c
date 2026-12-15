#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "POS/POS_types.h"
#include "POS/PosProto.h"
#include "MTH/MTH_flt.h"
#include "GEO/GEO_types.h"
#include "GEO/GeoBdVol.h"
#include "GLI/light.h"
#include "GLI/misc_trivial.h"
#include "GLI/sprite.h"
#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "HIE/HIE_globals.h"
#include "PO/POProto.h"
#include "IPO/IPOProto.h"
#include "GLI/VisuSet.h"
#include "GEO/GEO_globals.h"
#include "MMG/MMG_alloc.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GLI/Vpt3D.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "SPO/HieDrw.h"
#include "GLI/GLI_Defn.h"
#include "GAM/Actions/StdGame.h"
#include "SPO/HieExt.h"
#include "GEO/MMGGEO.h"
#include "MMG/MMG_globals.h"
#include "ISI/ISI_Ext.h"
#include "ISI/ISI_Func.h"
#include "GLI/VisuSet.h"
#include "GLI/VisuS_st.h"
#include "GAM/GAM_types.h"
#include "SPO/HieMtStk.h"

/* 0x00521A60 */
void ISI_ColISIToGEO(float *pfDst, const short *psSrc, long lCount)
{
    float       *pf    = pfDst;
    const short *ps    = psSrc;
    float       *pfEnd = pf + lCount * 4;

    while (pf < pfEnd)
    {
        *pf++ = (float)*ps++ * 0.00390625f;
        *pf++ = (float)*ps++ * 0.00390625f;
        *pf++ = (float)*ps++ * 0.00390625f;
        *pf++ = (float)*ps++ * 0.00390625f;
    }
}

/* 0x00521AF0 */
void ISI_ColGEOToISI(short *psDst, const float *pfSrc, long lCount)
{
    long lX;
    long lY;
    long lZ;
    long lW;

    while (lCount--)
    {
        lX = (long)(pfSrc[0] * ISI_tdxColorCompFac);
        lY = (long)(pfSrc[1] * ISI_tdxColorCompFac);
        lZ = (long)(pfSrc[2] * ISI_tdxColorCompFac);
        lW = (long)(pfSrc[3] * ISI_tdxColorCompFac);
        if (lX < ISI_tdxColorCompMin) lX = ISI_tdxColorCompMin; else if (lX > ISI_tdxColorCompMax) lX = ISI_tdxColorCompMax;
        if (lY < ISI_tdxColorCompMin) lY = ISI_tdxColorCompMin; else if (lY > ISI_tdxColorCompMax) lY = ISI_tdxColorCompMax;
        if (lZ < ISI_tdxColorCompMin) lZ = ISI_tdxColorCompMin; else if (lZ > ISI_tdxColorCompMax) lZ = ISI_tdxColorCompMax;
        if (lW < ISI_tdxColorCompMin) lW = ISI_tdxColorCompMin; else if (lW > ISI_tdxColorCompMax) lW = ISI_tdxColorCompMax;
        psDst[0] = (short)lX;
        psDst[1] = (short)lY;
        psDst[2] = (short)lZ;
        psDst[3] = (short)lW;
        pfSrc += 4;
        psDst += 4;
    }
}
