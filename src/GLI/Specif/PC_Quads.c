#undef _DLL
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "GLI/Specif/PC_DrawList.h"
#include "AGO/AGO2.h"
#include <stdlib.h>

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern IDirect3DIndexBuffer8 *GLI_g_p_stSpriteIndexBuffer;
extern unsigned char FUN_0040E6D0(void);
extern void FUN_0040E8E0(HRESULT hResult);
extern void FUN_0041F900(void);
extern void FUN_00415150(struct GLI_tdstMaterial_ *hMaterial);
extern void MAT_fn_vInvert(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hSource);
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *_p_stDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stSource);

IDirect3DVertexBuffer8   *GLI_g_p_stQuadVertexBuffer;
struct GLI_tdstMaterial_ *GLI_g_hQuadMaterial;
extern long DAT_005AF0EC;
extern unsigned long DAT_006152C8;
GLI_tdstSpriteVertex     *GLI_g_p_stQuadPosition;
GLI_tdstSpriteVertex     *GLI_g_p_stQuadVertex;
unsigned long             GLI_g_ulNbQuadVertices;
MTH3D_tdstVector          GLI_g_stQuadAxisZ;
MTH3D_tdstVector          GLI_g_stQuadAxisX;
struct GLI_tdstCamera_   *GLI_g_p_stQuadCamera;

typedef struct GLI_tdstQuadGenerator_
{
    long  lUnknown00;
    float xSizeX;
    float xSizeY;
} GLI_tdstQuadGenerator;

typedef struct GLI_tdstQuadParticle_
{
    MTH3D_tdstVector stPosition;
    long             lUnknown0C;
    GEO_tdstColor    stColor;
    unsigned char    ucState;
    unsigned char    bNewStrip;
    unsigned char    a18_ucUnknown22[18];
} GLI_tdstQuadParticle;

extern struct GLD_tdstViewportAttributes_ *GLI_g_p_stQuadViewport;

#define GLI_M_xRand(x, y) ((x) + ((((float)rand()) * ((y) - (x))) / (float)RAND_MAX))

extern unsigned long DAT_006152B8;
extern float DAT_00628860;

IDirect3DVertexBuffer8 *FUN_004273F0(long lNbQuads);
IDirect3DIndexBuffer8 *FUN_00427450(long lNbQuads);
void FUN_004254B0(void);
void FUN_00425010(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lParam);
void FUN_00425730(MAT_tdstTransformation *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_004255E0(MAT_tdstTransformation *p_stTransform, MAT_tdstTransformation *p_stObject, float xSizeX, float xSizeY);

void FUN_00424DD0(struct GLI_tdstCamera_ *p_stCam, long lNbPoints, GLI_tdstAligned3DVector *p_stSource, GLI_tdstAligned3DVector *p_stDest)
{
    GLI_tdstAligned3DVector *p_stEnd;
    float xScale, xX, xY;
    long i;

    p_stEnd = p_stDest + lNbPoints;
    switch (p_stCam->lCameraMode)
    {
    case 102:
    case 103:
        for (; p_stDest < p_stEnd; p_stDest++, p_stSource++)
        {
            p_stDest->xZ = MTH_fn_fInverseOpt(p_stSource->xZ);
            xScale = p_stDest->xZ * p_stCam->xScreen;
            p_stDest->xZ *= 1.0f / 4.0f;
            xX = xScale * p_stSource->xX;
            p_stDest->xX = xX * p_stCam->stScale.xX + p_stCam->stTrans.xX;
            xY = xScale * p_stSource->xY;
            p_stDest->xY = xY * p_stCam->stScale.xY + p_stCam->stTrans.xY;
        }
        break;
    case 100:
    case 101:
        for (i = 0; i < lNbPoints; i++)
        {
            p_stDest[i].xZ = 1.0f;
            xX = p_stSource[i].xX;
            p_stDest[i].xX = xX * p_stCam->stScale.xX + p_stCam->stTrans.xX;
            xY = p_stSource[i].xY;
            p_stDest[i].xY = xY * p_stCam->stScale.xY + p_stCam->stTrans.xY;
        }
        break;
    }
}

void FUN_00424ED0(long lNbPoints, MTH3D_tdstVector* a_stSource, GLI_tdstAligned3DVector* a_stDest, MAT_tdstTransformation* p_stMatrix)
{
    GLI_tdstAligned3DVector* p_stEnd;

    p_stEnd = a_stDest + lNbPoints;
    while (a_stDest < p_stEnd)
    {
        MTH4D_vMulMatrixVertexASM((MTH3D_tdstVector*)a_stDest, &p_stMatrix->stTransformMatrix, a_stSource);
        a_stDest++;
        a_stSource++;
    }
}

void FUN_004254B0(void)
{
    if (GLI_g_ulNbQuadVertices > 0)
    {
    GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}

void FUN_00425730(MAT_tdstTransformation *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stQuadCamera = *(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    MAT_fn_vInvert(p_stInverse, &GLI_g_p_stQuadCamera->stMatrix);
}

float FUN_00426620(MTH3D_tdstVector *p_stVertex)
{
    MTH3D_tdstVector stCamera;
    MTH3D_tdstVector stVertex;
    MAT_tdstTransformation stInverted;

    MAT_fn_vInvert(&stInverted, GLI_BIG_GLOBALS->gs_st_CameraMatrix);
    POS_fn_vGetTranslationVector(&stInverted, &stCamera);
    MAT_fn_vApplyOnVertex(&stVertex, GLI_BIG_GLOBALS->gs_st_CurrentMatrix, p_stVertex);
    stVertex.xX -= stCamera.xX;
    stVertex.xY -= stCamera.xY;
    stVertex.xZ -= stCamera.xZ;
    DAT_005AF0EC = 10000;
    DAT_006152C8 = 0;
    return MTH_M_xSqrt(MTH3D_M_xDotProductVectorORG(&stVertex, &stVertex));
}

/* 0x00427580 */
void GLI_v_StartDrawingRain(GLD_tdstViewportAttributes *_p_stViewport)
{
    GLI_tdstDrawMatrix stMatrix;

    stMatrix.a4_a4_f[0][1] = stMatrix.a4_a4_f[0][2] = stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][2] = stMatrix.a4_a4_f[1][3] = 0.0f;
    stMatrix.a4_a4_f[2][0] = stMatrix.a4_a4_f[2][1] = stMatrix.a4_a4_f[2][3] = stMatrix.a4_a4_f[3][0] = stMatrix.a4_a4_f[3][1] = stMatrix.a4_a4_f[3][2] = 0.0f;
    stMatrix.a4_a4_f[0][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[2][2] = stMatrix.a4_a4_f[3][3] = 1.0f;
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 256, &stMatrix) < 0)
        return;
    if (GLI_g_p_stQuadVertexBuffer == NULL)
    {
        GLI_g_p_stQuadVertexBuffer = FUN_004273F0(500);
        GLI_g_p_stSpriteIndexBuffer = FUN_00427450(500);
    }
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    if (GLI_g_p_stQuadVertexBuffer != NULL && GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) >= 0)
        GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
    else
        GLI_g_p_stQuadVertex = NULL;
}

