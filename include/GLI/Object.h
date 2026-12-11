#pragma once

#include "GLI/GLI_globals.h"
#include "MTH/MTH3D.h"
#include "GLD/GLD_Pub.h"
#include "ACP/ACP_types.h"
#include "GLI/GLI_Defn.h"
#include "GEO/GEO_types.h"

void
    GLI_xSetRLIForNextObjectToDraw ( ISI_tdstColor *p_ListOfRLI,GEO_tdstGeometricObject *p_stObj);

extern ISI_tdstColor *GLI_PC_g_p_stListOfRLI;

void GLI_vSetGlobalAlpha(MTH_tdxReal Alpha);
MTH_tdxReal GLI_vGetGlobalAlpha(void);

void __cdecl GLI_xSendObjectElement(
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);

unsigned char __cdecl GLI_vDrawWorldSprite(
    MTH3D_tdstVector                  *pPosition,
    void                              *hMaterial,
    MTH_tdxReal                        xScaleX,
    MTH_tdxReal                        xScaleY,
    GLD_tdstViewportAttributes        *p_stViewport,
    unsigned long                      ulAnimTime);

void __cdecl GLI_xSendObjectToViewportWithLights(
    GLD_tdstViewportAttributes        *p_stVpt,
    void                              *p_stObj,
    long                               lDrawModeMask);

void __cdecl GLI_vDoMaterialSelection(
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);

void __cdecl GLI_vDraw2DSpriteWithPercent(
    GLD_tdstViewportAttributes        *p_stViewport,
    MTH_tdxReal                        XMin,
    MTH_tdxReal                        YMin,
    MTH_tdxReal                        XMax,
    MTH_tdxReal                        YMax,
    ACP_tdxHandleOfMaterial            hMaterial);
