#undef _DLL
#include "GLI.h"
#include "HMU.h"
#include <stdlib.h>
#include "GLI/Material.h"
#include "GLI/Camera.h"

#define GLI_C_lNbNoiseValues 2052

typedef struct GLI_tdstParticle_
{
    MTH3D_tdstVector stPosition;
    unsigned char    a20_ucUnknownC[20];
    unsigned char    ucState;
    unsigned char    a19_ucUnknown21[19];
} GLI_tdstParticle;

float *GLI_g_d_xNoise;

float FUN_00429C70(float xValue);
long FUN_00429C90(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB);

extern unsigned long AGO_g_ulNbLights;

void FUN_00429680(void)
{
    AGO_g_ulNbLights = 0;
}

typedef struct AGO_tdstLight_
{
    MTH3D_tdstVector stPosition;
    float            a4_xColor[4];
    float            xSqrRadius;
    float            xRadius;
} AGO_tdstLight;

AGO_tdstLight AGO_g_a12_stLights[12];

/* 0x00429690 */
void TestAddAGOLight(void *p_stObject, MTH3D_tdstVector *p_stPosition, float *p_fColor, float xRadius)
{
    long i;
    unsigned long n = AGO_g_ulNbLights;

    if (n < 12)
    {
        MTH3D_M_vCopyVector(&AGO_g_a12_stLights[n].stPosition, p_stPosition);
        for (i = 0; i < 4; i++)
            AGO_g_a12_stLights[n].a4_xColor[i] = p_fColor[i];
        AGO_g_a12_stLights[n].xRadius = xRadius;
        AGO_g_a12_stLights[n].xSqrRadius = xRadius * xRadius;
        AGO_g_ulNbLights++;
    }
}

void FUN_00429B90(void)
{
    long i;

    GLI_g_d_xNoise = (float *)HMU_fn_p_vMalloc(GLI_C_lNbNoiseValues * sizeof(float), 1);
    for (i = 0; i < GLI_C_lNbNoiseValues; i++)
        GLI_g_d_xNoise[i] = (float)rand() * (10.0f / 32767.0f) - 5.0f;
}

long FUN_00429BE0(float xA, float xB)
{
    return (long)((xA * 1.5f + xB * 3.0f) * 1024.0f) & 0x7FF;
}

unsigned char FUN_00429C10(float xValue, float *p_xA, float *p_xB)
{
    if (xValue == *p_xA && xValue == *p_xB)
        return 0;
    if ((xValue >= *p_xA && xValue <= *p_xB) || (xValue >= *p_xB && xValue <= *p_xA))
        return 1;
    return 0;
}

float FUN_00429C70(float xValue)
{
    if (xValue < 0.0f)
        return -xValue;
    return xValue;
}

long FUN_00429C90(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB)
{
    if (FUN_00429C70(p_stA->xX - p_stB->xX) < 0.0000001f && FUN_00429C70(p_stA->xY - p_stB->xY) < 0.0000001f && FUN_00429C70(p_stA->xZ - p_stB->xZ) < 0.0000001f)
        return 1;
    return 0;
}

void FUN_00429D00(GLI_tdstParticle *d_stParticle, unsigned long ulNbParticles)
{
    unsigned long i, j;

    for (i = 0; i < ulNbParticles; i++)
    {
        if (d_stParticle[i].ucState == 1)
        {
            for (j = i + 1; j < ulNbParticles; j++)
            {
                if (d_stParticle[j].ucState == 1 && FUN_00429C90(&d_stParticle[j].stPosition, &d_stParticle[i].stPosition))
                    d_stParticle[j].ucState = 2;
            }
        }
    }
}

typedef struct GLI_tdstClipVertex_
{
    float a4_xPoint[4];
    float a4_xColor[4];
    float xU;
    float xV;
} GLI_tdstClipVertex;

typedef struct GLI_tdstClipTriangle_
{
    float a3_a4_xPoint[3][4];
    float a3_a4_xColor[3][4];
    struct
    {
        float xU;
        float xV;
    } a3_stUV[3];
} GLI_tdstClipTriangle;

typedef struct GLI_tdstNoiseVertex_
{
    float a4_xPoint[4];
    float a4_xColor[4];
    unsigned char ucState;
} GLI_tdstNoiseVertex;

float DAT_006152F4;

void FUN_0042A1C0(GLI_tdstNoiseVertex *p_stOut, GLI_tdstClipVertex *p_stA, GLI_tdstClipVertex *p_stB, float xV)
{
    long i;
    long lIndex;
    float xT, xInv, xDelta;

    xDelta = p_stB->xV - p_stA->xV;
    if (xDelta != 0.0f) xT = (xV - p_stA->xV) / xDelta; else xT = 1.0f;
    xInv = 1.0f - xT;
    lIndex = FUN_00429BE0(p_stA->xU, xV);
    if (FUN_00429C70(xInv) < 0.0000001f || FUN_00429C70(xT) < 0.0000001f) p_stOut->ucState = 1; else p_stOut->ucState = 0;
    for (i = 0; i < 4; i++)
    {
        p_stOut->a4_xPoint[i] = p_stA->a4_xPoint[i] * xInv + DAT_006152F4 * GLI_g_d_xNoise[lIndex + i] + p_stB->a4_xPoint[i] * xT;
        p_stOut->a4_xColor[i] = p_stA->a4_xColor[i] * xInv + p_stB->a4_xColor[i] * xT;
    }
}

void FUN_0042A2D0(GLI_tdstClipTriangle *p_stTri, GLI_tdstClipVertex *p_stOut, long lEdge, float xV)
{
    unsigned long i;
    long lA, lB;
    float xT, xInv;

    if (lEdge == 0)
    {
        lA = 0;
        lB = 1;
    }
    else if (lEdge == 1)
    {
        lA = 1;
        lB = 2;
    }
    else if (lEdge == 2)
    {
        lA = 2;
        lB = 0;
    }
    else
    {
        lA = 0;
        lB = 1;
    }
    xT = (xV - p_stTri->a3_stUV[lA].xU) / (p_stTri->a3_stUV[lB].xU - p_stTri->a3_stUV[lA].xU);
    xInv = 1.0f - xT;
    for (i = 0; i < 4; i++)
    {
        p_stOut->a4_xPoint[i] = p_stTri->a3_a4_xPoint[lA][i] * xInv + p_stTri->a3_a4_xPoint[lB][i] * xT;
        p_stOut->a4_xColor[i] = p_stTri->a3_a4_xColor[lA][i] * xInv + p_stTri->a3_a4_xColor[lB][i] * xT;
    }
    p_stOut->xU = xV;
    p_stOut->xV = p_stTri->a3_stUV[lA].xV * xInv + p_stTri->a3_stUV[lB].xV * xT;
}

extern MAT_tdstTransformation GLI_g_stInvertedCameraMatrix;
extern MTH4D_tdstVector DAT_0080F490, DAT_0080F4A0;

void GLI_vPrepareDisplayingAGOs(GLD_tdstViewportAttributes *_p_stViewport)
{
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, &(*(struct GLI_tdstCamera_ **)_p_stViewport->p_vSpecificToXD)->stMatrix);
    DAT_0080F4A0.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX;
    DAT_0080F4A0.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY;
    DAT_0080F4A0.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ;
    DAT_0080F490.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX;
    DAT_0080F490.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY;
    DAT_0080F490.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ;
    DAT_0080F490.xW = 0.0f;
    DAT_0080F4A0.xW = 0.0f;
}
