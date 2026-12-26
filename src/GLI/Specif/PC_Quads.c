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

typedef struct GLI_tdstQuadTriangle_
{
    float a3_a4_xPoint[3][4];
    GEO_tdstColor a3_stColor[3];
    MTH2D_tdstVector a3_stUV[3];
} GLI_tdstQuadTriangle;

typedef struct GLI_tdstQuadBuffer_
{
    unsigned long ulNbParticles;
    unsigned long a3_ulUnknown04[3];
    GLI_tdstQuadParticle a_stParticle[0x2000];
} GLI_tdstQuadBuffer;

extern struct IPO_tdstInstanciatedPhysicalObject_ *GLI_g_hCurrentIPO;
extern void *IPO_fn_hGetRadiosity(struct IPO_tdstInstanciatedPhysicalObject_ *_hInstanciatedPhysicalObject);
extern ISI_tdstColor *ISI_fn_dGetVertexRLI(void *_hISI);
extern long FUN_004154D0(struct GLI_tdstMaterial_ *_hMaterial);
extern long FUN_00415500(struct GLI_tdstMaterial_ *_hMaterial);
extern unsigned long FUN_00429D60(GLI_tdstQuadParticle *d_stOut, unsigned long ulMaxNb, GLI_tdstQuadTriangle *p_stTri, float xStepU, float xStepV, float xNoise);
extern void FUN_00429D00(GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);
extern float GLI_g_a512_fUnknown84B720[];
extern unsigned char GLI_g_bDrawingSprites;
extern long DAT_006152CC, DAT_006152D0, DAT_005AF0F0;
extern unsigned long DAT_006152BC, DAT_006152E0;
void FUN_00425540(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);
void FUN_00425750(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);
void FUN_00425C30(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);

#define GLI_M_vRLIToColor(p_stDest, p_stSource, p_fTable) \
{ \
    p_stRLI = (p_stSource); \
    xR = p_stRLI->xRed * (1.0f / 255.0f); \
    xG = p_stRLI->xGreen * (1.0f / 255.0f); \
    xB = p_stRLI->xBlue * (1.0f / 255.0f); \
    if (*(long *)&xR & 0x80000000) \
        xR = 0.0f; \
    if (*(long *)&xG & 0x80000000) \
        xG = 0.0f; \
    if (*(long *)&xB & 0x80000000) \
        xB = 0.0f; \
    xCoef = (MTH_M_xMax(xR, MTH_M_xMax(xG, xB)) + MTH_M_xMin(xR, MTH_M_xMin(xG, xB))) * 0.25f; \
    if (xCoef <= 0.5f) \
        xCoef = (p_fTable)[-(long)(xCoef * -255.0f)]; \
    else \
        xCoef = 1.0f; \
    (p_stDest)->xR = xR * xCoef * xR; \
    (p_stDest)->xG = xG * xCoef * xG; \
    (p_stDest)->xB = xB * xCoef * xB; \
    (p_stDest)->xA = p_stRLI->xAlpha * (1.0f / 255.0f) + 1.0f; \
    if ((p_stDest)->xR < 0.0f) \
        (p_stDest)->xR = 0.0f; \
    else if ((p_stDest)->xR > 1.0f) \
        (p_stDest)->xR = 1.0f; \
    if ((p_stDest)->xG < 0.0f) \
        (p_stDest)->xG = 0.0f; \
    else if ((p_stDest)->xG > 1.0f) \
        (p_stDest)->xG = 1.0f; \
    if ((p_stDest)->xB < 0.0f) \
        (p_stDest)->xB = 0.0f; \
    else if ((p_stDest)->xB > 1.0f) \
        (p_stDest)->xB = 1.0f; \
    if ((p_stDest)->xA < 0.0f) \
        (p_stDest)->xA = 0.0f; \
    else if ((p_stDest)->xA > 1.0f) \
        (p_stDest)->xA = 1.0f; \
}

