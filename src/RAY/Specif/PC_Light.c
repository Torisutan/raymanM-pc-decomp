#include "AI.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieConst.h"
#include "SPO/HieExt.h"
#include "SCT/SectHand.h"
#include "SCT/Sector.h"
#include "GLI/light.h"
#include "GLI/VisuSet.h"
#include "ISI/Specif/PC_Func.h"
#include "GLI/Object.h"
#include "ISI/ISI_Ext.h"
#include "IPO/IPOHandl.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "RAY/Specif/PC_Light.h"

extern unsigned char FUN_005202f0(IPO_tdxHandleToInstanciatedPhysicalObject _hIPO, unsigned char _ucIndex);
extern float *FUN_005219b0(void *_hISI, short _xNumISILOD, short _xNbVertexRLI);
extern void *ISI_fn_dGetVertexRLILODLightMapU(ACP_tdxHandleToRadiosity hRLI, short xLOD);

static GEO_tdstColor gs_a_stTabColor[10000];

void FUN_0053B630(GEO_tdstColor *p_stColor, float *p_fLightMap, short xNbVertex)
{
    short i;
    float xLum;
    float xInv;

    for (i = 0; i < xNbVertex; i++)
    {
        if (*(unsigned long *)&p_stColor[i].xR & 0x80000000)
            p_stColor[i].xR = 0.0f;
        if (*(unsigned long *)&p_stColor[i].xG & 0x80000000)
            p_stColor[i].xG = 0.0f;
        if (*(unsigned long *)&p_stColor[i].xB & 0x80000000)
            p_stColor[i].xB = 0.0f;
        xLum = (max(p_stColor[i].xR, max(p_stColor[i].xG, p_stColor[i].xB)) + min(p_stColor[i].xR, min(p_stColor[i].xG, p_stColor[i].xB))) * 0.5f;
        if (xLum > 1.0f)
        {
            xInv = 1.0f / xLum;
            p_stColor[i].xR *= xInv;
            p_stColor[i].xG *= xInv;
            p_stColor[i].xB *= xInv;
            xLum = (xLum - 1.0f) * 0.5f + 1.0f;
        }
        p_fLightMap[i] = xLum * 0.5f;
    }
}

void FUN_0053B750(HIE_tdstSuperObject *p_stNode, long bLightMap)
{
    void *hVisualSet;
    long lNbLOD;
    short sLOD;
    ACP_tdxIndex xNbVertex;
    ACP_tdxHandleToRadiosity hRLI;
    float xThreshold;
    GEO_tdstGeometricObject *hObject;
    HIE_tdstSuperObject *p_stChild;
    ISI_tdstColor *d_stVertexColor;

    if ((p_stNode->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror)) != 0)
    {
        hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(p_stNode)));
        lNbLOD = GLI_lGetVisualSetNumbertOfLOD(hVisualSet);
        hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(p_stNode));
        for (sLOD = 0; sLOD < lNbLOD; sLOD++)
        {
            GLI_vGetVisualSetLOD(hVisualSet, sLOD, &xThreshold, &hObject);
            xNbVertex = ISI_fn_xGetNbVertexRLILOD(hRLI, sLOD);
            if (bLightMap && hObject->bUsedForShadowDrawing)
            {
                d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, sLOD);
                ISI_ColISIToGEO(&gs_a_stTabColor[0].xR, (short *)d_stVertexColor, xNbVertex);
                FUN_0053B630(gs_a_stTabColor, (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, sLOD), xNbVertex);
            }
            d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, sLOD);
            ISI_ColGEOToISI((short *)d_stVertexColor, &gs_a_stTabColor[0].xR, xNbVertex);
        }
        FUN_005202f0(HIE_fn_hGetSuperObjectObject(p_stNode), 0);
    }
    for (p_stChild = p_stNode->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        FUN_0053B750(p_stChild, bLightMap);
}

