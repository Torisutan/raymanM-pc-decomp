#include "CPA_std.h"
#include "GEO/color.h"
#include "GEO/GeoObj.h"
#include "GLI/Material.h"
#include "GLD/GLD_Pub.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/light.h"
#include "SPO/HieDrw.h"
#include "GLI/watrplan.h"
#include "GAM/Collisio.h"
#include "MTH/MTH3D.h"

extern int gd_hFixSPO[32];
extern void GAM_fn_vClipFixObject(GLD_tdstViewportAttributes* p_stViewportAttr);
extern void GAM_fn_vResetClipFixObject(GLD_tdstViewportAttributes* p_stViewportAttr);
extern void HIE_fn_vSendSPOToFixViewport(GLD_tdstViewportAttributes* _hVpt, HIE_tdstSuperObject* _hSprObj, int _DrawMask, int _lCullingResult);

extern struct GLI_tdstMaterial_* g_hShadowPolygonVisualMaterial;
extern GLD_tdstDeviceAttributes g_stDevAttrib;
extern GLI_tdstTexture* g_p_stTextureOfTextureShadow;
extern GEO_tdstGeometricObject* g_p_hHandleOfGeometricShadowObject[10];
extern short g_p_hHandleOfElementForShadow[10];
extern void GEO_vSetVisualMaterialOfIndexedTriangles(GEO_tdstGeometricObject* hObject, short hElement, struct GLI_tdstMaterial_* hVisualMaterial);
extern unsigned char g_ucCurrentViewport;
extern void HIE_fn_vFastPS2PushMatrix(HIE_tdstSuperObject* _hSprObj);
extern int GEO_lMainCullingSphere(GLD_tdstViewportAttributes* p_stVpt, MTH3D_tdstVector* p_stShereCenter, float xRadius, MAT_tdstTransformation* p_stMatrix, MAT_tdstTransformation* p_stObjectMatrix, int _lCullingResult);
extern void HIE_vSetCharactereRLI(unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, float xPercent);
extern void HIE_fn_vFastPS2PopMatrix(void);

void SHW_fn_vInitShadow(short _hGLDDevice, int bMustAlloc)
{
    GEO_tdstColor stShadowPolygonColor;
    short i;
    GEO_tdstGeometricObject** p_hHandleGeoShwObj;
    short* p_hHandleOfElementForShadow;
    unsigned char ucOldHMUNormalBloc;
    unsigned char ucOldHMUTempBloc;
    static struct GLI_tdstMaterial_* s_hShadowPolygonVisualMaterialLocal;

    if (!bMustAlloc && !g_hShadowPolygonVisualMaterial)
        return;

    ucOldHMUNormalBloc = HMU_fn_ucGetActualNormalMemoryBlockUsed();
    ucOldHMUTempBloc = HMU_fn_ucGetActualTempMemoryBlockUsed();
    HMU_fn_vSetMemoriesInFixMode();

    if (!g_hShadowPolygonVisualMaterial)
    {
        GLI_xCreateMaterial(&g_hShadowPolygonVisualMaterial);
        s_hShadowPolygonVisualMaterialLocal = g_hShadowPolygonVisualMaterial;
    }
    else
    {
        g_hShadowPolygonVisualMaterial = s_hShadowPolygonVisualMaterialLocal;
    }

    stShadowPolygonColor.xR = 0.0f;
    stShadowPolygonColor.xG = 0.0f;
    stShadowPolygonColor.xB = 0.0f;
    stShadowPolygonColor.xA = 0.0f;
    GLI_xSetMaterialAmbientCoef(g_hShadowPolygonVisualMaterial, &stShadowPolygonColor);
    GLI_xSetMaterialDiffuseCoef(g_hShadowPolygonVisualMaterial, &stShadowPolygonColor);
    GLI_xSetMaterialSpecularCoef(g_hShadowPolygonVisualMaterial, 2, &stShadowPolygonColor);
    GLI_xSetMaterialType(g_hShadowPolygonVisualMaterial, 0xFFFFFFFF);
    GLD_bGetDeviceAttributes(_hGLDDevice, &g_stDevAttrib);
    GLI_xSetMaterialTexture(g_hShadowPolygonVisualMaterial, g_p_stTextureOfTextureShadow);

    p_hHandleGeoShwObj = g_p_hHandleOfGeometricShadowObject;
    p_hHandleOfElementForShadow = g_p_hHandleOfElementForShadow;
    for (i = 0; i < 10; i++, p_hHandleGeoShwObj++, p_hHandleOfElementForShadow++)
    {
        if (bMustAlloc && !*p_hHandleGeoShwObj)
        {
            GEO_vCreateGeometricObject(p_hHandleGeoShwObj, 100, 1);
            GEO_vCreateElementIndexedTriangles(*p_hHandleGeoShwObj, p_hHandleOfElementForShadow, 48, 100, 1);
        }
        GEO_vSetVisualMaterialOfIndexedTriangles(*p_hHandleGeoShwObj, *p_hHandleOfElementForShadow, g_hShadowPolygonVisualMaterial);
        FUN_00414C50(*p_hHandleGeoShwObj);
    }

    HMU_fn_vSetActualNormalMemoryBlock(ucOldHMUNormalBloc);
    HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
}

/* 0x0040A7F0 */
unsigned char HIE_fn_bSendSPOToFixViewport(GLD_tdstViewportAttributes* p_stFixViewportAttr, int _lDrawMask)
{
    short xI;
    HIE_tdstSuperObject** hSPO;
    char cSaveSinusEffectState;
    char cSaveGlobalFog;

    cSaveGlobalFog = GLI_cGlobalFogIsOn;
    GLI_cGlobalFogIsOn = 0;
    GLI_vFogOff();
    cSaveSinusEffectState = GLI_fn_SinusEffect_vGetState();
    if (!GLI_fn_SinusEffect_cIsSecondViewportAffected())
        GLI_fn_SinusEffect_vSetState(0);
    HIE_fn_bInitCameraMatrixStack(p_stFixViewportAttr);
    for (xI = 0, hSPO = (HIE_tdstSuperObject**)gd_hFixSPO; xI < g_xFixIndex; xI++, hSPO++)
    {
        if ((*hSPO)->ulFlags |= 0x40000)
            GAM_fn_vClipFixObject(p_stFixViewportAttr);
        HIE_fn_vSendSPOToFixViewport(p_stFixViewportAttr, (*hSPO), _lDrawMask & (*hSPO)->lDrawModeMask, 0);
        if ((*hSPO)->ulFlags |= 0x40000)
            GAM_fn_vResetClipFixObject(p_stFixViewportAttr);
    }
    GLI_fn_SinusEffect_vSetState(cSaveSinusEffectState);
    GLI_cGlobalFogIsOn = cSaveGlobalFog;
    if (cSaveGlobalFog)
        GLI_vFogOn();
    return 1;
}
