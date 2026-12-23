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

void __cdecl GLI_vCopyCamera ( struct GLI_tdstCamera_ *p_stCamDest ,struct GLI_tdstCamera_ *p_stCamSource )
{
    memcpy(p_stCamDest, p_stCamSource, sizeof(struct GLI_tdstCamera_));
}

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

void GLI_xSetCameraAspectAndRatio(GLI_tdstCamera* p_stCam, float xAlphaX, float xRatio)
{
    p_stCam->xAlphaX = xAlphaX;
    p_stCam->xRatio = xRatio;
    p_stCam->xAlphaY = xAlphaX * xRatio;
}

void GLI_xGetCameraAspectAndRatio(GLI_tdstCamera* p_stCam, float* p_xAlphaX, float* p_xRatio)
{
    *p_xAlphaX = p_stCam->xAlphaX;
    *p_xRatio = p_stCam->xRatio;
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

void GLI_fn_vSetCameraMirrorMode(GLI_tdstCamera* p_stCam, unsigned char _bMirrorMode)
{
    p_stCam->bCameraIsMirrored = _bMirrorMode;
}
