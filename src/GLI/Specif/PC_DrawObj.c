#undef _DLL
#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "GLI/VisuSet.h"
#include "GLI/Texture.h"
#include "GLI/Specif/PC_DrawList.h"
#include "MTH/MTH2D.h"
#include "GEO/GeoSprit.h"
#include "GLI/matstack.h"
#include "GEO/Element.h"
#include "GLI/Camera.h"
#include "GLI/light_st.h"
#include "GAM.h"
#include "GAM/Family.h"
#include "GAM/ObjsTbls.h"
#include "GLI/watrplan.h"
#include "IPO/IPOHandl.h"

void *HMU_fn_p_vMalloc(unsigned long ulSize, long lHeap);
void HMU_fn_vFree(void **p_vPointer, long lHeap);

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

long FUN_00412020(ACP_tdxHandleOfObject hObject, void *p_v, short xElement, short *d_xIndex, long lNbPoints, unsigned char ucParam);
long FUN_00412900(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00412B30(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00412C40(short xElement, ACP_tdxHandleOfObject hObject);
void FUN_00412E10(short xElement, ACP_tdxHandleOfObject hObject, char bNormals);
void FUN_00413280(short xElement);
long __cdecl FUN_00415530(ACP_tdxHandleOfMaterial _hMaterial);
extern long              GLI_g_lUnknown5AE7FC;
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
long FUN_00412810(ACP_tdxHandleOfObject hObject);
long FUN_00412850(ACP_tdxHandleOfObject hObject, short xElement);

extern void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char ucAlign);
extern struct GLI_tdstMaterial_ *GLI_g_CurrentSkinMaterial;
extern long GLI_g_CurrentSkinIndex;
extern long GLI_g_lDrawPriority;
void FUN_00414B70(void);
void FUN_00414BB0(void);
void FUN_00417B50(void);
long FUN_00410F50(ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, short xElement, void *p_vUnknown);

__inline unsigned char GLI_fn_bIsScaledMatrix(MAT_tdstTransformation *p)
{
    return (unsigned char)((p->eType == 4 || p->eType == 3 || p->eType == 7 || p->eType == 6 || p->eType == 8) ? 1 : 0);
}

extern IDirect3DVertexBuffer8 *GLI_g_a2_p_stVertexBuffers[][2];
extern long GLI_g_lNbVertexBuffers;
extern char GLI_g_cCurrentVertexBuffers;
extern DWORD GLI_g_ulVertexShader;
extern unsigned long DAT_0084B5F4;
extern long DAT_0084B5F8;
extern long DAT_0084B5FC;
extern unsigned long DAT_0084B608[2];
extern unsigned long DAT_0084B610;
extern long DAT_0084B614;
extern long DAT_0084B618;
extern long DAT_0084B61C;
extern IDirect3DVertexBuffer8 *DAT_0084B648[2];
extern unsigned long GLI_g_ulUnknown84738C;
extern float GLI_g_a512_fUnknown84B720[];
extern unsigned char FUN_0040E6D0(void);
extern short ISI_fn_xGetNbVertexRLI(ACP_tdxHandleToRadiosity hRLI);
extern short *ISI_fn_dGetVertexRLI(ACP_tdxHandleToRadiosity hRLI);
extern float *ISI_fn_dGetVertexRLILODLightMapU(ACP_tdxHandleToRadiosity hRLI, short xLOD);
extern void FUN_00521C00(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fLightMap);
extern void FUN_00521D30(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fLightMap);
extern void FUN_00521EC0(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fTable);

unsigned long FUN_004106A0(GEO_tdstElementIndexedTriangles *p_stElement)
{
    short *d_xPoints = (short *)p_stElement->d_stListOfFacesTripled;
    short *d_xUVs = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    short *d_xVertices;
    unsigned long ulNbVertices, i, j, k;
    long bFound;

    d_xVertices = (short *)HMU_fn_p_vMalloc((p_stElement->xNbUVStages + 1) * p_stElement->xNbFaces * 3 * sizeof(short), 1);
    ulNbVertices = 0;
    for (i = 0; i < (unsigned long)(p_stElement->xNbFaces * 3); i++)
    {
        bFound = 0;
        for (j = 0; j < ulNbVertices; j++)
        {
            if (d_xVertices[j * (p_stElement->xNbUVStages + 1)] == d_xPoints[i])
            {
                bFound = 1;
                for (k = 0; k < (unsigned long)p_stElement->xNbUVStages; k++)
                {
                    if (d_xVertices[j * (p_stElement->xNbUVStages + 1) + k + 1] != d_xUVs[k * p_stElement->xNbFaces * 3 + i])
                        bFound = 0;
                }
                if (bFound == 1)
                    break;
            }
        }
        if (!bFound)
        {
            if (ulNbVertices >= (unsigned long)(p_stElement->xNbFaces * 3))
            {
                __asm int 3
            }
            d_xVertices[ulNbVertices * (p_stElement->xNbUVStages + 1)] = d_xPoints[i];
            for (k = 0; k < (unsigned long)p_stElement->xNbUVStages; k++)
                d_xVertices[ulNbVertices * (p_stElement->xNbUVStages + 1) + k + 1] = d_xUVs[k * p_stElement->xNbFaces * 3 + i];
            ulNbVertices++;
        }
    }
    HMU_fn_vFree((void **)&d_xVertices, 1);
    return ulNbVertices;
}

extern IDirect3DVertexBuffer8 *GLI_g_a2_p_stVertexBuffers[][2];
extern long GLI_g_lNbVertexBuffers;
extern char GLI_g_cCurrentVertexBuffers;
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern void FUN_0040E8E0(HRESULT hResult);
extern DWORD GLI_g_ulVertexShader;

long FUN_00410840(GLI_tdstElementBuffers **d_p_stBuffers, long lNbElements)
{
    long i;

    for (i = 0; i < lNbElements; i++)
    {
        if (d_p_stBuffers[i]->p_stVertexBuffer != NULL)
            return 1;
    }
    return 0;
}

void FUN_00410870(void)
{
    long i;

    for (i = 0; i < GLI_g_lNbVertexBuffers; i++)
    {
        while (GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]) != 0)
            ;
        GLI_g_stObjectCounters.lNbBuffersReleased++;
    }
}

void FUN_004108C0(DWORD *d_ulDeclaration, long lNb)
{
    DWORD a10_ulDeclaration[10];
    HRESULT hResult;
    long i;

    if (GLI_g_ulVertexShader == 0)
    {
        a10_ulDeclaration[0] = 0x20000000;
        for (i = 1; i < lNb + 1; i++)
            a10_ulDeclaration[i] = d_ulDeclaration[i - 1];
        a10_ulDeclaration[lNb + 1] = 0x20000001;
        a10_ulDeclaration[lNb + 2] = 0x40040005;
        a10_ulDeclaration[lNb + 3] = 0xFFFFFFFF;
        GLI_g_stObjectCounters.lNbVertexShadersCreated++;
        hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexShader(GLI_g_p_stD3DDevice, a10_ulDeclaration, NULL, &GLI_g_ulVertexShader, 0);
        if (hResult < 0)
            FUN_0040E8E0(hResult);
    }
}

long FUN_00410960(GEO_tdstGeometricObject *p_stObj)
{
    long i;

    for (i = 0; i < p_stObj->xNbElements; i++)
    {
        if (p_stObj->d_xListOfElementsTypes[i] != 1 && p_stObj->d_xListOfElementsTypes[i] != 13)
            return 0;
    }
    return 1;
}
extern struct IPO_tdstInstanciatedPhysicalObject_ *GLI_g_hCurrentIPO;
void FUN_00414200(void *p_vElement, long lType);
extern POS_tdstCompletePosition *g_p_stCurrentMatrix;
extern MAT_tdstTransformation GLI_g_stInvertedCameraMatrix;
extern void MAT_fn_vInvert(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hSource);
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
void FUN_00414520(void);
void FUN_00414440(GLI_tdstDrawMatrix *p_stMatrix);
void FUN_00418720(void);
extern float MAT_fn_xGetXScale(MAT_tdstTransformation *_hTransform);
extern struct GLI_tdstMultiMaterial_ *GLI_g_p_stCurrentMultiMaterial;
extern struct GLI_tdstMaterial_ *GLI_g_hDefaultMaterial;
extern void GEO_vGetGameMaterialOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, struct GMT_tdstGameMaterial_ **p_hMaterial);
extern void GLI_vSetCurrentAnimatedTextureNumber(struct GLI_tdstMaterial_ *hMaterial, long lTextureNumber);
extern void GLI_vLockAnimatedTexture(struct GLI_tdstMaterial_ *hMaterial);
extern void GLI_vFogOff(void);
extern void GLI_vFogOn(void);
extern void FUN_00415A70(void);
extern void FUN_00415B20(void);
extern void FUN_00415150(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_004226A0(unsigned long ulParam);
extern void FUN_004223A0(unsigned long ulParam);
extern void FUN_00413AB0(void *p_vElement);
extern void FUN_004266C0(void *p_vElement);
extern void FUN_00417C70(GLI_tdstDrawQuad *p_stQuad);
extern void FUN_0041E880(void);
extern void FUN_0041E8E0(void);
extern void FUN_00417D70(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, GEO_tdstIndexedSprite *p_stSprite, GLI_tdstDrawMatrix *p_stMatrix);
extern void FUN_0041D380(void);
extern void FUN_004170A0(struct GLI_tdstLight_ **d_p_stLight, ACP_tdxHandleOfObject hObject, long lNbLights, long lParam);
extern void FUN_00413380(long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt);
extern void FUN_004169B0(void);
extern struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[300];
extern long gs_CurrentNumberOfLightInViewport;

long FUN_004131A0(struct GLI_tdstCamera_ *p_stCam);
void FUN_00413910(GLI_tdstDrawSpriteList *p_stList);
extern float GLI_g_stIdentityMatrix[4][4];
extern unsigned char GLI_g_bDrawWithEdges;
extern long GLI_g_lUnknown5AE7F0;
extern long GLI_g_lUnknown5AE7F4;
extern void FUN_00412F60(struct IPO_tdstInstanciatedPhysicalObject_ *hIPO);
extern void FUN_00417460(void);
extern IDirect3DIndexBuffer8 *GLI_g_p_stSpriteIndexBuffer;
extern void FUN_0041F900(void);
extern void FUN_00417B20(void);
extern void FUN_00402EA0();
unsigned long GLI_g_ulNbSpriteVertices;
unsigned long GLI_g_ulFirstSpriteVertex;
GLI_tdstSpriteVertex *GLI_g_d_stSpriteVertices;
struct GLI_tdstMaterial_ *GLI_g_hSpriteMaterial;
unsigned char GLI_g_bDrawingSprites;
struct GLI_tdstTexture_ *GLI_g_hSpriteTexture;
void FUN_00414200(void *p_vElement, long lType);
void FUN_00414440(GLI_tdstDrawMatrix *p_stMatrix);

long FUN_00410F50(ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, short xElement, void *p_vUnknown)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    unsigned long *d_ulColor = NULL;
    unsigned long *d_ulLightMapColor = NULL;
    float *d_xLightMapU = NULL;
    GLI_tdstElementBuffers *p_stBuffers;
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    unsigned long *a5_p_ulColor[5];
    float *p_xVertex;
    short *p_xIndex;
    short *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    unsigned long ulUsage;
    HRESULT hResult;
    short xNbMax, xNbVertices;
    short i, j, k, l, xFace;
    long lNbVertices;
    long bFound;
    long lNbStages;

    if (!GLI_g_ulUnknown84738C || !FUN_00410960(hObject) || p_stElement->ulUnknown2C || FUN_00415530(p_stElement->hMaterial)
        || ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMultiTextureType == 2)
        return 0;
    xNbMax = p_stElement->xUnknown32 == 0 ? (short)FUN_004106A0(p_stElement) : p_stElement->xUnknown32;
    ulUsage = 0x200;
    if (!FUN_0040E6D0())
        ulUsage = 0x210;
    if (p_stElement->xUnknown32 == 0)
    {
        GLI_g_stObjectCounters.lNbIndexBuffersCreated++;
        hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, p_stElement->xNbFaces * 3 * sizeof(short), ulUsage, 0x65, 2, &p_stIndexBuffer);
    }
    else
    {
        GLI_g_stObjectCounters.lNbIndexBuffersCreated++;
        hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, (p_stElement->xNbListIndices * 3 + p_stElement->xNbStripIndices) * sizeof(short), ulUsage, 0x65, 2, &p_stIndexBuffer);
    }
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return 0;
    }
    if (DAT_0084B610 >= DAT_0084B608[GLI_g_cCurrentVertexBuffers])
    {
        GLI_g_cCurrentVertexBuffers++;
        DAT_0084B618 = 0;
        DAT_0084B614 = 0;
        DAT_0084B610 = 0;
    }
    if (DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Lock(DAT_0084B648[GLI_g_cCurrentVertexBuffers], 0, 0, (BYTE **)&p_xVertex, 0x2000) < 0)
    {
        FUN_00410870();
        GLI_g_stObjectCounters.lNbBuffersReleased++;
        DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(DAT_0084B648[GLI_g_cCurrentVertexBuffers]);
        GLI_g_stObjectCounters.lNbElementsReleased++;
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return 0;
    }
    p_xVertex += DAT_0084B618;
    if (DAT_0084B5F8)
    {
        for (i = 0; i < DAT_0084B5FC; i++)
        {
            if (GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Lock(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers], 0, 0, (BYTE **)&a5_p_ulColor[i], 0x2000) < 0)
            {
                FUN_00410870();
                GLI_g_stObjectCounters.lNbBuffersReleased++;
                DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(DAT_0084B648[GLI_g_cCurrentVertexBuffers]);
                GLI_g_stObjectCounters.lNbElementsReleased++;
                p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
                return 0;
            }
            a5_p_ulColor[i] += DAT_0084B614;
        }
    }
    lNbVertices = xNbMax;
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    if (p_stBuffers == NULL)
    {
        FUN_00410870();
        GLI_g_stObjectCounters.lNbBuffersReleased++;
        DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(DAT_0084B648[GLI_g_cCurrentVertexBuffers]);
        GLI_g_stObjectCounters.lNbElementsReleased++;
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return 0;
    }
    p_stBuffers->ulVertexFormat = DAT_0084B5F4;
    p_stBuffers->lFirstVertex = DAT_0084B610;
    p_stBuffers->ulUnknown00 = 2;
    p_stBuffers->p_stVertexBuffer = DAT_0084B648[GLI_g_cCurrentVertexBuffers];
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulVertexSize = DAT_0084B61C * sizeof(float);
    for (i = 0; i < DAT_0084B5FC; i++)
    {
        if (DAT_0084B5F8)
            p_stBuffers->a5_p_stUVBuffer[i] = GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers];
        else
            p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    }
    for (i = (short)DAT_0084B5FC; i < 5; i++)
        p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    if (p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, 0x2000) < 0)
    {
        GLI_g_stObjectCounters.lNbElementsReleased++;
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        return 0;
    }
    p_xBufferIndex = p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
        p_xColor = ISI_fn_dGetVertexRLI(hRLI);
        d_xLightMapU = ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[0].c_Operator != 3
            && (p_stElement->ucUnknown31 || !hObject->d_dfVertexTransparency || !((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[0].ulSetMaterialFunction]))
        {
            if (p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6)
            {
                d_ulLightMapColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
                FUN_00521D30(d_ulLightMapColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
            }
            FUN_00521C00(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
        }
        else
            FUN_00521EC0(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a512_fUnknown84B720);
    }
    p_stBuffers->lNbVertices = lNbVertices;
    if (p_stElement->xUnknown32 == 0)
    {
        xNbVertices = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces * 3; xFace++)
        {
            bFound = 0;
            for (i = 0; i < xNbVertices; i++)
            {
                if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1)] == *p_xPoint)
                {
                    bFound = 1;
                    for (j = 0; j < p_stElement->xNbUVStages; j++)
                    {
                        if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1) + j + 1] != p_xUV[j * p_stElement->xNbFaces * 3])
                            bFound = 0;
                    }
                    if (bFound == 1)
                    {
                        *p_xIndex = i;
                        break;
                    }
                }
            }
            if (!bFound)
            {
                if (xNbVertices >= xNbMax)
                {
                    __asm int 3
                }
                p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1)] = *p_xPoint;
                *p_xIndex = xNbVertices;
                *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPoints[*p_xPoint];
                p_xVertex += 3;
                DAT_0084B618 += 3;
                *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[*p_xPoint];
                p_xVertex += 3;
                DAT_0084B618 += 3;
                if (hRLI && !DAT_0084B5F8)
                {
                    if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint] | 0xFF000000;
                    else
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint];
                    p_xVertex++;
                    DAT_0084B618++;
                }
                for (l = 0; l < p_stElement->xNbUVStages; l++)
                {
                    p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1) + l + 1] = p_xUV[l * p_stElement->xNbFaces * 3];
                    *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_xUV[l * p_stElement->xNbFaces * 3]];
                    p_xVertex += 2;
                    DAT_0084B618 += 2;
                }
                for (l = 0; l < (long)((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulNbTextureStages; l++)
                {
                    if (DAT_0084B5F8 && hRLI)
                    {
                        if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && l < 2 && d_ulLightMapColor)
                        {
                            if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        else
                        {
                            if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        a5_p_ulColor[l]++;
                    }
                }
                if (hRLI)
                {
                    p_xVertex[0] = 0.5f;
                    p_xVertex[1] = d_xLightMapU[*p_xPoint];
                    p_xVertex += 2;
                    DAT_0084B618 += 2;
                    if (DAT_0084B5F8)
                    {
                        if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && d_ulLightMapColor)
                        {
                            if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                        }
                        else
                        {
                            if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        }
                        if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (!hRLI)
                    k = p_stElement->xNbUVStages;
                else
                    k = p_stElement->xNbUVStages + 1;
                for (; k < GLI_g_lNbVertexBuffers; k++)
                {
                    p_xVertex += 2;
                    DAT_0084B618 += 2;
                }
                if (!hRLI)
                    l = (short)((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulNbTextureStages;
                else
                    l = (short)((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulNbTextureStages + 1;
                for (; l < DAT_0084B5FC; l++)
                {
                    if (DAT_0084B5F8 && hRLI)
                    {
                        if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                        else
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        if (hObject->d_dfVertexTransparency && l < 4 && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (DAT_0084B5F8)
                    DAT_0084B614++;
                xNbVertices++;
                DAT_0084B610++;
            }
            p_xIndex++;
            p_xPoint++;
            p_xUV++;
        }
    }
    else
    {
        for (xFace = 0; xFace < p_stElement->xUnknown32; xFace++)
        {
            p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1)] = p_stElement->a2_d_xUnknown34[0][xFace];
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPoints[p_stElement->a2_d_xUnknown34[0][xFace]];
            p_xVertex += 3;
            DAT_0084B618 += 3;
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[p_stElement->a2_d_xUnknown34[0][xFace]];
            p_xVertex += 3;
            DAT_0084B618 += 3;
            if (hRLI && !DAT_0084B5F8)
            {
                if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                else
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                p_xVertex++;
                DAT_0084B618++;
            }
            for (j = 0; j < p_stElement->xNbUVStages; j++)
            {
                p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1) + j + 1] = p_stElement->a2_d_xUnknown34[1][xFace * p_stElement->xNbUVStages + j];
                *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_stElement->a2_d_xUnknown34[1][xFace * p_stElement->xNbUVStages + j]];
                p_xVertex += 2;
                DAT_0084B618 += 2;
            }
            lNbStages = ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulNbTextureStages ? ((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulNbTextureStages : 1;
            for (j = 0; j < lNbStages; j++)
            {
                if (DAT_0084B5F8 && hRLI)
                {
                    if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && j < 2 && d_ulLightMapColor)
                    {
                        if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                        if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xUnknown34[0][xFace]] * 255.0f) << 24);
                    }
                    else
                    {
                        if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                        if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xUnknown34[0][xFace]] * 255.0f) << 24);
                    }
                    a5_p_ulColor[j]++;
                }
            }
            if (hRLI)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = d_xLightMapU[p_stElement->a2_d_xUnknown34[0][xFace]];
                p_xVertex += 2;
                DAT_0084B618 += 2;
                if (DAT_0084B5F8)
                {
                    if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && d_ulLightMapColor)
                    {
                        if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                    }
                    else
                    {
                        if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                    }
                    if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[j].ulSetMaterialFunction])
                        *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)(((float **)hObject->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xUnknown34[0][xFace]] * 255.0f) << 24);
                    a5_p_ulColor[j]++;
                }
            }
            if (!hRLI)
                k = p_stElement->xNbUVStages;
            else
                k = p_stElement->xNbUVStages + 1;
            for (; k < GLI_g_lNbVertexBuffers; k++)
            {
                p_xVertex += 2;
                DAT_0084B618 += 2;
            }
            j = (short)lNbStages;
            if (hRLI)
                j = lNbStages + 1;
            for (; j < DAT_0084B5FC; j++)
            {
                if (DAT_0084B5F8 && hRLI)
                    a5_p_ulColor[j]++;
            }
            if (DAT_0084B5F8)
                DAT_0084B614++;
            DAT_0084B610++;
        }
        for (i = 0; i < p_stElement->xNbStripIndices; i++)
        {
            *p_xIndex = p_stElement->a2_d_xUnknown40[0][i];
            p_xIndex++;
        }
        for (i = 0; i < p_stElement->xNbListIndices * 3; i++)
        {
            *p_xIndex = p_stElement->a2_d_xUnknown40[1][i];
            p_xIndex++;
        }
    }
    if (hRLI && p_stElement->ulUnknown48 != 6)
    {
        p_stBuffers->ulUnknown04 = p_stElement->xNbUVStages;
        i = -1;
        bFound = 0;
        do
        {
            i++;
            if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[i].c_UVSource == 4)
                bFound = 1;
        } while (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[i].c_Flags & 0x40);
        if (bFound)
            p_stBuffers->ulUnknown04++;
    }
    else
        p_stBuffers->ulUnknown04 = (unsigned long)-1;
    if (d_ulColor)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && d_ulLightMapColor)
        HMU_fn_vFree((void **)&d_ulLightMapColor, 1);
    if (DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Unlock(DAT_0084B648[GLI_g_cCurrentVertexBuffers]) < 0)
    {
        GLI_g_stObjectCounters.lNbBuffersReleased++;
        DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(DAT_0084B648[GLI_g_cCurrentVertexBuffers]);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        return 0;
    }
    if (DAT_0084B5F8)
    {
        for (i = 0; i < DAT_0084B5FC; i++)
        {
            if (GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Unlock(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]) < 0)
            {
                GLI_g_stObjectCounters.lNbBuffersReleased++;
                GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(GLI_g_a2_p_stVertexBuffers[i][GLI_g_cCurrentVertexBuffers]);
                HMU_fn_vFree((void **)&p_stBuffers, 1);
                return 0;
            }
        }
    }
    if (p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer) < 0)
    {
        FUN_00410870();
        GLI_g_stObjectCounters.lNbBuffersReleased++;
        DAT_0084B648[GLI_g_cCurrentVertexBuffers]->lpVtbl->Release(DAT_0084B648[GLI_g_cCurrentVertexBuffers]);
        GLI_g_stObjectCounters.lNbElementsReleased++;
        p_stIndexBuffer->lpVtbl->Release(p_stIndexBuffer);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
        return 0;
    }
    p_stElement->ulUnknown2C = (unsigned long)p_stBuffers;
    return 1;
}

