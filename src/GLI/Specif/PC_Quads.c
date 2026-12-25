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

IDirect3DVertexBuffer8 *FUN_004273F0(long lNbQuads);
IDirect3DIndexBuffer8 *FUN_00427450(long lNbQuads);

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

void FUN_00427580(void)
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
    unsigned char    a20_ucUnknown20[20];
} GLI_tdstQuadParticle;

extern struct GLD_tdstViewportAttributes_ *GLI_g_p_stQuadViewport;
void FUN_004254B0(void);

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