void FUN_004266C0(GEO_tdstElementIndexedTriangles *p_stElement)
{
    GLI_tdstQuadParticle a_stParticle[0x2000];
    GLI_tdstQuadTriangle stTriangle;
    GLI_tdstQuadParticle *d_stParticle;
    GLI_tdstQuadBuffer *p_stBuffer;
    GLI_tdstQuadBuffer *p_stNewBuffer = NULL;
    MTH3D_tdstVector *d_stPoint;
    GEO_tdstTripledIndex *p_stIndex, *p_stIndexUV;
    ACP_tdst2DUVValues *d_stUV;
    void *hRLI;
    float xDist, xStepU, xStepV, xNoise, xScrollU, xScrollV;
    unsigned long ulNbParticles = 0;
    unsigned long ulFace;
    long bStatic = 0;
    long lA, lB, lC;
    float xR, xG, xB, xCoef;
    ISI_tdstColor *p_stRLI;

    d_stPoint = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
    p_stBuffer = (GLI_tdstQuadBuffer *)p_stElement->ulUnknown2C;
    if (GLI_g_hCurrentIPO)
        hRLI = IPO_fn_hGetRadiosity(GLI_g_hCurrentIPO);
    else
        hRLI = NULL;
    xDist = FUN_00426620(d_stPoint);
    DAT_006152CC = 0;
    DAT_006152B8 = 0;
    if (xDist > 5000.0f)
        return;
    DAT_006152D0 = 0;
    if (FUN_004154D0((struct GLI_tdstMaterial_ *)p_stElement->hMaterial))
        DAT_006152D0 = 1;
    DAT_005AF0F0 = 0;
    if (FUN_00415500((struct GLI_tdstMaterial_ *)p_stElement->hMaterial))
        DAT_005AF0F0 = 1;
    if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[0].a2_fSpeedTrans[0] == 0.0f && ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[0].a2_fSpeedTrans[1] == 0.0f)
        bStatic = 1;
    if (p_stBuffer != NULL && bStatic)
    {
        ulNbParticles = p_stBuffer->ulNbParticles;
        d_stParticle = p_stBuffer->a_stParticle;
    }
    else
    {
        if (p_stBuffer == NULL && bStatic)
        {
            p_stBuffer = (GLI_tdstQuadBuffer *)HMU_fn_p_vMalloc(sizeof(GLI_tdstQuadBuffer), 1);
            for (ulFace = 0; ulFace < 5; ulFace++)
                ((GLI_tdstElementBuffers *)p_stBuffer)->a5_p_stUVBuffer[ulFace] = NULL;
            d_stParticle = p_stBuffer->a_stParticle;
            p_stNewBuffer = p_stBuffer;
            p_stElement->ulUnknown2C = (unsigned long)p_stBuffer;
        }
        else
            d_stParticle = a_stParticle;
        xStepU = ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->stDiffuse.xR;
        xStepV = ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->stDiffuse.xG;
        xNoise = ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->stAmbient.xB;
        if (xStepU <= 0.1f)
            xStepU = 0.1f;
        if (xStepV <= 0.1f)
            xStepV = 0.1f;
        p_stIndex = p_stElement->d_stListOfFacesTripled;
        p_stIndexUV = p_stElement->d_stListOfFacesTripledIndexUV;
        d_stUV = p_stElement->d_stListOfElementUV;
        xScrollU = DAT_00628860 * ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[0].a2_fSpeedTrans[0] * 1000.0f;
        xScrollV = DAT_00628860 * ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[0].a2_fSpeedTrans[1] * 1000.0f;
        for (ulFace = 0; ulFace < p_stElement->xNbFaces; ulFace++)
        {
            lA = p_stIndex->a3_xIndex[0];
            lB = p_stIndex->a3_xIndex[1];
            lC = p_stIndex->a3_xIndex[2];
            MTH3D_M_vCopyVector((MTH3D_tdstVector *)stTriangle.a3_a4_xPoint[0], &d_stPoint[lA]);
            MTH3D_M_vCopyVector((MTH3D_tdstVector *)stTriangle.a3_a4_xPoint[1], &d_stPoint[lB]);
            MTH3D_M_vCopyVector((MTH3D_tdstVector *)stTriangle.a3_a4_xPoint[2], &d_stPoint[lC]);
            if (hRLI == NULL)
            {
                stTriangle.a3_stColor[0].xR = 1.0f;
                stTriangle.a3_stColor[0].xG = 1.0f;
                stTriangle.a3_stColor[0].xB = 1.0f;
                stTriangle.a3_stColor[0].xA = 0.1f;
                stTriangle.a3_stColor[1].xR = 1.0f;
                stTriangle.a3_stColor[1].xG = 1.0f;
                stTriangle.a3_stColor[1].xB = 1.0f;
                stTriangle.a3_stColor[1].xA = 0.1f;
                stTriangle.a3_stColor[2].xR = 1.0f;
                stTriangle.a3_stColor[2].xG = 1.0f;
                stTriangle.a3_stColor[2].xB = 1.0f;
                stTriangle.a3_stColor[2].xA = 0.1f;
            }
            else
            {
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[0], &ISI_fn_dGetVertexRLI(hRLI)[lA], GLI_g_a512_fUnknown84B720);
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[1], &ISI_fn_dGetVertexRLI(hRLI)[lB], GLI_g_a512_fUnknown84B720);
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[2], &ISI_fn_dGetVertexRLI(hRLI)[lC], GLI_g_a512_fUnknown84B720);
            }
            stTriangle.a3_stUV[0].xX = d_stUV[p_stIndexUV->a3_xIndex[0]].xU + xScrollU;
            stTriangle.a3_stUV[0].xY = d_stUV[p_stIndexUV->a3_xIndex[0]].xV + xScrollV;
            stTriangle.a3_stUV[1].xX = d_stUV[p_stIndexUV->a3_xIndex[1]].xU + xScrollU;
            stTriangle.a3_stUV[1].xY = d_stUV[p_stIndexUV->a3_xIndex[1]].xV + xScrollV;
            stTriangle.a3_stUV[2].xX = d_stUV[p_stIndexUV->a3_xIndex[2]].xU + xScrollU;
            stTriangle.a3_stUV[2].xY = d_stUV[p_stIndexUV->a3_xIndex[2]].xV + xScrollV;
            ulNbParticles += FUN_00429D60(&d_stParticle[ulNbParticles], 0x1FFF - ulNbParticles, &stTriangle, xStepU, xStepV, xNoise);
            p_stIndex++;
            p_stIndexUV++;
        }
        FUN_00429D00(d_stParticle, ulNbParticles);
        if (bStatic)
        {
            d_stParticle = p_stBuffer->a_stParticle;
            p_stNewBuffer->ulNbParticles = ulNbParticles;
        }
    }
    DAT_006152E0 += ulNbParticles;
    if (xDist <= 40.0f)
        DAT_006152C8 = ulNbParticles;
    else
        DAT_006152C8 = (unsigned long)((1.0f - (xDist - 40.0f) * (1.0f / 4960.0f)) * ulNbParticles);
    DAT_006152B8 = ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->uwNumberOfDisplayNode ? ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->uwNumberOfDisplayNode : 1;
    GLI_g_bDrawingSprites = 1;
    for (DAT_006152BC = 0; DAT_006152BC < DAT_006152B8; DAT_006152BC++)
    {
        if (DAT_005AF0F0)
        {
            if (DAT_006152D0)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                    FUN_00426090((GLI_tdstQuadGenerator *)p_stElement->hMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
            }
            else if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                FUN_00425C30((GLI_tdstQuadGenerator *)p_stElement->hMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
        }
        else
        {
            if (DAT_006152D0)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                    FUN_00425750((GLI_tdstQuadGenerator *)p_stElement->hMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
            }
            else if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                FUN_00425540((GLI_tdstQuadGenerator *)p_stElement->hMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
        }
    }
    GLI_g_bDrawingSprites = 0;
}

IDirect3DVertexBuffer8 *FUN_004273F0(long lNbQuads)
{
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    D3DVERTEXBUFFER_DESC stDesc;
    HRESULT hResult;

    stDesc.Usage = 0x200;
    if (!FUN_0040E6D0())
        stDesc.Usage = 0x210;
    stDesc.Size = lNbQuads * sizeof(GLI_tdstSpriteVertex);
    stDesc.FVF = 0x142;
    stDesc.Pool = 0;

    GLI_g_stObjectCounters.lNbVertexBuffersCreated++;
    hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.FVF, stDesc.Pool, &p_stVertexBuffer);
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return NULL;
    }
    return p_stVertexBuffer;
}