long FUN_004276B0(struct GLI_tdstMaterial_ *hMaterial)
{
    if (hMaterial != NULL && hMaterial->uwNumberOfDisplayNode > 1)
    {
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        FUN_00415150(hMaterial);
    }
    return 0;
}

void FUN_00425010(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lParam)
{
    MAT_tdstTransformation stInverse;

    if (GLI_g_p_stQuadVertexBuffer == NULL)
    {
        GLI_g_p_stQuadVertexBuffer = FUN_004273F0(500);
        GLI_g_p_stSpriteIndexBuffer = FUN_00427450(500);
    }
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    *GLI_g_hQuadMaterial = *GLI_BIG_GLOBALS->hCurrentMaterial;
    GLI_g_hQuadMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = 0.0f;
    GLI_g_hQuadMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_hQuadMaterial;
    GLI_BIG_GLOBALS->pvUnknown_5A588 = NULL;
    FUN_0041F900();
    GLI_g_p_stQuadCamera = *(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    MAT_fn_vInvert(&stInverse, &GLI_g_p_stQuadCamera->stMatrix);
    GLI_g_stQuadAxisX.xX = stInverse.stTransformMatrix.stCol_0.xX * xSizeX;
    GLI_g_stQuadAxisX.xY = stInverse.stTransformMatrix.stCol_0.xY * xSizeX;
    GLI_g_stQuadAxisX.xZ = stInverse.stTransformMatrix.stCol_0.xZ * xSizeX;
    GLI_g_stQuadAxisZ.xX = stInverse.stTransformMatrix.stCol_1.xX * xSizeY;
    GLI_g_stQuadAxisZ.xY = stInverse.stTransformMatrix.stCol_1.xY * xSizeY;
    GLI_g_stQuadAxisZ.xZ = stInverse.stTransformMatrix.stCol_1.xZ * xSizeY;
    if (GLI_g_p_stQuadVertexBuffer != NULL && GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) >= 0)
        GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
    else
        GLI_g_p_stQuadVertex = NULL;
}

void FUN_00425160(MTH3D_tdstVector *p_stCenter, GEO_tdstColor *p_stColor)
{
    MTH3D_tdstVector stCenter, stInCamera;
    float xAlpha, xDistance;
    unsigned long ulColor;

    MTH3D_M_vCopyVector(&stCenter, p_stCenter);
    MAT_fn_vApplyOnVertex(&stInCamera, &GLI_g_p_stQuadCamera->stMatrix, &stCenter);
    xDistance = stInCamera.xZ * stInCamera.xZ;
    xAlpha = p_stColor->xA;
    if (xDistance <= 9.0f)
        xAlpha = 0.0f;
    else if (xDistance < 25.0f)
        xAlpha = xAlpha * (xDistance - 9.0f) * 0.0625f;
    if (GLI_g_p_stQuadVertex != NULL)
    {
        ulColor = ((((((long)(xAlpha * 255.0f) << 8) | (long)(p_stColor->xR * 255.0f)) << 8) | (long)(p_stColor->xG * 255.0f)) << 8) | (long)(p_stColor->xB * 255.0f);
        GLI_g_p_stQuadPosition[0].stPosition.xX = p_stCenter->xX - GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisZ.xX;
        GLI_g_p_stQuadPosition[0].stPosition.xY = p_stCenter->xY - GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisZ.xY;
        GLI_g_p_stQuadPosition[0].stPosition.xZ = p_stCenter->xZ - GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisZ.xZ;
        GLI_g_p_stQuadVertex[0].ulColor = ulColor;
        GLI_g_p_stQuadPosition[0].xU = 0.0f;
        GLI_g_p_stQuadPosition[0].xV = 0.0f;
        GLI_g_p_stQuadPosition[1].stPosition.xX = GLI_g_stQuadAxisX.xX + p_stCenter->xX - GLI_g_stQuadAxisZ.xX;
        GLI_g_p_stQuadPosition[1].stPosition.xY = GLI_g_stQuadAxisX.xY + p_stCenter->xY - GLI_g_stQuadAxisZ.xY;
        GLI_g_p_stQuadPosition[1].stPosition.xZ = GLI_g_stQuadAxisX.xZ + p_stCenter->xZ - GLI_g_stQuadAxisZ.xZ;
        GLI_g_p_stQuadVertex[1].ulColor = ulColor;
        GLI_g_p_stQuadPosition[1].xU = 1.0f;
        GLI_g_p_stQuadPosition[1].xV = 0.0f;
        GLI_g_p_stQuadPosition[2].stPosition.xX = GLI_g_stQuadAxisZ.xX + p_stCenter->xX + GLI_g_stQuadAxisX.xX;
        GLI_g_p_stQuadPosition[2].stPosition.xY = GLI_g_stQuadAxisZ.xY + p_stCenter->xY + GLI_g_stQuadAxisX.xY;
        GLI_g_p_stQuadPosition[2].stPosition.xZ = GLI_g_stQuadAxisZ.xZ + p_stCenter->xZ + GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stQuadVertex[2].ulColor = ulColor;
        GLI_g_p_stQuadPosition[2].xU = 1.0f;
        GLI_g_p_stQuadPosition[2].xV = 1.0f;
        GLI_g_p_stQuadPosition[3].stPosition.xX = p_stCenter->xX - GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisZ.xX;
        GLI_g_p_stQuadPosition[3].stPosition.xY = p_stCenter->xY - GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisZ.xY;
        GLI_g_p_stQuadPosition[3].stPosition.xZ = p_stCenter->xZ - GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisZ.xZ;
        GLI_g_p_stQuadVertex[3].ulColor = ulColor;
        GLI_g_p_stQuadPosition[3].xU = 0.0f;
        GLI_g_p_stQuadPosition[3].xV = 1.0f;
        GLI_g_p_stQuadPosition += 4;
        GLI_g_p_stQuadVertex += 4;
        GLI_g_ulNbQuadVertices += 4;
    }
    if (GLI_g_ulNbQuadVertices >= 496)
    {
    GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
            GLI_g_p_stQuadVertex = NULL;
        GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
        GLI_g_ulNbQuadVertices = 0;
    }
}

