#include "CPA_std.h"
#include <windows.h>
#include "GAM/Specif/PC_DrawLock.h"
#include "HIE/HieSpObj.h"
#include "GAM/ToolCam.h"
#include "GLI/Camera.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/MainChar.h"

extern void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned int _ulMode, unsigned int _ulWhat, unsigned int _ulWidth, unsigned int _ulHeight, unsigned int _ulClipTop, unsigned int _ulClipLeft, unsigned int _ulClipBottom, unsigned int _ulClipRight, int _iPosX, int _iPosY);

extern void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* hIntCineinfo, HIE_tdstSuperObject* hSuperObject);
extern void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
extern void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2);


void fn_vCreateViewPort(unsigned char _ucIndex);
long FUN_0042E460(void)
{
    unsigned char ucIndex;

    for (ucIndex = 0; ucIndex < 4; ucIndex++)
    {
        g_stEngineStructure.a_p_stFixCamera[ucIndex] = NULL;
        fn_vCreateViewPort(ucIndex);
    }
    g_stEngineStructure.a_p_stFixCamera[4] = NULL;
    fn_vCreateViewPort(4);
    return 1;
}


unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void)
{
    return g_stEngineStructure.ucNumberOfPlayersInMultiMode;
}

/* 0x0042E4C0 */
unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void)
{
    return 4;
}

/* 0x0042E4D0 */
unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void)
{
    return g_stEngineStructure.ucNumberOfColumnsInMultiMode;
}


void GAM_MultiVP_fn_vSetNumberOfPlayers(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns)
{
    _ucNumberOfPlayers = (_ucNumberOfPlayers < 1) ? 1 : _ucNumberOfPlayers;
    _ucNumberOfColumns = (_ucNumberOfColumns < 1) ? 1 : _ucNumberOfColumns;
    g_stEngineStructure.ucNumberOfPlayersInMultiMode = (_ucNumberOfPlayers > 4) ? 4 : _ucNumberOfPlayers;
    g_stEngineStructure.ucNumberOfColumnsInMultiMode = _ucNumberOfColumns;
    GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
}

/* 0x0042E520 */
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

/* 0x0042E570 */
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

/* 0x0042E5B0 */
void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio)
{
    if (_ucRatio != g_stEngineStructure.ucMiniScreenRatioInMultiMode) {
        g_stEngineStructure.ucMiniScreenRatioInMultiMode = _ucRatio;
        GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
    }
}

/* 0x0042E5E0 */
void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2)
{
    if ((_ucVPIndex1 >= g_stEngineStructure.ucNumberOfPlayersInMultiMode) || (_ucVPIndex2 >= g_stEngineStructure.ucNumberOfPlayersInMultiMode) || (_ucVPIndex1 == _ucVPIndex2))

        return;

    GAM_MultiVP_fn_vInvertOneVP(0, _ucVPIndex1, _ucVPIndex2);
    GAM_MultiVP_fn_vInvertOneVP(1, _ucVPIndex1, _ucVPIndex2);
}


void GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts(void)
{
    MC_tdxHandleToMainCharacterNode hMCN;
    unsigned char uc_ViewPortIndex;

    hMCN = MC_fn_hGetFirstMainCharNode();
    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
    {
        if (hMCN == NULL)
            break;
        GAM_MultiVP_fn_vSetPlayerForViewPort(uc_ViewPortIndex, MC_fn_hGetCharacterInMainCharacterNode(hMCN));
        if (g_stEngineStructure.h_DbgCamCharacter == NULL)
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
    }
}


