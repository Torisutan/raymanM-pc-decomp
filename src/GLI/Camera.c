#include "GLI/Camera.h"
#include "GLI/util.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoMem.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/GLD.h"

#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "GLI/watrplan.h"
#include "GLI/Specif/PC_WatrPlan.h"

void __cdecl GLI_xCreateCamera(GLI_tdstCamera **h_stCam, long lCameraMode)
{
	*h_stCam = (GLI_tdstCamera *)HMU_fn_p_vMalloc(sizeof(GLI_tdstCamera), 0);

    if (*h_stCam != NULL) {

        (*h_stCam)->lCameraMode = lCameraMode;
        switch ((*h_stCam)->lCameraMode) {
        case GLI_C_lIsoCamWithDistorsion :
        case GLI_C_lIsoCamWithoutDistorsion :
            (*h_stCam)->xAlphaX = GLI_M_LongToValue( 1 ) ;
            (*h_stCam)->xAlphaY = GLI_M_LongToValue( 1 ) ;
            break ;

        case GLI_C_lPersCamWithDistorsion :
        case GLI_C_lPersCamWithoutDistorsion :
            (*h_stCam)->xAlphaX = GLI_M_PIO4 ;
            (*h_stCam)->xAlphaY = GLI_M_PIO4 ;
            break;
        default:
            break;
        }

        (*h_stCam)->xNear = 0.25f;

        (*h_stCam)->xFar = 10000.0f;
        (*h_stCam)->xRatio = GLI_M_Div((*h_stCam)->xAlphaY , (*h_stCam)->xAlphaX );
    }
}

void __cdecl GLI_vCopyCamera ( struct GLI_tdstCamera_ *p_stCamDest ,struct GLI_tdstCamera_ *p_stCamSource )
{
    memcpy(p_stCamDest, p_stCamSource, sizeof(struct GLI_tdstCamera_));
}

/* 0x00410530 */
void GLI_xSetCameraNearFar(GLI_tdstCamera* p_stCam, float xNear, float xFar)
{
    p_stCam->xNear = 0.25f;
    if (xFar == 0.0f)
        p_stCam->xFar = 100000.0f;
    else
        p_stCam->xFar = xFar;
}

void __cdecl GLI_xGetCameraMatrix(GLI_tdstCamera *p_stCam, POS_tdstCompletePosition *p_stMatrix)
{

    *p_stMatrix = p_stCam -> stMatrix ;
}

void __cdecl GLI_xSetCameraMatrix(GLI_tdstCamera *p_stCam, POS_tdstCompletePosition *p_stMatrix)
{

    p_stCam -> stMatrix = *p_stMatrix ;
}

/* 0x004105A0 */
void GLI_xSetCameraAspectAndRatio(GLI_tdstCamera* p_stCam, float xAlphaX, float xRatio)
{
    p_stCam->xAlphaX = xAlphaX;
    p_stCam->xRatio = xRatio;
    p_stCam->xAlphaY = xAlphaX * xRatio;
}

/* 0x004105D0 */
void GLI_xGetCameraAspectAndRatio(GLI_tdstCamera* p_stCam, float* p_xAlphaX, float* p_xRatio)
{
    *p_xAlphaX = p_stCam->xAlphaX;
    *p_xRatio = p_stCam->xRatio;
}

void __cdecl GLI_xSetCameraRatio(GLI_tdstCamera *p_stCam, float xRatio)
{
    p_stCam->xRatio  = xRatio ;
    p_stCam->xAlphaY = MTH_M_xMul ( p_stCam->xAlphaX , xRatio ) ;
}

/* 0x00410610 */
void __cdecl GLI_xSetViewportCamera ( GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, GLI_tdstCamera *p_stCam )
{
    GLD_tdstViewportAttributes      stViewAttrib;
    GLI_tdstSpecificAttributesFor3D *p_stSpecAttrib3D;

    if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
        return;
    p_stSpecAttrib3D = (GLI_tdstSpecificAttributesFor3D *)stViewAttrib.p_vSpecificToXD;

    if ( p_stCam != p_stSpecAttrib3D->p_stCam )
    {
        p_stSpecAttrib3D->p_stCam = p_stCam;
        GLI_xAdjustCameraToViewport ( hDevice, hViewport, p_stCam );
    }
}

