#include "CPA_std.h"
#include <windows.h>
#include "gam/actions/3ddata.h"
#include "GAM/ToolCam.h"
#include "GAM/Specif/PC_DrawLock.h"
#include "GAM/ErrGame.h"

extern unsigned long SCT_g_ulDisplayingAgos;
extern void FUN_00436cb0(unsigned char _ucIndex);

extern unsigned char g_ucDebugCamera;

/* 0x00442520 */
void GAM_fn_vCheckIfDebugCamera(HIE_tdstSuperObject** hCamera)
{
    if (g_ucDebugCamera != 0)
        *hCamera = g_stEngineStructure.h_StdCamCaracter;
}

extern void GLI_vUpdateEffectData(unsigned long);
extern void FUN_0040E390(long, long, long, long);
extern unsigned char CAM_fn_bCineInfoGetIsDebugCamera(struct tdstInternalStructurCineinfo_ *);
char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex);
void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex);


void fn_vDisplayAll(unsigned char _ucViewPortIndex)
{
    tdstNodeCamera *p_stNodeCamera;
    int i;
    int j;
    struct tdstCineinfo_ *h_CineInfo;

    if (g_stEngineStructure.h_DbgCamCharacter && !g_ucDebugCamera && _ucViewPortIndex)
        return;
    GLI_vUpdateEffectData(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
    CAM_fn_vActualizeAViewport(_ucViewPortIndex);
    GAM_MultiVP_fn_bWriteFrameToViewPort(_ucViewPortIndex);
    GAM_MultiVP_fn_vDisplayAllInOneViewPort(_ucViewPortIndex);
    if (g_ucDebugCamera && !_ucViewPortIndex)
    {
        j = 0;
        LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, i)
        {
            h_CineInfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
            if (CAM_fn_bCineInfoGetIsDebugCamera(h_CineInfo->hCurrent))
                j++;
            if (j == g_ucDebugCamera && CAM_fn_bCineInfoGetIsDebugCamera(h_CineInfo->hCurrent))
                ;
        }
    }
    if (g_ucDebugCamera)
        FUN_0040E390(0, 0, 0, 0);
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
    GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucViewPortIndex]);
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