long FUN_00411FD0(ACP_tdxHandleOfObject hObject, void *p_vUnknown1, void *p_vUnknown2)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00410F50(hObject, p_vUnknown1, xElement, p_vUnknown2);
            break;
        }
    }
    return 1;
}

long FUN_00412850(ACP_tdxHandleOfObject hObject, short xElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers          *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;

    while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
        ;
    GLI_g_stObjectCounters.lNbBuffersReleased++;
    while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
        ;
    GLI_g_stObjectCounters.lNbElementsReleased++;
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->ulUnknown2C = 0;
    return 1;
}

extern void FUN_0041D400(void);
long __fastcall FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char gs_a300_bLightIsUsed[300];
extern float GLI_g_xAmbientAdd;
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *_p_stDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stSource);
extern float MAT_fn_xGetMaxScale(MAT_tdstTransformation *_hTransform);
extern void FUN_004173C0(struct GLI_tdstLight_ *p_stLight, void *p_vUnused, GEO_tdstColor *p_stColor);
extern void FUN_00418820(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor);
extern void FUN_00418C90(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor);
extern void FUN_00419210(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ);
extern void FUN_00419670(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, unsigned long ulColor);
extern unsigned char FUN_0040E6D0(void);
extern IDirect3DIndexBuffer8 *FUN_00427450(long lNbQuads);
extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bOneShotAnim;
extern float g_BaseTimeForParticleAnimation;
extern IDirect3DVertexBuffer8 *GLI_g_p_stScreenVertexBuffer;
extern GLI_tdstScreenVertex *GLI_g_d_stScreenVertices;
extern unsigned long GLI_g_ulNbScreenVertices;

void FUN_00412C40(short xElement, ACP_tdxHandleOfObject hObject)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstElementBuffers *p_stBuffers;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    D3DVERTEXBUFFER_DESC stDesc;
    GLI_tdstObjectVertex *p_stVertex;
    short *p_xIndex;
    MTH3D_tdstVector *d_stPoint, *d_stNormal;
    ACP_tdst2DUVValues *d_stUV;
    unsigned char ucSize;
    short i, j;

    p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    p_stIndexBuffer = p_stBuffers->p_stIndexBuffer;
    ucSize = 6;
    if (p_stVertexBuffer->lpVtbl->GetDesc(p_stVertexBuffer, &stDesc) < 0)
        return;
    if ((stDesc.FVF & 0xF00) == 0x100)
        ucSize += 2;
    if ((stDesc.FVF & 0xF00) == 0x200)
        ucSize += 4;
    if ((stDesc.FVF & 0xF00) == 0x300)
        ucSize += 6;
    if ((stDesc.FVF & 0xF00) == 0x400)
        ucSize += 8;
    if ((stDesc.FVF & 0xF00) == 0x500)
        ucSize += 10;
    d_stPoint = hObject->d_stListOfPoints;
    d_stNormal = hObject->d_stListOfPointsNormals;
    d_stUV = p_stElement->d_stListOfElementUV;
    if (p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_stVertex, 0) < 0)
        return;
    if (p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, 0) < 0)
        return;
    p_stVertex = (GLI_tdstObjectVertex *)((float *)p_stVertex + p_stBuffers->lFirstVertex * ucSize);
    for (i = 0; i < hObject->xNbPoints; i++)
    {
        p_stVertex->stPoint = *d_stPoint;
        p_stVertex->stNormal = *d_stNormal;
        for (j = 0; j < p_stElement->xNbUVStages; j++)
            p_stVertex->a_stUV[j] = *d_stUV++;
        d_stPoint++;
        d_stNormal++;
        p_stVertex = (GLI_tdstObjectVertex *)((float *)p_stVertex + ucSize);
    }
    memcpy(p_xIndex, p_stElement->d_stListOfFacesTripled, p_stElement->xNbFaces * sizeof(GEO_tdstTripledIndex));
    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
    p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer);
}

void FUN_00412E10(short xElement, ACP_tdxHandleOfObject hObject, char bNormals)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstElementBuffers *p_stBuffers;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    GLI_tdstObjectVertex *p_stVertex;
    MTH3D_tdstVector *d_stPoint, *d_stNormal;
    short *p_xIndex;
    unsigned char ucSize;
    short i;

    p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    d_stPoint = hObject->d_stListOfPoints;
    d_stNormal = hObject->d_stListOfPointsNormals;
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    p_stVertexBuffer = p_stBuffers->p_stVertexBuffer;
    p_xIndex = p_stBuffers->a_xIndex;
    ucSize = 6;
    if (p_stBuffers->ulVertexFormat & 0x40)
        ucSize = 7;
    if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x100)
        ucSize += 2;
    else if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x200)
        ucSize += 4;
    else if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x300)
        ucSize += 6;
    else if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x400)
        ucSize += 8;
    if (!(p_stBuffers->ulVertexFormat & 0x10))
        ucSize -= 3;
    if (p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_stVertex, 0) < 0)
        return;
    p_stVertex = (GLI_tdstObjectVertex *)((float *)p_stVertex + p_stBuffers->lFirstVertex * ucSize);
    i = (short)p_stBuffers->lNbVertices;
    do
    {
        p_stVertex->stPoint = d_stPoint[*p_xIndex];
        if (bNormals)
            p_stVertex->stNormal = d_stNormal[*p_xIndex];
        p_xIndex += p_stElement->xNbUVStages + 1;
        p_stVertex = (GLI_tdstObjectVertex *)((float *)p_stVertex + ucSize);
    } while (--i);
    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
}

long FUN_00413040(struct GLI_tdstCamera_ *p_stCam)
{
    GLI_tdstDrawMatrix stView;
    MAT_tdstTransformation *p_stMatrix = &p_stCam->stMatrix;

    FUN_00418720();
    stView.a4_a4_f[0][0] = -p_stMatrix->stTransformMatrix.stCol_0.xX;
    stView.a4_a4_f[1][0] = -p_stMatrix->stTransformMatrix.stCol_1.xX;
    stView.a4_a4_f[2][0] = -p_stMatrix->stTransformMatrix.stCol_2.xX;
    stView.a4_a4_f[0][1] = p_stMatrix->stTransformMatrix.stCol_0.xY;
    stView.a4_a4_f[1][1] = p_stMatrix->stTransformMatrix.stCol_1.xY;
    stView.a4_a4_f[2][1] = p_stMatrix->stTransformMatrix.stCol_2.xY;
    stView.a4_a4_f[0][2] = p_stMatrix->stTransformMatrix.stCol_0.xZ;
    stView.a4_a4_f[1][2] = p_stMatrix->stTransformMatrix.stCol_1.xZ;
    stView.a4_a4_f[2][2] = p_stMatrix->stTransformMatrix.stCol_2.xZ;
    if (!p_stCam->bCameraIsMirrored)
    {
        stView.a4_a4_f[3][0] = -p_stMatrix->stTransformMatrix.stCol_3.xX;
        if (GLI_g_stRenderStates.xCullMode != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 22, 2);
            GLI_g_stRenderStates.xCullMode = 2.0f;
        }
    }
    else
    {
        stView.a4_a4_f[3][0] = p_stMatrix->stTransformMatrix.stCol_3.xX;
        stView.a4_a4_f[0][0] = p_stMatrix->stTransformMatrix.stCol_0.xX;
        stView.a4_a4_f[1][0] = p_stMatrix->stTransformMatrix.stCol_1.xX;
        stView.a4_a4_f[2][0] = p_stMatrix->stTransformMatrix.stCol_2.xX;
        if (GLI_g_stRenderStates.xCullMode != 3.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 22, 3);
            GLI_g_stRenderStates.xCullMode = 3.0f;
        }
    }
    stView.a4_a4_f[3][1] = p_stMatrix->stTransformMatrix.stCol_3.xY;
    stView.a4_a4_f[3][2] = p_stMatrix->stTransformMatrix.stCol_3.xZ;
    stView.a4_a4_f[0][3] = stView.a4_a4_f[1][3] = stView.a4_a4_f[2][3] = 0.0f;
    stView.a4_a4_f[3][3] = 1.0f;
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, p_stMatrix);
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 2, &stView) >= 0)
        return FUN_004131A0(p_stCam);
    return 0;
}

long FUN_004131A0(struct GLI_tdstCamera_ *p_stCam)
{
    GLI_tdstDrawMatrix stProjection;
    float xOffset;

    memset(&stProjection, 0, sizeof(stProjection));
    stProjection.a4_a4_f[0][0] = p_stCam->xXProjectionRatio;
    stProjection.a4_a4_f[1][1] = p_stCam->xYProjectionRatio;
    stProjection.a4_a4_f[2][2] = MTH_M_xDiv(p_stCam->xFar, MTH_M_xSub(p_stCam->xFar, p_stCam->xNear));
    stProjection.a4_a4_f[2][3] = 1.0f;
    xOffset = p_stCam->xNear;
    xOffset *= stProjection.a4_a4_f[2][2];
    xOffset = MTH_M_xNegOpt(xOffset);
    stProjection.a4_a4_f[3][2] = xOffset;
    return GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 3, &stProjection) >= 0;
}

void GLI_xSetRLIForNextObjectToDraw(ISI_tdstColor *p_ListOfRLI, GEO_tdstGeometricObject *p_stObj)
{
    GLI_g_p_stRLIForNextObjectToDraw = p_ListOfRLI;
}

void FUN_00413240(void *p_v)
{
    GLI_BIG_GLOBALS->pvUnknown_5A588 = p_v;
}

void FUN_00413260(short xElement, long lParam2, long lParam3)
{
    GLI_g_lUnknown845220 = lParam3;
    FUN_00413280(xElement);
}

