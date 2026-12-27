#include "GLI.h"
#include "GLI/VisuSet.h"
#include "GLI/watrplan.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "FIL/FIL_Pub.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MMG/Specif/PC_SNAReloc.h"
#include "TEX.H"
#include "GLI/Init_Gli.h"
#include "MTH/MTH3D.h"
#include "GAM.h"
#include "GLI/Specif/PC_Globals.h"
#include "POS.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/Specif/PC_Proj.h"
#include "GLI/sprite.h"

tdstLensFlareTab g_stLensFlare;

static void *gp_vLensFlareRef;

char g_GLI_bForceAAAColor=0;
unsigned char g_GLI_ForcedAAAColor[3];

#include "ISI/ISI_Ext.h"
#include "GLI/Cache.h"
#include "ERM/CpaError.h"

#include "GLI/GLI_BigGlobals.h"

#pragma intrinsic(memcpy)

#include "GLI/VisuS_st.h"

#include "GAM/GamOpt.h"

#include <string.h>
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Vpt3D.h"
#include "GLI/mater_st.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/u_Draw.h"
#include "MTH/MTH3D.h"
#include "GLD/GLD_Pub.h"

#include "GLI/Object.h"
#include "GLI/mater_st.h"

#include "GLI/Material.h"
#include "GEO/color.h"
#include "GLI/GLI_Defn.h"

#include "GEO/GeoSprit.h"
#include "GMT/GmtFunct.h"

#include "GLD/GLD_Pub.h"

#include "GLI/Vpt3D.h"

MTH_tdxReal GLI_g_fZValueForSprite = MTH_C_ONE;
#define GLI_SPRITE_MATERIAL_MASK   (GLI_C_lAllIsEnable - GLI_C_lIsTestingBackface - GLI_C_lIsNotGrided)

#include "GAM/Actions/3dData.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"

extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bOneShotAnim;
extern float g_BaseTimeForParticleAnimation;

extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

#include <math.h>
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/mater_st.h"
#include "HIE/HieSpObj.h"
#include "SCT/Sector.h"

extern void FUN_004159E0(MTH_tdxReal xAlpha);
extern void FUN_00415B20(void);
extern void FUN_0041C6B0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);

extern MTH_tdxReal FUN_00415A60(void);

unsigned char __cdecl fn_bDisplaySky(void *hCamSector, void *hCamera, void *p_stVpt)
{
    struct GLD_tdstViewportAttributes_ *p_stVptAttr;
    SECT_tdxHandleOfSectorObject hSectorObject;
    MTH3D_tdstVector a3_stVector[3];
    float a4_a4_xCorner[4][4];
    float a4_a2_xUV[4][2];
    float xAlpha;
    long lSavedFog;

    p_stVptAttr = (struct GLD_tdstViewportAttributes_ *)p_stVpt;
    hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject((HIE_tdstSuperObject *)hCamSector);
    if (hSectorObject->pSkyVisualMaterial == NULL)
        return 0;

    MTH3D_M_vCopyVector(&a3_stVector[0], &((MAT_tdstTransformation *)hCamera)->stTransformMatrix.stCol_0);
    MTH3D_M_vCopyVector(&a3_stVector[1], &((MAT_tdstTransformation *)hCamera)->stTransformMatrix.stCol_1);
    MTH3D_M_vCopyVector(&a3_stVector[2], &((MAT_tdstTransformation *)hCamera)->stTransformMatrix.stCol_2);

    if (MTH3D_M_xGetZofVector(&a3_stVector[0]) > 0.9f)
        xAlpha = 0.0f;
    else
        xAlpha = (float)-(atan2(MTH3D_M_xGetYofVector(&a3_stVector[0]), MTH3D_M_xGetXofVector(&a3_stVector[0])) * 0.3183098861837907);

    a4_a4_xCorner[0][0] = (float)p_stVptAttr->dwClipLeftInPix;
    a4_a4_xCorner[0][1] = (float)p_stVptAttr->dwClipTopInPix;
    a4_a4_xCorner[1][0] = (float)p_stVptAttr->dwClipRightInPix;
    a4_a4_xCorner[1][1] = (float)p_stVptAttr->dwClipTopInPix;
    a4_a4_xCorner[2][0] = (float)p_stVptAttr->dwClipRightInPix;
    a4_a4_xCorner[2][1] = (float)p_stVptAttr->dwClipBottomInPix;
    a4_a4_xCorner[3][0] = (float)p_stVptAttr->dwClipLeftInPix;
    a4_a4_xCorner[3][1] = (float)p_stVptAttr->dwClipBottomInPix;

    a4_a2_xUV[0][0] = xAlpha;
    a4_a2_xUV[0][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]);
    a4_a2_xUV[1][0] = xAlpha + 1.0f;
    a4_a2_xUV[1][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]);
    a4_a2_xUV[2][0] = xAlpha + 1.0f;
    a4_a2_xUV[2][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]) + 1.0f;
    a4_a2_xUV[3][0] = xAlpha;
    a4_a2_xUV[3][1] = MTH3D_M_xGetZofVector(&a3_stVector[2]) + 1.0f;

    FUN_004159E0(1.0f);

    GLI_BIG_GLOBALS->hCurrentMaterial = hSectorObject->pSkyVisualMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBFF;
    lSavedFog = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_BIG_GLOBALS->xFogIsOn = 2;
    FUN_00415B20();
    FUN_0041C6B0(a4_a4_xCorner, a4_a2_xUV);
    GLI_BIG_GLOBALS->xFogIsOn = lSavedFog;
    return 1;
}