#include <string.h>
void GAM_MultiVP_fn_vInitMultiPlayerMode(void)
{
    memset(g_stEngineStructure.a_hSO_CurrentMainPlayers, 0, sizeof(g_stEngineStructure.a_hSO_CurrentMainPlayers));
    if (g_stEngineStructure.h_DbgCamCharacter == NULL)
        GAM_MultiVP_fn_vSetNumberOfPlayers(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
    else
        GAM_MultiVP_fn_vSetNumberOfPlayers(2, 1);
    GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts();
}


void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns)
{
    unsigned char ucIndex;
    unsigned short uwLinePercent;
    unsigned short uwColumnPercent;
    unsigned short uwLinePercentInit = 0;
    unsigned short uwColumnPercentInit = 0;
    unsigned short uwColumnSizePercentage;
    unsigned short uwLineSizePercentage;
    unsigned char ucNumberOfLines;

    ucNumberOfLines = _ucNumberOfPlayers / _ucNumberOfColumns;
    if (_ucNumberOfPlayers % _ucNumberOfColumns)
        ucNumberOfLines++;

    if (g_stEngineStructure.ucMiniScreenRatioInMultiMode == 1)
    {
        uwColumnSizePercentage = (unsigned short)(100.0f / _ucNumberOfColumns);
        uwLineSizePercentage = (unsigned short)(100.0f / ucNumberOfLines);
    }
    else if (ucNumberOfLines > _ucNumberOfColumns)
    {
        uwLineSizePercentage = (unsigned short)(100.0f / ucNumberOfLines);
        uwColumnSizePercentage = uwLineSizePercentage;
        uwColumnPercentInit = (100 - uwLineSizePercentage * _ucNumberOfColumns) / 2;
    }
    else
    {
        uwColumnSizePercentage = (unsigned short)(100.0f / _ucNumberOfColumns);
        uwLineSizePercentage = uwColumnSizePercentage;
        uwLinePercentInit = (100 - uwColumnSizePercentage * ucNumberOfLines) / 2;
    }

    uwLinePercent = uwLinePercentInit;
    uwColumnPercent = uwColumnPercentInit;
    for (ucIndex = 0; ucIndex < _ucNumberOfPlayers; ucIndex++)
    {
        fn_vChangeViewPortPercent(ucIndex, 1, 1, uwColumnSizePercentage, uwLineSizePercentage, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucIndex, 1, 5, 0, 0, 0, 0, 0, 0, uwColumnPercent, uwLinePercent);

        fn_vChangeViewPortPercent(ucIndex, 0, 1, uwColumnSizePercentage, uwLineSizePercentage, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucIndex, 0, 5, 0, 0, 0, 0, 0, 0, uwColumnPercent, uwLinePercent);

        if ((ucIndex + 1) % _ucNumberOfColumns)
        {
            uwColumnPercent = uwColumnPercent + (short)uwColumnSizePercentage;
        }
        else
        {
            uwColumnPercent = uwColumnPercentInit;
            uwLinePercent = uwLinePercent + (short)uwLineSizePercentage;
        }
    }

    if (g_stEngineStructure.h_DbgCamCharacter)
    {
        fn_vChangeViewPortPercent(0, 1, 1, 100, 100, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(0, 0, 1, 100, 100, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(1, 1, 3, 0, 0, 0, 0, 0, 0, 0, 360);
        fn_vChangeViewPortPercent(1, 1, 1, 25, 25, 0, 0, 0, 0, 0, 0);
    }
}

/* 0x0042E970 */
void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos)
{
    int iGameOrFix;

    for (iGameOrFix = 0; iGameOrFix < 2; iGameOrFix++)
    {
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 1, a2_ulSize[0], a2_ulSize[1], 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 5, 0, 0, 0, 0, 0, 0, a2_ulPos[0], a2_ulPos[1]);
    }
}


void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2)
{
    GLD_tdstViewportAttributes stViewAttrib1;
    GLD_tdstViewportAttributes stViewAttrib2;
    GLI_tdstCamera *p_stCam1;
    GLI_tdstCamera *p_stCam2;

    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (_ucWhat == 1)
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], &p_stCam1);
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], &p_stCam2);
    }
    else
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], &p_stCam1);
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], &p_stCam2);
    }
    if (p_stCam1 && p_stCam2)
    {
        if (_ucWhat == 1)
        {
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], &stViewAttrib1);
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], &stViewAttrib2);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], &stViewAttrib2);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], p_stCam1);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], &stViewAttrib1);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], p_stCam2);
        }
        else
        {
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], &stViewAttrib1);
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], &stViewAttrib2);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], &stViewAttrib2);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], p_stCam1);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], &stViewAttrib1);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], p_stCam2);
        }
    }
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