void FUN_00413280(short xElement)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GEO_tdstElementIndexedTriangles *p_stElement;

    GEO_vGetGameMaterialOfIndexedTriangles(p_stGlobals->p_stObj, xElement, (struct GMT_tdstGameMaterial_ **)&p_stGlobals->hCurrentMaterial);
    p_stElement = (GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    if ((~p_stGlobals->lDrawModeMask & 0x1000000) && !p_stElement->bVisibleInPortal)
        return;
    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    if (FUN_00415530(GLI_BIG_GLOBALS->hCurrentMaterial))
    {
        FUN_00415A70();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            FUN_00414200(p_stElement, 1);
        else
            FUN_004266C0(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
    }
    else
    {
        p_stGlobals->wUnknown_5A6D0 = xElement;
        if (((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48)
            FUN_004226A0(((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48);
        else
            FUN_00415B20();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            FUN_00414200(p_stElement, 1);
        else
            FUN_00413AB0(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
    }
}

void FUN_00413380(long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stBig = GLI_BIG_GLOBALS;
    struct GEO_tdstGeometricObject_ *p_stSavedObj;
    short i;

    p_stSavedObj = p_stBig->p_stObj;
    for (i = 0; i < p_stBig->p_stObj->xNbElements; i++)
    {
        switch (p_stBig->p_stObj->d_xListOfElementsTypes[i])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00413260(i, lParam2, (long)p_stVpt);
            break;
        case GEO_C_xElementSprites:
        {
            GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals;
            GLI_tdstDrawSpriteList *p_stList;
            GLI_tdstDrawSprite *p_stSprite, *p_stEnd;
            GLI_tdstDrawMatrix stMatrix;
            MAT_tdstTransformation *p_stCamMatrix;
            unsigned char bFirst;
            unsigned char bFirstSend;
            long lSavedMask;
            float xScale;

            p_stGlobals = GLI_BIG_GLOBALS;
            bFirst = 1;
            bFirstSend = 1;
            p_stList = (GLI_tdstDrawSpriteList *)p_stGlobals->p_stObj->d_stListOfElements[i];
            lSavedMask = p_stGlobals->lDrawModeMask;
            p_stGlobals->lDrawModeMask &= ~0x400;
            p_stSprite = p_stList->d_stSprite;
            p_stEnd = p_stSprite + p_stList->xNbSprites;
            for (; p_stSprite != p_stEnd; p_stSprite++)
            {
                p_stGlobals->hCurrentMaterial = *p_stSprite->p_stElement->p_hMaterial;
                FUN_00415B20();
                if (p_stGlobals->lClippingModeMask & 0x8000)
                {
                    if (bFirstSend)
                    {
                        FUN_00414440((GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix);
                        p_stList->p_stObj = p_stGlobals->p_stObj;
                        FUN_00414200(p_stList, 3);
                        bFirstSend = 0;
                    }
                }
                else
                {
                    if (bFirst)
                    {
                        p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                        *(GLI_tdstDrawMatrix *)p_stGlobals->a4_a4_fUnknown_5A668 = *(GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix;
                        if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                        {
                            xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                            stMatrix.a4_a4_f[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                            stMatrix.a4_a4_f[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                            stMatrix.a4_a4_f[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                            stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[1][2] = 0.0f;
                            stMatrix.a4_a4_f[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                            stMatrix.a4_a4_f[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                            stMatrix.a4_a4_f[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                        }
                        else
                        {
                            stMatrix.a4_a4_f[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                            stMatrix.a4_a4_f[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                            stMatrix.a4_a4_f[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                            stMatrix.a4_a4_f[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                            stMatrix.a4_a4_f[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                            stMatrix.a4_a4_f[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                            stMatrix.a4_a4_f[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                            stMatrix.a4_a4_f[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                            stMatrix.a4_a4_f[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                        }
                        stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][3] = stMatrix.a4_a4_f[2][3] = 0.0f;
                        stMatrix.a4_a4_f[3][3] = 1.0f;
                        bFirst = 0;
                    }
                    FUN_00417D70(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, (GEO_tdstIndexedSprite *)p_stSprite, &stMatrix);
                }
            }
            p_stGlobals->lDrawModeMask = lSavedMask;
            p_stBig->p_stObj = p_stSavedObj;
            break;
        }
        }
    }
}

void GLI_xSendObjectToViewportWithLights(struct GLD_tdstViewportAttributes_ *p_stVpt, ACP_tdxHandleOfObject hObject, long lHierachDrawMask)
{
    MAT_tdstTransformation stSavedMatrix = { 0 };
    struct GLI_tdstCamera_ **pp_stCam;

    if (hObject->xNbPoints > 5000)
        return;
    pp_stCam = (struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    GLI_BIG_GLOBALS->p_stVpt = p_stVpt;
    GLI_BIG_GLOBALS->lDrawModeMask = lHierachDrawMask;
    GLI_BIG_GLOBALS->lClippingModeMask = 0;
    GLI_BIG_GLOBALS->p_stObj = hObject;
    GLI_BIG_GLOBALS->gs_st_CurrentMatrix = g_p_stCurrentMatrix;
    GLI_BIG_GLOBALS->gs_st_CameraMatrix = &(*pp_stCam)->stMatrix;
    GLI_BIG_GLOBALS->p_stCurrentCamera = *pp_stCam;
    if (GEO_bIsLookAt(hObject))
    {
        stSavedMatrix = *g_p_stCurrentMatrix;
        GEO_vTurnLookAt(hObject, p_stVpt, NULL, g_p_stCurrentMatrix);
    }
    FUN_00414440((GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix);
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &g_p_stCurrentMatrix->stTransformMatrix) < 0)
        return;
    FUN_0041D380();
    FUN_004170A0(gs_aDEF_p_CurrentListOfLight, GLI_BIG_GLOBALS->p_stObj, gs_CurrentNumberOfLightInViewport, 0);
    FUN_00413380(0, p_stVpt);
    FUN_004169B0();
    if (GEO_bIsLookAt(hObject))
        *g_p_stCurrentMatrix = stSavedMatrix;
}

void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned long ulSuperObjectFlag)
{
    GLI_xSendObjectToViewportWithLights(p_stVpt, p_stObj, lDrawModeMask);
}

void FUN_004141A0(void);

void GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawList *p_stList = (GLI_tdstDrawList *)p_stGlobals->pvUnknown_5A664;
    GLI_tdstDrawElement *p_stElement;
    GLI_tdstDrawMatrix *p_stMatrix;

    if (p_stList == NULL)
        return;
    p_stElement = p_stList->p_stFirstSorted;
    p_stMatrix = (GLI_tdstDrawMatrix *)1;
    p_stList->stStates.p_stCurrent = (GLI_tdstDrawState *)1;
    while (p_stElement != NULL)
    {
        p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
        FUN_0041E880();
        if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
        {
            p_stList->stStates.lFlags = 0;
            p_stList->stStates.p_stCurrent = p_stElement->p_stState;
        }
        p_stGlobals->p_stObj = p_stElement->p_stObj;
        GLI_g_hCurrentIPO = p_stElement->hIPO;
        GLI_g_p_stRLIForNextObjectToDraw = p_stElement->p_stRLI;
        if (p_stElement->hSkinMaterial)
        {
            GLI_vSetCurrentAnimatedTextureNumber(p_stElement->hSkinMaterial, p_stElement->xSkinIndex);
            GLI_vLockAnimatedTexture(p_stElement->hSkinMaterial);
        }
        if (p_stElement->stFog.stColor.xR < -9000.0f)
        {
            GLI_vFogOff();
            p_stGlobals->p_stActiveFog = NULL;
        }
        else
        {
            GLI_vFogOn();
            p_stGlobals->p_stActiveFog = &p_stElement->stFog;
        }
        switch (p_stElement->lType)
        {
        case 0x80:
            FUN_00417C70((GLI_tdstDrawQuad *)p_stElement->p_vElement);
            break;
        case 3:
            *(GLI_tdstDrawMatrix *)p_stGlobals->a4_a4_fUnknown_5A668 = *p_stElement->p_stMatrix;
            FUN_00413910((GLI_tdstDrawSpriteList *)p_stElement->p_vElement);
            break;
        case 1:
            GLI_BIG_GLOBALS->hCurrentMaterial = *(struct GLI_tdstMaterial_ **)p_stElement->p_vElement;
            GLI_BIG_GLOBALS->pvUnknown_5A588 = NULL;
            FUN_0041E8E0();
            if (p_stMatrix != p_stElement->p_stMatrix && p_stElement->p_stMatrix != NULL)
            {
                p_stMatrix = p_stElement->p_stMatrix;
                GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, p_stMatrix);
            }
            GLI_BIG_GLOBALS->gs_st_CurrentMatrix = &p_stElement->stMatrix;
            if (FUN_00415530(GLI_BIG_GLOBALS->hCurrentMaterial))
                FUN_004266C0(p_stElement->p_vElement);
            else
                FUN_00413AB0(p_stElement->p_vElement);
            break;
        }
        p_stElement = p_stElement->p_stNext;
    }
    FUN_004141A0();
}

void FUN_00413910(GLI_tdstDrawSpriteList *p_stList)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawSprite *p_stSprite, *p_stEnd;
    GLI_tdstDrawMatrix stMatrix;
    MAT_tdstTransformation *p_stCamMatrix;
    unsigned char bFirst = 1;
    long lSavedMask;
    float xScale;

    p_stGlobals->p_stObj = p_stList->p_stObj;
    lSavedMask = p_stGlobals->lDrawModeMask;
    p_stGlobals->lDrawModeMask &= ~0x400;
    p_stSprite = p_stList->d_stSprite;
    p_stEnd = p_stSprite + p_stList->xNbSprites;
    for (; p_stSprite != p_stEnd; p_stSprite++)
    {
        p_stGlobals->hCurrentMaterial = *p_stSprite->p_stElement->p_hMaterial;
        FUN_00414520();
        FUN_00415B20();
        if (p_stGlobals->lClippingModeMask & 0x8000)
        {
            FUN_0041E8E0();
            if (bFirst)
            {
                p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                {
                    xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                    stMatrix.a4_a4_f[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.a4_a4_f[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.a4_a4_f[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[1][2] = 0.0f;
                    stMatrix.a4_a4_f[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.a4_a4_f[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.a4_a4_f[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                }
                else
                {
                    stMatrix.a4_a4_f[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.a4_a4_f[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.a4_a4_f[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                    stMatrix.a4_a4_f[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.a4_a4_f[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.a4_a4_f[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                    stMatrix.a4_a4_f[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.a4_a4_f[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                    stMatrix.a4_a4_f[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                }
                stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][3] = stMatrix.a4_a4_f[2][3] = 0.0f;
                stMatrix.a4_a4_f[3][3] = 1.0f;
                bFirst = 0;
            }
            FUN_00417D70(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, (GEO_tdstIndexedSprite *)p_stSprite, &stMatrix);
        }
    }
    p_stGlobals->lDrawModeMask = lSavedMask;
}

void FUN_004141A0(void)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;

    if (p_stList)
    {
        p_stList->stElements.lNbInBlock = 0;
        p_stList->stElements.lCurrentBlock = 0;
        p_stList->stElements.p_stCurrentBlock = &p_stList->stElements.stFirstBlock;
        p_stList->stElements.p_stCurrent = p_stList->stElements.stFirstBlock.a_stElement;
        p_stList->stMatrices.lNbInBlock = 0;
        p_stList->stMatrices.lCurrentBlock = 0;
        p_stList->stMatrices.p_stCurrentBlock = &p_stList->stMatrices.stFirstBlock;
        p_stList->stMatrices.p_stCurrent = p_stList->stMatrices.stFirstBlock.a_stMatrix - 1;
        p_stList->p_stFirstSorted = NULL;
        FUN_00414BB0();
        FUN_00417B50();
    }
}

void FUN_00414520(void)
{
    GLI_tdstDrawStateList *p_stList = &GLI_DRAW_LIST->stStates;

    if (p_stList->lFlags & 1)
    {
        if (p_stList->lNbInBlock == GLI_C_lNbDrawStatesPerBlock)
        {
            if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
            {
                p_stList->p_stCurrentBlock->p_stNext = (GLI_tdstDrawStateBlock *)HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawStateBlock), 1);
                p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
                p_stList->lNbBlocks++;
            }
            p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
            p_stList->lNbInBlock = 0;
            p_stList->lCurrentBlock++;
            p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stState;
        }
        else
            p_stList->p_stCurrent++;
    }
    p_stList->p_stCurrent->ucNbLights = 0;
    p_stList->p_stCurrent->ulAmbientColor = 0;
    p_stList->lFlags = 0;
    if (GLI_BIG_GLOBALS->lDrawModeMask & 8)
        p_stList->p_stCurrent->xGlobalAlpha = 1.0f;
    else
        p_stList->p_stCurrent->xGlobalAlpha = GLI_BIG_GLOBALS->xGlobalAlpha;
    p_stList->p_stCurrent->lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
}

void FUN_00414630(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;

    if (p_stList->stStates.p_stCurrent->ucNbLights < 8)
    {
        p_stList->stStates.p_stCurrent->a8_p_stLight[p_stList->stStates.p_stCurrent->ucNbLights] = p_stLight;
        p_stList->stStates.p_stCurrent->ucNbLights++;
    }
}

void FUN_00414660(unsigned long ulColor)
{
    GLI_DRAW_LIST->stStates.p_stCurrent->ulAmbientColor = ulColor;
}

#include <math.h>
#include <float.h>
extern D3DMATERIAL8 GLI_g_stDeviceMaterial;
#define GLI_M_vSetRenderStateOnce(_lState, _lField, _lValue) \
    if (GLI_g_stRenderStates._lField != (_lValue)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, _lState, _lValue); \
        GLI_g_stRenderStates._lField = (_lValue); \
    }

void FUN_00414680(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawList **p_p_stList = (GLI_tdstDrawList **)&GLI_BIG_GLOBALS->pvUnknown_5A664;
    GLI_tdstDrawState *p_stState = (*p_p_stList)->stStates.p_stCurrent;
    struct GLI_tdstLight_ *p_stLight;
    D3DLIGHT8 stLight;
    struct GLI_tdstLight_ **d_p_stLight;
    unsigned char i;

    GLI_BIG_GLOBALS->lDrawModeMask = p_stState->lDrawModeMask;
    GLI_BIG_GLOBALS->lCurrentDrawMask = p_stGlobals->hCurrentMaterial->ulMaterialType & p_stState->lDrawModeMask;
    if (GLI_g_p_stRLIForNextObjectToDraw == NULL && !GLI_g_bDrawingSprites)
    {
        if (GLI_g_bDrawWithEdges)
        {
            GLI_g_stDeviceMaterial.Diffuse.r = 0.2f;
            GLI_g_stDeviceMaterial.Diffuse.g = 0.2f;
            GLI_g_stDeviceMaterial.Diffuse.b = 0.2f;
            GLI_g_stDeviceMaterial.Emissive.r = (((unsigned long)GLI_g_lUnknown5AE7F0 >> 16) & 0xff) * 0.0039f;
            GLI_g_stDeviceMaterial.Emissive.g = (((unsigned long)GLI_g_lUnknown5AE7F0 >> 8) & 0xff) * 0.0039f;
            GLI_g_stDeviceMaterial.Emissive.b = ((unsigned long)GLI_g_lUnknown5AE7F0 & 0xff) * 0.0039f;
        }
        else
        {
            GLI_g_stDeviceMaterial.Diffuse.r = p_stGlobals->hCurrentMaterial->stDiffuse.xR;
            GLI_g_stDeviceMaterial.Diffuse.g = p_stGlobals->hCurrentMaterial->stDiffuse.xG;
            GLI_g_stDeviceMaterial.Diffuse.b = p_stGlobals->hCurrentMaterial->stDiffuse.xB;
            GLI_g_stDeviceMaterial.Emissive.r = p_stGlobals->hCurrentMaterial->stAmbient.xR + GLI_g_xAmbientAdd;
            GLI_g_stDeviceMaterial.Emissive.g = p_stGlobals->hCurrentMaterial->stAmbient.xG + GLI_g_xAmbientAdd;
            GLI_g_stDeviceMaterial.Emissive.b = p_stGlobals->hCurrentMaterial->stAmbient.xB + GLI_g_xAmbientAdd;
        }
    }
    else
    {
        GLI_g_stDeviceMaterial.Diffuse.r = 1.0f;
        GLI_g_stDeviceMaterial.Diffuse.g = 1.0f;
        GLI_g_stDeviceMaterial.Diffuse.b = 1.0f;
        GLI_g_stDeviceMaterial.Emissive.r = 0.0f;
        GLI_g_stDeviceMaterial.Emissive.g = 0.0f;
        GLI_g_stDeviceMaterial.Emissive.b = 0.0f;
    }
    GLI_g_stDeviceMaterial.Emissive.a = GLI_g_stDeviceMaterial.Diffuse.a = p_stState->xGlobalAlpha;
    GLI_g_stDeviceMaterial.Ambient = GLI_g_stDeviceMaterial.Diffuse;
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, &GLI_g_stDeviceMaterial);
    if (((*p_p_stList)->stStates.lFlags & 2) && !GLI_g_bDrawingSprites)
        return;
    if ((GLI_g_p_stRLIForNextObjectToDraw != NULL && p_stState->ucNbLights == 0 && p_stState->ulAmbientColor == 0) || GLI_g_bDrawingSprites)
    {
        GLI_M_vSetRenderStateOnce(137, a_lUnknown1C[3], 0)
        return;
    }
    GLI_M_vSetRenderStateOnce(137, a_lUnknown1C[3], 1)
    GLI_M_vSetRenderStateOnce(139, lUnknownC, (long)p_stState->ulAmbientColor)
    for (i = p_stState->ucNbLights; i < (*p_p_stList)->stStates.ulNbLightsEnabled; i++)
        GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, i, 0);
    for (i = 0, d_p_stLight = p_stState->a8_p_stLight; i < p_stState->ucNbLights; i++, d_p_stLight++)
    {
        p_stLight = *d_p_stLight;
        switch (p_stLight->lTypeOfLight)
        {
        case 3:
            stLight.Type = 2;
            stLight.Falloff = 1.0f;
            stLight.Theta = p_stLight->xLittleAlpha;
            stLight.Phi = p_stLight->xBigAlpha;
            stLight.Range = p_stLight->xFar;
            stLight.Attenuation0 = p_stLight->a3_xAttenuation[0];
            stLight.Attenuation1 = p_stLight->a3_xAttenuation[1];
            stLight.Attenuation2 = p_stLight->a3_xAttenuation[2];
            stLight.Direction.x = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xX;
            stLight.Direction.y = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xY;
            stLight.Direction.z = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xZ;
            break;
        case 2:
            stLight.Type = 1;
            stLight.Range = p_stLight->xFar;
            stLight.Attenuation0 = 1.0f;
            if (p_stLight->xFar > 0.0f)
            {
                stLight.Attenuation1 = 9.0f / p_stLight->xFar;
            }
            else
            {
                stLight.Attenuation1 = 0.0f;
            }
            stLight.Attenuation2 = 0.0f;
            break;
        case 1:
            stLight.Type = 3;
            stLight.Direction.x = p_stLight->stMatrix.stTransformMatrix.stCol_2.xX;
            stLight.Direction.y = p_stLight->stMatrix.stTransformMatrix.stCol_2.xY;
            stLight.Direction.z = p_stLight->stMatrix.stTransformMatrix.stCol_2.xZ;
            stLight.Range = (float)sqrt(FLT_MAX);
            break;
        }
        if (p_stLight->bIsPainting)
        {
            stLight.Ambient = *(D3DCOLORVALUE *)&p_stLight->stColor;
            stLight.Diffuse.r = 1.0f;
            stLight.Diffuse.g = 1.0f;
            stLight.Diffuse.b = 1.0f;
            stLight.Specular.r = 1.0f;
            stLight.Specular.g = 1.0f;
            stLight.Specular.b = 1.0f;
        }
        else
        {
            memset(&stLight.Ambient, 0, sizeof(stLight.Ambient));
            stLight.Diffuse = *(D3DCOLORVALUE *)&p_stLight->stColor;
        }
        stLight.Position.x = p_stLight->stMatrix.stTransformMatrix.stCol_3.xX;
        stLight.Position.y = p_stLight->stMatrix.stTransformMatrix.stCol_3.xY;
        stLight.Position.z = p_stLight->stMatrix.stTransformMatrix.stCol_3.xZ;
        if (GLI_g_p_stD3DDevice->lpVtbl->SetLight(GLI_g_p_stD3DDevice, i, &stLight) < 0)
        {
            __asm int 3
        }
        if (GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, i, 1) < 0)
        {
            __asm int 3
        }
    }
    GLI_DRAW_LIST->stStates.ulNbLightsEnabled = p_stState->ucNbLights;
    GLI_DRAW_LIST->stStates.lFlags |= 2;
}

void FUN_00414BB0(void)
{
    GLI_tdstDrawStateList *p_stList = &GLI_DRAW_LIST->stStates;

    p_stList->lFlags = 0x80;
    p_stList->lCurrentBlock = 0;
    p_stList->lNbInBlock = 0;
    p_stList->p_stCurrentBlock = &p_stList->stFirstBlock;
    p_stList->p_stCurrent = p_stList->stFirstBlock.a_stState;
}

void FUN_00414440(GLI_tdstDrawMatrix *p_stMatrix)
{
    GLI_tdstDrawMatrixList *p_stList = &GLI_DRAW_LIST->stMatrices;

    if (p_stMatrix == NULL)
        p_stMatrix = (GLI_tdstDrawMatrix *)GLI_g_stIdentityMatrix;
    if (p_stList->lNbInBlock == GLI_C_lNbDrawMatricesPerBlock)
    {
        if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
        {
            p_stList->p_stCurrentBlock->p_stNext = (GLI_tdstDrawMatrixBlock *)HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawMatrixBlock), 1);
            p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->lNbBlocks++;
        }
        p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
        p_stList->lNbInBlock = 0;
        p_stList->lCurrentBlock++;
        p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stMatrix;
    }
    else
        p_stList->p_stCurrent++;
    *p_stList->p_stCurrent = *p_stMatrix;
    p_stList->lNbInBlock++;
}

void FUN_00414B70(void)
{
    if (!(GLI_DRAW_LIST->stStates.lFlags & 1))
    {
        GLI_DRAW_LIST->stStates.lNbInBlock++;
        GLI_DRAW_LIST->stStates.lFlags |= 1;
    }
}

extern unsigned long GLI_g_ulUnknown84738C;
extern unsigned long AGO_g_ulNbLights;
extern void FUN_00413000(ACP_tdxHandleOfObject hObject, void *p_v);
extern void FUN_00429700(ACP_tdxHandleOfObject hObject, GEO_tdstElementIndexedTriangles *p_stElement, void *hRLI, float **d_p_xLightMap, short xNbVertex);
extern long FUN_00422960(long *p_lPass, GLI_tdstElementBuffers *p_stBuffers, unsigned long ulParam);
#define GLI_M_vSetTextureStageStateOnce(_lStage, _lState, _lValue) \
    if (GLI_g_a_stTextureStages[_lStage].a_lUnknown0[(_lState) - 1] != (_lValue)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, _lState, _lValue); \
        GLI_g_a_stTextureStages[_lStage].a_lUnknown0[(_lState) - 1] = (_lValue); \
    }
#define GLI_M_vSetElementBuffers() \
    if (p_stBuffers->a5_p_stUVBuffer[lPass]) \
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulVertexShader); \
    else \
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, p_stBuffers->ulVertexFormat); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, p_stBuffers->p_stVertexBuffer, p_stBuffers->ulVertexSize); \
    if (p_stBuffers->a5_p_stUVBuffer[lPass]) \
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, p_stBuffers->a5_p_stUVBuffer[lPass], 4); \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, p_stBuffers->p_stIndexBuffer, p_stBuffers->lFirstVertex)

typedef struct GLI_tdstColorVertex_
{
    MTH3D_tdstVector stPoint;
    MTH3D_tdstVector stNormal;
    unsigned long    ulColor;
} GLI_tdstColorVertex;

void FUN_00413AB0(void *p_vElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)p_vElement;
    GLI_tdstElementBuffers *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    float *p_xSinusVertex = NULL;
    long lPass;
    long bUpdateColors;
    D3DVERTEXBUFFER_DESC stDesc;
    unsigned char ucSize;
    unsigned char ucColorSize;
    GLI_tdstColorVertex *p_stVertex;
    GLI_tdstColorVertex *p_stColorVertex;
    short *p_xIndex;
    long lNb;
    unsigned long ulFormat;
    unsigned long ulColorFormat;

    if (((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->ulMultiTextureType == 2)
        return;
    lPass = (p_stElement->ulUnknown48 == 3);
    if (GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter > p_stBuffers->ulUnknown00)
    {
        p_stBuffers->ulUnknown00 = GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter;
        if (GLI_g_hCurrentIPO)
            FUN_00412F60(GLI_g_hCurrentIPO);
    }
    if ( ( (g_cSinusEffectState == 1) && !(GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
         ( (g_cSinusEffectState == 2) && (GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
         (g_cSinusEffectState == 3) )
    {
        unsigned char ucSinusSize;
        short i;

        FUN_00413000(GLI_BIG_GLOBALS->p_stObj, (void *)1);
        if (p_stBuffers->p_stVertexBuffer->lpVtbl->Lock(p_stBuffers->p_stVertexBuffer, 0, 0, (BYTE **)&p_xSinusVertex, 0) == 0)
        {
            p_stBuffers->p_stVertexBuffer->lpVtbl->GetDesc(p_stBuffers->p_stVertexBuffer, &stDesc);
            ucSinusSize = 6;
            if ((stDesc.FVF & 0xF00) == 0x100)
                ucSinusSize += 2;
            else if ((stDesc.FVF & 0xF00) == 0x200)
                ucSinusSize += 4;
            else if ((stDesc.FVF & 0xF00) == 0x300)
                ucSinusSize += 6;
            else if ((stDesc.FVF & 0xF00) == 0x400)
                ucSinusSize += 8;
            else if ((stDesc.FVF & 0xF00) == 0x500)
                ucSinusSize += 10;
            if (stDesc.FVF & 0x40)
                ucSinusSize++;
            for (i = 0; i < (short)p_stBuffers->lNbVertices; i++)
            {
                GLI_vSinusEffetOn3DVertex(p_xSinusVertex);
                p_xSinusVertex += ucSinusSize;
            }
            p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
        }
    }
    if (GLI_g_hCurrentIPO && (AGO_g_ulNbLights || (p_stBuffers->ulUnknown34 & 2)))
    {
        FUN_00429700(GLI_BIG_GLOBALS->p_stObj, p_stElement, IPO_fn_hGetRadiosity(GLI_g_hCurrentIPO), (float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency, GLI_BIG_GLOBALS->p_stObj->xNbPoints);
        p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    }
    bUpdateColors = 1;
    do
    {
        if (!GLI_g_ulUnknown84738C && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && ((ulFormat = p_stBuffers->ulVertexFormat) & 0x40))
        {
            if (bUpdateColors == 1 && (!((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[lPass].ulSetMaterialFunction] || GLI_BIG_GLOBALS->pvUnknown_5A590))
            {
                bUpdateColors = 0;
                ucSize = 7;
                if (p_stBuffers->p_stVertexBuffer->lpVtbl->Lock(p_stBuffers->p_stVertexBuffer, 0, 0, (BYTE **)&p_stVertex, 0) < 0)
                    return;
                if ((ulFormat & 0xF00) == 0x100)
                    ucSize += 2;
                else if ((ulFormat & 0xF00) == 0x200)
                    ucSize += 4;
                else if ((ulFormat & 0xF00) == 0x300)
                    ucSize += 6;
                else if ((ulFormat & 0xF00) == 0x400)
                    ucSize += 8;
                if (!(ulFormat & 0x10))
                    ucSize -= 3;
                lNb = p_stBuffers->lNbVertices;
                do
                {
                    p_stVertex->ulColor |= 0xFF000000;
                    p_stVertex = (GLI_tdstColorVertex *)((float *)p_stVertex + ucSize);
                } while (--lNb);
                p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
            }
            if (!GLI_BIG_GLOBALS->pvUnknown_5A590 && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[lPass].ulSetMaterialFunction])
            {
                ulColorFormat = p_stBuffers->ulVertexFormat;
                ucColorSize = 7;
                bUpdateColors = 1;
                p_xIndex = p_stBuffers->a_xIndex;
                if (p_stBuffers->p_stVertexBuffer->lpVtbl->Lock(p_stBuffers->p_stVertexBuffer, 0, 0, (BYTE **)&p_stColorVertex, 0) < 0)
                    return;
                if ((ulColorFormat & 0xF00) == 0x100)
                    ucColorSize += 2;
                else if ((ulColorFormat & 0xF00) == 0x200)
                    ucColorSize += 4;
                else if ((ulColorFormat & 0xF00) == 0x300)
                    ucColorSize += 6;
                else if ((ulColorFormat & 0xF00) == 0x400)
                    ucColorSize += 8;
                if (!(ulColorFormat & 0x10))
                    ucColorSize -= 3;
                lNb = p_stBuffers->lNbVertices;
                do
                {
                    p_stColorVertex->ulColor = (p_stColorVertex->ulColor & 0xFFFFFF) | ((unsigned long)(long)(((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[((struct GLI_tdstMaterial_ *)p_stElement->hMaterial)->a_stMultiMaterial[lPass].ulSetMaterialFunction][*p_xIndex] * 255.0f) << 24);
                    p_stColorVertex = (GLI_tdstColorVertex *)((float *)p_stColorVertex + ucColorSize);
                    p_xIndex += p_stElement->xNbUVStages + 1;
                } while (--lNb);
                p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
            }
        }
        if (p_stElement->xUnknown32 == 0)
        {
            GLI_M_vSetElementBuffers();
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, p_stBuffers->lNbVertices, 0, p_stElement->xNbFaces);
        }
        else
        {
            if (p_stElement->xNbStripIndices != 0)
            {
                GLI_M_vSetElementBuffers();
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLESTRIP, 0, p_stBuffers->lNbVertices, 0, p_stElement->xNbStripIndices - 2);
            }
            if (p_stElement->xNbListIndices != 0)
            {
                GLI_M_vSetElementBuffers();
                GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, p_stBuffers->lNbVertices, p_stElement->xNbStripIndices, p_stElement->xNbListIndices);
            }
        }
        if (p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 5 || p_stElement->ulUnknown48 == 4)
        {
            if (p_stElement->ulUnknown48 != 3 && lPass == 0)
                lPass = 1;
            GLI_M_vSetTextureStageStateOnce(1, 1, 1)
            GLI_M_vSetTextureStageStateOnce(1, 2, 2)
            GLI_M_vSetTextureStageStateOnce(1, 3, 0)
            GLI_M_vSetTextureStageStateOnce(1, 4, 1)
            GLI_M_vSetTextureStageStateOnce(1, 5, 2)
            GLI_M_vSetTextureStageStateOnce(1, 6, 0)
        }
        lPass++;
    } while (FUN_00422960(&lPass, p_stBuffers, p_stElement->ulUnknown48));
}

void FUN_00414200(void *p_vElement, long lType)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;
    GLI_tdstDrawElement *p_stElement, *p_stPrevious, *p_stNext;

    if (p_stList->stElements.lNbInBlock == GLI_C_lNbDrawElementsPerBlock)
    {
        if (p_stList->stElements.lCurrentBlock == p_stList->stElements.lNbBlocks)
        {
            p_stList->stElements.p_stCurrentBlock->p_stNext = (GLI_tdstDrawElementBlock *)HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawElementBlock), 1);
            p_stList->stElements.p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->stElements.lNbBlocks++;
        }
        p_stList->stElements.p_stCurrentBlock = p_stList->stElements.p_stCurrentBlock->p_stNext;
        p_stList->stElements.lNbInBlock = 0;
        p_stList->stElements.lCurrentBlock++;
        p_stList->stElements.p_stCurrent = p_stList->stElements.p_stCurrentBlock->a_stElement;
    }
    p_stList->stElements.p_stCurrent->p_vElement = p_vElement;
    p_stList->stElements.p_stCurrent->hIPO = GLI_g_hCurrentIPO;
    p_stList->stElements.p_stCurrent->p_stObj = GLI_BIG_GLOBALS->p_stObj;
    p_stList->stElements.p_stCurrent->lType = lType;
    p_stList->stElements.p_stCurrent->p_stRLI = (struct ISI_tdstColor_ *)GLI_g_p_stRLIForNextObjectToDraw;
    p_stList->stElements.p_stCurrent->p_stMatrix = p_stList->stMatrices.p_stCurrent;
    p_stList->stElements.p_stCurrent->stMatrix = *GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
    FUN_00414B70();
    p_stList->stElements.p_stCurrent->p_stState = p_stList->stStates.p_stCurrent;
    if (GLI_BIG_GLOBALS->p_stActiveFog)
        p_stList->stElements.p_stCurrent->stFog = *GLI_BIG_GLOBALS->p_stActiveFog;
    else
        p_stList->stElements.p_stCurrent->stFog.stColor.xR = -10001.0f;
    p_stList->stElements.p_stCurrent->lCurrentDrawMask = GLI_BIG_GLOBALS->lCurrentDrawMask;
    p_stList->stElements.p_stCurrent->xSkinIndex = GLI_g_CurrentSkinIndex;
    p_stList->stElements.p_stCurrent->hSkinMaterial = GLI_g_CurrentSkinMaterial;
    p_stList->stElements.p_stCurrent->lPriority = GLI_g_lDrawPriority;
    p_stElement = p_stList->stElements.p_stCurrent++;
    p_stList->stElements.lNbInBlock++;
    p_stNext = p_stList->p_stFirstSorted;
    if (p_stNext == NULL)
    {
        p_stElement->p_stNext = NULL;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else if (p_stNext->lPriority > p_stElement->lPriority)
    {
        p_stElement->p_stNext = p_stNext;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else
    {
        p_stPrevious = p_stNext;
        p_stNext = p_stNext->p_stNext;
        while (p_stNext != NULL)
        {
            if (p_stElement->lPriority < p_stNext->lPriority)
            {
                p_stElement->p_stNext = p_stNext;
                p_stPrevious->p_stNext = p_stElement;
                return;
            }
            p_stPrevious = p_stNext;
            p_stNext = p_stNext->p_stNext;
        }
        p_stElement->p_stNext = NULL;
        p_stPrevious->p_stNext = p_stElement;
    }
}

void GLI_vSetScissors(GLD_tdstViewportAttributes *p_stVpt)
{
    D3DVIEWPORT8 stViewport;

    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = p_stVpt->dwLeftInPixForClip;
    stViewport.Y = p_stVpt->dwTopInPixForClip;
    stViewport.Width = p_stVpt->dwRightInPixForClip - p_stVpt->dwLeftInPixForClip + 1;
    stViewport.Height = p_stVpt->dwBottomInPixForClip - p_stVpt->dwTopInPixForClip + 1;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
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

long GLI_g_lSpriteMaterialUnknown68;

void FUN_00415A70(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = GLI_g_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    FUN_00415150(p_stGlobals->hCurrentMaterial);
    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture && p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
    }
}

void FUN_00415B20(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstMaterial_ *hMaterial;
    struct GLI_tdstTexture_ *hTexture;
    unsigned long ulColor;
    float xAlpha;
    float xTmp;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = GLI_g_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    FUN_00415150(p_stGlobals->hCurrentMaterial);
    FUN_0041D400();
    if (p_stGlobals->lCurrentDrawMask & 8)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha == 1.0)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulColor = GLI_M_ulColor(*(long *)&xTmp, p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    hMaterial = p_stGlobals->hCurrentMaterial;
    if (hMaterial->a_stMultiMaterial[0].pst_Texture && (hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
        ulColor = (ulColor & 0xFF000000) | GLI_M_ulColor(0, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = hMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = hMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR += p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsAdd.xG += p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsAdd.xB += p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB;
    p_stGlobals->GLI_stColorsAdd.xA += p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA;
    if (p_stGlobals->lCurrentDrawMask & 8)
    {
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & 0x4000000)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;
    if (hTexture != (struct GLI_tdstTexture_ *)1 && hTexture != NULL && (hTexture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & 0x4000000))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    p_stGlobals->GLI_stColorsAdd.xR += GLI_g_xAmbientAdd;
    p_stGlobals->GLI_stColorsAdd.xG += GLI_g_xAmbientAdd;
    p_stGlobals->GLI_stColorsAdd.xB += GLI_g_xAmbientAdd;
    p_stGlobals->GLI_stColorsMul.xR += GLI_g_xAmbientAdd;
    p_stGlobals->GLI_stColorsMul.xG += GLI_g_xAmbientAdd;
    p_stGlobals->GLI_stColorsMul.xB += GLI_g_xAmbientAdd;
}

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

long __fastcall FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char gs_a300_bLightIsUsed[300];
extern float GLI_g_xAmbientAdd;
extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bOneShotAnim;
extern float g_BaseTimeForParticleAnimation;
extern IDirect3DVertexBuffer8 *GLI_g_p_stScreenVertexBuffer;
extern GLI_tdstScreenVertex *GLI_g_d_stScreenVertices;
extern unsigned long GLI_g_ulNbScreenVertices;

long __fastcall FUN_00417300(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    MTH3D_tdstVector stVector;

    if (p_stGlobals->stRadiusOfCurrentBoundingSphere == 0.0f)
        return 1;
    MTH3D_M_vCopyVector(&stVector, &p_stLight->stMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stVector, &stVector, &p_stGlobals->stCenterOfCurrentBoundingSphere);
    if (MTH3D_M_xNormVector(&stVector) < p_stLight->xFar + p_stGlobals->stRadiusOfCurrentBoundingSphere)
        return 1;
    return 0;
}

long __fastcall FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char gs_a300_bLightIsUsed[300];
extern float GLI_g_xAmbientAdd;
extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bOneShotAnim;
extern float g_BaseTimeForParticleAnimation;
extern IDirect3DVertexBuffer8 *GLI_g_p_stScreenVertexBuffer;
extern GLI_tdstScreenVertex *GLI_g_d_stScreenVertices;
extern unsigned long GLI_g_ulNbScreenVertices;

__inline long GLI_fn_bLightTouchesObject(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    MTH3D_tdstVector stVector;

    if (p_stGlobals->stRadiusOfCurrentBoundingSphere == 0.0f)
        return 1;
    MTH3D_M_vSubVector(&stVector, (MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3, &p_stGlobals->stCenterOfCurrentBoundingSphere);
    if (MTH3D_M_xNormVector(&stVector) - p_stGlobals->stRadiusOfCurrentBoundingSphere > p_stLight->xFar)
        return 0;
    return 1;
}

void FUN_004170A0(struct GLI_tdstLight_ **d_p_stLight, ACP_tdxHandleOfObject hObject, long lNbLights, long lParam)
{
    long i;
    long bAmbient = 0;
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GEO_tdstColor *p_stColor = &p_stGlobals->GLI_aDEF_stColorsRLIA;

    MAT_fn_vApplyOnVertex(&p_stGlobals->stCenterOfCurrentBoundingSphere, (MAT_tdstTransformation *)p_stGlobals->gs_st_CurrentMatrix, &p_stGlobals->p_stObj->xBoudingSphereCenter);
    p_stGlobals->stRadiusOfCurrentBoundingSphere = MAT_fn_xGetMaxScale((MAT_tdstTransformation *)p_stGlobals->gs_st_CurrentMatrix) * p_stGlobals->p_stObj->xBoudingSphereRadius;
    p_stGlobals->lClippingModeMask = 0;
    p_stColor->xR = 0.0f;
    p_stColor->xG = 0.0f;
    p_stColor->xB = 0.0f;
    p_stColor->xA = 1.0f;
    FUN_00414520();
    for (i = 0; i < lNbLights; i++, d_p_stLight++)
    {
        if ((*d_p_stLight)->b_lOnOff && (*d_p_stLight)->bValid && gs_a300_bLightIsUsed[i])
        {
            switch ((*d_p_stLight)->lTypeOfLight)
            {
            case 4:
                bAmbient = 1;
                FUN_004173C0(*d_p_stLight, hObject, p_stColor);
                break;
            case 2:
                if (GLI_fn_bLightTouchesObject(*d_p_stLight))
                    FUN_00414630(*d_p_stLight);
                break;
            case 1:
                FUN_00414630(*d_p_stLight);
                break;
            case 3:
                if (FUN_00417300(*d_p_stLight))
                    FUN_00414630(*d_p_stLight);
                break;
            }
        }
    }
    if (GLI_g_bDrawWithEdges)
        FUN_00414660(0xFFFFFFFF);
    else if (bAmbient)
        FUN_00414660(GLI_M_ulColorOfBytes(0xFF, (p_stColor->xR < 1.0f ? p_stColor->xR : 1.0f) * 255.0f, (p_stColor->xG < 1.0f ? p_stColor->xG : 1.0f) * 255.0f, (p_stColor->xB < 1.0f ? p_stColor->xB : 1.0f) * 255.0f));
}

void GLI_vSetModifierIntensity(long lParam1, long lParam2)
{
    if (GLI_BIG_GLOBALS->lModifierMulIntensity != lParam1 || GLI_BIG_GLOBALS->lModifierAddIntensity != lParam2)
    {
        GLI_BIG_GLOBALS->lModifierMulIntensity = lParam1;
        GLI_g_lUnknown5AE7FC = lParam1;
        GLI_BIG_GLOBALS->lModifierAddIntensity = lParam2;
    }
}

short FUN_004175A0(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GEO_tdstDoubledIndex *p_stEdge);

void FUN_00417460(void)
{
    ACP_tdxIndex xElement;
    unsigned long ulNbEdges = 0;
    GEO_tdstDoubledIndex *d_stEdges = (GEO_tdstDoubledIndex *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
    unsigned long i;

    for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
    {
        if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
            GEO_tdstTripledIndex *p_stFace = p_stElement->d_stListOfFacesTripled;
            GEO_tdstTripledIndex *p_stEdges;

            p_stElement->d_stListOfFacesEdges = p_stEdges = (GEO_tdstTripledIndex *)HMU_fn_p_vMalloc(p_stElement->xNbFaces * sizeof(GEO_tdstTripledIndex), 1);
            for (i = 0; i < (unsigned long)p_stElement->xNbFaces; p_stFace++, p_stEdges++, i++)
            {
                p_stEdges->a3_xIndex[0] = FUN_004175A0(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[1], &ulNbEdges, d_stEdges);
                p_stEdges->a3_xIndex[1] = FUN_004175A0(p_stFace->a3_xIndex[1], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
                p_stEdges->a3_xIndex[2] = FUN_004175A0(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
            }
        }
    }
    GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI = (GEO_tdstDoubledIndex *)HMU_fn_p_vMalloc(ulNbEdges * sizeof(GEO_tdstDoubledIndex), 1);
    memcpy(GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI, d_stEdges, ulNbEdges * sizeof(GEO_tdstDoubledIndex));
    GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI = (ACP_tdxIndex)ulNbEdges;
}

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

void FUN_00417A50(long lNbVertices)
{
    if (((GLI_g_ulNbSpriteVertices + lNbVertices) & ~3) < 4000)
    {
        if (GLI_g_hSpriteMaterial == GLI_BIG_GLOBALS->hCurrentMaterial)
            return;
        FUN_00418720();
        GLI_g_hSpriteMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_g_hSpriteTexture = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture;
        if (GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, D3DLOCK_NOOVERWRITE) < 0)
        {
            GLI_g_d_stSpriteVertices = NULL;
            return;
        }
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 1;
    }
    else
    {
        FUN_00418720();
        if (GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, 0) < 0)
        {
            GLI_g_d_stSpriteVertices = NULL;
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

long FUN_00412900(ACP_tdxHandleOfObject hObject, short xElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers *p_stBuffers;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    D3DVERTEXBUFFER_DESC stDesc;
    unsigned long ulVertexFormat;
    long lVertexSize;
    HRESULT hResult;
    short i;

    stDesc.Usage = 0x200;
    if (!FUN_0040E6D0())
        stDesc.Usage = 0x210;
    ulVertexFormat = 0x12;
    lVertexSize = 6;
    switch (p_stElement->xNbUVStages)
    {
    case 0:
        stDesc.Size = 0;
        break;
    case 1:
        ulVertexFormat = 0x112;
        break;
    case 2:
        ulVertexFormat = 0x212;
        break;
    case 3:
        ulVertexFormat = 0x312;
        break;
    case 4:
        ulVertexFormat = 0x412;
        break;
    case 5:
        ulVertexFormat = 0x512;
        break;
    }
    for (i = 0; i < p_stElement->xNbUVStages; i++)
        lVertexSize += 2;
    p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    stDesc.Size = hObject->xNbPoints * lVertexSize * sizeof(float);
    GLI_g_stObjectCounters.lNbVertexBuffersCreated++;
    hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, stDesc.Size, stDesc.Usage, ulVertexFormat, 0, &p_stVertexBuffer);
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return 0;
    }
    GLI_g_stObjectCounters.lNbIndexBuffersCreated++;
    hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, p_stElement->xNbFaces * 3 * sizeof(short), stDesc.Usage, 0x65, 2, &p_stIndexBuffer);
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return 0;
    }
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * hObject->xNbPoints * sizeof(short), 1);
    if (p_stBuffers == NULL)
    {
        GLI_g_stObjectCounters.lNbBuffersReleased++;
        p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
        return 0;
    }
    p_stBuffers->lNbVertices = hObject->xNbPoints;
    p_stBuffers->p_stVertexBuffer = p_stVertexBuffer;
    p_stBuffers->p_stIndexBuffer = p_stIndexBuffer;
    p_stBuffers->ulVertexFormat = ulVertexFormat;
    p_stBuffers->lFirstVertex = 0;
    p_stBuffers->ulVertexSize = lVertexSize * sizeof(float);
    p_stBuffers->ulUnknown34 = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_p_stUVBuffer[i] = NULL;
    p_stElement->ulUnknown2C = (unsigned long)p_stBuffers;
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
        if (!p_stBuffers->lFirstVertex)
        {
            while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
                ;
            GLI_g_stObjectCounters.lNbBuffersReleased++;
            GLI_g_stObjectCounters.lUnknown1C++;
            for (i = 0; i < 5; i++)
            {
                if (p_stBuffers->a5_p_stUVBuffer[i] != NULL)
                {
                    while (p_stBuffers->a5_p_stUVBuffer[i]->lpVtbl->Release(p_stBuffers->a5_p_stUVBuffer[i]) != 0)
                        ;
                    GLI_g_stObjectCounters.lNbBuffersReleased++;
                }
            }
        }
        while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
            ;
        GLI_g_stObjectCounters.lNbElementsReleased++;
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

long __fastcall FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char gs_a300_bLightIsUsed[300];
extern float GLI_g_xAmbientAdd;
extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bOneShotAnim;
extern float g_BaseTimeForParticleAnimation;
extern IDirect3DVertexBuffer8 *GLI_g_p_stScreenVertexBuffer;
extern GLI_tdstScreenVertex *GLI_g_d_stScreenVertices;
extern unsigned long GLI_g_ulNbScreenVertices;

void FUN_00417B60(void)
{
    DWORD ulUsage = 0x200;
    HRESULT hResult;
    unsigned long i;

    if (!FUN_0040E6D0())
        ulUsage = 0x210;
    GLI_g_stObjectCounters.lNbVertexBuffersCreated++;
    hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, 4000 * 24, ulUsage, 0x142, 0, &GLI_g_p_stDynamicVertexBuffer);
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return;
    }
    GLI_g_stObjectCounters.lNbVertexBuffersCreated++;
    hResult = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, 4000 * sizeof(GLI_tdstScreenVertex), ulUsage, 0x144, 0, &GLI_g_p_stScreenVertexBuffer);
    if (hResult < 0)
    {
        FUN_0040E8E0(hResult);
        return;
    }
    GLI_g_ulNbSpriteVertices = 0;
    GLI_g_ulNbScreenVertices = 0;
    GLI_g_ulFirstSpriteVertex = 0;
    if (GLI_g_p_stScreenVertexBuffer != NULL && GLI_g_p_stScreenVertexBuffer->lpVtbl->Lock(GLI_g_p_stScreenVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stScreenVertices, 0x1000) >= 0)
    {
        for (i = 0; i < 1000; i++)
        {
            GLI_g_d_stScreenVertices[i].xZ = 0.0f;
            GLI_g_d_stScreenVertices[i].xRHW = 0.99999f;
        }
        GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
        GLI_g_p_stSpriteIndexBuffer = FUN_00427450(500);
    }
    else
        GLI_g_d_stScreenVertices = NULL;
}

void FUN_00417C70(GLI_tdstDrawQuad *p_stQuad)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulMaterialType;

    p_stGlobals->hCurrentMaterial = p_stQuad->hMaterial;
    ulMaterialType = p_stGlobals->hCurrentMaterial->ulMaterialType;
    p_stGlobals->hCurrentMaterial->ulMaterialType &= ~0x400;
    FUN_00415B20();
    FUN_00414520();
    FUN_0041E8E0();
    switch (p_stQuad->cType)
    {
    case 0:
        FUN_00418820(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor);
        break;
    case 1:
        FUN_00418C90(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor);
        break;
    case 2:
        FUN_00419210(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor, &p_stQuad->u.stSize.stAxisX, &p_stQuad->u.stSize.stAxisZ);
        break;
    case 3:
        FUN_00419670(&p_stQuad->stPosition, &p_stQuad->u.a3_stCorner[0], &p_stQuad->u.a3_stCorner[1], &p_stQuad->u.a3_stCorner[2], p_stQuad->ulColor);
        break;
    }
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType;
}

extern GLI_tdstDrawQuad GLI_g_a1024_stDrawQuads[1024];
extern unsigned long SCT_g_ulDisplayingAgos;

static __inline void GLI_fn_vAddWorldQuad(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lUnknown611254 == 1024)
    {
        __asm int 3
    }
    else
    {
        p_stQuad = &GLI_g_a1024_stDrawQuads[GLI_g_lUnknown611254++];
        p_stQuad->cType = 3;
        p_stQuad->stPosition = *p_stA;
        p_stQuad->u.a3_stCorner[0] = *p_stB;
        p_stQuad->u.a3_stCorner[1] = *p_stC;
        p_stQuad->u.a3_stCorner[2] = *p_stD;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->ulColor = ulColor;
        FUN_00414200(p_stQuad, 0x80);
    }
}

void GLI_vDrawWorldQuadOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;

    p_stGlobals->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = 1.0f;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    p_stGlobals->hCurrentMaterial = hMaterial;
    p_stGlobals->lDrawModeMask = 0xFFFFFBF7;
    FUN_00415B20();
    if (p_stGlobals->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
        {
            GLI_fn_vAddWorldQuad(p_stA, p_stB, p_stC, p_stD, hMaterial, p_stGlobals->ulColorInitForSprite);
        }
        else
        {
            FUN_00414520();
            FUN_0041E8E0();
            FUN_00419670(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
        }
    }
    else
        FUN_00419670(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

long FUN_00418650(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority)
{
    long lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
        FUN_00418820(p_stPosition, xSizeX, xSizeY, p_stVpt, 0xFFFFFFFF);
    else
        FUN_00418820(p_stPosition, xSizeX, xSizeY, p_stVpt, 0xFFFFFFFF);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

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

extern void FUN_00418720(void);
extern long GLI_g_bTextureTransformSet;

#define GLI_M_vTestSpriteVertices(_lNb) \
    if (((GLI_g_ulNbSpriteVertices + (_lNb)) & ~3) >= 4000) \
    { \
        GLI_g_ulNbSpriteVertices = 0; \
        GLI_g_ulFirstSpriteVertex = 0; \
    }
#define GLI_M_vLockSpriteVertices(_lNb) \
    if (((GLI_g_ulNbSpriteVertices + (_lNb)) & ~3) <= 4000) \
    { \
        if (GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, 0x1000) < 0) \
        { \
            GLI_g_d_stSpriteVertices = NULL; \
            return; \
        } \
    } \
    else \
    { \
        GLI_g_lCurrentVertexBuffer = 1 - GLI_g_lCurrentVertexBuffer; \
        if (GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stSpriteVertices, 0x2000) < 0) \
        { \
            GLI_g_d_stSpriteVertices = NULL; \
            return; \
        } \
        GLI_g_ulNbSpriteVertices = 0; \
        GLI_g_ulFirstSpriteVertex = 0; \
    }
#define GLI_M_vResetTextureTransform() \
    if (GLI_g_bTextureTransformSet) \
    { \
        if (GLI_g_a_stTextureStages[0].xTransform != 0.0f) \
        { \
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 24, 0); \
            GLI_g_a_stTextureStages[0].xTransform = 0.0f; \
        } \
        GLI_g_bTextureTransformSet = 0; \
    }
#define GLI_M_vDrawSpriteQuad() \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, GLI_g_ulNbSpriteVertices); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex)); \
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, 4, 0, 2); \
    GLI_g_ulNbSpriteVertices += 4; \
    GLI_g_ulFirstSpriteVertex += 4

static __inline void GLI_fn_vTransformVertexUnknownInlined(MTH3D_tdstVector *_p_stVertex, MTH4D_tdstMatrix *_p_stMatrix, MTH3D_tdstVector *_p_stDest)
{
    _p_stDest->xX = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xX, _p_stMatrix->stCol_0.xX, _p_stVertex->xY, _p_stMatrix->stCol_1.xX, _p_stVertex->xZ, _p_stMatrix->stCol_2.xX), _p_stMatrix->stCol_3.xX);
    _p_stDest->xY = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xX, _p_stMatrix->stCol_0.xY, _p_stVertex->xY, _p_stMatrix->stCol_1.xY, _p_stVertex->xZ, _p_stMatrix->stCol_2.xY), _p_stMatrix->stCol_3.xY);
    _p_stDest->xZ = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xX, _p_stMatrix->stCol_0.xZ, _p_stVertex->xY, _p_stMatrix->stCol_1.xZ, _p_stVertex->xZ, _p_stMatrix->stCol_2.xZ), _p_stMatrix->stCol_3.xZ);
}

void FUN_00417D70(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, GEO_tdstIndexedSprite *p_stSprite, GLI_tdstDrawMatrix *p_stMatrix)
{
    MTH4D_tdstMatrix *p_stWorld = (MTH4D_tdstMatrix *)GLI_BIG_GLOBALS->a4_a4_fUnknown_5A668;

    if (p_stSprite->hSprite != NULL && !(p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawDisable))
    {
        FUN_00418720();
        FUN_0041E8E0();
        GLI_M_vTestSpriteVertices(4);
        GLI_fn_vTransformVertexUnknownInlined(&p_stObj->d_stListOfPoints[p_stSprite->xCenterPoint], p_stWorld, (MTH3D_tdstVector *)p_stMatrix->a4_a4_f[3]);
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, p_stMatrix);
        GLI_M_vLockSpriteVertices(4);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = p_stSprite->hSprite->d_xSizeOfSprite->xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = -GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = p_stSprite->hSprite->d_xSizeOfSprite->xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = -GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
        if (p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawMode2DScaled)
            GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = 0xFFFFFFFF;
        else
            GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
        GLI_M_vResetTextureTransform();
        GLI_M_vDrawSpriteQuad();
    }
}

void FUN_00418240(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial)
{
    unsigned long lSavedMask;
    long i;

    FUN_00418720();
    GLI_M_vTestSpriteVertices(4);
    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pVisualMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    FUN_00415B20();
    FUN_0041E8E0();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &GLI_g_stIdentityMatrix);
    GLI_M_vLockSpriteVertices(3);
    for (i = 0; i < 3; i++)
    {
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + i].stPosition.xX = c[i][0];
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + i].stPosition.xY = c[i][1];
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + i].stPosition.xZ = c[i][2];
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + i].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + i].xU = uvs[i][0];
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + i].xV = uvs[i][1];
    }
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, 24);
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, GLI_g_ulNbSpriteVertices, 1);
    GLI_M_vResetTextureTransform();
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    GLI_g_ulNbSpriteVertices += 3;
    GLI_g_ulFirstSpriteVertex += 3;
}

void FUN_00418820(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor)
{
    MTH3D_tdstVector stUp;
    MTH3D_tdstVector stRight;
    unsigned long ulSpriteColor;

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
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 0.0f;
    GLI_g_ulNbSpriteVertices += 4;
}

static __inline void GLI_fn_vAddPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lUnknown611254 == 1024)
    {
        __asm int 3
    }
    else
    {
        p_stQuad = &GLI_g_a1024_stDrawQuads[GLI_g_lUnknown611254++];
        p_stQuad->cType = 1;
        p_stQuad->stPosition = *p_stPosition;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->u.stSize.xSizeX = xSizeX;
        p_stQuad->u.stSize.xSizeY = xSizeY;
        p_stQuad->ulColor = ulColor;
        FUN_00414200(p_stQuad, 0x80);
    }
}

