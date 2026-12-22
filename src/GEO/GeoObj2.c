#include "GEO.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "GEO/GeoMem.h"
#include "TMP/Tmp_Ext.h"
#include "MTH/MTH3D.h"
#include "GMT/GmtFunct.h"
#include <string.h>
#pragma intrinsic(memcpy)

#include "GEO/Fmd.h"

#include "GLI/Material.h"

/* 0x005098C0 */
void GEO_fn_vUpdateMinMaxBoxWithPoint(
    MTH3D_tdstVector *p_stMinPoint,
    MTH3D_tdstVector *p_stMaxPoint,
    MTH3D_tdstVector *p_stPoint)
{
    MTH3D_tdstVector *p_stPointToTest = p_stPoint;

    if( p_stPointToTest->xX < p_stMinPoint->xX )
    {
        p_stMinPoint->xX = p_stPointToTest->xX;
    }
    else if( p_stPointToTest->xX > p_stMaxPoint->xX )
    {
        p_stMaxPoint->xX = p_stPointToTest->xX;
    }
    if( MTH3D_M_xGetYofVector( p_stPointToTest ) < MTH3D_M_xGetYofVector( p_stMinPoint ) )
    {
        MTH3D_M_vSetYofVector( p_stMinPoint,  MTH3D_M_xGetYofVector( p_stPointToTest ) );
    }
    else if( MTH3D_M_xGetYofVector( p_stPointToTest ) > MTH3D_M_xGetYofVector( p_stMaxPoint ) )
    {
        MTH3D_M_vSetYofVector( p_stMaxPoint,  MTH3D_M_xGetYofVector( p_stPointToTest ) );
    }
    if( MTH3D_M_xGetZofVector( p_stPointToTest ) < MTH3D_M_xGetZofVector( p_stMinPoint ) )
    {
        MTH3D_M_vSetZofVector( p_stMinPoint,  MTH3D_M_xGetZofVector( p_stPointToTest ) );
    }
    else if( MTH3D_M_xGetZofVector( p_stPointToTest ) > MTH3D_M_xGetZofVector( p_stMaxPoint ) )
    {
        MTH3D_M_vSetZofVector( p_stMaxPoint,  MTH3D_M_xGetZofVector( p_stPointToTest ) );
    }
}