extern void MAT_fn_vApplyOnVector(MTH3D_tdstVector *_p_stDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stSource);

void FUN_004255E0(MAT_tdstTransformation *p_stTransform, MAT_tdstTransformation *p_stObject, float xSizeX, float xSizeY)
{
    MTH3D_tdstVector stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    GLI_g_stQuadAxisZ.xX = p_stObject->stTransformMatrix.stCol_2.xX;
    GLI_g_stQuadAxisZ.xY = p_stObject->stTransformMatrix.stCol_2.xY;
    GLI_g_stQuadAxisZ.xZ = p_stObject->stTransformMatrix.stCol_2.xZ;
    MTH3D_M_vCrossProductVectorASM(&stCross, &GLI_g_stQuadAxisZ, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stQuadAxisX, &stCross);
    GLI_g_stQuadAxisX.xX *= xSizeX;
    GLI_g_stQuadAxisX.xY *= xSizeX;
    GLI_g_stQuadAxisX.xZ *= xSizeX;
    GLI_g_stQuadAxisZ.xX *= xSizeY;
    GLI_g_stQuadAxisZ.xY *= xSizeY;
    GLI_g_stQuadAxisZ.xZ *= xSizeY;
}

void FUN_004276E0(MAT_tdstTransformation *p_stTransform, MTH3D_tdstVector *p_stAxis, float xSizeX, float xSizeY)
{
    MTH3D_tdstVector stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    GLI_g_stQuadAxisZ.xX = p_stAxis->xX;
    GLI_g_stQuadAxisZ.xY = p_stAxis->xY;
    GLI_g_stQuadAxisZ.xZ = p_stAxis->xZ;
    MTH3D_M_vNormalizeVector(&GLI_g_stQuadAxisZ, &GLI_g_stQuadAxisZ);
    MTH3D_M_vCrossProductVectorASM(&stCross, &GLI_g_stQuadAxisZ, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stQuadAxisX, &stCross);
    GLI_g_stQuadAxisX.xX = GLI_g_stQuadAxisX.xX * xSizeX;
    GLI_g_stQuadAxisX.xY = GLI_g_stQuadAxisX.xY * xSizeX;
    GLI_g_stQuadAxisX.xZ = GLI_g_stQuadAxisX.xZ * xSizeX;
    GLI_g_stQuadAxisZ.xX = GLI_g_stQuadAxisZ.xX * xSizeY;
    GLI_g_stQuadAxisZ.xY = GLI_g_stQuadAxisZ.xY * xSizeY;
    GLI_g_stQuadAxisZ.xZ = GLI_g_stQuadAxisZ.xZ * xSizeY;
}

void FUN_00425540(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    float xSizeX, xSizeY;
    unsigned long i;

    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stQuadViewport, 1);
    for (i = 0; i < ulNbParticles; i++)
        FUN_00425160(&d_stParticle[i].stPosition, &d_stParticle[i].stColor);
    FUN_004254B0();
}