long GLI_vDrawWorldPlanarSprite(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority)
{
    long lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    FUN_00415B20();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddPlanarSprite(p_stPosition, xSizeX, xSizeY, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            FUN_00414520();
            FUN_0041E8E0();
            FUN_00418C90(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
        }
    }
    else
        FUN_00418C90(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

static __inline void GLI_fn_vAddOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lUnknown611254 == 1024)
    {
        __asm int 3
    }
    else
    {
        p_stQuad = &GLI_g_a1024_stDrawQuads[GLI_g_lUnknown611254++];
        p_stQuad->cType = 2;
        p_stQuad->stPosition = *p_stPosition;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->u.stSize.xSizeX = xSizeX;
        p_stQuad->u.stSize.xSizeY = xSizeY;
        p_stQuad->u.stSize.stAxisX = *p_stAxisX;
        p_stQuad->u.stSize.stAxisZ = *p_stAxisZ;
        p_stQuad->ulColor = ulColor;
        FUN_00414200(p_stQuad, 0x80);
    }
}

void FUN_00418C90(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor)
{
    GLI_BIG_GLOBALS->p_stObj = NULL;
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, GLI_g_stIdentityMatrix) < 0)
        return;
    FUN_00418720();
    FUN_0041E8E0();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = MTH_M_xAdd(p_stPosition->xX, xSizeX);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = MTH_M_xSub(p_stPosition->xX, xSizeX);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = MTH_M_xAdd(p_stPosition->xY, xSizeY);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = MTH_M_xSub(p_stPosition->xY, xSizeY);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = p_stPosition->xZ;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

