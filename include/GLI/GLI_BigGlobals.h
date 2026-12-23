#ifndef GLI_BIGGLOBALS_H
#define GLI_BIGGLOBALS_H

#include "MTH/MTH3D.h"
#include "POS.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "GLI/Specif/PC_BigGlobals.h"

struct GLD_tdstViewportAttributes_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstTexture_;
struct GLI_tdstMaterial_;
struct GLI_tdstCamera_;
struct tdstFogParams_;

typedef struct GLI_tdstInternalGlobalValuesFor3dEngine_
{
    struct GLD_tdstViewportAttributes_ *p_stVpt;
    struct GEO_tdstGeometricObject_ *p_stObj;
    long lDrawModeMask;
    long lCurrentDrawMask;
    long GLD_RenderingCounter;
    long lClippingModeMask;

    MTH3D_tdstVector stCenterOfCurrentBoundingSphere;
    MTH_tdxReal stRadiusOfCurrentBoundingSphere;

    GLI_tdstAligned3DVector GLI_TurnedScaledDisplecedPoint[GLI_C_lMaxVertexPerObject];
    GLI_tdstAligned2DVector GLI_ScreenPoint[GLI_C_lMaxVertexPerObject];
    MTH_tdxReal GLI_aDEF_xWaterPlaneDepth[(GLI_C_lMaxVertexPerObject >> 1) - 8];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLID[GLI_C_lMaxVertexPerObject];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLIS[GLI_C_lMaxVertexPerObject];
    struct GEO_tdstColor_ GLI_aDEF_stColorsRLIA;
    GLI_tdst2DUVValues GLI_aDEF_stEnvUV[GLI_C_lMaxVertexPerObject];

    struct GEO_tdstColor_ GLI_stColorsAdd;
    struct GEO_tdstColor_ GLI_stColorsMul;

    void *pvUnknown_5A588;
    void *pvUnknown_5A58C;
    void *pvUnknown_5A590;
    POS_tdstCompletePosition *gs_st_CameraMatrix;
    POS_tdstCompletePosition *gs_st_CurrentMatrix;
    POS_tdstCompletePosition gs_st_CurrentMatrixInverted;
    POS_tdstCompletePosition gs_st_CurrentMatrixMultiplyedWithCameraMatrix;

    struct GLI_tdstMaterial_ *hCurrentMaterial;
    struct GLI_tdstCamera_ *p_stCurrentCamera;
    long xWaterPlaneDistance;
    GLI_tdstAligned3DVector stWaterPlanNormale;
    unsigned long ulColorInitForSprite;
    void *pvUnknown_5A664;
    float a4_a4_fUnknown_5A668[4][4];

    struct tdstFogParams_ *p_stActiveFog;
    struct tdstFogParams_ *p_stLastComputedFog;
    long xFogIsOn;
    long xTextureDontAcceptFog;

    long lAMirrorIsDetected;
    long bDrawMirrorSymetric;
    long lDisplayMenuIsDetected;

    float xGlobalAlpha;
    long lModifierMulIntensity;
    long lModifierAddIntensity;
    short wUnknown_5A6D0;
}
GLI_tdstInternalGlobalValuesFor3dEngine;

#endif
