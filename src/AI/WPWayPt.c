#include <stddef.h>
#include "acp_base.h"
#include "MTH/MTH_flt.h"

#include "AI.h"
#include "FON/fontext.h"
#include "GAM.h"
#include "MEC.h"
#include "MEC/MecBase.h"

#include "AI/AITools.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "POS.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"

#define _WP_D_WAYPOINT_FRIEND_
#include "AI/WPWayPt.h"
#undef _WP_D_WAYPOINT_FRIEND_

#include "GAM/Actions/cineinfo.h"

extern float g_DistanceWaypointMin;
extern float g_DistanceWaypointMax;

void FUN_004E8510(void)
{
    g_DistanceWaypointMin = 0;
    g_DistanceWaypointMax = 0;
}

/* 0x004E8530 */
void fn_vSetDistanceWaypointMin(float xDistWP)
{
    g_DistanceWaypointMin = xDistWP;
}

/* 0x004E8540 */
void fn_vSetDistanceWaypointMax(float xDistWP)
{
    g_DistanceWaypointMax = xDistWP;
}

/* 0x004E8550 */
float fn_xGetDistanceWaypointMin(void)
{
    return g_DistanceWaypointMin;
}

/* 0x004E8560 */
float fn_xGetDistanceWaypointMax(void)
{
    return g_DistanceWaypointMax;
}

/* 0x004E8570 */
void WP_fnv_WayPoint_GetVertex
(
 WP_tdhWayPoint _hWayPoint,
 MTH3D_tdstVector*_pstVector
)
{
 WP_M_vWayPointGetVertex(_hWayPoint,_pstVector);
}

void WP_fnv_WayPoint_SetVertex(WP_tdhWayPoint _hWayPoint, MTH3D_tdstVector *_pstNewVector)
{
    _hWayPoint->m_stVertex = *_pstNewVector;
}

/* 0x004E85B0 */
float WP_fnx_WayPoint_GetRadius(WP_tdstWayPoint* _hWayPoint)
{
    return _hWayPoint->m_xRadius;
}

/* 0x004E85C0 */
void WP_fnv_WayPoint_SetRadius(WP_tdstWayPoint* _hWayPoint, float _xNewRadius)
{
    _hWayPoint->m_xRadius = _xNewRadius;
}

/* 0x004E85D0 */
unsigned char WP_fnb_WayPoint_IsDynamic(WP_tdstWayPoint* _hWayPoint)
{
    return _hWayPoint->m_hSuperObject != 0;
}

/* 0x004E85E0 */
void WP_fnv_WayPoint_ComputeLocation( WP_tdhWayPoint _hWayPoint, MTH3D_tdstVector*_p_stVertex)
{
	MTH3D_tdstVector stWPVertex;
	POS_tdxHandleToPosition hGlobalMatrix;

	if (WP_M_hWayPointGetSuperObject(_hWayPoint))
	{
		WP_M_vWayPointGetVertex(_hWayPoint,&stWPVertex);
		hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix (WP_M_hWayPointGetSuperObject(_hWayPoint));
		POS_fn_vMulMatrixVertex( _p_stVertex, HIE_fn_hGetSuperObjectGlobalMatrix (WP_M_hWayPointGetSuperObject(_hWayPoint)), &stWPVertex );
	}
	else
		WP_M_vWayPointGetVertex(_hWayPoint,_p_stVertex);
}
