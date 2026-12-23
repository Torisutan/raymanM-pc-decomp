#undef _DLL
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "GLI/VisuSet.h"

void *HMU_fn_p_vMalloc(unsigned long ulSize, long lHeap);
void HMU_fn_vFree(void **p_vPointer, long lHeap);

typedef struct GLI_tdstElementBuffers_
{
    unsigned long           ulUnknown00;
    unsigned long           ulUnknown04;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    IDirect3DVertexBuffer8 *a5_p_stUVBuffer[5];
    unsigned long           a3_ulUnknown20[3];
    IDirect3DIndexBuffer8  *p_stIndexBuffer;
    long                    bShared;
} GLI_tdstElementBuffers;

IDirect3DVertexBuffer8  *GLI_g_p_stDynamicVertexBuffer;
unsigned char            GLI_g_a2_bVertexBufferLocked[2];
long                     GLI_g_lCurrentVertexBuffer;
long                     GLI_g_lUnknown611254;
ISI_tdstColor           *GLI_g_p_stRLIForNextObjectToDraw;
long                     GLI_g_lUnknown845220;
ACP_tdxHandleOfMaterial  GLI_g_hShadowMaterial;
long                     GLI_g_lUnknown6021F0;
long                     GLI_g_lUnknown5C0300;
long                     GLI_g_lUnknown847AB0;
long                     GLI_g_lUnknown5C02FC;
long                     GLI_g_lUnknown5C02F8;
extern unsigned char     GLI_g_bHasStencil;
extern long              GLI_g_lNbBuffersReleased;
extern long              GLI_g_lUnknown84B6FC;
extern long              GLI_g_lNbElementsReleased;