extern void MAT_fn_vSetXRotation(MAT_tdstTransformation *p_stMatrix, float xAngle);
extern void MAT_fn_vSetZRotation(MAT_tdstTransformation *p_stMatrix, float xAngle);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation *p_stMatrix);
extern void MAT_fn_vCompose(MAT_tdstTransformation *p_stDst, MAT_tdstTransformation *p_stA, MAT_tdstTransformation *p_stB);
extern void MAT_fn_vNormalize(MAT_tdstTransformation *p_stMatrix);


void GAM_fn_vCreateGameDeviceAndViewPorts(void)
{
    FUN_0042E460();
}


void fn_vInitCameraMatrix(GLI_tdstCamera* _p_tdstCamera);
void FUN_0042EE60(unsigned char _ucIndex)
{
    GLI_tdstCamera *p_stCam;

    GLI_xCreateCamera(&p_stCam, 0x67);
    g_stEngineStructure.a_p_stFixCamera[_ucIndex] = p_stCam;
    GLI_xSetCameraAspectAndRatio(p_stCam, 1.5f, 0.75f);
    GLI_xSetCameraNearFar(p_stCam, 0.1f, 1000.0f);
    fn_vInitCameraMatrix(p_stCam);
    ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[_ucIndex].p_vSpecificToXD)->p_stCam = p_stCam;
}


#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
#include "GAM/Macros.h"
#include "GLD/GLD_Pub.h"
void FUN_0042EE60(unsigned char _ucIndex);
void fn_vCreateGameViewPort(unsigned char _ucIndex);
void fn_vCreateViewPort(unsigned char _ucIndex)
{
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwWidthInPercent = 100;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwHeightInPercent = 100;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipTopInPerMille = 0;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipBottomInPerMille = 1000;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipLeftInPerMille = 0;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipRightInPerMille = 1000;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].iOffsetPosX = 0;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].iOffsetPosY = 0;
    if (!GLD_bCreateViewport(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stFixViewportAttr[_ucIndex], &g_stEngineStructure.a_hGLDFixViewport[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    if (!GLD_bGiveSpecificAttributesToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], &g_stEngineStructure.a_stFixAttributes3D[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], &g_stEngineStructure.a_stFixViewportAttr[_ucIndex]);
    if (g_stEngineStructure.a_p_stFixCamera[_ucIndex] == NULL)
        FUN_0042EE60(_ucIndex);
    GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], g_stEngineStructure.a_p_stFixCamera[_ucIndex]);
    GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], g_stEngineStructure.a_p_stFixCamera[_ucIndex]);
    GLI_fn_vSetCameraMirrorMode(g_stEngineStructure.a_p_stFixCamera[_ucIndex], 0);
    fn_vCreateGameViewPort(_ucIndex);
}


#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
#include "GAM/Macros.h"
#include "GLD/GLD_Pub.h"
void fn_vCreateGameViewPort(unsigned char _ucIndex)
{
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwWidthInPercent = 100;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwHeightInPercent = 100;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipTopInPerMille = 0;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipBottomInPerMille = 1000;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipLeftInPerMille = 0;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipRightInPerMille = 1000;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].iOffsetPosX = 0;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].iOffsetPosY = 0;
    if (!GLD_bCreateViewport(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucIndex], &g_stEngineStructure.a_hGLDViewport[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    g_stEngineStructure.a_stGameAttributes3D[_ucIndex].p_stCam = NULL;
    g_stEngineStructure.a_stGameAttributes3D[_ucIndex].xNear = 0;
    if (!GLD_bGiveSpecificAttributesToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stGameAttributes3D[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
}


void fn_vInitCameraMatrix(GLI_tdstCamera* _p_tdstCamera)
{
    MAT_tdstTransformation stCameraMatrix;
    MAT_tdstTransformation stTransformMatrix;
    MTH3D_tdstVector stTranslationVector;
    MTH3D_tdstVector *p_stTrs;

    GLI_xGetCameraMatrix(_p_tdstCamera, &stCameraMatrix);
    p_stTrs = &stTranslationVector; p_stTrs->xX = 0.0f; p_stTrs->xY = 0.0f; p_stTrs->xZ = 5.0f;
    MAT_fn_vSetIdentity(&stCameraMatrix);
    POS_fn_vSetTranslationVectorInlined(&stCameraMatrix, &stTranslationVector);
    MAT_fn_vSetXRotation(&stCameraMatrix, 1.5707964f);
    MAT_fn_vSetIdentity(&stTransformMatrix);
    MAT_fn_vSetZRotation(&stTransformMatrix, 3.1415927f);
    MAT_fn_vCompose(&stCameraMatrix, &stTransformMatrix, &stCameraMatrix);
    MAT_fn_vNormalize(&stCameraMatrix);
    GLI_xSetCameraMatrix(_p_tdstCamera, &stCameraMatrix);
}


void FUN_0042EFB0(void)
{
    unsigned char i;

    for (i = 0; i < 4; i++)
        GLD_bDeleteViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[i]);
}


void FUN_0042EFB0(void);
void GAM_fn_vDestroyGameDeviceAndViewPorts(void)
{
    FUN_0042EFB0();
}

/* 0x0042EFE0 */
void fn_vReputGameViewportCamera(void)
{
    unsigned char uc_ViewPortIndex;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++) GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], g_stEngineStructure.a_p_stGameViewportCamera[uc_ViewPortIndex]);
}