void FUN_00425750(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    MAT_tdstTransformation stInverse;
    GEO_tdstColor stDiffuse;
    float xPositionX, xPositionY, xPositionZ, xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xSizeX, xSizeY;
    float xStepU, xStepV, xU, xV;
    unsigned long ulPacked, ulNbColumns, ulNbRows, ulNbFrames, ulFrame;
    long lRow;
    unsigned long ulColor, ulNbLayers, i;

    GLI_xGetMaterialDiffuseCoef((struct GLI_tdstMaterial_ *)p_stGenerator, &stDiffuse);
    ulPacked = (unsigned long)stDiffuse.xB;
    ulNbColumns = ulPacked & 0xFF;
    ulNbRows = (ulPacked >> 8) & 0xFF;
    ulNbFrames = (ulPacked >> 16) & 0xFF;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (float)ulNbColumns;
    xStepV = 1.0f / (float)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)(DAT_00628860 * 20.0f) % ulNbFrames;
    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425730(&stInverse, GLI_g_p_stQuadViewport);
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stQuadViewport, 1);
    xStepU = -xStepU;
    xStepV = -xStepV;
    ulNbLayers = DAT_006152B8;
    xSumX = GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisZ.xX;
    xSumY = GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisZ.xY;
    xSumZ = GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisZ.xZ;
    xDiffX = GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisZ.xX;
    xDiffY = GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisZ.xY;
    xDiffZ = GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisZ.xZ;
    for (i = 0; i < ulNbParticles; i += ulNbLayers)
    {
        if (d_stParticle[i].ucState != 2)
        {
            xPositionX = d_stParticle[i].stPosition.xX;
            xPositionY = d_stParticle[i].stPosition.xY;
            xPositionZ = d_stParticle[i].stPosition.xZ;
            lRow = ulFrame / ulNbColumns;
            xU = -((float)(ulFrame - lRow * ulNbColumns) * xStepU);
            xV = (float)lRow * xStepV + 1.0f;
            ulFrame++;
            if (ulFrame == ulNbFrames)
                ulFrame = 0;
            ulColor = ((((((long)(d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)(d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)(d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)(d_stParticle[i].stColor.xB * 255.0f);
            GLI_g_p_stQuadPosition[0].stPosition.xX = xPositionX - xSumX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xPositionY - xSumY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xPositionZ - xSumZ;
            GLI_g_p_stQuadVertex[0].ulColor = ulColor;
            GLI_g_p_stQuadPosition[0].xU = xU;
            GLI_g_p_stQuadPosition[0].xV = xV + xStepV;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xPositionX + xDiffX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xPositionY + xDiffY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xPositionZ + xDiffZ;
            GLI_g_p_stQuadVertex[1].ulColor = ulColor;
            GLI_g_p_stQuadPosition[1].xU = xU - xStepU;
            GLI_g_p_stQuadPosition[1].xV = xV + xStepV;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xPositionX + xSumX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xPositionY + xSumY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xPositionZ + xSumZ;
            GLI_g_p_stQuadVertex[2].ulColor = ulColor;
            GLI_g_p_stQuadPosition[2].xU = xU - xStepU;
            GLI_g_p_stQuadPosition[2].xV = xV;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xPositionX - xDiffX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xPositionY - xDiffY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xPositionZ - xDiffZ;
            GLI_g_p_stQuadVertex[3].ulColor = ulColor;
            GLI_g_p_stQuadPosition[3].xU = xU;
            GLI_g_p_stQuadPosition[3].xV = xV;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
            if (GLI_g_ulNbQuadVertices >= 496)
            {
                GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
                if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                    GLI_g_p_stQuadVertex = NULL;
                GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
                GLI_g_ulNbQuadVertices = 0;
            }
        }
    }
    FUN_004254B0();
}

void FUN_00425C30(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    MAT_tdstTransformation stInverse;
    float xPositionX, xPositionY, xPositionZ, xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xSizeX, xSizeY;
    unsigned long ulColor, ulNbLayers, i;
    unsigned long j;
    long bNewStrip;

    if (ulNbParticles == 0)
        return;
    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425730(&stInverse, GLI_g_p_stQuadViewport);
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stQuadViewport, 1);
    ulNbLayers = DAT_006152B8;
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewStrip = 1;
    if (GLI_g_p_stQuadVertex != NULL)
    {
    for (i = 0; i < ulNbParticles; i += ulNbLayers)
    {
        if (bNewStrip)
        {
            bNewStrip = 0;
            FUN_004255E0(&stInverse, (MAT_tdstTransformation *)&d_stParticle[i], xSizeX, xSizeY);
            xSumX = GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisZ.xX;
            xSumY = GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisZ.xY;
            xSumZ = GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisZ.xZ;
            xDiffX = GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisZ.xX;
            xDiffY = GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisZ.xY;
            xDiffZ = GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisZ.xZ;
        }
        if (d_stParticle[i].ucState != 2)
        {
            xPositionX = d_stParticle[i].stPosition.xX;
            xPositionY = d_stParticle[i].stPosition.xY;
            xPositionZ = d_stParticle[i].stPosition.xZ;
            ulColor = ((((((long)(d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)(d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)(d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)(d_stParticle[i].stColor.xB * 255.0f);
            GLI_g_p_stQuadPosition[0].stPosition.xX = xPositionX - xSumX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xPositionY - xSumY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xPositionZ - xSumZ;
            GLI_g_p_stQuadVertex[0].ulColor = ulColor;
            GLI_g_p_stQuadPosition[0].xU = 0.0f;
            GLI_g_p_stQuadPosition[0].xV = 0.0f;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xPositionX + xSumX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xPositionY + xSumY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xPositionZ + xSumZ;
            GLI_g_p_stQuadVertex[1].ulColor = ulColor;
            GLI_g_p_stQuadPosition[1].xU = 1.0f;
            GLI_g_p_stQuadPosition[1].xV = 0.0f;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xPositionX + xDiffX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xPositionY + xDiffY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xPositionZ + xDiffZ;
            GLI_g_p_stQuadVertex[2].ulColor = ulColor;
            GLI_g_p_stQuadPosition[2].xU = 1.0f;
            GLI_g_p_stQuadPosition[2].xV = 1.0f;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xPositionX - xDiffX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xPositionY - xDiffY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xPositionZ - xDiffZ;
            GLI_g_p_stQuadVertex[3].ulColor = ulColor;
            GLI_g_p_stQuadPosition[3].xU = 0.0f;
            GLI_g_p_stQuadPosition[3].xV = 1.0f;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
            if (GLI_g_ulNbQuadVertices >= 496)
            {
                GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
                if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                    GLI_g_p_stQuadVertex = NULL;
                GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
                GLI_g_ulNbQuadVertices = 0;
            }
        }
        for (j = i + 1; j <= i + ulNbLayers; j++)
        {
            if (d_stParticle[j].bNewStrip)
                bNewStrip = 1;
        }
    }
    }
    FUN_004254B0();
}

void FUN_00426090(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    MAT_tdstTransformation stInverse;
    GEO_tdstColor stDiffuse;
    float xPositionX, xPositionY, xPositionZ, xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xSizeX, xSizeY;
    float xStepU, xStepV, xU, xV;
    unsigned long ulPacked, ulNbColumns, ulNbRows, ulNbFrames, ulFrame;
    long lRow;
    unsigned long ulColor, ulNbLayers, i;
    unsigned long j;
    long bNewStrip;

    GLI_xGetMaterialDiffuseCoef((struct GLI_tdstMaterial_ *)p_stGenerator, &stDiffuse);
    ulPacked = (unsigned long)stDiffuse.xB;
    ulNbColumns = ulPacked & 0xFF;
    ulNbRows = (ulPacked >> 8) & 0xFF;
    ulNbFrames = (ulPacked >> 16) & 0xFF;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (float)ulNbColumns;
    xStepV = 1.0f / (float)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)(DAT_00628860 * 20.0f) % ulNbFrames;
    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425730(&stInverse, GLI_g_p_stQuadViewport);
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stQuadViewport, 1);
    ulNbLayers = DAT_006152B8;
    xStepU = -xStepU;
    xStepV = -xStepV;
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewStrip = 1;
    for (i = 0; i < ulNbParticles; i += ulNbLayers)
    {
        if (bNewStrip)
        {
            bNewStrip = 0;
            FUN_004255E0(&stInverse, (MAT_tdstTransformation *)&d_stParticle[i], xSizeX, xSizeY);
            xSumX = GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisZ.xX;
            xSumY = GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisZ.xY;
            xSumZ = GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisZ.xZ;
            xDiffX = GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisZ.xX;
            xDiffY = GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisZ.xY;
            xDiffZ = GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisZ.xZ;
        }
        if (d_stParticle[i].ucState != 2)
        {
            xPositionX = d_stParticle[i].stPosition.xX;
            xPositionY = d_stParticle[i].stPosition.xY;
            xPositionZ = d_stParticle[i].stPosition.xZ;
            lRow = ulFrame / ulNbColumns;
            xU = -((float)(ulFrame - lRow * ulNbColumns) * xStepU);
            xV = (float)lRow * xStepV + 1.0f;
            ulFrame++;
            if (ulFrame == ulNbFrames)
                ulFrame = 0;
            ulColor = ((((((long)(d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)(d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)(d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)(d_stParticle[i].stColor.xB * 255.0f);
            GLI_g_p_stQuadPosition[0].stPosition.xX = xPositionX - xSumX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xPositionY - xSumY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xPositionZ - xSumZ;
            GLI_g_p_stQuadVertex[0].ulColor = ulColor;
            GLI_g_p_stQuadPosition[0].xU = xU;
            GLI_g_p_stQuadPosition[0].xV = xV + xStepV;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xPositionX + xDiffX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xPositionY + xDiffY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xPositionZ + xDiffZ;
            GLI_g_p_stQuadVertex[1].ulColor = ulColor;
            GLI_g_p_stQuadPosition[1].xU = xU - xStepU;
            GLI_g_p_stQuadPosition[1].xV = xV + xStepV;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xPositionX + xSumX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xPositionY + xSumY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xPositionZ + xSumZ;
            GLI_g_p_stQuadVertex[2].ulColor = ulColor;
            GLI_g_p_stQuadPosition[2].xU = xU - xStepU;
            GLI_g_p_stQuadPosition[2].xV = xV;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xPositionX - xDiffX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xPositionY - xDiffY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xPositionZ - xDiffZ;
            GLI_g_p_stQuadVertex[3].ulColor = ulColor;
            GLI_g_p_stQuadPosition[3].xU = xU;
            GLI_g_p_stQuadPosition[3].xV = xV;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
            if (GLI_g_ulNbQuadVertices >= 496)
            {
                GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
                if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                    GLI_g_p_stQuadVertex = NULL;
                GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
                GLI_g_ulNbQuadVertices = 0;
            }
        }
        for (j = i + 1; j <= i + ulNbLayers; j++)
        {
            if (d_stParticle[j].bNewStrip)
                bNewStrip = 1;
        }
    }
    FUN_004254B0();
}

/* 0x00427870 */
void GLI_vDisplaySerialParticleRain(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_RainParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    float xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    if (GLI_g_p_stQuadVertexBuffer == NULL)
    {
        GLI_g_p_stQuadVertexBuffer = FUN_004273F0(500);
        GLI_g_p_stSpriteIndexBuffer = FUN_00427450(500);
    }
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    FUN_00425730(&stInverse, p_stViewportAttributes);
    FUN_004276E0(&stInverse, (MTH3D_tdstVector *)&pParticleArray->Direction, sx, sy);
    xAxisXX = GLI_g_stQuadAxisX.xX;
    xAxisXY = GLI_g_stQuadAxisX.xY;
    xAxisXZ = GLI_g_stQuadAxisX.xZ;
    xAxisZX = GLI_g_stQuadAxisZ.xX;
    xAxisZY = GLI_g_stQuadAxisZ.xY;
    xAxisZZ = GLI_g_stQuadAxisZ.xZ;
    if (GLI_g_p_stQuadVertex != NULL)
    {
        for (i = NumberOfParticles; i != 0; i--)
        {
            if (pParticleArray->Flags == 0)
            {
                ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
                xX = pParticleArray->Position.xX;
                xY = pParticleArray->Position.xY;
                xZ = pParticleArray->Position.xZ;
                GLI_g_p_stQuadPosition[0].stPosition.xX = xX - xAxisXX - xAxisZX;
                GLI_g_p_stQuadPosition[0].stPosition.xY = xY - xAxisXY - xAxisZY;
                GLI_g_p_stQuadPosition[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
                GLI_g_p_stQuadVertex[0].ulColor = ulColor;
                GLI_g_p_stQuadPosition[0].xU = 1.0f;
                GLI_g_p_stQuadPosition[0].xV = 1.0f;
                GLI_g_p_stQuadPosition[1].stPosition.xX = xX + xAxisXX - xAxisZX;
                GLI_g_p_stQuadPosition[1].stPosition.xY = xY + xAxisXY - xAxisZY;
                GLI_g_p_stQuadPosition[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
                GLI_g_p_stQuadVertex[1].ulColor = ulColor;
                GLI_g_p_stQuadPosition[1].xU = 0.0f;
                GLI_g_p_stQuadPosition[1].xV = 1.0f;
                GLI_g_p_stQuadPosition[2].stPosition.xX = xX + xAxisZX + xAxisXX;
                GLI_g_p_stQuadPosition[2].stPosition.xY = xY + xAxisZY + xAxisXY;
                GLI_g_p_stQuadPosition[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
                GLI_g_p_stQuadVertex[2].ulColor = ulColor;
                GLI_g_p_stQuadPosition[2].xU = 0.0f;
                GLI_g_p_stQuadPosition[2].xV = 0.0f;
                GLI_g_p_stQuadPosition[3].stPosition.xX = xX - xAxisXX + xAxisZX;
                GLI_g_p_stQuadPosition[3].stPosition.xY = xY - xAxisXY + xAxisZY;
                GLI_g_p_stQuadPosition[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
                GLI_g_p_stQuadVertex[3].ulColor = ulColor;
                GLI_g_p_stQuadPosition[3].xU = 1.0f;
                GLI_g_p_stQuadPosition[3].xV = 0.0f;
                GLI_g_p_stQuadPosition += 4;
                GLI_g_p_stQuadVertex += 4;
                GLI_g_ulNbQuadVertices += 4;
            }
            if (GLI_g_ulNbQuadVertices >= 496)
            {
                GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
                if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                    GLI_g_p_stQuadVertex = NULL;
                GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
                GLI_g_ulNbQuadVertices = 0;
            }
            pParticleArray++;
        }
        if (GLI_g_ulNbQuadVertices > 0)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            GLI_g_ulNbQuadVertices = 0;
        }
        else
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    }
}

/* 0x00427CA0 */
void GLI_vDisplaySerialFlow(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_RainParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    float xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    FUN_00425730(&stInverse, p_stViewportAttributes);
    xAxisXX = stInverse.stTransformMatrix.stCol_0.xX * sx;
    xAxisXY = stInverse.stTransformMatrix.stCol_0.xY * sx;
    xAxisXZ = stInverse.stTransformMatrix.stCol_0.xZ * sx;
    xAxisZX = stInverse.stTransformMatrix.stCol_1.xX * sy;
    xAxisZY = stInverse.stTransformMatrix.stCol_1.xY * sy;
    xAxisZZ = stInverse.stTransformMatrix.stCol_1.xZ * sy;
    if (GLI_g_p_stQuadVertex != NULL)
    {
        for (i = NumberOfParticles; i != 0; i--)
        {
            if (pParticleArray->Flags == 0)
            {
                ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
                xX = pParticleArray->Position.xX;
                xY = pParticleArray->Position.xY;
                xZ = pParticleArray->Position.xZ;
                GLI_g_p_stQuadPosition[0].stPosition.xX = xX - xAxisXX - xAxisZX;
                GLI_g_p_stQuadPosition[0].stPosition.xY = xY - xAxisXY - xAxisZY;
                GLI_g_p_stQuadPosition[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
                GLI_g_p_stQuadVertex[0].ulColor = ulColor;
                GLI_g_p_stQuadPosition[0].xU = 1.0f;
                GLI_g_p_stQuadPosition[0].xV = 1.0f;
                GLI_g_p_stQuadPosition[1].stPosition.xX = xX + xAxisXX - xAxisZX;
                GLI_g_p_stQuadPosition[1].stPosition.xY = xY + xAxisXY - xAxisZY;
                GLI_g_p_stQuadPosition[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
                GLI_g_p_stQuadVertex[1].ulColor = ulColor;
                GLI_g_p_stQuadPosition[1].xU = 0.0f;
                GLI_g_p_stQuadPosition[1].xV = 1.0f;
                GLI_g_p_stQuadPosition[2].stPosition.xX = xX + xAxisZX + xAxisXX;
                GLI_g_p_stQuadPosition[2].stPosition.xY = xY + xAxisZY + xAxisXY;
                GLI_g_p_stQuadPosition[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
                GLI_g_p_stQuadVertex[2].ulColor = ulColor;
                GLI_g_p_stQuadPosition[2].xU = 0.0f;
                GLI_g_p_stQuadPosition[2].xV = 0.0f;
                GLI_g_p_stQuadPosition[3].stPosition.xX = xX - xAxisXX + xAxisZX;
                GLI_g_p_stQuadPosition[3].stPosition.xY = xY - xAxisXY + xAxisZY;
                GLI_g_p_stQuadPosition[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
                GLI_g_p_stQuadVertex[3].ulColor = ulColor;
                GLI_g_p_stQuadPosition[3].xU = 1.0f;
                GLI_g_p_stQuadPosition[3].xV = 0.0f;
                GLI_g_p_stQuadPosition += 4;
                GLI_g_p_stQuadVertex += 4;
                GLI_g_ulNbQuadVertices += 4;
            }
            if (GLI_g_ulNbQuadVertices >= 496)
            {
                GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
                GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
                GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
                GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
                if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                    GLI_g_p_stQuadVertex = NULL;
                GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
                GLI_g_ulNbQuadVertices = 0;
            }
            pParticleArray++;
        }
        if (GLI_g_ulNbQuadVertices > 0)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            GLI_g_ulNbQuadVertices = 0;
        }
        else
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    }
}

/* 0x00428090 */
void GLI_v_DisplayLightning(GLD_tdstViewportAttributes *p_stViewport, MTH3D_tdstVector *p_stEnd, MTH3D_tdstVector *p_stStart, struct GLI_tdstMaterial_ *hMaterial, float xSize)
{
    GLI_tdstDrawMatrix stMatrix;
    MAT_tdstTransformation stInverse;
    MTH3D_tdstVector stDelta, stStep, stPrevious, stCurrent, stNew, stDirection, stBranch;
    unsigned long ulColor, ulBranchColor;
    float xLength, xAmplitude, xAlpha;
    long i;

    stMatrix.a4_a4_f[0][1] = stMatrix.a4_a4_f[0][2] = stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][2] = stMatrix.a4_a4_f[1][3] = 0.0f;
    stMatrix.a4_a4_f[2][0] = stMatrix.a4_a4_f[2][1] = stMatrix.a4_a4_f[2][3] = stMatrix.a4_a4_f[3][0] = stMatrix.a4_a4_f[3][1] = stMatrix.a4_a4_f[3][2] = 0.0f;
    stMatrix.a4_a4_f[0][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[2][2] = stMatrix.a4_a4_f[3][3] = 1.0f;
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 256, &stMatrix) < 0)
        return;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    FUN_0041F900();
    if (GLI_g_p_stQuadVertexBuffer == NULL)
    {
        GLI_g_p_stQuadVertexBuffer = FUN_004273F0(500);
        GLI_g_p_stSpriteIndexBuffer = FUN_00427450(500);
    }
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    if (GLI_g_p_stQuadVertexBuffer == NULL || GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
    {
        GLI_g_p_stQuadVertex = NULL;
        return;
    }
    GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
    MTH3D_M_vSubVector(&stDelta, p_stEnd, p_stStart);
    MTH3D_M_vCopyVector(&stStep, &stDelta);
    stStep.xX = stStep.xX / 7.0f;
    stStep.xY = stStep.xY / 7.0f;
    stStep.xZ = stStep.xZ / 7.0f;
    xLength = MTH3D_M_xNormVector(&stDelta);
    xAmplitude = xLength / 14.0f;
    {
        float xInverse = 1.0f / xLength;

        MTH3D_M_vMulScalarVector(&stDelta, xInverse, &stDelta);
    }
    FUN_00425730(&stInverse, p_stViewport);
    MTH3D_M_vCopyVector(&stPrevious, p_stStart);
    MTH3D_M_vCopyVector(&stCurrent, &stPrevious);
    xAlpha = GLI_M_xRand(0.0f, 255.0f);
    GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha / 255.0f;
    ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)xAlpha, 255, 255, 255);
    ulBranchColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlpha * 0.1f), 255, 255, 255);
    for (i = 0; i < 7; i++)
    {
        MTH3D_M_vAddVector(&stNew, &stCurrent, &stStep);
        MTH3D_M_vCopyVector(&stCurrent, &stNew);
        if (i != 6)
        {
            stNew.xX += GLI_M_xRand(-xAmplitude, xAmplitude);
            stNew.xY += GLI_M_xRand(-xAmplitude, xAmplitude);
        }
        MTH3D_M_vSubVector(&stDirection, &stNew, &stPrevious);
        {
            float xInverse = 1.0f / MTH3D_M_xNormVector(&stDirection);

            MTH3D_M_vMulScalarVector(&stDirection, xInverse, &stDirection);
        }
        FUN_004276E0(&stInverse, &stDirection, xSize, 1.0f);
        GLI_g_p_stQuadPosition[0].stPosition.xX = stPrevious.xX - GLI_g_stQuadAxisX.xX;
        GLI_g_p_stQuadPosition[0].stPosition.xY = stPrevious.xY - GLI_g_stQuadAxisX.xY;
        GLI_g_p_stQuadPosition[0].stPosition.xZ = stPrevious.xZ - GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stQuadVertex[0].ulColor = ulColor;
        GLI_g_p_stQuadPosition[0].xU = 0.0f;
        GLI_g_p_stQuadPosition[0].xV = 0.0f;
        GLI_g_p_stQuadPosition[1].stPosition.xX = stPrevious.xX + GLI_g_stQuadAxisX.xX;
        GLI_g_p_stQuadPosition[1].stPosition.xY = stPrevious.xY + GLI_g_stQuadAxisX.xY;
        GLI_g_p_stQuadPosition[1].stPosition.xZ = stPrevious.xZ + GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stQuadVertex[1].ulColor = ulColor;
        GLI_g_p_stQuadPosition[1].xU = 1.0f;
        GLI_g_p_stQuadPosition[1].xV = 0.0f;
        GLI_g_p_stQuadPosition[2].stPosition.xX = stNew.xX + GLI_g_stQuadAxisX.xX;
        GLI_g_p_stQuadPosition[2].stPosition.xY = stNew.xY + GLI_g_stQuadAxisX.xY;
        GLI_g_p_stQuadPosition[2].stPosition.xZ = stNew.xZ + GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stQuadVertex[2].ulColor = ulColor;
        GLI_g_p_stQuadPosition[2].xU = 1.0f;
        GLI_g_p_stQuadPosition[2].xV = 1.0f;
        GLI_g_p_stQuadPosition[3].stPosition.xX = stNew.xX - GLI_g_stQuadAxisX.xX;
        GLI_g_p_stQuadPosition[3].stPosition.xY = stNew.xY - GLI_g_stQuadAxisX.xY;
        GLI_g_p_stQuadPosition[3].stPosition.xZ = stNew.xZ - GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stQuadVertex[3].ulColor = ulColor;
        GLI_g_p_stQuadPosition[3].xU = 0.0f;
        GLI_g_p_stQuadPosition[3].xV = 1.0f;
        GLI_g_p_stQuadPosition += 4;
        GLI_g_p_stQuadVertex += 4;
        GLI_g_ulNbQuadVertices += 4;
        if (i != 6)
        {
            MTH3D_M_vCopyVector(&stBranch, &stNew);
            stBranch.xX += GLI_M_xRand(xAmplitude * -2.0f, xAmplitude * 2.0f);
            stBranch.xY += GLI_M_xRand(xAmplitude * -2.0f, xAmplitude * 2.0f);
            stBranch.xZ += GLI_M_xRand(xAmplitude * -2.0f, -xAmplitude);
            GLI_g_p_stQuadPosition[0].stPosition.xX = stNew.xX - GLI_g_stQuadAxisX.xX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = stNew.xY - GLI_g_stQuadAxisX.xY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = stNew.xZ - GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stQuadVertex[0].ulColor = ulColor;
            GLI_g_p_stQuadPosition[0].xU = 0.0f;
            GLI_g_p_stQuadPosition[0].xV = 0.0f;
            GLI_g_p_stQuadPosition[1].stPosition.xX = stNew.xX + GLI_g_stQuadAxisX.xX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = stNew.xY + GLI_g_stQuadAxisX.xY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = stNew.xZ + GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stQuadVertex[1].ulColor = ulColor;
            GLI_g_p_stQuadPosition[1].xU = 1.0f;
            GLI_g_p_stQuadPosition[1].xV = 0.0f;
            GLI_g_p_stQuadPosition[2].stPosition.xX = stBranch.xX + GLI_g_stQuadAxisX.xX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = stBranch.xY + GLI_g_stQuadAxisX.xY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = stBranch.xZ + GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stQuadVertex[2].ulColor = ulBranchColor;
            GLI_g_p_stQuadPosition[2].xU = 1.0f;
            GLI_g_p_stQuadPosition[2].xV = 1.0f;
            GLI_g_p_stQuadPosition[3].stPosition.xX = stBranch.xX - GLI_g_stQuadAxisX.xX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = stBranch.xY - GLI_g_stQuadAxisX.xY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = stBranch.xZ - GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stQuadVertex[3].ulColor = ulBranchColor;
            GLI_g_p_stQuadPosition[3].xU = 0.0f;
            GLI_g_p_stQuadPosition[3].xV = 1.0f;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        MTH3D_M_vCopyVector(&stPrevious, &stNew);
        if (GLI_g_ulNbQuadVertices >= 492)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                GLI_g_p_stQuadVertex = NULL;
            GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
            GLI_g_ulNbQuadVertices = 0;
        }
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}

/* 0x004289F0 */
void GLI_vDisplaySerialLeaves(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_LeavesParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    float xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            xAxisXX = pParticleArray->UsedV1.xX;
            xAxisXY = pParticleArray->UsedV1.xY;
            xAxisXZ = pParticleArray->UsedV1.xZ;
            xAxisZX = pParticleArray->UsedV2.xX;
            xAxisZY = pParticleArray->UsedV2.xY;
            xAxisZZ = pParticleArray->UsedV2.xZ;
            GLI_g_p_stQuadPosition[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stQuadVertex[0].ulColor = ulColor;
            GLI_g_p_stQuadPosition[0].xU = 1.0f;
            GLI_g_p_stQuadPosition[0].xV = 1.0f;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stQuadVertex[1].ulColor = ulColor;
            GLI_g_p_stQuadPosition[1].xU = 0.0f;
            GLI_g_p_stQuadPosition[1].xV = 1.0f;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            GLI_g_p_stQuadVertex[2].ulColor = ulColor;
            GLI_g_p_stQuadPosition[2].xU = 0.0f;
            GLI_g_p_stQuadPosition[2].xV = 0.0f;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xX - xAxisXX + xAxisZX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xY - xAxisXY + xAxisZY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
            GLI_g_p_stQuadVertex[3].ulColor = ulColor;
            GLI_g_p_stQuadPosition[3].xU = 1.0f;
            GLI_g_p_stQuadPosition[3].xV = 0.0f;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 496)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                GLI_g_p_stQuadVertex = NULL;
            GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
            GLI_g_ulNbQuadVertices = 0;
        }
        pParticleArray++;
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}

/* 0x00428D60 */
void GLI_vDisplaySerialBees(GLD_tdstViewportAttributes *p_stViewportAttributes, struct AGO2_BeeParticle_ *_pParticleArray_, int NumberOfParticles, void *pMaterial, void *pMaterial2, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    MTH3D_tdstVector stUp, stWing;
    AGO2_BeeParticle *pParticleArray;
    float xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ, xHeight;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial2;
    FUN_0041F900();
    GLI_v_StartDrawingRain(p_stViewportAttributes);
    FUN_00425730(&stInverse, p_stViewportAttributes);
    xAxisXX = stInverse.stTransformMatrix.stCol_0.xX * sx;
    xAxisXY = stInverse.stTransformMatrix.stCol_0.xY * sx;
    xAxisXZ = stInverse.stTransformMatrix.stCol_0.xZ * sx;
    xAxisZX = stInverse.stTransformMatrix.stCol_1.xX * sy;
    xAxisZY = stInverse.stTransformMatrix.stCol_1.xY * sy;
    xAxisZZ = stInverse.stTransformMatrix.stCol_1.xZ * sy;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            GLI_g_p_stQuadPosition[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stQuadVertex[0].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[0].xU = 1.0f;
            GLI_g_p_stQuadPosition[0].xV = 1.0f;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stQuadVertex[1].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[1].xU = 0.0f;
            GLI_g_p_stQuadPosition[1].xV = 1.0f;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            GLI_g_p_stQuadVertex[2].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[2].xU = 0.0f;
            GLI_g_p_stQuadPosition[2].xV = 0.0f;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xX - xAxisXX + xAxisZX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xY - xAxisXY + xAxisZY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xZ - xAxisXZ + xAxisZZ;
            GLI_g_p_stQuadVertex[3].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[3].xU = 1.0f;
            GLI_g_p_stQuadPosition[3].xV = 0.0f;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 496)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                GLI_g_p_stQuadVertex = NULL;
            GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
            GLI_g_ulNbQuadVertices = 0;
        }
        pParticleArray++;
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    GLI_v_StartDrawingRain(p_stViewportAttributes);
    stUp.xX = 0.0f;
    stUp.xY = 0.0f;
    stUp.xZ = -1.0f;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            MTH3D_M_vCrossProductVectorWithoutBuffer(&stWing, (MTH3D_tdstVector *)&pParticleArray->PreviousPosition, &stUp);
            xHeight = GLI_M_xRand(sx * -1.0f, sx);
            xAxisXX = pParticleArray->Direction.xX * sx;
            xAxisXY = pParticleArray->Direction.xY * sx;
            xAxisXZ = pParticleArray->Direction.xZ * sx;
            stWing.xX = stWing.xX * sx * 3.0f;
            stWing.xY = stWing.xY * sx * 3.0f;
            stWing.xZ = stWing.xZ * sx * 3.0f;
            GLI_g_p_stQuadPosition[0].stPosition.xX = xX - xAxisXX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xY - xAxisXY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xZ - xAxisXZ;
            GLI_g_p_stQuadVertex[0].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[0].xU = 1.0f;
            GLI_g_p_stQuadPosition[0].xV = 1.0f;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xX + xAxisXX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xY + xAxisXY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xZ + xAxisXZ;
            GLI_g_p_stQuadVertex[1].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[1].xU = 0.0f;
            GLI_g_p_stQuadPosition[1].xV = 1.0f;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xX + stWing.xX + xAxisXX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xY + stWing.xY + xAxisXY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xZ + stWing.xZ + xAxisXZ + xHeight;
            GLI_g_p_stQuadVertex[2].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[2].xU = 0.0f;
            GLI_g_p_stQuadPosition[2].xV = 0.0f;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xX - xAxisXX + stWing.xX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xY - xAxisXY + stWing.xY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xZ - xAxisXZ + stWing.xZ + xHeight;
            GLI_g_p_stQuadVertex[3].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[3].xU = 1.0f;
            GLI_g_p_stQuadPosition[3].xV = 0.0f;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
            GLI_g_p_stQuadPosition[0].stPosition.xX = xX - xAxisXX;
            GLI_g_p_stQuadPosition[0].stPosition.xY = xY - xAxisXY;
            GLI_g_p_stQuadPosition[0].stPosition.xZ = xZ - xAxisXZ;
            GLI_g_p_stQuadVertex[0].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[0].xU = 1.0f;
            GLI_g_p_stQuadPosition[0].xV = 1.0f;
            GLI_g_p_stQuadPosition[1].stPosition.xX = xX + xAxisXX;
            GLI_g_p_stQuadPosition[1].stPosition.xY = xY + xAxisXY;
            GLI_g_p_stQuadPosition[1].stPosition.xZ = xZ + xAxisXZ;
            GLI_g_p_stQuadVertex[1].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[1].xU = 0.0f;
            GLI_g_p_stQuadPosition[1].xV = 1.0f;
            GLI_g_p_stQuadPosition[2].stPosition.xX = xX + xAxisXX - stWing.xX;
            GLI_g_p_stQuadPosition[2].stPosition.xY = xY + xAxisXY - stWing.xY;
            GLI_g_p_stQuadPosition[2].stPosition.xZ = xZ + xAxisXZ - stWing.xZ + xHeight;
            GLI_g_p_stQuadVertex[2].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[2].xU = 0.0f;
            GLI_g_p_stQuadPosition[2].xV = 0.0f;
            GLI_g_p_stQuadPosition[3].stPosition.xX = xX - xAxisXX - stWing.xX;
            GLI_g_p_stQuadPosition[3].stPosition.xY = xY - xAxisXY - stWing.xY;
            GLI_g_p_stQuadPosition[3].stPosition.xZ = xZ - xAxisXZ - stWing.xZ + xHeight;
            GLI_g_p_stQuadVertex[3].ulColor = 0xFFFFFFFF;
            GLI_g_p_stQuadPosition[3].xU = 1.0f;
            GLI_g_p_stQuadPosition[3].xV = 0.0f;
            GLI_g_p_stQuadPosition += 4;
            GLI_g_p_stQuadVertex += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 492)
        {
            GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
            if (GLI_g_p_stQuadVertexBuffer->lpVtbl->Lock(GLI_g_p_stQuadVertexBuffer, 0, 0, (BYTE **)&GLI_g_p_stQuadVertex, 0x2000) < 0)
                GLI_g_p_stQuadVertex = NULL;
            GLI_g_p_stQuadPosition = GLI_g_p_stQuadVertex;
            GLI_g_ulNbQuadVertices = 0;
        }
        pParticleArray++;
    }
    if (GLI_g_ulNbQuadVertices > 0)
    {
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stQuadVertexBuffer, sizeof(GLI_tdstSpriteVertex));
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, 0);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, GLI_g_ulNbQuadVertices, 0, GLI_g_ulNbQuadVertices >> 1);
        GLI_g_ulNbQuadVertices = 0;
    }
    else
        GLI_g_p_stQuadVertexBuffer->lpVtbl->Unlock(GLI_g_p_stQuadVertexBuffer);
}
