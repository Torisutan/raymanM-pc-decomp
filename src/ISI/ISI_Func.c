#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "POS.h"
#include "POS/PosProto.h"
#include "MTH/MTH_flt.h"
#include "GEO.h"
#include "GEO/GeoBdVol.h"
#include "GLI/light.h"
#include "GLI.h"
#include "GLI/sprite.h"
#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "PO/POProto.h"
#include "ISI/Specif/PC_Func.h"
#include "SPO/HieDraw.h"
#include "IPO/IPOFunct.h"
#include "GLI/VisuSet.h"
#include "MMG/CpaMmg.h"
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
#include "MMG/ErrMmg.h"

#include "ISI/ISI_Ext.h"
#include "ISI/ISI_Func.h"

#include "GLI/VisuSet.h"

#include "GLI/VisuS_st.h"

#include "GAM.h"
#include "SPO/HieMtStk.h"

/* 0x00521A60 */
void ISI_ColISIToGEO(float *pfDst, const short *psSrc, long lCount)
{
    float       *pf    = pfDst;
    const short *ps    = psSrc;
    float       *pfEnd = pf + lCount * 4;

    while (pf < pfEnd)
    {
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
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

#include "GAM/Actions/MSlight.h"
#include "GLI/light.h"

#include "GAM/Actions/3dData.h"

#define SPO_M_UpdateLightsBeforeSending(_hSO,_hLight,_hVpt) \
{                                                           \
    if (((_hSO)->ulFlags & HIE_C_Flag_ExcluLight))          \
        GLI_xSetViewportLightsOnOff(0);                     \
    _hLight=HIE_fn_hGetSuperObjectLight(_hSO);              \
    if(_hLight)                                             \
        GLI_vAddLightToViewport(_hVpt,_hLight);             \
}

#define SPO_M_UpdateLightsAfterSending(_hSO,_hLight,_hVpt)  \
{                                                           \
    if(_hLight)                                             \
    {                                                       \
        GLI_vPopLightsInViewport(_hVpt , 1);                \
    }                                                       \
    if (((_hSO)->ulFlags & HIE_C_Flag_ExcluLight))          \
        GLI_xSetViewportLightsOnOff(1);                     \
}