/* 0x00410660 */
void __cdecl GLI_xGetViewportCamera(short hDevice, short hViewport, struct GLI_tdstCamera_ **p_stCam)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    GLI_tdstSpecificAttributesFor3D *p_stSpecAttrib3D;

    if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
      return ;

    p_stSpecAttrib3D = (GLI_tdstSpecificAttributesFor3D *)stViewAttrib.p_vSpecificToXD;
    (*p_stCam) = p_stSpecAttrib3D->p_stCam ;
}

static struct GLI_tdstCamera_ *p_stCamAntiBug;

/* 0x0040FBD0 */
void GLI_xAdjustCameraToViewport( GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, struct GLI_tdstCamera_ *p_stCam )
{
	GLD_tdstDeviceAttributes        stDevAttrib;
	struct GLD_tdstViewportAttributes_ stViewAttrib;

	if ( !GLD_bGetDeviceAttributes( hDevice, &stDevAttrib ) )
		return;

	if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
		return;

	if( p_stCam == NULL )
		p_stCam = p_stCamAntiBug;
	else
		p_stCamAntiBug = p_stCam;

	GLI_xAdjustCameraToViewport2( &stDevAttrib, &stViewAttrib, p_stCam );
}

#include "GEO/GeoObj.h"
#include "GLI/Object.h"
#include "GLI/mater_st.h"
#include "GLI/u_Draw.h"
#include "SCT/Sector.h"
#include "GLI/Proj.h"
#include "GLI/Specif/PC_Proj.h"
#include "GLI/GLI_BigGlobals.h"

/* 0x0040FC40 */
void GLI_vGet3DVertexFromScreenPos(GLD_tdstViewportAttributes *p_stVpt, MTH3D_tdstVector *p_stPos3D, MTH_tdxReal xRatioX, MTH_tdxReal xRatioY, MTH_tdxReal xSize)
{
    GLI_tdst2DVertex stPos2D, stTrans;
    GLI_tdstSpecificAttributesFor3D *p_stSpecAttrib3D;
    GLI_tdstCamera *p_stCam;
    MTH_tdxReal xScreen, xWidth, xRatio;
    MTH3D_tdstVector stTemp;
    MAT_tdstTransformation stMatrix, stInvMatrix;

    xWidth = MTH_M_xLongToReal(p_stVpt->dwWidth);
    xRatio = xWidth * (1.0f / 640.0f);
    stPos2D.xX = xRatioX * 640.0f;
    stPos2D.xY = xRatioY * 480.0f;
    p_stSpecAttrib3D = (GLI_tdstSpecificAttributesFor3D *)p_stVpt->p_vSpecificToXD;
    p_stCam = p_stSpecAttrib3D->p_stCam;
    switch (p_stCam->lCameraMode)
    {
        case GLI_C_lIsoCamWithDistorsion:
        case GLI_C_lIsoCamWithoutDistorsion:
            xScreen = 0.1f;
            break;
        case GLI_C_lPersCamWithDistorsion:
        case GLI_C_lPersCamWithoutDistorsion:
            xScreen = xWidth * p_stCam->xScreen * (1.0f / 640.0f);
            break;
        default:
            p_stPos3D->xX = p_stPos3D->xY = p_stPos3D->xZ = MTH_C_ZERO;
            return;
    }
    if (xSize != 0.0)
    {
        MTH_tdxReal xInv = 1.0f / xSize;

        stTemp.xX = (stPos2D.xX - 320.0f) / p_stCam->stScale.xX * xInv;
        stTemp.xY = (stPos2D.xY - 240.0f) / p_stCam->stScale.xY * xInv;
        stTemp.xZ = (xSize + 1.0f) * xInv * xScreen / (xRatio * xRatio);
    }
    else
    {
        stTemp.xX = (stPos2D.xX - 320.0f) / p_stCam->stScale.xX;
        stTemp.xY = (stPos2D.xY - 240.0f) / p_stCam->stScale.xY;
        stTemp.xZ = MTH_C_ZERO;
    }
    GLI_xGetCameraMatrix(p_stCam, &stMatrix);
    MAT_fn_vInvert(&stInvMatrix, &stMatrix);
    MAT_fn_vApplyOnVertex(p_stPos3D, &stInvMatrix, &stTemp);
}

/* 0x00410690 */
void GLI_fn_vSetCameraMirrorMode(GLI_tdstCamera* p_stCam, unsigned char _bMirrorMode)
{
    p_stCam->bCameraIsMirrored = _bMirrorMode;
}
