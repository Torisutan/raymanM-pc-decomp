#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "GAM/ToolCam.h"
#include "GLI/Camera.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/MainChar.h"

extern void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned int _ulMode, unsigned int _ulWhat, unsigned int _ulWidth, unsigned int _ulHeight, unsigned int _ulClipTop, unsigned int _ulClipLeft, unsigned int _ulClipBottom, unsigned int _ulClipRight, int _iPosX, int _iPosY);

extern void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* hIntCineinfo, HIE_tdstSuperObject* hSuperObject);
extern void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
extern void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2);

unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void)
{
    return g_stEngineStructure.ucNumberOfColumnsInMultiMode;
}

void GAM_MultiVP_fn_vSetPlayerForViewPort(unsigned char _ucViewPortIndex, HIE_tdstSuperObject* hCameraTargetSO)
{
    HIE_tdstSuperObject* hSprObjCamera;

    if (_ucViewPortIndex > g_stEngineStructure.ucNumberOfPlayersInMultiMode)
        return;

    hSprObjCamera = CAM_fn_hGetActiveCamera(_ucViewPortIndex);
    if (hSprObjCamera)
        CAM_fn_vCineInfoSetSuperObjectTargeted(hSprObjCamera->hLinkedObject.p_stCharacter->h_Cineinfo->hCurrent, hCameraTargetSO);

    g_stEngineStructure.a_hSO_CurrentMainPlayers[_ucViewPortIndex] = (int)hCameraTargetSO;
}

unsigned char GAM_MultiVP_fn_vGetViewPortFromPlayer(HIE_tdstSuperObject* hCameraTargetSO)
{
    int i;
    int Found;

    i = 0;
    Found = 0;
    do
    {
        if (g_stEngineStructure.a_hSO_CurrentMainPlayers[i] == (int)hCameraTargetSO)
            Found = 1;
        else
            i++;
    } while (i < g_stEngineStructure.ucNumberOfPlayersInMultiMode && !Found);

    if (Found)
        return i + 1;
    return 0;
}

void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio)
{
    if (_ucRatio != g_stEngineStructure.ucMiniScreenRatioInMultiMode) {
        g_stEngineStructure.ucMiniScreenRatioInMultiMode = _ucRatio;
        GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
    }
}

void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2)
{
    if ((_ucVPIndex1 >= g_stEngineStructure.ucNumberOfPlayersInMultiMode) || (_ucVPIndex2 >= g_stEngineStructure.ucNumberOfPlayersInMultiMode) || (_ucVPIndex1 == _ucVPIndex2))

        return;

    GAM_MultiVP_fn_vInvertOneVP(0, _ucVPIndex1, _ucVPIndex2);
    GAM_MultiVP_fn_vInvertOneVP(1, _ucVPIndex1, _ucVPIndex2);
}

void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos)
{
    int iGameOrFix;

    for (iGameOrFix = 0; iGameOrFix < 2; iGameOrFix++)
    {
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 1, a2_ulSize[0], a2_ulSize[1], 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 5, 0, 0, 0, 0, 0, 0, a2_ulPos[0], a2_ulPos[1]);
    }
}

void fn_vReputGameViewportCamera(void)
{
    unsigned char uc_ViewPortIndex;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++) GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], g_stEngineStructure.a_p_stGameViewportCamera[uc_ViewPortIndex]);
}

void GAM_fn_vActualizeAllGameViewportSize(void)
{
    unsigned char uc_ViewPortIndex;
    GLI_tdstCamera* p_stCam;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++) { GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], &p_stCam); if (p_stCam) { GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], p_stCam); } GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex], &p_stCam); if (p_stCam) { GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex], p_stCam); } }
}