/* 0x0041CCF0 */
void GLI_vDisplayFrame(MTH3D_tdstVector *pPosition,
                       MTH3D_tdstVector *pDirection,
                       MTH_tdxReal Transparency,
                       GLD_tdstViewportAttributes *_p_stViewport)
{
    MTH_tdxReal xSavedAlpha;

    xSavedAlpha = FUN_00415A60();
    GLI_vSetGlobalAlpha(Transparency);

    gs_hDefaultMaterial->stAmbient.xB = 0.0f;
    gs_hDefaultMaterial->stAmbient.xG = 0.0f;
    gs_hDefaultMaterial->stAmbient.xR = 0.0f;

    GLI_vDraw2DSpriteWithPercent(
        _p_stViewport,
        pPosition->xX,  pPosition->xY,
        pDirection->xX, pDirection->xY,
        gs_hDefaultMaterial);

    FUN_004159E0(xSavedAlpha);
}

#include "SCT/Sector.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "HIE/HieSpObj.h"
#include "GLI/Specif/PC_UDraw.h"

#include "GLI/light.h"
#include "GEO/GeoObj.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DeviceState.h"
#include <math.h>
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern MAT_tdstTransformation GLI_g_stInvertedCameraMatrix;
extern unsigned long GLI_g_ulNbSpriteVertices;
extern GLI_tdstSpriteVertex *GLI_g_d_stSpriteVertices;
extern void FUN_00417A50(long lNbVertices);

long GLI_vDrawWorldSpriteWithUVsOpt(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, float xU0, float xV0, float xU1, float xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority)
{
    MTH3D_tdstVector stUp;
    MTH3D_tdstVector stRight;
    unsigned long ulSpriteColor;
    unsigned long lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    ulSpriteColor = GLI_M_ulColorOfBytes((unsigned char)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f), 255, 255, 255);
    stRight.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stRight.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stRight.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stUp.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stUp.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stUp.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    FUN_00417A50(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = p_stPosition->xX + stRight.xX + stUp.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = p_stPosition->xX + stRight.xX - stUp.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xX = p_stPosition->xX - stRight.xX + stUp.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = p_stPosition->xX - stRight.xX - stUp.xX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = p_stPosition->xZ + stRight.xZ - stUp.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = p_stPosition->xZ - stRight.xZ - stUp.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xZ = p_stPosition->xZ - stRight.xZ + stUp.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = p_stPosition->xZ + stRight.xZ + stUp.xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xY = p_stPosition->xY - stRight.xY + stUp.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = p_stPosition->xY + stRight.xY + stUp.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = p_stPosition->xY + stRight.xY - stUp.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = p_stPosition->xY - stRight.xY - stUp.xY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = ulSpriteColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = xV0;
    GLI_g_ulNbSpriteVertices += 4;
    return g_bHasTextureAnimationFinished;
}

unsigned long GLI_g_ulUnknown611258 = 0;

