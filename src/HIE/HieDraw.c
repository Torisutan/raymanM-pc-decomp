#include "SPO.h"
#include "HIE/Specif/PC_HiePick.h"
#include "HIE/Specif/PC_HieDraw.h"
#include "HIE/HieSpObj.h"
#include "POS.h"
#include "POS/PosProto.h"
#include "MTH/MTH_flt.h"
#include "GEO.h"
#include "GEO/GeoBdVol.h"
#include "GLI/light.h"
#include "GLI.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/sprite.h"
#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "PO/POProto.h"
#include "IPO/IPOFunct.h"
#include "GLI/VisuSet.h"
#include "GEO/MMGGEO.h"
#include "MMG/CpaMmg.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GLI/Vpt3D.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "SPO/HieDrw.h"
#include "SPO/HieDraw.h"
#include "GLI/GLI_Defn.h"

POS_tdstCompletePosition *g_p_stCurrentInCamCoordsMatrix;

ACP_tdxIndex g_xFixIndex	= 0;
ACP_tdxIndex g_xFixIndexSave	= 0;

unsigned char g_ucNbRLIUse = 0;
unsigned char g_ucIndex1 = 0;
unsigned char g_ucIndex2 = 0;
float g_xPercent;

ACP_tdxBool bViewingInMirror;

#include "GAM/Actions/StdGame.h"

#include "SPO/HieExt.h"

#include "ISI/ISI_Ext.h"
#include "ISI/ISI_Func.h"
#include "ISI/Specif/PC_Func.h"

#include "GLI/VisuSet.h"

#include "GLI/VisuS_st.h"

#include "GAM.h"
#include "SPO/HieMtStk.h"

#include "GAM/Actions/MSlight.h"
#include "GLI/light.h"

#include "GAM/Actions/3dData.h"

/* 0x00409CE0 */
void HIE_fn_vSendCharacterModulesToViewPort(void *hVpt,
                                             HIE_tdstSuperObject *hSprObj,
                                             long DrawMask)
{
    HIE_tdstSuperObject *hChild;
    GLI_tdxHandleToLight hLight;

    if (HIE_fn_SO_bIsSuperimposed(hSprObj))
        return;

    HIE_fn_vPushMatrix(hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(hSprObj);

    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(0);
    hLight = HIE_fn_hGetSuperObjectLight(hSprObj);
    if (hLight)
        GLI_vAddLightToViewport(hVpt, hLight);

    DrawMask &= HIE_fn_lGetSuperObjectDrawMask(hSprObj);
    if (HIE_M_MustBeDisplayed(DrawMask) && !HIE_fn_SO_bIsHidden(hSprObj))
        fn_vSendOneModuleToViewPort(hVpt, hSprObj, DrawMask);

    for (hChild = hSprObj->hFirstElementDyn;
         hChild != NULL;
         hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            HIE_fn_vSendCharacterModulesToViewPort(hVpt, hChild, DrawMask);
    }

    if (hLight)
        GLI_vPopLightsInViewport(hVpt, 1);
    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(1);

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

void HIE_vSetCharactereRLI ( unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, MTH_tdxReal xPercent);

#define SPO_M_UpdateLightsBeforeSending(_hSO,_hLight,_hVpt) \
{                                                           \
    if (HIE_fn_bGetSuperObjectExcluLight(_hSO))             \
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
    if (HIE_fn_bGetSuperObjectExcluLight(_hSO))             \
        GLI_xSetViewportLightsOnOff(1);                     \
}

extern struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[C_lMaxLightInViewport];

extern long gs_CurrentNumberOfLightInViewport;

extern HIE_tdxHandleToSuperObject	gd_hFixSPO[HIE_C_MaxNumberOfSPOInTheFix] ;

/* 0x0040B080 */
void HIE_vSetCharactereRLI ( unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, MTH_tdxReal xPercent)
{
    g_ucNbRLIUse = ucNbRLI;
    g_ucIndex1  = (unsigned char)(ucIndex1 - 1);
    g_ucIndex2  = (unsigned char)(ucIndex2 - 1);
    g_xPercent = xPercent;
}
