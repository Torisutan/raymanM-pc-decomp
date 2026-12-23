#pragma once

#include "POS.h"
#include "GLI/vertex.h"
#include "GLD/GLD_Pub.h"

typedef struct GLI_tdstCamera_
{
    long                     lCameraMode;
    MAT_tdstTransformation   stMatrix;
    MTH_tdxReal              xAlphaX;
    MTH_tdxReal              xAlphaY;
    MTH_tdxReal              xNear;
    MTH_tdxReal              xFar;
    MTH_tdxReal              xScreen;
    GLI_tdst2DVertex         stScale;
    GLI_tdst2DVertex         stTrans;
    MTH_tdxReal              xXProjectionRatio;
    MTH_tdxReal              xYProjectionRatio;
    MTH3D_tdstVector         stNormPlaneLeft;
    MTH_tdxReal              xDistPlaneLeft;
    MTH3D_tdstVector         stNormPlaneRight;
    MTH_tdxReal              xDistPlaneRight;
    MTH3D_tdstVector         stNormPlaneUp;
    MTH_tdxReal              xDistPlaneUp;
    MTH3D_tdstVector         stNormPlaneDown;
    MTH_tdxReal              xDistPlaneDown;
    MTH_tdxReal              xRatio;
    unsigned char            ucCameraTransparency;
    MTH_tdxReal              xTranspDist;
    unsigned char            bCameraIsMirrored;
}
GLI_tdstCamera;

#define GLI_C_lIsoCamWithDistorsion     100
#define GLI_C_lIsoCamWithoutDistorsion  101
#define GLI_C_lPersCamWithDistorsion    102
#define GLI_C_lPersCamWithoutDistorsion 103

void __cdecl GLI_xGetCameraMatrix(struct GLI_tdstCamera_ *p_stCam, struct MAT_tdstTransformation_ *p_stMatrix);
void __cdecl GLI_xSetCameraMatrix(struct GLI_tdstCamera_ *p_stCam, struct MAT_tdstTransformation_ *p_stMatrix);
void __cdecl GLI_xSetCameraAspectAndRatio(struct GLI_tdstCamera_ *p_stCam, float xAlphaX, float xRatio);
void __cdecl GLI_xGetCameraAspectAndRatio(struct GLI_tdstCamera_ *p_stCam, float *p_xAlphaX, float *p_xRatio);
void __cdecl GLI_xSetCameraRatio(struct GLI_tdstCamera_ *p_stCam, float xRatio);
void __cdecl GLI_fn_vSetCameraMirrorMode(struct GLI_tdstCamera_ *p_stCam, unsigned char _bMirrorMode);
void __cdecl GLI_xSetCameraNearFar(struct GLI_tdstCamera_ *p_stCam, float xNear_unused, float xFar);

void __cdecl GLI_xCreateCamera(GLI_tdstCamera **h_stCam, long lCameraMode);

void __cdecl GLI_xSetViewportCamera ( GLD_tdhDevice, GLD_tdhViewport,
                         struct GLI_tdstCamera_ * ) ;

extern CPA_EXPORT void
GLI_xAdjustCameraToViewport2 ( GLD_tdstDeviceAttributes *p_stDev,
                               GLD_tdstViewportAttributes *p_stVpt,
                               struct GLI_tdstCamera_ *p_stCam ) ;

void __cdecl GLI_vCopyCamera ( struct GLI_tdstCamera_ *p_stCamDest ,struct GLI_tdstCamera_ *p_stCamSource );

void __cdecl GLI_xGetViewportCamera ( GLD_tdhDevice hDevice,
                         GLD_tdhViewport hViewport,
                         struct GLI_tdstCamera_ **p_stCam );

void GLI_xAdjustCameraToViewport ( short hDevice,
                              short hViewport,
                              struct GLI_tdstCamera_ *p_stCam ) ;

extern CPA_EXPORT void GLI_vGet3DVertexFromScreenPos ( GLD_tdstViewportAttributes *p_stVpt,MTH3D_tdstVector *p_stVertex,MTH_tdxReal xX, MTH_tdxReal xY, MTH_tdxReal xSize ) ;
