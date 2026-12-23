#include "CPA_std.h"
#include "GEO/color.h"
#include "GEO/GeoObj.h"
#include "GLI/Material.h"
#include "GLD/GLD_Pub.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/light.h"
#include "SPO/HieDrw.h"
#include "GLI/watrplan.h"

extern int gd_hFixSPO[32];
extern void GAM_fn_vClipFixObject(GLD_tdstViewportAttributes* p_stViewportAttr);
extern void GAM_fn_vResetClipFixObject(GLD_tdstViewportAttributes* p_stViewportAttr);
extern void HIE_fn_vSendSPOToFixViewport(GLD_tdstViewportAttributes* _hVpt, HIE_tdstSuperObject* _hSprObj, int _DrawMask, int _lCullingResult);

unsigned char HIE_fn_bSendSPOToFixViewport(GLD_tdstViewportAttributes* p_stFixViewportAttr, int _lDrawMask)
{
    short xI;
    HIE_tdstSuperObject** hSPO;
    char cSaveSinusEffectState;
    char cSaveGlobalFog;

    cSaveGlobalFog = GLI_cGlobalFogIsOn;
    GLI_cGlobalFogIsOn = 0;
    GLI_vFogOff();
    cSaveSinusEffectState = GLI_fn_SinusEffect_vGetState();
    if (!GLI_fn_SinusEffect_cIsSecondViewportAffected())
        GLI_fn_SinusEffect_vSetState(0);
    HIE_fn_bInitCameraMatrixStack(p_stFixViewportAttr);
    for (xI = 0, hSPO = (HIE_tdstSuperObject**)gd_hFixSPO; xI < g_xFixIndex; xI++, hSPO++)
    {
        if ((*hSPO)->ulFlags |= 0x40000)
            GAM_fn_vClipFixObject(p_stFixViewportAttr);
        HIE_fn_vSendSPOToFixViewport(p_stFixViewportAttr, (*hSPO), _lDrawMask & (*hSPO)->lDrawModeMask, 0);
        if ((*hSPO)->ulFlags |= 0x40000)
            GAM_fn_vResetClipFixObject(p_stFixViewportAttr);
    }
    GLI_fn_SinusEffect_vSetState(cSaveSinusEffectState);
    GLI_cGlobalFogIsOn = cSaveGlobalFog;
    if (cSaveGlobalFog)
        GLI_vFogOn();
    return 1;
}