long GLI_vDrawWorldOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ)
{
    long lSavedMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (float)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddOrthoPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stAxisX, p_stAxisZ, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            FUN_00414520();
            FUN_0041E8E0();
            FUN_00419210(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
        }
    }
    else
        FUN_00419210(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

void FUN_00419210(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ)
{
    GLI_tdstDrawMatrix *p_stMatrix = (GLI_tdstDrawMatrix *)GLI_BIG_GLOBALS->a4_a4_fUnknown_5A668;
    MTH3D_tdstVector stAxisY;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00418720();
    FUN_0041E8E0();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vResetTextureTransform();
    MTH3D_M_vCrossProductVector(&stAxisY, p_stAxisX, p_stAxisZ);
    p_stMatrix->a4_a4_f[0][0] = p_stAxisX->xX;
    p_stMatrix->a4_a4_f[0][1] = p_stAxisX->xY;
    p_stMatrix->a4_a4_f[0][2] = p_stAxisX->xZ;
    p_stMatrix->a4_a4_f[1][0] = p_stAxisZ->xX;
    p_stMatrix->a4_a4_f[1][1] = p_stAxisZ->xY;
    p_stMatrix->a4_a4_f[1][2] = p_stAxisZ->xZ;
    p_stMatrix->a4_a4_f[2][0] = stAxisY.xX;
    p_stMatrix->a4_a4_f[2][1] = stAxisY.xY;
    p_stMatrix->a4_a4_f[2][2] = stAxisY.xZ;
    p_stMatrix->a4_a4_f[0][3] = p_stMatrix->a4_a4_f[1][3] = p_stMatrix->a4_a4_f[2][3] = 0.0f;
    p_stMatrix->a4_a4_f[3][0] = p_stPosition->xX;
    p_stMatrix->a4_a4_f[3][1] = p_stPosition->xY;
    p_stMatrix->a4_a4_f[3][2] = p_stPosition->xZ;
    p_stMatrix->a4_a4_f[3][3] = 1.0f;
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, p_stMatrix) < 0)
        return;
    GLI_M_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = -xSizeX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xX = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = xSizeX;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = -xSizeY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = xSizeY;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

