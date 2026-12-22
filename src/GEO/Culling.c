#include "GEO.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "SPO.h"
#include "SPO/HieDraw.h"
#include "MMG/CpaMmg.h"
#include "GEO/GeoMem.h"
#include "GEO/MMGGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "GLI/Vpt3D.h"
#include "POS/PosProto.h"
#include "HDL/HDL.h"

static MTH_tdxReal				        GEO_g_xZFar;
static MTH_tdxReal				        GEO_g_xZFarTransparencyZone = MTH_M_xLongToReal(10);
static MTH_tdxReal                     GEO_g_xOoZFarTransparencyZone = MTH_M_xConstFloatToReal(0.1f);

float GEO_g_xZFarTransparencyLevel;

static MTH3D_tdstVector gs_stGlobalNormPlaneLeft;
static MTH3D_tdstVector gs_stGlobalNormPlaneRight;
static MTH3D_tdstVector gs_stGlobalNormPlaneUp;
static MTH3D_tdstVector gs_stGlobalNormPlaneDown;
static MTH3D_tdstVector gs_stGlobalNormPlaneNear;
static MTH3D_tdstVector gs_stCameraPosInGlobal;

/* 0x0050E120 */
void GEO_vSetZFarTransparencyZone(MTH_tdxReal _xZ)
{
    GEO_g_xZFarTransparencyZone = _xZ;
    if (_xZ)
        GEO_g_xOoZFarTransparencyZone = MTH_M_xInv( _xZ );
}

long GEO_lMainCullingSphere ( GLD_tdstViewportAttributes *p_stVpt , MTH3D_tdstVector *p_stShereCenter , MTH_tdxReal xRadius, POS_tdstCompletePosition *p_stMatrix, POS_tdstCompletePosition *p_stMatrixW, long _lCullingResult );

/* 0x0050E510 */
long GEO_lCullingSphereNoMMM(
    GLD_tdstViewportAttributes *p_stVpt,
    MTH3D_tdstVector        *p_stShereCenter,
    MTH_tdxReal              xRadius,
    POS_tdstCompletePosition *p_stMatrix,
    long                     _lCullingresult)
{
    return GEO_lMainCullingSphere(
        p_stVpt, p_stShereCenter, xRadius,
        HIE_hRetrieveCurrentMatrix(), p_stMatrix, _lCullingresult);
}