long FUN_00412020(ACP_tdxHandleOfObject hObject, void *p_v, short xElement, short *d_xIndex, long lNbPoints, long lParam);
long FUN_00412900(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00412B30(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00412C40(short xElement, ACP_tdxHandleOfObject hObject);
void FUN_00412E10(short xElement, ACP_tdxHandleOfObject hObject, void *p_v);
void FUN_00413280(long lElement);
void FUN_004135E0(long lParam1, long lParam2, long lParam3);
long __cdecl FUN_00415530(ACP_tdxHandleOfMaterial _hMaterial);
extern long              GLI_g_lUnknown5AE7FC;
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
long FUN_00412810(ACP_tdxHandleOfObject hObject);
long FUN_00412850(ACP_tdxHandleOfObject hObject, short xElement);

long FUN_00412850(ACP_tdxHandleOfObject hObject, short xElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers          *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;

    while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
        ;
    GLI_g_lNbBuffersReleased++;
    while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
        ;
    GLI_g_lNbElementsReleased++;
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->ulUnknown2C = 0;
    return 1;
}

void GLI_xSetRLIForNextObjectToDraw(ISI_tdstColor *p_ListOfRLI, GEO_tdstGeometricObject *p_stObj)
{
    GLI_g_p_stRLIForNextObjectToDraw = p_ListOfRLI;
}

void FUN_00413240(void *p_v)
{
    GLI_BIG_GLOBALS->pvUnknown_5A588 = p_v;
}

void FUN_00413260(long lElement, long lParam2, long lParam3)
{
    GLI_g_lUnknown845220 = lParam3;
    FUN_00413280(lElement);
}

long FUN_00414C50(ACP_tdxHandleOfObject hObject)
{
    return FUN_004128C0(hObject);
}

long FUN_00414C60(ACP_tdxHandleOfObject hObject)
{
    return FUN_00412810(hObject);
}

void FUN_00414C70(void)
{
    GLI_BIG_GLOBALS->wUnknown_5A6D0 = 0;
}

void FUN_004159E0(float xAlpha)
{
    if (xAlpha > 1.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha;
}

float FUN_00415A60(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha;
}

extern unsigned char GLI_g_bDrawWithEdges;
extern long GLI_g_lUnknown5AE7F0;
extern long GLI_g_lUnknown5AE7F4;
extern struct IPO_tdstInstanciatedPhysicalObject_ *GLI_g_hCurrentIPO;
extern void FUN_00412F60(struct IPO_tdstInstanciatedPhysicalObject_ *hIPO);
extern void FUN_00417460(void);
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
unsigned long GLI_g_ulNbSpriteVertices;
unsigned long GLI_g_ulFirstSpriteVertex;
BYTE *GLI_g_p_ucSpriteVertices;
struct GLI_tdstMaterial_ *GLI_g_hSpriteMaterial;
long GLI_g_lSpriteMaterialUnknown68;
unsigned char GLI_g_bDrawingSprites;
extern IDirect3DIndexBuffer8 *GLI_g_p_stSpriteIndexBuffer;
extern float GLI_g_stIdentityMatrix[4][4];
extern void FUN_00415150(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_00414520(void);
extern void FUN_0041F900(void);
extern void FUN_00417B20(void);
extern void FUN_00418720(void);

void FUN_00416990(unsigned char bDrawWithEdges, long lParam1, long lParam2)
{
    GLI_g_bDrawWithEdges = bDrawWithEdges;
    GLI_g_lUnknown5AE7F0 = lParam1;
    GLI_g_lUnknown5AE7F4 = lParam2;
}

void FUN_004169B0(void)
{
    if (!GLI_g_bDrawWithEdges)
    {
        if (GLI_BIG_GLOBALS->p_stObj->ucUnknown3E)
        {
            GLI_BIG_GLOBALS->p_stObj->ucUnknown3E = 0;
            if (GLI_g_hCurrentIPO)
                FUN_00412F60(GLI_g_hCurrentIPO);
        }
    }
    else
    {
        GLI_BIG_GLOBALS->p_stObj->ucUnknown3E = 1;
        if (!GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI)
            FUN_00417460();
    }
}

void FUN_00417420(long lParam1, long lParam2)
{
    if (GLI_BIG_GLOBALS->lUnknown_5A6C8 != lParam1 || GLI_BIG_GLOBALS->lUnknown_5A6CC != lParam2)
    {
        GLI_BIG_GLOBALS->lUnknown_5A6C8 = lParam1;
        GLI_g_lUnknown5AE7FC = lParam1;
        GLI_BIG_GLOBALS->lUnknown_5A6CC = lParam2;
    }
}

extern void FUN_00402EA0();

short FUN_004175A0(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GEO_tdstDoubledIndex *p_stEdge)
{
    unsigned long i;
    unsigned long ulNbEdges = *p_ulNbEdges;

    for (i = 0; i < ulNbEdges; p_stEdge++, i++)
    {
        if ((p_stEdge->a2_xIndex[0] == xPoint1 && p_stEdge->a2_xIndex[1] == xPoint2) || (p_stEdge->a2_xIndex[0] == xPoint2 && p_stEdge->a2_xIndex[1] == xPoint1))
            return (short)i;
    }
    p_stEdge->a2_xIndex[0] = xPoint1;
    p_stEdge->a2_xIndex[1] = xPoint2;
    (*p_ulNbEdges)++;
    return (short)ulNbEdges;
}

void FUN_00417600(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    if (GLI_g_bHasStencil)
    {
        hObject->d_stListOfEdgesDI = NULL;
        hObject->xNbEdgesDI = 0;
        for (xElement = 0; xElement < hObject->xNbElements; xElement++)
        {
            if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
            {
                GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];

                p_stElement->d_stListOfFacesAdjacent = NULL;
                p_stElement->d_stListOfFacesEdges = NULL;
            }
        }
    }
}

void FUN_004176B0(void)
{
    if (GLI_g_bHasStencil)
    {
        GLI_g_lUnknown6021F0 = 0;
        GLI_g_lUnknown5C0300 = 0;
        GLI_g_lUnknown847AB0 = 0;
        GLI_g_lUnknown5C02FC = 0;
        GLI_g_lUnknown5C02F8 = 0;
    }
}

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
unsigned long GLI_g_ulNbSpriteVertices;
unsigned long GLI_g_ulFirstSpriteVertex;
BYTE *GLI_g_p_ucSpriteVertices;
struct GLI_tdstMaterial_ *GLI_g_hSpriteMaterial;
struct GLI_tdstTexture_ *GLI_g_hSpriteTexture;
unsigned char GLI_g_bDrawingSprites;
extern IDirect3DIndexBuffer8 *GLI_g_p_stSpriteIndexBuffer;
extern float GLI_g_stIdentityMatrix[4][4];
extern void FUN_00415150(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_00414520(void);
extern void FUN_0041F900(void);
extern void FUN_00417B20(void);
extern void FUN_00418720(void);

void FUN_00417A50(long lNbVertices)
{
    if (((GLI_g_ulNbSpriteVertices + lNbVertices) & ~3) < 4000)
    {
        if (GLI_g_hSpriteMaterial == GLI_BIG_GLOBALS->hCurrentMaterial)
            return;
        FUN_00418720();
        GLI_g_hSpriteMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_g_hSpriteTexture = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture;
        if (GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, &GLI_g_p_ucSpriteVertices, D3DLOCK_NOOVERWRITE) < 0)
        {
            GLI_g_p_ucSpriteVertices = NULL;
            return;
        }
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 1;
    }
    else
    {
        FUN_00418720();
        if (GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, &GLI_g_p_ucSpriteVertices, 0) < 0)
        {
            GLI_g_p_ucSpriteVertices = NULL;
            return;
        }
        GLI_g_ulNbSpriteVertices = 0;
        GLI_g_ulFirstSpriteVertex = 0;
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 1;
    }
}

void FUN_00417B20(void)
{
    if (GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer])
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 0;
}

void FUN_00417B50(void)
{
    GLI_g_lUnknown611254 = 0;
}

long FUN_00412810(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412850(hObject, xElement);
            break;
        }
    }
    return 1;
}

