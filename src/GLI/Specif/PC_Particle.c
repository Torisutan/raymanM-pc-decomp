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

#include "GEO/GeoObj.h"
#include "ISI/ISI.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
extern ACP_tdxBool INT_fn_bIntersectSphereWithSphere(MTH3D_tdstVector *p_stCenter1, MTH_tdxReal xRadius1, MTH3D_tdstVector *p_stCenter2, MTH_tdxReal xRadius2);
extern struct ISI_tdstColor_ *ISI_fn_dGetVertexRLILOD(void *_hISI, short _xNumISILOD);
extern void ISI_ColISIToGEO(float *pfDst, const short *psSrc, long lCount);
extern void FUN_0053B630(GEO_tdstColor *p_stColor, float *p_fLightMap, short xNbVertex);
extern void FUN_00402EA0(short xElement, ACP_tdxHandleOfObject hObject, void *hRLI, long lParam);

static ISI_tdstISI    gs_stISI;
static ISI_tdstISILOD gs_stISILOD;
static ISI_tdstColor  gs_a_stLightISIColor[5000];
static GEO_tdstColor  gs_a_stLightColor[5000];
static GEO_tdstColor  gs_a_stLightGEOColor[5000];
static float          gs_a_xLightMapU[5000];

void FUN_00429700(ACP_tdxHandleOfObject hObject, GEO_tdstElementIndexedTriangles *p_stElement, void *hRLI, float **d_p_xLightMap, short xNbVertex)
{
    ISI_tdstColor *d_stVertexRLI;
    float **d_p_xMap;
    ISI_tdstColor *p_stSource;
    GLI_tdstElementBuffers *p_stBuffers;
    MTH3D_tdstVector *p_stPoint;
    MTH3D_tdstVector *p_stNormal;
    float *p_xLightMap;
    float *p_xValue;
    short xElement;
    short xVertex;
    long i, j;
    long lNbVertex;
    unsigned long ulLight;
    long bFound;
    float xColorR, xColorG, xColorB, xColorA;
    MTH3D_tdstVector stPosition;
    float xGapX, xGapY, xGapZ;
    GEO_tdstColor *p_stColor;
    float xSqrRadius, xInvSqrRadius, xSqrDist, xDot, xIntensity, xAlpha;

    if (hRLI == NULL)
        return;
    d_stVertexRLI = ISI_fn_dGetVertexRLILOD(hRLI, 0);
    if (d_stVertexRLI == NULL)
        return;
    xElement = 0;
    while (hObject->d_stListOfElements[xElement] != p_stElement)
        xElement++;
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    p_stPoint = hObject->d_stListOfPoints;
    p_stNormal = hObject->d_stListOfPointsNormals;
    if (p_stNormal == NULL || p_stPoint == NULL || p_stBuffers == NULL)
        return;
    bFound = 0;
    for (ulLight = 0; ulLight < AGO_g_ulNbLights && !bFound; ulLight++)
    {
        if (INT_fn_bIntersectSphereWithSphere(&AGO_g_a12_stLights[ulLight].stPosition, AGO_g_a12_stLights[ulLight].xRadius, &hObject->xBoudingSphereCenter, MTH_M_xMul(hObject->xBoudingSphereRadius, 1.0)))
            bFound = 1;
    }
    if (!bFound)
    {
        if (p_stBuffers->ulUnknown34 & 2)
        {
            FUN_00402EA0(xElement, hObject, hRLI, 0);
            p_stBuffers->ulUnknown34 &= ~2;
        }
        return;
    }
    gs_stISI.xNbISILOD = 1;
    gs_stISI.d_stISILOD = &gs_stISILOD;
    gs_stISILOD.d_fLightMapU = (long)gs_a_xLightMapU;
    gs_stISILOD.d_stVertexRLI = gs_a_stLightISIColor;
    gs_stISILOD.xNbVertexRLI = xNbVertex;
    p_stBuffers->ulUnknown34 |= 2;
    lNbVertex = xNbVertex;
    p_stColor = gs_a_stLightColor;
    p_stSource = d_stVertexRLI;
    for (i = lNbVertex; i; i--)
    {
        p_stColor->xR = (float)(unsigned short)p_stSource->xRed;
        p_stColor->xG = (float)(unsigned short)p_stSource->xGreen;
        p_stColor->xB = (float)(unsigned short)p_stSource->xBlue;
        p_stColor->xA = (float)(unsigned short)p_stSource->xAlpha;
        p_stColor++;
        p_stSource++;
    }
    p_xLightMap = NULL;
    if (d_p_xLightMap)
    {
        for (d_p_xMap = d_p_xLightMap, i = 2; i; i--, d_p_xMap++)
        {
            p_xValue = *d_p_xMap;
            if (p_xValue)
            {
                p_xLightMap = p_xValue;
                for (xVertex = 0; xVertex < xNbVertex; xVertex++)
                    p_xValue[xVertex] = 0.0f;
            }
        }
    }
    for (ulLight = 0; ulLight < AGO_g_ulNbLights; ulLight++)
    {
        MTH3D_tdstVector *p_stP = p_stPoint;
        MTH3D_tdstVector *p_stN = p_stNormal;
        float *p_xMap = p_xLightMap;

        xSqrRadius = AGO_g_a12_stLights[ulLight].xSqrRadius;
        xInvSqrRadius = 1.0f / xSqrRadius;
        xColorR = AGO_g_a12_stLights[ulLight].a4_xColor[0];
        xColorG = AGO_g_a12_stLights[ulLight].a4_xColor[1];
        xColorB = AGO_g_a12_stLights[ulLight].a4_xColor[2];
        xColorA = AGO_g_a12_stLights[ulLight].a4_xColor[3];
        stPosition.xX = AGO_g_a12_stLights[ulLight].stPosition.xX;
        stPosition.xY = AGO_g_a12_stLights[ulLight].stPosition.xY;
        stPosition.xZ = AGO_g_a12_stLights[ulLight].stPosition.xZ;
        p_stColor = gs_a_stLightColor;
        for (xVertex = xNbVertex; xVertex; xVertex--)
        {
            xGapX = stPosition.xX - p_stP->xX;
            xGapY = stPosition.xY - p_stP->xY;
            xGapZ = stPosition.xZ - p_stP->xZ;
            xSqrDist = xGapX * xGapX + xGapY * xGapY + xGapZ * xGapZ;
            if (xSqrDist < xSqrRadius)
            {
                if ((xDot = MTH_M_xAdd3(MTH_M_xMul(xGapX, p_stN->xX), MTH_M_xMul(xGapY, p_stN->xY), MTH_M_xMul(xGapZ, p_stN->xZ))) > 0.0f)
                {
                    xIntensity = (1.0f / xSqrDist - xInvSqrRadius) * xDot * xDot;
                    p_stColor->xR += xColorR * xIntensity;
                    p_stColor->xG += xColorG * xIntensity;
                    p_stColor->xB += xColorB * xIntensity;
                    xAlpha = xColorA * xIntensity;
                    p_stColor->xA += xAlpha;
                    if (p_xMap)
                        *p_xMap += xAlpha * (2.0f / 255.0f);
                }
            }
            p_stP++;
            p_stN++;
            p_stColor++;
            if (p_xMap)
                p_xMap++;
        }
    }
    for (i = lNbVertex - 1; i != 0; i--)
    {
        gs_a_stLightISIColor[i].xRed = (short)gs_a_stLightColor[i].xR;
        gs_a_stLightISIColor[i].xGreen = (short)gs_a_stLightColor[i].xG;
        gs_a_stLightISIColor[i].xBlue = (short)gs_a_stLightColor[i].xB;
        gs_a_stLightISIColor[i].xAlpha = (short)gs_a_stLightColor[i].xA;
    }
    gs_a_stLightISIColor[0].xRed = (short)gs_a_stLightColor[0].xR;
    gs_a_stLightISIColor[0].xGreen = (short)gs_a_stLightColor[0].xG;
    gs_a_stLightISIColor[0].xBlue = (short)gs_a_stLightColor[0].xB;
    gs_a_stLightISIColor[0].xAlpha = (short)gs_a_stLightColor[0].xA;
    ISI_ColISIToGEO(&gs_a_stLightGEOColor[0].xR, (short *)gs_a_stLightISIColor, lNbVertex);
    FUN_0053B630(gs_a_stLightGEOColor, (float *)gs_stISILOD.d_fLightMapU, xNbVertex);
    if (d_p_xLightMap)
    {
        for (i = 0; i < 2; i++)
        {
            p_xValue = d_p_xLightMap[i];
            if (p_xValue)
            {
                for (j = 0; j < lNbVertex; j++)
                {
                    if (*p_xValue > 1.0f)
                        *p_xValue = 1.0f;
                    else if (*p_xValue < 0.0f)
                        *p_xValue = 0.0f;
                    p_xValue++;
                }
            }
        }
    }
    FUN_00402EA0(xElement, hObject, &gs_stISI, 1);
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
    unsigned char bNewStrip;
    MTH3D_tdstVector stNormal;
    long lUnknown30;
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