void FUN_0041D0D0(struct tdstFogParams_ *p_stFog)
{
    float xNear;
    float xFar;
    float xBlendStart;
    float xBlendEnd;
    float xStart;
    GEO_tdstColor stColor;

    xBlendStart = p_stFog->xBlendStart / 255.0f;
    xBlendEnd = p_stFog->xBlendEnd / 255.0f;
    xNear = p_stFog->xDepthStart;
    xFar = p_stFog->xDepthEnd;
    if (xFar - xNear != 0.0f)
    {
        if (xBlendStart == 0.0f)
            xStart = xNear;
        else
            xStart = (xNear * xBlendEnd - xFar * xBlendStart) / (xBlendEnd - xBlendStart);
    }
    else
        xStart = 0.0f;
    if (p_stFog->stColor.xR < 0.0f)
        p_stFog->stColor.xR = 0.0f;
    else if (p_stFog->stColor.xR > 1.0f)
        p_stFog->stColor.xR = 1.0f;
    if (p_stFog->stColor.xG < 0.0f)
        p_stFog->stColor.xG = 0.0f;
    else if (p_stFog->stColor.xG > 1.0f)
        p_stFog->stColor.xG = 1.0f;
    if (p_stFog->stColor.xB < 0.0f)
        p_stFog->stColor.xB = 0.0f;
    else if (p_stFog->stColor.xB > 1.0f)
        p_stFog->stColor.xB = 1.0f;
    if (GLI_BIG_GLOBALS->pvUnknown_5A588 != NULL && ((GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->p_stObj->xNbElements - 1 < GLI_BIG_GLOBALS->wUnknown_5A6D0 ? GLI_BIG_GLOBALS->p_stObj->xNbElements - 1 : GLI_BIG_GLOBALS->wUnknown_5A6D0])->ulUnknown48 != 6)
    {
        stColor.xR = (float)sqrt(p_stFog->stColor.xR * 0.5f);
        stColor.xG = (float)sqrt(p_stFog->stColor.xG * 0.5f);
        stColor.xB = (float)sqrt(p_stFog->stColor.xB * 0.5f);
        if (stColor.xR > 1.0f)
            stColor.xR = 1.0f;
        if (stColor.xG > 1.0f)
            stColor.xG = 1.0f;
        if (stColor.xB > 1.0f)
            stColor.xB = 1.0f;
        GLI_g_ulUnknown611258 = GLI_M_ulColor(0, stColor.xR * 255.0f, stColor.xG * 255.0f, stColor.xB * 255.0f);
    }
    else
        GLI_g_ulUnknown611258 = GLI_M_ulColor(0, p_stFog->stColor.xR * 255.0f, p_stFog->stColor.xG * 255.0f, p_stFog->stColor.xB * 255.0f);
    if (GLI_g_stRenderStates.xFogStart != xStart)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 36, *(DWORD *)&xStart);
        GLI_g_stRenderStates.xFogStart = xStart;
    }
    if (GLI_g_stRenderStates.xFogEnd != xFar)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 37, *(DWORD *)&xFar);
        GLI_g_stRenderStates.xFogEnd = xFar;
    }
    if (GLI_g_stRenderStates.ulFogColor != GLI_g_ulUnknown611258)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 34, GLI_g_ulUnknown611258);
        GLI_g_stRenderStates.ulFogColor = GLI_g_ulUnknown611258;
    }
}

void FUN_0041D380(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stBig = GLI_BIG_GLOBALS;

    if (p_stBig->xFogIsOn && p_stBig->p_stLastComputedFog != p_stBig->p_stActiveFog)
    {
        FUN_0041D0D0(p_stBig->p_stActiveFog);
        p_stBig->p_stLastComputedFog = p_stBig->p_stActiveFog;
    }
}

unsigned char GLI_g_ucUnknown5AE861 = 0xFF;

void FUN_0041D3C0(void);

long FUN_0041D3F0(void)
{
    FUN_0041D3C0();
    return 1;
}

void FUN_0041D3C0(void)
{
    if (GLI_g_stRenderStates.lZWriteEnable != 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 1);
        GLI_g_stRenderStates.lZWriteEnable = 1;
    }
    GLI_g_ucUnknown5AE861 = 0xFF;
}

void __cdecl GLI_vSetLensFlareRef(void *p_vRef)
{
}
