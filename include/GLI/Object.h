#pragma once

#include "GLI/Specif/PC_Globals.h"
#include "MTH/MTH3D.h"
#include "GLD/GLD_Pub.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GLI/GLI_Defn.h"
#include "GEO.h"

struct GLI_tdstLight_;
void __cdecl
GLI_xSendObjectToViewport ( struct GLD_tdstViewportAttributes_ *p_stVpt ,
                            struct GEO_tdstGeometricObject_ *p_stObj ,
                            struct GLI_tdstLight_ *p_stLight ,
                            long lDrawModeMask);

extern CPA_EXPORT  void
GLI_vCreateObjectsReference();

struct GLI_tdstCamera_;
extern CPA_EXPORT ACP_tdxBool GLI_vAdjustCameraToMirror(
							ACP_tdxHandleOfObject hHandleOfGometricMirror,
						   GEO_tdxHandleToMatrix	hGlobalMatrixOfMirror,
						   GEO_tdxHandleToMatrix	hGlobalMatrixOfCamera,
						   struct GLI_tdstCamera_ *pstCamera,
						   GLD_tdstViewportAttributes *p_stVpt,
						   long lDrawModeMask);

void GLI_fn_vInitMenuBackground(void);

void __cdecl GLI_fn_vDisplayMenuBackground(void *pvParam);

extern struct GEO_tdstGeometricObject_ *GLI_g_hMenuBackgroundObject;
extern void                            *GLI_gp_stMenuBackgroundElement;

void
    GLI_xSetRLIForNextObjectToDraw ( ISI_tdstColor *p_ListOfRLI,GEO_tdstGeometricObject *p_stObj);

void GLI_vSetGlobalAlpha(MTH_tdxReal Alpha);
MTH_tdxReal GLI_vGetGlobalAlpha(void);

void __cdecl GLI_vDraw2DSpriteWithPercent(
    GLD_tdstViewportAttributes        *p_stViewport,
    MTH_tdxReal                        XMin,
    MTH_tdxReal                        YMin,
    MTH_tdxReal                        XMax,
    MTH_tdxReal                        YMax,
    ACP_tdxHandleOfMaterial            hMaterial);

void __cdecl GLI_xSendObjectToViewportWithLights(
    GLD_tdstViewportAttributes        *p_stVpt,
    void                              *p_stObj,
    long                               lDrawModeMask);

void __cdecl GLI_vDoMaterialSelection(
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);

void
    GLI_vDraw2DSprite ( GLD_tdstViewportAttributes *p_stVpt ,
                       MTH_tdxReal  xXPointA,
                       MTH_tdxReal  xXPointB,
                       MTH_tdxReal  xYPointA,
                       MTH_tdxReal  xYPointB,
                       ACP_tdxHandleOfMaterial hMaterial);

extern CPA_EXPORT void GLI_xComputeLightForObject(GEO_tdstGeometricObject *p_stObj,
                                GEO_tdstColor *Tab_stColor,
                                long bShadows);

extern char g_GLI_bForceAAAColor;

void __cdecl GLI_xSendObjectElement(
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