IDirect3DIndexBuffer8 *FUN_00427450(long lNbQuads)
{
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    unsigned short *p_uwIndex = NULL;
    D3DINDEXBUFFER_DESC stDesc;
    unsigned long ulNbVertices;
    unsigned long i;
    HRESULT hResult;

    ulNbVertices = lNbQuads * 4;
    stDesc.Usage = 0x200;
    if (!FUN_0040E6D0())
        stDesc.Usage = 0x210;
    stDesc.Format = 0x65;
    stDesc.Pool = 2;
    stDesc.Size = ulNbVertices * 6 / 4 * sizeof(short);
    GLI_g_stObjectCounters.lNbIndexBuffersCreated++;
    hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, stDesc.Format, stDesc.Pool, &p_stIndexBuffer);
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return NULL;
    }
    if (p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_uwIndex, 0x2000) < 0)
    {
        GLI_g_stObjectCounters.lNbElementsReleased++;
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return NULL;
    }
    if (p_uwIndex == NULL)
        return NULL;
    for (i = 0; i < ulNbVertices * 6 / 24; i++)
    {
        p_uwIndex[i * 6] = (unsigned short)(i * 4);
        p_uwIndex[i * 6 + 1] = (unsigned short)(i * 4 + 1);
        p_uwIndex[i * 6 + 2] = (unsigned short)(i * 4 + 2);
        p_uwIndex[i * 6 + 3] = (unsigned short)(i * 4);
        p_uwIndex[i * 6 + 4] = (unsigned short)(i * 4 + 2);
        p_uwIndex[i * 6 + 5] = (unsigned short)(i * 4 + 3);
    }
    if (p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer) < 0)
    {
        GLI_g_stObjectCounters.lNbElementsReleased++;
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return NULL;
    }
    return p_stIndexBuffer;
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