long FUN_004128C0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412900(hObject, xElement);
            break;
        }
    }
    return 1;
}

long FUN_00412AC0(ACP_tdxHandleOfObject hObject, void *p_v)
{
    ACP_tdxIndex  xElement;
    short        *d_xIndex;

    d_xIndex = (short *)HMU_fn_p_vMalloc(hObject->xNbPoints * sizeof(short), 1);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412020(hObject, p_v, xElement, d_xIndex, hObject->xNbPoints, 1);
            break;
        }
    }
    HMU_fn_vFree((void **)&d_xIndex, 1);
    return 1;
}

void FUN_00412C10(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412B30(hObject, xElement);
            break;
        }
    }
}

void FUN_00412FD0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412C40(xElement, hObject);
            break;
        }
    }
}

void FUN_00413000(ACP_tdxHandleOfObject hObject, void *p_v)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412E10(xElement, hObject, p_v);
            break;
        }
    }
}

void FUN_00412B30(ACP_tdxHandleOfObject hObject, short xElement)
{
    GLI_tdstElementBuffers *p_stBuffers;
    long                    i;
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];

    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    if (p_stBuffers != NULL && !FUN_00415530(*(ACP_tdxHandleOfMaterial *)p_stElement))
    {
        if (!p_stBuffers->bShared)
        {
            while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
                ;
            GLI_g_lNbBuffersReleased++;
            GLI_g_lUnknown84B6FC++;
            for (i = 0; i < 5; i++)
            {
                if (p_stBuffers->a5_p_stUVBuffer[i] != NULL)
                {
                    while (p_stBuffers->a5_p_stUVBuffer[i]->lpVtbl->Release(p_stBuffers->a5_p_stUVBuffer[i]) != 0)
                        ;
                    GLI_g_lNbBuffersReleased++;
                }
            }
        }
        while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
            ;
        GLI_g_lNbElementsReleased++;
        HMU_fn_vFree((void **)&p_stBuffers, 1);
    }
    ((GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement])->ulUnknown2C = 0;
}

void FUN_00417650(void)
{
    GEO_tdstColor stColor;

    stColor.xA = 0.7f;
    stColor.xG = stColor.xB = stColor.xR = 0.0f;
    GLI_xCreateMaterial(&GLI_g_hShadowMaterial);
    GLI_xSetMaterialAmbientCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_xSetMaterialDiffuseCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_g_hShadowMaterial->a_stMultiMaterial[0].c_Operator = 3;
}

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
unsigned long GLI_g_ulNbSpriteVertices;
unsigned long GLI_g_ulFirstSpriteVertex;
BYTE *GLI_g_p_ucSpriteVertices;
struct GLI_tdstMaterial_ *GLI_g_hSpriteMaterial;
struct GLI_tdstTexture_ *GLI_g_hSpriteTexture;
unsigned char GLI_g_bDrawingSprites;
extern IDirect3DIndexBuffer8 *GLI_g_p_stSpriteIndexBuffer;
extern float GLI_g_stIdentityMatrix[4][4];
extern void FUN_00415150(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_00414520(void);
extern void FUN_0041F900(void);
extern void FUN_00417B20(void);
extern void FUN_00418720(void);

void FUN_00418720(void)
{
    struct GLI_tdstMaterial_ *hMaterial;

    if (GLI_g_ulNbSpriteVertices - GLI_g_ulFirstSpriteVertex)
    {
        hMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_hSpriteMaterial;
        GLI_g_bDrawingSprites = 1;
        FUN_00415150(GLI_g_hSpriteMaterial);
        FUN_00414520();
        FUN_0041F900();
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix) < 0)
            return;
        FUN_00417B20();
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, GLI_g_ulFirstSpriteVertex);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, 24);
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, GLI_g_ulNbSpriteVertices - GLI_g_ulFirstSpriteVertex, 0, (GLI_g_ulNbSpriteVertices - GLI_g_ulFirstSpriteVertex) / 2);
        GLI_g_bDrawingSprites = 0;
    }
    GLI_g_ulFirstSpriteVertex = GLI_g_ulNbSpriteVertices;
}
