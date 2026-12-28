#undef _DLL
#include "GLI.h"
#include "HMU.h"
#include <stdlib.h>
#include "MTH/MTH4D.h"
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

float *DAT_006152F0 = NULL;

float FUN_00429C70(float xValue);
long FUN_00429C90(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB);

unsigned long AGO_g_ulNbLights = 0;

void *GLI_g_AnimatedTextureToUse = NULL;

unsigned char GLI_g_bUnknown6152EC = 0;

unsigned char GLI_g_a3_ucUnknown80F4B0[3];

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

AGO_tdstLight DAT_00845040[12];

/* 0x00429690 */
void TestAddAGOLight(void *p_stObject, MTH3D_tdstVector *p_stPosition, float *p_fColor, float xRadius)
{
    long i;
    unsigned long n = AGO_g_ulNbLights;

    if (n < 12)
    {
        MTH3D_M_vCopyVector(&DAT_00845040[n].stPosition, p_stPosition);
        for (i = 0; i < 4; i++)
            DAT_00845040[n].a4_xColor[i] = p_fColor[i];
        DAT_00845040[n].xRadius = xRadius;
        DAT_00845040[n].xSqrRadius = xRadius * xRadius;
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

ISI_tdstISI    DAT_0080F4D0;
ISI_tdstISILOD DAT_0080F4C0;
ISI_tdstColor  DAT_0083B400[5000];
GEO_tdstColor  DAT_00827B80[5000];
GEO_tdstColor  DAT_0080F4E0[5000];
float          DAT_00822D60[5000];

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
        if (INT_fn_bIntersectSphereWithSphere(&DAT_00845040[ulLight].stPosition, DAT_00845040[ulLight].xRadius, &hObject->xBoudingSphereCenter, MTH_M_xMul(hObject->xBoudingSphereRadius, 1.0)))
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
    DAT_0080F4D0.xNbISILOD = 1;
    DAT_0080F4D0.d_stISILOD = &DAT_0080F4C0;
    DAT_0080F4C0.d_fLightMapU = (long)DAT_00822D60;
    DAT_0080F4C0.d_stVertexRLI = DAT_0083B400;
    DAT_0080F4C0.xNbVertexRLI = xNbVertex;
    p_stBuffers->ulUnknown34 |= 2;
    lNbVertex = xNbVertex;
    p_stColor = DAT_00827B80;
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

        xSqrRadius = DAT_00845040[ulLight].xSqrRadius;
        xInvSqrRadius = 1.0f / xSqrRadius;
        xColorR = DAT_00845040[ulLight].a4_xColor[0];
        xColorG = DAT_00845040[ulLight].a4_xColor[1];
        xColorB = DAT_00845040[ulLight].a4_xColor[2];
        xColorA = DAT_00845040[ulLight].a4_xColor[3];
        stPosition.xX = DAT_00845040[ulLight].stPosition.xX;
        stPosition.xY = DAT_00845040[ulLight].stPosition.xY;
        stPosition.xZ = DAT_00845040[ulLight].stPosition.xZ;
        p_stColor = DAT_00827B80;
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
        DAT_0083B400[i].xRed = (short)DAT_00827B80[i].xR;
        DAT_0083B400[i].xGreen = (short)DAT_00827B80[i].xG;
        DAT_0083B400[i].xBlue = (short)DAT_00827B80[i].xB;
        DAT_0083B400[i].xAlpha = (short)DAT_00827B80[i].xA;
    }
    DAT_0083B400[0].xRed = (short)DAT_00827B80[0].xR;
    DAT_0083B400[0].xGreen = (short)DAT_00827B80[0].xG;
    DAT_0083B400[0].xBlue = (short)DAT_00827B80[0].xB;
    DAT_0083B400[0].xAlpha = (short)DAT_00827B80[0].xA;
    ISI_ColISIToGEO(&DAT_0080F4E0[0].xR, (short *)DAT_0083B400, lNbVertex);
    FUN_0053B630(DAT_0080F4E0, (float *)DAT_0080F4C0.d_fLightMapU, xNbVertex);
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
    FUN_00402EA0(xElement, hObject, &DAT_0080F4D0, 1);
}