void FUN_00419670(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, unsigned long ulColor)
{
    FUN_00418720();
    FUN_0041E8E0();
    GLI_M_vTestSpriteVertices(4);
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, GLI_g_stIdentityMatrix) < 0)
        return;
    GLI_M_vLockSpriteVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = ulColor;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

void FUN_00419980(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    FUN_00418720();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vTestSpriteVertices(12);
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, GLI_g_stIdentityMatrix) < 0)
        return;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vLockSpriteVertices(4);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = ((unsigned long)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = xV1;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

#define GLI_M_vLockScreenVertices(_lNb) \
    if (GLI_g_ulNbScreenVertices + (_lNb) <= 1000) \
    { \
        if (GLI_g_p_stScreenVertexBuffer->lpVtbl->Lock(GLI_g_p_stScreenVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stScreenVertices, 0x1000) < 0) \
        { \
            GLI_g_d_stScreenVertices = NULL; \
            return; \
        } \
    } \
    else \
    { \
        long lVertex; \
        if (GLI_g_p_stScreenVertexBuffer->lpVtbl->Lock(GLI_g_p_stScreenVertexBuffer, 0, 0, (BYTE **)&GLI_g_d_stScreenVertices, 0x2000) < 0) \
        { \
            GLI_g_d_stScreenVertices = NULL; \
            return; \
        } \
        for (lVertex = 0; lVertex < 1000; lVertex++) \
        { \
            GLI_g_d_stScreenVertices[lVertex].xZ = 0.0f; \
            GLI_g_d_stScreenVertices[lVertex].xRHW = 0.99999f; \
        } \
        GLI_g_ulNbScreenVertices = 0; \
    }
#define GLI_M_vDrawScreenQuad() \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, GLI_g_p_stSpriteIndexBuffer, GLI_g_ulNbScreenVertices); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stScreenVertexBuffer, sizeof(GLI_tdstScreenVertex)); \
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x144); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, 4, 0, 4, 0, 2); \
    GLI_g_ulNbScreenVertices += 4
extern unsigned char GLI_g_bUnknown6152EC;
extern unsigned char GLI_g_a3_ucUnknown80F4B0[3];

void FUN_00419D30(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, float xU0, float xV0, float xU1, float xV1, MTH3D_tdstVector *p_stD, MTH3D_tdstVector *p_stE, MTH3D_tdstVector *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial)
{
    FUN_00418720();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vTestSpriteVertices(12);
    if (GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, GLI_g_stIdentityMatrix) < 0)
        return;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vLockSpriteVertices(6);
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition = *p_stA;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition = *p_stB;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition = *p_stC;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition = *p_stD;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition = *p_stE;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition = *p_stF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].ulColor = GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].ulColor = ((unsigned long)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = xU0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = xU1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = xU2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].xU = xU3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].xU = xU3;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = xV0;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = xV1;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].xV = xV2;
    GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].xV = xV3;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, 4, GLI_g_ulNbSpriteVertices, 2);
    GLI_g_ulNbSpriteVertices += 6;
    GLI_g_ulFirstSpriteVertex += 6;
}

void FUN_0041A1B0(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    long lFogIsOn;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vLockScreenVertices(4);
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_M_ulColorOfBytes(0xFF, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xV = 0.0f;
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

void FUN_0041C6B0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2])
{
    GLI_M_vLockScreenVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = 0xFFFFFFFF;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xX = d_a4_xCorner[0][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xY = d_a4_xCorner[0][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xX = d_a4_xCorner[1][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xY = d_a4_xCorner[1][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xX = d_a4_xCorner[2][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xY = d_a4_xCorner[2][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xX = d_a4_xCorner[3][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xY = d_a4_xCorner[3][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xZ = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xU = d_a2_xUV[0][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xV = d_a2_xUV[0][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xU = d_a2_xUV[1][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xV = d_a2_xUV[1][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xU = d_a2_xUV[2][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xV = d_a2_xUV[2][1];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xU = d_a2_xUV[3][0];
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xV = d_a2_xUV[3][1];
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 0);
    GLI_M_vDrawScreenQuad();
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 1);
    GLI_M_vLockScreenVertices(0);
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xZ = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xZ = 0.0f;
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
}

/* 0x0041A5D0 */
void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    long lFogIsOn;

    xLeft += (float)p_stVpt->iOffsetPosX;
    xTop += (float)p_stVpt->iOffsetPosY;
    xRight += (float)p_stVpt->iOffsetPosX;
    xBottom += (float)p_stVpt->iOffsetPosY;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vLockScreenVertices(4);
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_M_ulColorOfBytes(0xFF, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xU = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xU = xU1;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xU = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xU = xU0;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xV = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xV = xV1;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xV = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xV = xV0;
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

void FUN_0041C280(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    long lFogIsOn;

    GLI_M_vLockScreenVertices(4);
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = ulColor;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xX = (float)(long)xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xY = (float)(long)xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xX = (float)(long)xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xY = (float)(long)xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xV = 1.0f;
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    FUN_0041E8E0();
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 23, 8);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 7, 0);
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 23, 4);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 7, 1);
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

extern unsigned char GLI_g_bUnknown6152EC;
extern unsigned char GLI_g_a3_ucUnknown80F4B0[3];

extern void FUN_004276E0(MAT_tdstTransformation *p_stTransform, MTH3D_tdstVector *p_stAxis, float xSizeX, float xSizeY);
extern MTH3D_tdstVector GLI_g_stQuadAxisX, GLI_g_stQuadAxisZ;

void FUN_0041AA40(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xAnimTime, long bFading, float xAlphaA, float xAlphaB)
{
    MAT_tdstTransformation stInverse;
    MTH3D_tdstVector stDelta, stAxisX, stCentre, stAxisZ;
    float xLength;
    long lSavedMask;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = xAnimTime;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    FUN_00418720();
    GLI_M_vTestSpriteVertices(12);
    MAT_fn_vInvert(&stInverse, &(*(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD)->stMatrix);
    stDelta.xX = p_stB->xX - p_stA->xX;
    stDelta.xY = p_stB->xY - p_stA->xY;
    stDelta.xZ = p_stB->xZ - p_stA->xZ;
    stCentre.xX = p_stA->xX + stDelta.xX * 0.5f;
    stCentre.xY = p_stA->xY + stDelta.xY * 0.5f;
    stCentre.xZ = p_stA->xZ + stDelta.xZ * 0.5f;
    xLength = MTH3D_M_xNormVector(&stDelta) * 0.5f;
    FUN_004276E0(&stInverse, &stDelta, xSize, xLength);
    stAxisX = GLI_g_stQuadAxisX;
    stAxisZ = GLI_g_stQuadAxisZ;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = xAnimTime;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = GLI_BIG_GLOBALS->lCurrentDrawMask;
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, GLI_g_stIdentityMatrix);
    if (bFading)
    {
        GLI_M_vLockSpriteVertices(12);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = stCentre.xX + stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = stCentre.xY + stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 6].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 6].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 6].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 6].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 6].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 6].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 7].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 7].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 7].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 7].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 7].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 7].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 8].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 8].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 8].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 8].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 8].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 8].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 9].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 9].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 9].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 9].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 9].xV = 0.5f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 9].ulColor = 0xFFFFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 10].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 10].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 10].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 10].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 10].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 10].ulColor = 0x00FFFFFF;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 11].stPosition.xX = stCentre.xX - stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 11].stPosition.xY = stCentre.xY - stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 11].stPosition.xZ = stCentre.xZ - stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 11].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 11].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 11].ulColor = 0x00FFFFFF;
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, 4, GLI_g_ulNbSpriteVertices, 4);
        GLI_g_ulNbSpriteVertices += 12;
        GLI_g_ulFirstSpriteVertex += 12;
    }
    else
    {
        xAlphaA *= 1.0f / 255.0f;
        xAlphaB *= 1.0f / 255.0f;
        GLI_M_vLockSpriteVertices(6);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = stCentre.xX + stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = stCentre.xY + stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].xV = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition.xX = stCentre.xX + stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition.xY = stCentre.xY + stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].xU = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 4].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition.xX = stCentre.xX - stAxisX.xX + stAxisZ.xX;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition.xY = stCentre.xY - stAxisX.xY + stAxisZ.xY;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ + stAxisZ.xZ;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].xU = 0.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].xV = 1.0f;
        GLI_g_d_stSpriteVertices[GLI_g_ulNbSpriteVertices + 5].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, 0x142);
        GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, 4, GLI_g_ulNbSpriteVertices, 2);
        GLI_g_ulNbSpriteVertices += 6;
        GLI_g_ulFirstSpriteVertex += 6;
    }
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

void FUN_0041B8A0(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    float xWidth, xHeight, xRatio;
    long lFogIsOn;

    xWidth = (float)p_stVpt->dwWidth;
    xHeight = (float)p_stVpt->dwHeight;
    xRatio = xWidth / xHeight * 0.75f;
    xRight *= 0.01f;
    xRight *= xWidth;
    xRight += (float)p_stVpt->iOffsetPosX;
    xLeft *= 0.01f;
    xLeft *= xWidth;
    xLeft += (float)p_stVpt->iOffsetPosX;
    xTop *= 0.01f;
    xTop *= xHeight;
    xTop += (float)p_stVpt->iOffsetPosY;
    xTop *= xRatio;
    xBottom *= 0.01f;
    xBottom *= xHeight;
    xBottom += (float)p_stVpt->iOffsetPosY;
    xBottom *= xRatio;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBF7;
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vLockScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    if (GLI_g_bUnknown6152EC)
    {
        unsigned long ulAlpha = (GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000);
        unsigned long ulColor = (((GLI_g_a3_ucUnknown80F4B0[0] << 8) | GLI_g_a3_ucUnknown80F4B0[1]) << 8) | GLI_g_a3_ucUnknown80F4B0[2] | ulAlpha;

        GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = ulAlpha | 0xFFFFFF;
        GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = ulColor;
    }
    else
        GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xU = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xU = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xV = 1.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xV = 0.0f;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xV = 0.0f;
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

void FUN_0041BD80(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    float xWidth, xHeight, xRatio;
    long lFogIsOn;

    xWidth = (float)p_stVpt->dwWidth;
    xHeight = (float)p_stVpt->dwHeight;
    xRatio = xWidth / xHeight * 0.75f;
    xRight *= 0.01f;
    xRight *= xWidth;
    xRight += (float)p_stVpt->iOffsetPosX;
    xLeft *= 0.01f;
    xLeft *= xWidth;
    xLeft += (float)p_stVpt->iOffsetPosX;
    xTop *= 0.01f;
    xTop *= xHeight;
    xTop += (float)p_stVpt->iOffsetPosY;
    xTop *= xRatio;
    xBottom *= 0.01f;
    xBottom *= xHeight;
    xBottom += (float)p_stVpt->iOffsetPosY;
    xBottom *= xRatio;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBF7;
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vLockScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    if (GLI_g_bUnknown6152EC)
    {
        unsigned long ulAlpha = (GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000);
        unsigned long ulColor = (((GLI_g_a3_ucUnknown80F4B0[0] << 8) | GLI_g_a3_ucUnknown80F4B0[1]) << 8) | GLI_g_a3_ucUnknown80F4B0[2] | ulAlpha;

        GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = ulAlpha | 0xFFFFFF;
        GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = ulColor;
    }
    else
        GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xX = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xU = xU0;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xU = xU1;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xU = xU1;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xU = xU0;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices].xV = 1.0f - xV0;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 1].xV = 1.0f - xV0;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 2].xV = 1.0f - xV1;
    GLI_g_d_stScreenVertices[GLI_g_ulNbScreenVertices + 3].xV = 1.0f - xV1;
    GLI_g_p_stScreenVertexBuffer->lpVtbl->Unlock(GLI_g_p_stScreenVertexBuffer);
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

