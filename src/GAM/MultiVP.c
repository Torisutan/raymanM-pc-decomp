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

unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void)
{
    return 4;
}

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

void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos)
{
    int iGameOrFix;

    for (iGameOrFix = 0; iGameOrFix < 2; iGameOrFix++)
    {
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 1, a2_ulSize[0], a2_ulSize[1], 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 5, 0, 0, 0, 0, 0, 0, a2_ulPos[0], a2_ulPos[1]);
    }
}

extern void MAT_fn_vSetXRotation(MAT_tdstTransformation *p_stMatrix, float xAngle);
extern void MAT_fn_vSetZRotation(MAT_tdstTransformation *p_stMatrix, float xAngle);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation *p_stMatrix);
extern void MAT_fn_vCompose(MAT_tdstTransformation *p_stDst, MAT_tdstTransformation *p_stA, MAT_tdstTransformation *p_stB);
extern void MAT_fn_vNormalize(MAT_tdstTransformation *p_stMatrix);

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
