#include "CPA_std.h"
#include "gam/actions/3ddata.h"
#include "GAM/ErrGame.h"

extern unsigned long SCT_g_ulDisplayingAgos;
extern void FUN_00436cb0(unsigned char _ucIndex);

extern unsigned char g_ucDebugCamera;


void GAM_fn_vCheckIfDebugCamera(HIE_tdstSuperObject** hCamera)
{
    if (g_ucDebugCamera != 0)
        *hCamera = g_stEngineStructure.h_StdCamCaracter;
}


void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex)
{
    GLI_xSendListToViewport(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    GLI_xSendListToViewport(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    if (!GLD_bWriteToViewportFinished(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex]))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPortFinished);
    }
    SCT_g_ulDisplayingAgos = 1;
    if (_ucIndex == 0)
        AGO_vProcessAllParts(&g_stEngineStructure.a_stViewportAttr[0]);
    else
        AGO_vReDisplayAllParts(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    SCT_g_ulDisplayingAgos = 0;
    GLI_xSendListToViewport(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    FUN_00436cb0(_ucIndex);
    CAM_vDisplayInfo();
}