extern void FUN_0041D0D0(struct tdstFogParams_ *p_stFog);
#define GLI_M_vSetCullMode(_lMode, _xMode) \
    if (GLI_g_stRenderStates.xCullMode != (_xMode)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 22, _lMode); \
        GLI_g_stRenderStates.xCullMode = (_xMode); \
    }
extern unsigned char GLI_g_ucDepthTestIsEqual;
extern GLI_tdstDrawMatrix GLI_g_stTextureMatrix;
#define GLI_M_vSetTextureFilterOnce(_lStage, _lState, _lField, _lValue) \
    if (GLI_g_a_stTextureStages[_lStage].a_lUnknown0[_lField] != (_lValue)) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, _lState, _lValue); \
        GLI_g_a_stTextureStages[_lStage].a_lUnknown0[_lField] = (_lValue); \
    }

static __inline void GLI_vSetTextureMatrix(long _lStage)
{
    GLI_tdstMultiMaterial *p_stMulti;

    if (GLI_g_a_stTextureStages[_lStage].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, _lStage, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
        GLI_g_a_stTextureStages[_lStage].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
    }
    p_stMulti = GLI_g_p_stCurrentMultiMaterial;
    if (p_stMulti->c_UVSource < 4)
    {
        if (GLI_g_a_stTextureStages[_lStage].xUnknown24 != (float)p_stMulti->c_UVSource)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 11, p_stMulti->c_UVSource);
            GLI_g_a_stTextureStages[_lStage].xUnknown24 = (float)p_stMulti->c_UVSource;
        }
    }
    else if (p_stMulti->c_UVSource == 4)
    {
        if (GLI_g_a_stTextureStages[_lStage].xUnknown24 != 65536.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 11, 0x10000);
            GLI_g_a_stTextureStages[_lStage].xUnknown24 = 65536.0f;
        }
    }
    if (p_stMulti->c_UVSource == 4)
    {
        GLI_g_stTextureMatrix.a4_a4_f[0][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[1][1] = -0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[3][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[3][1] = 0.5f;
        if (GLI_g_a_stTextureStages[_lStage].xTransform != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 24, 2);
            GLI_g_a_stTextureStages[_lStage].xTransform = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16 + _lStage, &GLI_g_stTextureMatrix);
    }
    else
    {
        GLI_g_stTextureMatrix.a4_a4_f[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_f[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_f[0][1] = -(MTH_M_xMul(p_stMulti->a2_fDynamicRot[1], p_stMulti->fScaleV));
        GLI_g_stTextureMatrix.a4_a4_f[1][1] = MTH_M_xMul(p_stMulti->a2_fDynamicRot[0], p_stMulti->fScaleV);
        GLI_g_stTextureMatrix.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
        GLI_g_stTextureMatrix.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
        if (GLI_g_a_stTextureStages[_lStage].xTransform != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 24, 2);
            GLI_g_a_stTextureStages[_lStage].xTransform = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16 + _lStage, &GLI_g_stTextureMatrix);
    }
}

static __inline void GLI_vSetTextureTransform(long _lStage, GLI_tdstMultiMaterial *p_stMulti)
{
    if (p_stMulti->c_UVSource < 4)
    {
        if (GLI_g_a_stTextureStages[_lStage].xUnknown24 != (float)p_stMulti->c_UVSource)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 11, p_stMulti->c_UVSource);
            GLI_g_a_stTextureStages[_lStage].xUnknown24 = (float)p_stMulti->c_UVSource;
        }
    }
    else if (p_stMulti->c_UVSource == 4)
    {
        if (GLI_g_a_stTextureStages[_lStage].xUnknown24 != 65536.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 11, 0x10000);
            GLI_g_a_stTextureStages[_lStage].xUnknown24 = 65536.0f;
        }
    }
    if (p_stMulti->c_UVSource == 4)
    {
        GLI_g_stTextureMatrix.a4_a4_f[0][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[1][1] = -0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[3][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[3][1] = 0.5f;
        if (GLI_g_a_stTextureStages[_lStage].xTransform != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 24, 2);
            GLI_g_a_stTextureStages[_lStage].xTransform = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16 + _lStage, &GLI_g_stTextureMatrix);
    }
    else
    {
        GLI_g_stTextureMatrix.a4_a4_f[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_f[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_f[0][1] = -(p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleV);
        GLI_g_stTextureMatrix.a4_a4_f[1][1] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleV;
        GLI_g_stTextureMatrix.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
        GLI_g_stTextureMatrix.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
        if (GLI_g_a_stTextureStages[_lStage].xTransform != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, 24, 2);
            GLI_g_a_stTextureStages[_lStage].xTransform = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16 + _lStage, &GLI_g_stTextureMatrix);
    }
}

void FUN_0041D400(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    switch (g_p_stCurrentMatrix->eType)
    {
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 143, 1);
        break;
    default:
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 143, 0);
        break;
    }
    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_g_p_stCurrentMultiMaterial->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    GLI_M_vSetTextureStageStateOnce(1, 1, 1)
    GLI_M_vSetTextureStageStateOnce(1, 2, 2)
    GLI_M_vSetTextureStageStateOnce(1, 3, 0)
    GLI_M_vSetTextureStageStateOnce(1, 4, 1)
    GLI_M_vSetTextureStageStateOnce(1, 5, 2)
    GLI_M_vSetTextureStageStateOnce(1, 6, 0)
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if ((p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && ((void **)p_stGlobals->p_stObj->d_dfVertexTransparency)[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction]
            && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6D0])->ucUnknown31))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    FUN_00414680();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            FUN_0041D0D0(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
        }
    }
    else
    {
        GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(3, 3.0f);
            }
            else
            {
                GLI_M_vSetCullMode(2, 2.0f);
            }
        }
        else
        {
            GLI_M_vSetCullMode(1, 1.0f);
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(2, 2.0f);
            }
            else
            {
                GLI_M_vSetCullMode(3, 3.0f);
            }
        }
        else
        {
            GLI_M_vSetCullMode(1, 1.0f);
        }
    }
    if (bAlpha)
    {
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case 2:
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            else
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 2)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            break;
        case 0:
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 2)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            break;
        case 5:
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 2)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 3)
            break;
        case 1:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 2)
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
            break;
        case 8:
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 1)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            else
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 1)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 2)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            GLI_M_vSetCullMode(1, 1.0f)
            break;
        case 255:
            break;
        default:
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            break;
        }
        if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6D0])->ucUnknown31 && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction])
        {
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 0)
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 4)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
        }
        if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
        }
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
    }
    else
    {
        GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
        GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
        GLI_M_vSetTextureStageStateOnce(0, 1, 3)
        GLI_M_vSetTextureStageStateOnce(0, 2, 2)
        GLI_M_vSetTextureStageStateOnce(0, 3, 0)
        GLI_M_vSetTextureStageStateOnce(0, 4, 3)
        GLI_M_vSetTextureStageStateOnce(0, 5, 2)
        GLI_M_vSetTextureStageStateOnce(0, 6, 0)
        GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
        GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
            }
        }
        else
        {
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
        }
        if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            GLI_g_a_stTextureStages[0].p_stTexture = NULL;
        }
    }
}

void FUN_0041E880(void)
{
    if (GLI_BIG_GLOBALS->lCurrentDrawMask & 0x8000000)
    {
        if (GLI_g_stRenderStates.lZWriteEnable != 0)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 0);
            GLI_g_stRenderStates.lZWriteEnable = 0;
        }
    }
    else
    {
        if (GLI_g_stRenderStates.lZWriteEnable != 1)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 1);
            GLI_g_stRenderStates.lZWriteEnable = 1;
        }
    }
}

void FUN_0041E8E0(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned char ucAdditive = 0;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetTextureStageStateOnce(1, 1, 1)
    GLI_M_vSetTextureStageStateOnce(1, 2, 2)
    GLI_M_vSetTextureStageStateOnce(1, 3, 0)
    GLI_M_vSetTextureStageStateOnce(1, 4, 1)
    GLI_M_vSetTextureStageStateOnce(1, 5, 2)
    GLI_M_vSetTextureStageStateOnce(1, 6, 0)
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    FUN_00414680();
    GLI_M_vSetCullMode(1, 1.0f)
    if (GLI_g_p_stCurrentMultiMaterial->c_Operator != 0xFF)
    {
        if (GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_g_p_stCurrentMultiMaterial->pst_Texture->ucIsLoaded)
        {
            switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
            {
            case 3:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
                    }
                }
                else
                {
                    GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
                }
                if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
                {
                    GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                    GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                    GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                    GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                    GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                    GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
                }
                else
                {
                    GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                    GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                    GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                    GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                    GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                    GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
                }
                break;
            default:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
                    }
                }
                else
                {
                    GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
                }
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
                break;
            case 1:
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 2)
                if (p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
                break;
            case 0:
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 2)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
                ucAdditive = 1;
                break;
            case 5:
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 2)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 3)
                ucAdditive = 1;
                break;
            case 255:
                break;
            }
            if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
            }
            GLI_vSetTextureMatrix(0);
            if (ucAdditive && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction])
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
            }
        }
        else
        {
            if (p_stGlobals->xFogIsOn)
            {
                if (p_stGlobals->p_stActiveFog)
                {
                    FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                    p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
                }
            }
            else
            {
                GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
            }
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 3)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 3)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
        }
    }
}

void FUN_0041F900(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetCullMode(1, 1.0f)
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture)
    {
        if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
        }
        else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
        {
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
        }
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
            }
        }
        else
        {
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
        }
        FUN_00414680();
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case 2:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
            GLI_M_vSetTextureStageStateOnce(0, 1, 4)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            break;
        case 3:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 4)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 0)
            break;
        case 1:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 2)
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 0)
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
            break;
        case 0:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 2)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            break;
        case 5:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 2)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 3)
            break;
        case 8:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 1)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
            GLI_M_vSetTextureStageStateOnce(0, 1, 4)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
            break;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentMultiMaterial);
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
        }
    }
    else
    {
        GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
        GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
        GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
        GLI_M_vSetTextureStageStateOnce(0, 1, 3)
        GLI_M_vSetTextureStageStateOnce(0, 2, 2)
        GLI_M_vSetTextureStageStateOnce(0, 3, 0)
        GLI_M_vSetTextureStageStateOnce(0, 4, 3)
        GLI_M_vSetTextureStageStateOnce(0, 5, 2)
        GLI_M_vSetTextureStageStateOnce(0, 6, 0)
        GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
        GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
        if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            GLI_g_a_stTextureStages[0].p_stTexture = NULL;
        }
    }
}

#define GLI_C_lMaxObjectsInList 512
extern unsigned char DAT_00879BF4;
extern ACP_tdxHandleOfObject DAT_0087AC00[GLI_C_lMaxObjectsInList];
extern void *DAT_0087A400[GLI_C_lMaxObjectsInList];
extern void *DAT_00879C00[GLI_C_lMaxObjectsInList];
#include "SPO.h"
#include "HIE/HieSpObj.h"
extern HIE_tdstSuperObject *SECT_hFatherSector;
extern void **GLI_g_d_vUnknown61529C;
extern unsigned long GLI_g_ulNbUnknown6152A0;
extern void **GLI_g_d_vUnknown6152A4;
extern void FUN_0050F710(ACP_tdxHandleOfObject hObject, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);
extern long FUN_004109A0(ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long lNbObjects, long lPass);

void FUN_004205E0(GEO_tdstElementIndexedTriangles *p_stElement, long *d_lUnknown)
{
    struct GLI_tdstMaterial_ *hMaterial = (struct GLI_tdstMaterial_ *)p_stElement->hMaterial;

    if (hMaterial->ulNbTextureStages < 2)
    {
        if ((d_lUnknown == NULL || p_stElement->ucUnknown31 || !d_lUnknown[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]) && hMaterial->a_stMultiMaterial[0].c_Operator != 3 && hMaterial->a_stMultiMaterial[0].c_Operator != 8 && hMaterial->a_stMultiMaterial[0].pst_Texture != NULL)
        {
            p_stElement->ulUnknown48 = 6;
            return;
        }
    }
    else if (d_lUnknown != NULL)
    {
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && !d_lUnknown[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] && hMaterial->a_stMultiMaterial[1].c_Operator == 2 && d_lUnknown[hMaterial->a_stMultiMaterial[1].ulSetMaterialFunction])
        {
            p_stElement->ulUnknown48 = 3;
            return;
        }
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && !d_lUnknown[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] && hMaterial->a_stMultiMaterial[1].c_Operator == 3)
        {
            p_stElement->ulUnknown48 = 3;
            return;
        }
    }
    else
    {
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && hMaterial->a_stMultiMaterial[1].c_Operator == 3)
        {
            p_stElement->ulUnknown48 = 3;
            return;
        }
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && hMaterial->a_stMultiMaterial[1].c_Operator == 1)
        {
            p_stElement->ulUnknown48 = 5;
            return;
        }
    }
    p_stElement->ulUnknown48 = 0;
}

void FUN_004206E0(void)
{
    if (GLI_g_stRenderStates.a_lUnknown1C[1] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 15, 0);
        GLI_g_stRenderStates.a_lUnknown1C[1] = 0;
    }
    if (GLI_g_stRenderStates.a_lUnknown1C[2] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 27, 0);
        GLI_g_stRenderStates.a_lUnknown1C[2] = 0;
    }
    GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(0, 1, 2)
    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
    GLI_M_vSetTextureStageStateOnce(0, 4, 4)
    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
    GLI_vSetTextureMatrix(0);
    GLI_g_p_stCurrentMultiMaterial++;
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(1, 1, 16)
    GLI_M_vSetTextureStageStateOnce(1, 2, 2)
    GLI_M_vSetTextureStageStateOnce(1, 3, 1)
    GLI_M_vSetTextureStageStateOnce(1, 4, 16)
    GLI_M_vSetTextureStageStateOnce(1, 5, 2)
    GLI_M_vSetTextureStageStateOnce(1, 6, 1)
    GLI_vSetTextureMatrix(1);
}

void FUN_00420ED0(void)
{
    if (GLI_g_stRenderStates.a_lUnknown1C[1] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 15, 0);
        GLI_g_stRenderStates.a_lUnknown1C[1] = 0;
    }
    if (GLI_g_stRenderStates.a_lUnknown1C[2] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 27, 0);
        GLI_g_stRenderStates.a_lUnknown1C[2] = 0;
    }
    GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(0, 1, 4)
    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
    GLI_M_vSetTextureStageStateOnce(0, 4, 4)
    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
    GLI_vSetTextureMatrix(0);
    GLI_g_p_stCurrentMultiMaterial++;
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(1, 1, 7)
    GLI_M_vSetTextureStageStateOnce(1, 2, 1)
    GLI_M_vSetTextureStageStateOnce(1, 3, 2)
    GLI_M_vSetTextureStageStateOnce(1, 4, 4)
    GLI_M_vSetTextureStageStateOnce(1, 5, 1)
    GLI_M_vSetTextureStageStateOnce(1, 6, 2)
    GLI_vSetTextureMatrix(1);
}

void FUN_004216C0(void)
{
    if (GLI_g_stRenderStates.a_lUnknown1C[1] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 15, 0);
        GLI_g_stRenderStates.a_lUnknown1C[1] = 0;
    }
    if (GLI_g_stRenderStates.a_lUnknown1C[2] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 27, 0);
        GLI_g_stRenderStates.a_lUnknown1C[2] = 0;
    }
    GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(0, 1, 2)
    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
    GLI_M_vSetTextureStageStateOnce(0, 4, 2)
    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
    GLI_vSetTextureMatrix(0);
    GLI_g_p_stCurrentMultiMaterial++;
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(1, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(1, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(1, 1, 4)
    GLI_M_vSetTextureStageStateOnce(1, 2, 1)
    GLI_M_vSetTextureStageStateOnce(1, 3, 2)
    GLI_M_vSetTextureStageStateOnce(1, 4, 4)
    GLI_M_vSetTextureStageStateOnce(1, 5, 1)
    GLI_M_vSetTextureStageStateOnce(1, 6, 2)
    GLI_vSetTextureMatrix(1);
}

void FUN_00421EA0(void)
{
    if (GLI_g_stRenderStates.a_lUnknown1C[1] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 15, 0);
        GLI_g_stRenderStates.a_lUnknown1C[1] = 0;
    }
    if (GLI_g_stRenderStates.a_lUnknown1C[2] == 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 27, 0);
        GLI_g_stRenderStates.a_lUnknown1C[2] = 0;
    }
    GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 1)
    if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
    {
        GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
        GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
    }
    GLI_M_vSetTextureStageStateOnce(0, 1, 5)
    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
    GLI_M_vSetTextureStageStateOnce(0, 4, 5)
    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
    GLI_vSetTextureMatrix(0);
    GLI_M_vSetTextureStageStateOnce(1, 1, 1)
    GLI_M_vSetTextureStageStateOnce(1, 2, 2)
    GLI_M_vSetTextureStageStateOnce(1, 3, 0)
    GLI_M_vSetTextureStageStateOnce(1, 4, 1)
    GLI_M_vSetTextureStageStateOnce(1, 5, 2)
    GLI_M_vSetTextureStageStateOnce(1, 6, 0)
}