#include "GAM/Specif/PC_DrawLock.h"
void fn_vChangeViewportRatio(unsigned char _ucVPIndex, unsigned long ulMode, float xRatio)
{
    GLI_tdstCamera *p_stCam;

    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (ulMode == 1)
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &p_stCam);
        if (p_stCam)
        {
            GLI_xSetCameraRatio(p_stCam, xRatio);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], p_stCam);
        }
    }
    else
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &p_stCam);
        if (p_stCam)
        {
            GLI_xSetCameraRatio(p_stCam, xRatio);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], p_stCam);
        }
    }
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}


#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
#include "GAM/Macros.h"
#include "GLD/GLD_Pub.h"
void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned long _ulMode, unsigned long _ulWhat, unsigned long _ulWidth, unsigned long _ulHeight, unsigned long _ulClipTop, unsigned long _ulClipLeft, unsigned long _ulClipBottom, unsigned long _ulClipRight, long _lPosX, long _lPosY)
{
    GLD_tdstViewportAttributes stViewAttrib;
    GLI_tdstCamera *p_stCam;
    GLD_tdstDeviceAttributes stDeviceAttr;

    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (_ulMode == 1)
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &p_stCam);
    else
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &p_stCam);
    if (p_stCam)
    {
        if (_ulMode == 1)
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &stViewAttrib);
        else
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &stViewAttrib);
        if (_ulWhat == 1)
        {
            stViewAttrib.dwWidthInPercent = _ulWidth;
            stViewAttrib.dwHeightInPercent = _ulHeight;
        }
        else if (_ulWhat == 2)
        {
            stViewAttrib.dwClipTopInPerMille = _ulClipTop;
            stViewAttrib.dwClipLeftInPerMille = _ulClipLeft;
            stViewAttrib.dwClipBottomInPerMille = _ulClipBottom;
            stViewAttrib.dwClipRightInPerMille = _ulClipRight;
        }
        else if (_ulWhat == 3)
        {
            stViewAttrib.iOffsetPosX = _lPosX;
            stViewAttrib.iOffsetPosY = _lPosY;
        }
        else if (_ulWhat == 4)
        {
            stViewAttrib.iOffsetPosX = _lPosX * (long)stViewAttrib.dwWidth / 1000;
            stViewAttrib.iOffsetPosY = _lPosY * (long)stViewAttrib.dwHeight / 1000;
        }
        else if (_ulWhat == 5)
        {
            GLD_bGetDeviceAttributes(g_stEngineStructure.hGLDDevice, &stDeviceAttr);
            stViewAttrib.iOffsetPosX = _lPosX * (long)stDeviceAttr.dwWidth / 100;
            stViewAttrib.iOffsetPosY = _lPosY * (long)stDeviceAttr.dwHeight / 100;
        }
        if (_ulMode == 1)
        {
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &stViewAttrib);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], p_stCam);
        }
        else
        {
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &stViewAttrib);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], p_stCam);
        }
    }
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

/* 0x0042F330 */
void GAM_fn_vActualizeAllGameViewportSize(void)
{
    unsigned char uc_ViewPortIndex;
    GLI_tdstCamera* p_stCam;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++) { GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], &p_stCam); if (p_stCam) { GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], p_stCam); } GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex], &p_stCam); if (p_stCam) { GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex], p_stCam); } }
}
