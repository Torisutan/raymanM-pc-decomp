#include "GEO/GEO_types.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS/POS_types.h"
#include "HIE/HIE_types.h"
#include "MMG/MMG_alloc.h"
#include "GEO/GeoMem.h"
#include "GEO/GEO_globals.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "GLI/Vpt3D.h"
#include "POS/PosProto.h"
#include "HDL/HDL.h"

static MTH_tdxReal				        GEO_g_xZFarTransparencyZone = MTH_M_xLongToReal(10);

static MTH_tdxReal                     GEO_g_xOoZFarTransparencyZone = MTH_M_xConstFloatToReal(0.1f);

/* 0x0050E120 */
void GEO_vSetZFarTransparencyZone(MTH_tdxReal _xZ)
{
    GEO_g_xZFarTransparencyZone = _xZ;
    if (_xZ)
        GEO_g_xOoZFarTransparencyZone = MTH_M_xInv( _xZ );
}
