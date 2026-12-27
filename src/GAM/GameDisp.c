#include "CPA_std.h"
#include <windows.h>
#include "gam/actions/3ddata.h"
#include "GAM/ToolCam.h"
#include "GAM/Specif/PC_DrawLock.h"
#include "GAM/ErrGame.h"

extern unsigned long SCT_g_ulDisplayingAgos;
extern void fn_vDisplayFix(unsigned char _ucIndex);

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
extern unsigned char g_bInGameMenu;
extern void FUN_004176B0(void);
extern void FUN_004141A0(void);
extern void __cdecl GEO_fn_vMorphAddInMainLoop(void);
extern void CAM_fn_vApplyTransparencyOnSuperObject(struct tdstCineinfo_ *h_CineInfo);
extern void CAM_fn_vRestoreTransparencyOnSuperObject(struct tdstCineinfo_ *h_CineInfo);
extern void __cdecl fn_vSendBackGroundColor(HIE_tdstSuperObject *_hSprObjSector);
extern void IPO_fn_vFrameInitForRLITables(void);
extern void IPO_fn_vFrameEndForRLITables(void);
extern void SHW_fn_vInitShadowCounter(void);
extern unsigned char __cdecl fn_bDisplaySky(void *hCamSector, void *hCamera, void *p_stVpt);
extern HIE_tdstSuperObject *fn_h_SectInfoGetCurrentSector(struct tdstSectInfo_ *_h_SectInfo);
extern void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(MTH3D_tdstVector *, short, short, struct GLD_tdstViewportAttributes_ *, HIE_tdstSuperObject *, long);
extern void FUN_00402EA0();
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


char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex)
{
    MTH3D_tdstVector stAbsolutePositionOfCamera;
    BOOL bWriteEnabled;
    HIE_tdstSuperObject *hSprObjCamera;
    HIE_tdstSuperObject *hCamCurrentSector;

    FUN_004176B0();
    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    GLD_bBeginWriteToDevice(g_stEngineStructure.hGLDDevice);
    FUN_004141A0();
    if (!GLD_bRequestWriteToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex], &bWriteEnabled))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPort);
        return 0;
    }
    if (bWriteEnabled)
    {
        GEO_fn_vMorphAddInMainLoop();
        hSprObjCamera = CAM_fn_hGetActiveCamera(_ucIndex);
        POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hSprObjCamera), &stAbsolutePositionOfCamera);
        hCamCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo));
        CAM_fn_vApplyTransparencyOnSuperObject(M_GetMSHandle(hSprObjCamera, Cineinfo));
        fn_vSendBackGroundColor(hCamCurrentSector);
        FUN_00402EA0(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
        IPO_fn_vFrameInitForRLITables();
        SHW_fn_vInitShadowCounter();
        SCT_fn_vSendSectorWhereIAmToViewportWithMirror(&stAbsolutePositionOfCamera, g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex], hCamCurrentSector, g_stEngineStructure.ulDisplayMode);
        IPO_fn_vFrameEndForRLITables();
        CAM_fn_vRestoreTransparencyOnSuperObject(M_GetMSHandle(hSprObjCamera, Cineinfo));
        if (g_bInGameMenu)
            FUN_00402EA0(&g_stEngineStructure.a_stFixViewportAttr[_ucIndex]);
        else
            fn_bDisplaySky(hCamCurrentSector, hSprObjCamera, &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
        GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
        GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
        return 1;
    }
    return -1;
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
    fn_vDisplayFix(_ucIndex);
    CAM_vDisplayInfo();
}