/* 0x0053B860 */
void RAY_vComputeAllIPOInSector(HIE_tdstSuperObject *p_stNode, long bShadows)
{
    void          *hVisualSet;
    long           lNbLOD;
    short          sLOD;
    ACP_tdxIndex   xNbVertex;
    ACP_tdxHandleToRadiosity hRLI;
    float          xThreshold;
    GEO_tdstGeometricObject *hObject;
    HIE_tdstSuperObject *p_stChild;
    float         *p_fLightMap;
    ACP_tdxIndex   i;
    ISI_tdstColor *d_stVertexColor;

    HIE_fn_vPushMatrix(p_stNode);
    if ((p_stNode->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror)) != 0)
    {
        hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(p_stNode)));
        lNbLOD = GLI_lGetVisualSetNumbertOfLOD(hVisualSet);
        hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(p_stNode));
        if (hRLI == NULL)
        {
            hRLI = ISI_fn_hCreateISI((ACP_tdxIndex)lNbLOD);
            for (sLOD = 0; sLOD < lNbLOD; sLOD++)
            {
                GLI_vGetVisualSetLOD(hVisualSet, sLOD, &xThreshold, &hObject);
                ISI_fn_hCreateISILOD(hRLI, sLOD, hObject->xNbPoints);
                FUN_005219b0(hRLI, sLOD, hObject->xNbPoints);
            }
            IPO_fn_vSetRadiosity(HIE_fn_hGetSuperObjectObject(p_stNode), hRLI);
        }

        for (sLOD = 0; sLOD < lNbLOD; sLOD++)
        {
            GLI_vGetVisualSetLOD(hVisualSet, sLOD, &xThreshold, &hObject);
            GLI_xComputeLightForObject(hObject, gs_a_stTabColor, bShadows);
            xNbVertex = ISI_fn_xGetNbVertexRLILOD(hRLI, sLOD);
            p_fLightMap = (float *)ISI_fn_dGetVertexRLILODLightMapU(hRLI, sLOD);
            for (i = 0; i < xNbVertex; i++)
                p_fLightMap[i] = 0.5f;
            d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, sLOD);
            ISI_ColGEOToISI((short *)d_stVertexColor, &gs_a_stTabColor[0].xR, xNbVertex);
        }
        FUN_005202f0(HIE_fn_hGetSuperObjectObject(p_stNode), 0);
    }
    for (p_stChild = p_stNode->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        RAY_vComputeAllIPOInSector(p_stChild, bShadows);
    HIE_fn_vPopMatrix();
}

/* 0x0053B9E0 */
void RAY_vComputeAllSectorRec(HIE_tdstSuperObject *p_stSuperObj, long bShadows)
{
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    struct GLI_tdstLight_ *hLight;
    HIE_tdstSuperObject *p_stChild;
    ACP_tdxIndex xNbLights;
    ACP_tdxIndex i;

    HIE_fn_vPushMatrix(p_stSuperObj);
    if (HIE_fn_ulGetSuperObjectType(p_stSuperObj) == HIE_C_ulSector)
    {
        GLI_vClearListOfLightInViewport(NULL);
        xNbLights = (ACP_tdxIndex)LST2_M_StaticGetNumberOfElements(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        hStaticLightsElement = LST2_M_StaticGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        for (i = 0; i < xNbLights; i++)
        {
            hLight = hStaticLightsElement->hStaticLights;
            if ((GLI_ucGetObjectLighted(hLight) & 1) != 0)
                GLI_vAddLightToViewport(NULL, hLight);
            hStaticLightsElement = LST2_M_StaticGetNextElement(hStaticLightsElement);
        }
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        {
            RAY_vComputeAllIPOInSector(p_stChild, bShadows);
            FUN_0053B750(p_stChild, 1);
        }
    }
    else
    {
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
            RAY_vComputeAllSector(p_stChild, bShadows);
    }
    HIE_fn_vPopMatrix();
}

/* 0x0053BAA0 */
void RAY_vComputeAllSector(HIE_tdstSuperObject *p_stSuperObj, long bShadows)
{
    HIE_fn_bLoadIdentity();
    HIE_fn_vInvalidateAllGlobalMatrices();
    GLI_vResetTableOfActiveLightsForChar(1);
    RAY_vComputeAllSectorRec(p_stSuperObj, bShadows);
    HIE_fn_vPopMatrix();
}