void FUN_004223A0(unsigned long ulParam)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    GLI_g_p_stCurrentMultiMaterial = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    p_stGlobals->pvUnknown_5A590 = NULL;
    if (GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_g_p_stCurrentMultiMaterial->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if ((p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && ((void **)p_stGlobals->p_stObj->d_dfVertexTransparency)[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction]
            && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6D0])->ucUnknown31))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentMultiMaterial->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    FUN_00414680();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            FUN_0041D0D0(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            if (GLI_g_stRenderStates.a_lUnknown1C[0] != 1)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 28, 1);
                GLI_g_stRenderStates.a_lUnknown1C[0] = 1;
            }
        }
    }
    else if (GLI_g_stRenderStates.a_lUnknown1C[0] != 0)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 28, 0);
        GLI_g_stRenderStates.a_lUnknown1C[0] = 0;
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(3, 3.0f);
            }
            else
            {
                GLI_M_vSetCullMode(2, 2.0f);
            }
        }
        else
        {
            GLI_M_vSetCullMode(1, 1.0f);
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(2, 2.0f);
            }
            else
            {
                GLI_M_vSetCullMode(3, 3.0f);
            }
        }
        else
        {
            GLI_M_vSetCullMode(1, 1.0f);
        }
    }
    switch (ulParam)
    {
    case 3:
        FUN_004206E0();
        break;
    case 5:
        FUN_00420ED0();
        break;
    case 4:
        FUN_004216C0();
        break;
    case 6:
        FUN_00421EA0();
        break;
    default:
    {
        __asm int 3
    }
    }
}

void FUN_004226A0(unsigned long ulParam)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulColor;
    unsigned long ulFlatMode;
    unsigned long ulBits;
    float xAlpha;
    float xTmp;
    long lR, lG, lB;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = GLI_g_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    FUN_00415150(p_stGlobals->hCurrentMaterial);
    FUN_004223A0(ulParam);

    ulFlatMode = p_stGlobals->lCurrentDrawMask & 8;
    if (ulFlatMode != 0)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha == 1.0)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulBits = *(unsigned long *)&xTmp;
        lR = (long)(p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f);
        lG = (long)(p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f);
        lB = (long)(p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        ulColor = (((ulBits << 8) | ((unsigned long)lR & 0xff)) << 8 | ((unsigned long)lG & 0xff)) << 8 | ((unsigned long)lB & 0xff);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }

    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL && (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
    {
        lR = (long)(p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f);
        lG = (long)(p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f);
        lB = (long)(p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        ulColor = ((((unsigned long)lG & 0xff) | (((unsigned long)lR & 0xff) << 8)) << 8) | (ulColor & 0xff000000) | ((unsigned long)lB & 0xff);
    }

    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = p_stGlobals->hCurrentMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = p_stGlobals->hCurrentMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR = p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR + p_stGlobals->GLI_stColorsAdd.xR;
    p_stGlobals->GLI_stColorsAdd.xG = p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG + p_stGlobals->GLI_stColorsAdd.xG;
    p_stGlobals->GLI_stColorsAdd.xB = p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB + p_stGlobals->GLI_stColorsAdd.xB;
    p_stGlobals->GLI_stColorsAdd.xA = p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA + p_stGlobals->GLI_stColorsAdd.xA;

    if (ulFlatMode != 0)
    {
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & 0x4000000)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }

    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != (struct GLI_tdstTexture_ *)1 && p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL && (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & 0x4000000))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }

    p_stGlobals->GLI_stColorsAdd.xR = GLI_g_xAmbientAdd + p_stGlobals->GLI_stColorsAdd.xR;
    p_stGlobals->GLI_stColorsAdd.xG = GLI_g_xAmbientAdd + p_stGlobals->GLI_stColorsAdd.xG;
    p_stGlobals->GLI_stColorsAdd.xB = GLI_g_xAmbientAdd + p_stGlobals->GLI_stColorsAdd.xB;
    p_stGlobals->GLI_stColorsMul.xR = GLI_g_xAmbientAdd + p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsMul.xG = GLI_g_xAmbientAdd + p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsMul.xB = GLI_g_xAmbientAdd + p_stGlobals->GLI_stColorsMul.xB;
}

long FUN_00422960(long *p_lPass, GLI_tdstElementBuffers *p_stBuffers, unsigned long ulParam)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstMultiMaterial *p_stMulti;

    p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->wUnknown_5A6D0];
    while (GLI_g_p_stCurrentMultiMaterial->c_Flags & 0x40)
    {
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator == 8 && !GLI_g_ucDepthTestIsEqual)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 23, 3);
            GLI_g_ucDepthTestIsEqual = 1;
        }
        GLI_g_p_stCurrentMultiMaterial++;
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator != 0xFF)
        {
            if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 0)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 1)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 2)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
            }
            else if ((GLI_g_p_stCurrentMultiMaterial->ulTextureProperties & 3) == 3)
            {
                GLI_M_vSetTextureFilterOnce(0, 13, 6, 1)
                GLI_M_vSetTextureFilterOnce(0, 14, 7, 1)
            }
        }
        if (GLI_BIG_GLOBALS->xFogIsOn)
        {
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 1)
        }
        switch (GLI_g_p_stCurrentMultiMaterial->c_Operator)
        {
        case 0xFF:
            (*p_lPass)++;
            p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->wUnknown_5A6D0];
            continue;
        case 2:
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            else
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 2)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[GLI_g_p_stCurrentMultiMaterial->ulSetMaterialFunction])
            {
                if (ulParam)
                {
                    GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                    GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                    GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                    GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                    GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                    GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
                }
                else
                {
                    GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                    GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                    GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                    GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                    GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                    GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                    GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                    GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                    GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
                }
            }
            break;
        case 3:
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
            }
            else
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 6)
            }
            GLI_M_vSetRenderStateOnce(14, lZWriteEnable, 0)
            break;
        case 1:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 5)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 2)
            GLI_M_vSetRenderStateOnce(28, a_lUnknown1C[0], 0)
            break;
        case 0:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 2)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            break;
        case 5:
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 2)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 2)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 3)
            break;
        case 8:
            if (GLI_g_p_stCurrentMultiMaterial->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 1)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 4)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 4)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            else
            {
                GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 1)
                GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 0)
                GLI_M_vSetTextureStageStateOnce(0, 1, 2)
                GLI_M_vSetTextureStageStateOnce(0, 2, 2)
                GLI_M_vSetTextureStageStateOnce(0, 3, 0)
                GLI_M_vSetTextureStageStateOnce(0, 4, 2)
                GLI_M_vSetTextureStageStateOnce(0, 5, 2)
                GLI_M_vSetTextureStageStateOnce(0, 6, 0)
                GLI_M_vSetRenderStateOnce(19, lUnknown0, 2)
                GLI_M_vSetRenderStateOnce(20, lUnknown4, 1)
            }
            break;
        }
        p_stMulti = GLI_g_p_stCurrentMultiMaterial;
        if (p_stMulti->c_UVSource < 4)
        {
            if (GLI_g_a_stTextureStages[0].xUnknown24 != (float)p_stMulti->c_UVSource)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 11, p_stMulti->c_UVSource);
                GLI_g_a_stTextureStages[0].xUnknown24 = (float)p_stMulti->c_UVSource;
            }
        }
        else if (p_stMulti->c_UVSource == 4)
        {
            if (GLI_g_a_stTextureStages[0].xUnknown24 != 65536.0f)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 11, 0x10000);
                GLI_g_a_stTextureStages[0].xUnknown24 = 65536.0f;
            }
        }
        if (p_stMulti->c_UVSource == 4)
        {
            GLI_g_stTextureMatrix.a4_a4_f[0][0] = 0.5f;
            GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[1][1] = -0.5f;
            GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[3][0] = 0.5f;
            GLI_g_stTextureMatrix.a4_a4_f[3][1] = 0.5f;
            if (GLI_g_a_stTextureStages[0].xTransform != 2.0f)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 24, 2);
                GLI_g_a_stTextureStages[0].xTransform = 2.0f;
            }
            GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16, &GLI_g_stTextureMatrix);
        }
        else
        {
            float *d_xRot = p_stMulti->a2_fDynamicRot;

            GLI_g_stTextureMatrix.a4_a4_f[0][0] = (d_xRot[0] * p_stMulti->fScaleU);
            GLI_g_stTextureMatrix.a4_a4_f[1][0] = ((d_xRot[1]) * (p_stMulti->fScaleU));
            GLI_g_stTextureMatrix.a4_a4_f[0][1] = -(d_xRot[1] * p_stMulti->fScaleV);
            GLI_g_stTextureMatrix.a4_a4_f[1][1] = d_xRot[0] * p_stMulti->fScaleV;
            GLI_g_stTextureMatrix.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
            GLI_g_stTextureMatrix.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
            if (GLI_g_a_stTextureStages[0].xTransform != 2.0f)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 24, 2);
                GLI_g_a_stTextureStages[0].xTransform = 2.0f;
            }
            GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16, &GLI_g_stTextureMatrix);
        }
        if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam);
            GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stCurrentMultiMaterial->pst_Texture->p_stSpecParam;
        }
        return 1;
    }
    if (GLI_BIG_GLOBALS->pvUnknown_5A588 && !GLI_BIG_GLOBALS->pvUnknown_5A590 && GLI_g_p_stCurrentMultiMaterial->pst_Texture && GLI_BIG_GLOBALS->pvUnknown_5A58C && p_stBuffers->ulUnknown04 != -1 && ulParam != 6)
    {
        if (GLI_g_p_stCurrentMultiMaterial->c_Operator == 8 && !GLI_g_ucDepthTestIsEqual)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 23, 3);
            GLI_g_ucDepthTestIsEqual = 1;
        }
        if (p_stElement->xUnknown32 != 0)
        {
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 3)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 3)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 3)
            if (GLI_g_a_stTextureStages[0].p_stTexture != NULL)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
                GLI_g_a_stTextureStages[0].p_stTexture = NULL;
            }
        }
        else
        {
            GLI_M_vSetRenderStateOnce(15, a_lUnknown1C[1], 0)
            GLI_M_vSetRenderStateOnce(27, a_lUnknown1C[2], 1)
            GLI_M_vSetTextureStageStateOnce(0, 1, 4)
            GLI_M_vSetTextureStageStateOnce(0, 2, 2)
            GLI_M_vSetTextureStageStateOnce(0, 3, 0)
            GLI_M_vSetTextureStageStateOnce(0, 4, 4)
            GLI_M_vSetTextureStageStateOnce(0, 5, 2)
            GLI_M_vSetTextureStageStateOnce(0, 6, 0)
            GLI_M_vSetRenderStateOnce(19, lUnknown0, 9)
            GLI_M_vSetRenderStateOnce(20, lUnknown4, 3)
            if (GLI_g_a_stTextureStages[0].p_stTexture != (IDirect3DTexture8 *)((struct GLI_tdstTexture_ *)GLI_BIG_GLOBALS->pvUnknown_5A58C)->p_stSpecParam)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)((struct GLI_tdstTexture_ *)GLI_BIG_GLOBALS->pvUnknown_5A58C)->p_stSpecParam);
                GLI_g_a_stTextureStages[0].p_stTexture = (IDirect3DTexture8 *)((struct GLI_tdstTexture_ *)GLI_BIG_GLOBALS->pvUnknown_5A58C)->p_stSpecParam;
            }
            if (GLI_g_a_stTextureStages[0].xUnknown24 != (float)p_stBuffers->ulUnknown04)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 11, p_stBuffers->ulUnknown04);
                GLI_g_a_stTextureStages[0].xUnknown24 = (float)p_stBuffers->ulUnknown04;
            }
            GLI_g_stTextureMatrix.a4_a4_f[0][0] = 1.0f;
            GLI_g_stTextureMatrix.a4_a4_f[1][1] = 1.0f;
            GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
            if (!GLI_g_bTextureTransformSet)
            {
                if (GLI_g_a_stTextureStages[0].xTransform != 0.0f)
                {
                    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, 24, 0);
                    GLI_g_a_stTextureStages[0].xTransform = 0.0f;
                }
                GLI_g_bTextureTransformSet = 1;
            }
            GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, 16, &GLI_g_stTextureMatrix);
            GLI_M_vSetTextureFilterOnce(0, 13, 6, 3)
            GLI_M_vSetTextureFilterOnce(0, 14, 7, 3)
        }
        GLI_BIG_GLOBALS->pvUnknown_5A590 = (void *)1;
        return 1;
    }
    if (GLI_g_ucDepthTestIsEqual)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 23, 4);
        GLI_g_ucDepthTestIsEqual = 0;
    }
    return 0;
}

void FUN_0050F7E0(HIE_tdstSuperObject *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    HIE_tdstSuperObject *hChild;

    for (hChild = hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (hChild->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
        {
            d_hRadiosities[*p_lNbObjects] = IPO_fn_hGetRadiosity((IPO_tdxHandleToInstanciatedPhysicalObject)HIE_fn_hGetSuperObjectObject(hChild));
            FUN_0050F710(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject((IPO_tdxHandleToInstanciatedPhysicalObject)HIE_fn_hGetSuperObjectObject(hChild))), 0), NULL, d_hObjects, d_pvUnknown, p_lNbObjects, lMaxObjects);
        }
        FUN_0050F7E0(hChild, d_hObjects, d_hRadiosities, d_pvUnknown, p_lNbObjects, lMaxObjects);
    }
}

void FUN_0042BAC0(long lPass)
{
    HIE_tdstSuperObject *hChild;
    long lNbObjects;
    long i;

    lNbObjects = 0;
    if (SECT_hFatherSector == NULL)
        return;
    DAT_00879BF4 = 0;
    for (hChild = SECT_hFatherSector->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        FUN_0050F7E0(hChild, DAT_0087AC00, DAT_0087A400, DAT_00879C00, &lNbObjects, GLI_C_lMaxObjectsInList);
    if (lPass == 0)
    {
        FUN_004109A0(DAT_0087AC00, DAT_0087A400, DAT_00879C00, lNbObjects, 0);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_00879C00[i] == NULL)
                FUN_00411FD0(DAT_0087AC00[i], DAT_0087A400[i], DAT_00879C00[i]);
        }
    }
    else
    {
        FUN_004109A0(DAT_0087AC00, DAT_0087A400, DAT_00879C00, lNbObjects, 1);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_00879C00[i] != NULL)
                FUN_00411FD0(DAT_0087AC00[i], DAT_0087A400[i], DAT_00879C00[i]);
        }
    }
}

static __inline GEO_tdxHandleToVisualSet PO_fn_hGetVisualSetInlined(PO_tdxHandleToPhysicalObject _hPhysicalObject)
{
    return PO_fn_hGetVisualSet(_hPhysicalObject);
}

void FUN_0050F750(struct tdstFamilyList_ *hFamily, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    tdxHandleToObjectsTablesList hList;
    long i;

    if (hFamily == NULL)
        return;
    for (hList = hFamily->hForObjectsTablesList.hFirstElementSLk; hList != NULL; hList = hList->hNextBrotherSLk)
    {
        for (i = 0; i < hList->wNumberOfElement; i++)
        {
            if (hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
                FUN_0050F710(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSetInlined(hList->d_stObjectsTable[i].h_Target), 0), p_vUnknown, d_hObjects, d_pvUnknown, p_lNbObjects, lMaxObjects);
        }
    }
}

void FUN_0042B910(void *p_vUnknown)
{
    struct tdstFamilyList_ *hFamily;
    struct tdstFamilyList_ *hNextFamily;
    tdxHandleToObjectsTablesList hList;
    GEO_tdxHandleToVisualSet hVisualSet;
    GEO_tdstGeometricObject *hObject;
    MTH_tdxReal xThreshold;
    long lNbObjects;
    long i;
    long lIndex;
    unsigned long j;

    lNbObjects = 0;
    DAT_00879BF4 = 1;
    LST2_M_DynamicForEachMovingElementOf(&g_stEngineStructure.hFamilyList, hFamily, hNextFamily, lIndex)
    {
        lNbObjects = 0;
        FUN_0050F750(hFamily, NULL, DAT_0087AC00, DAT_00879C00, &lNbObjects, GLI_C_lMaxObjectsInList);
        if ((p_vUnknown != NULL && DAT_00879C00[0] != NULL) || (p_vUnknown == NULL && DAT_00879C00[0] == NULL))
        {
            for (i = 0; i < lNbObjects; i++)
                DAT_0087A400[i] = NULL;
            for (hList = hFamily->hForObjectsTablesList.hFirstElementSLk; hList != NULL; hList = hList->hNextBrotherSLk)
            {
                for (i = 0; i < hList->wNumberOfElement; i++)
                {
                    if (hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
                    {
                        hVisualSet = PO_fn_hGetVisualSetInlined(hList->d_stObjectsTable[i].h_Target);
                        GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
                        for (j = 0; hObject != GLI_g_d_vUnknown61529C[j] && j < GLI_g_ulNbUnknown6152A0; j++)
                            ;
                        if (j != GLI_g_ulNbUnknown6152A0)
                            GLI_g_d_vUnknown6152A4[j] = GLI_hGetRLI(hVisualSet, 0);
                    }
                }
            }
            FUN_004109A0(DAT_0087AC00, DAT_0087A400, DAT_00879C00, lNbObjects, (long)DAT_00879C00[0]);
            for (i = 0; i < lNbObjects; i++)
            {
                if (p_vUnknown == DAT_00879C00[i])
                    FUN_00411FD0(DAT_0087AC00[i], DAT_0087A400[i], DAT_00879C00[i]);
            }
        }
    }
}

void FUN_0050F710(ACP_tdxHandleOfObject hObject, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    long i;

    if (hObject != NULL)
    {
        if (*p_lNbObjects == lMaxObjects)
        {
            __asm int 3
        }
        for (i = 0; i < *p_lNbObjects; i++)
        {
            if (d_hObjects[i] == hObject)
                return;
        }
        d_hObjects[*p_lNbObjects] = hObject;
        (*p_lNbObjects)++;
    }
}