void FUN_00429B90(void)
{
    long i;

    DAT_006152F0 = (float *)HMU_fn_p_vMalloc(GLI_C_lNbNoiseValues * sizeof(float), 1);
    for (i = 0; i < GLI_C_lNbNoiseValues; i++)
        DAT_006152F0[i] = (float)rand() * (10.0f / 32767.0f) - 5.0f;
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

float DAT_006152F4 = 0;

void FUN_0042A1C0(GLI_tdstNoiseVertex *p_stOut, GLI_tdstClipVertex *p_stA, GLI_tdstClipVertex *p_stB, float xV);
void FUN_0042A2D0(GLI_tdstClipTriangle *p_stTri, GLI_tdstClipVertex *p_stOut, long lEdge, float xV);

static __inline float fn_xUnknownInlinedFirst(float xMin, float xStep, float xInvStep)
{
    float x = (long)(xMin * xInvStep) * xStep;

    return (x < xMin) ? x + xStep : x;
}

static __inline float fn_xUnknownInlinedLast(float xStart, float xMax, float xStep)
{
    float x = xStart;

    while (x + xStep <= xMax)
        x += xStep;
    return x + xStep * 0.5f;
}

unsigned long FUN_00429D60(GLI_tdstNoiseVertex *d_stOut, unsigned long ulMaxNb, GLI_tdstClipTriangle *p_stTri, float xStepU, float xStepV, float xNoise)
{
    GLI_tdstClipVertex stVertexA, stVertexB;
    GLI_tdstClipVertex *p_stFirst, *p_stLast;
    MTH4D_tdstVector stEdge0;
    MTH4D_tdstVector stEdge1;
    MTH4D_tdstVector stCross;
    MTH4D_tdstVector stNormal;
    float xLength, xU, xV, xMinU, xMaxU, xMinV, xMaxV;
    float xInvU, xInvV;
    float xOldMinU, xOldMaxU, xOldMinV, xOldMaxV;
    unsigned long ulNb;
    long i, lNbEdges;
    char a3_cEdge[3];
    unsigned char bNewStrip;

    xInvU = 1.0f / xStepU;
    xInvV = 1.0f / xStepV;
    ulNb = 0;
    bNewStrip = 1;
    if (!DAT_006152F0)
        FUN_00429B90();
    stEdge0.xX = p_stTri->a3_a4_xPoint[1][0] - p_stTri->a3_a4_xPoint[0][0];
    stEdge0.xY = p_stTri->a3_a4_xPoint[1][1] - p_stTri->a3_a4_xPoint[0][1];
    stEdge0.xZ = p_stTri->a3_a4_xPoint[1][2] - p_stTri->a3_a4_xPoint[0][2];
    stEdge1.xX = p_stTri->a3_a4_xPoint[2][0] - p_stTri->a3_a4_xPoint[1][0];
    stEdge1.xY = p_stTri->a3_a4_xPoint[2][1] - p_stTri->a3_a4_xPoint[1][1];
    stEdge1.xZ = p_stTri->a3_a4_xPoint[2][2] - p_stTri->a3_a4_xPoint[1][2];
    stCross.xX = stEdge0.xY * stEdge1.xZ - stEdge0.xZ * stEdge1.xY;
    stCross.xY = stEdge0.xZ * stEdge1.xX - stEdge0.xX * stEdge1.xZ;
    stCross.xZ = stEdge0.xX * stEdge1.xY - stEdge0.xY * stEdge1.xX;
    xLength = stCross.xX * stCross.xX + stCross.xY * stCross.xY + stCross.xZ * stCross.xZ;
    if (xLength == 0.0f)
        return 0;
    xLength = 1.0f / (float)sqrt(xLength);
    FUN_00524F30(&stNormal, xLength, &stCross);
    DAT_006152F4 = xNoise;
    xMinU = p_stTri->a3_stUV[0].xU;
    xMaxU = p_stTri->a3_stUV[0].xU;
    for (i = 1; i < 3; i++)
    {
        if (xMinU > p_stTri->a3_stUV[i].xU)
            xMinU = p_stTri->a3_stUV[i].xU;
        if (p_stTri->a3_stUV[i].xU > xMaxU)
            xMaxU = p_stTri->a3_stUV[i].xU;
    }
    xOldMinU = xMinU;
    xOldMaxU = xMaxU;
    xMinU = fn_xUnknownInlinedFirst(xMinU, xStepU, xInvU);
    xMaxU = fn_xUnknownInlinedLast(xMinU, xMaxU, xStepU);
    if (xMinU > xOldMaxU || xMaxU < xOldMinU)
        return 0;
    for (xU = xMinU; xU <= xMaxU && ulNb < ulMaxNb; xU += xStepU)
    {
        lNbEdges = 0;
        if (FUN_00429C10(xU, &p_stTri->a3_stUV[0].xU, &p_stTri->a3_stUV[1].xU))
            a3_cEdge[lNbEdges++] = 0;
        if (FUN_00429C10(xU, &p_stTri->a3_stUV[1].xU, &p_stTri->a3_stUV[2].xU))
            a3_cEdge[lNbEdges++] = 1;
        if (FUN_00429C10(xU, &p_stTri->a3_stUV[2].xU, &p_stTri->a3_stUV[0].xU))
            a3_cEdge[lNbEdges++] = 2;
        if (lNbEdges == 3)
            continue;
        if (lNbEdges == 2)
        {
            FUN_0042A2D0(p_stTri, &stVertexA, a3_cEdge[0], xU);
            FUN_0042A2D0(p_stTri, &stVertexB, a3_cEdge[1], xU);
            if (stVertexA.xV < stVertexB.xV)
            {
                p_stFirst = &stVertexA;
                p_stLast = &stVertexB;
            }
            else
            {
                p_stFirst = &stVertexB;
                p_stLast = &stVertexA;
            }
            xMinV = p_stFirst->xV;
            xOldMinV = xMinV;
            xMaxV = p_stLast->xV;
            xOldMaxV = xMaxV;
            xMinV = fn_xUnknownInlinedFirst(xMinV, xStepV, xInvV);
            xMaxV = fn_xUnknownInlinedLast(xMinV, xMaxV, xStepV);
            if (xMinV <= xOldMaxV && xMaxV >= xOldMinV)
            {
                for (xV = xMinV; xV <= xMaxV && ulNb < ulMaxNb; xV += xStepV)
                {
                    d_stOut[ulNb].bNewStrip = bNewStrip;
                    d_stOut[ulNb].stNormal.xX = stNormal.xX;
                    d_stOut[ulNb].stNormal.xY = stNormal.xY;
                    d_stOut[ulNb].stNormal.xZ = stNormal.xZ;
                    bNewStrip = 0;
                    FUN_0042A1C0(&d_stOut[ulNb++], p_stFirst, p_stLast, xV);
                }
            }
        }
    }
    return ulNb;
}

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
        p_stOut->a4_xPoint[i] = p_stA->a4_xPoint[i] * xInv + DAT_006152F4 * DAT_006152F0[lIndex + i] + p_stB->a4_xPoint[i] * xT;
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

extern MAT_tdstTransformation DAT_0084B5A0;
MTH4D_tdstVector DAT_0080F4A0;
MTH4D_tdstVector DAT_0080F490;

void GLI_vPrepareDisplayingAGOs(GLD_tdstViewportAttributes *_p_stViewport)
{
    MAT_fn_vInvert(&DAT_0084B5A0, &(*(struct GLI_tdstCamera_ **)_p_stViewport->p_vSpecificToXD)->stMatrix);
    DAT_0080F4A0.xX = DAT_0084B5A0.stTransformMatrix.stCol_0.xX;
    DAT_0080F4A0.xY = DAT_0084B5A0.stTransformMatrix.stCol_0.xY;
    DAT_0080F4A0.xZ = DAT_0084B5A0.stTransformMatrix.stCol_0.xZ;
    DAT_0080F490.xX = DAT_0084B5A0.stTransformMatrix.stCol_1.xX;
    DAT_0080F490.xY = DAT_0084B5A0.stTransformMatrix.stCol_1.xY;
    DAT_0080F490.xZ = DAT_0084B5A0.stTransformMatrix.stCol_1.xZ;
    DAT_0080F490.xW = 0.0f;
    DAT_0080F4A0.xW = 0.0f;
}
