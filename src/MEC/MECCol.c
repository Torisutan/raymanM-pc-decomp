#include <stddef.h>
#include <string.h>

#include "MEC/MBase.h"
#include "COL/Futil.h"
#include "COL/Box.h"
#include "COL/Inters.h"
#include "COL/OctreeGO.h"
#include "COL/CollGOUt.h"
#include "COL/CollGOCo.h"
#include "COL/CsEltEdg.h"
#include "COL/CsSphElt.h"
#include "COL/CollGO.h"
#include "PCS/PCS_Hdl.h"
#include "PCS/PCS_Str.h"
#include "PCS/PCS_Mcr.h"
#include "PCS/PCS_Prt.h"
#include "PCS/PCS_Fct.h"
#include "SCT/SectHand.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "FIL/FIL_Pub.h"
#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtEnv.h"
#include "PRT/PrtMeca.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "GAM.h"
#include "AI.h"
#include "MEC.h"
#include "MEC/MECTools.h"
#include "MEC/MECCol.h"

#include "MEC/MECDef.h"

MTH_tdxReal g_xZWater = MTH_C_ZERO;

#include "GAM/Collisio.h"

#include "GAM/Actions/Brain.h"

#include "MEC/DNMSurSt.h"

/* 0x00538170 */
void __cdecl MEC_fn_vReportCollideActor (HIE_tdstSuperObject *hCollideSupObj, DNM_tdstMecObstacle *p_stCollideObstacle)
{
	DNM_tdstDynamics* p_stDynamic;
	DNM_tdstObstacle* p_stObstacle;
	MTH3D_tdstVector stVector;
	HIE_tdstSuperObject *hSupObj;

	hSupObj = (HIE_tdstSuperObject *)DNM_M_p_stObstacleGetObject (p_stCollideObstacle);

	if (hSupObj == NULL) return;
	hSupObj = MEC_fn_hGetFatherActor (hSupObj);

	p_stDynamic= fn_p_stDynamGetDynamicsSO (hSupObj);
	if (!p_stDynamic) return;

	if (!DNM_M_bDynamicsIsCollisionReport(p_stDynamic)) return;

	DNM_M_ulReportAddSurfaceState (DNM_M_p_stDynamicsGetReport(p_stDynamic),C_WOT_ulForceMobile);

	p_stObstacle = DNM_M_p_stReportGetCharacter ( DNM_M_p_stDynamicsGetReport(p_stDynamic) );
	DNM_M_xObstacleSetRate (p_stObstacle,0);
	MTH3D_M_vNegVector (&stVector,DNM_M_p_stObstacleGetNorm(p_stCollideObstacle));
	DNM_M_ObstacleSetNorm (p_stObstacle,&stVector);
	DNM_M_ObstacleSetContact (p_stObstacle,DNM_M_p_stObstacleGetContact(p_stCollideObstacle));
	DNM_M_p_stObstacleSetObject (p_stObstacle,hCollideSupObj);
	DNM_M_vObstacleSetCollidedMaterial (p_stObstacle,DNM_M_hObstacleGetMyMaterial(p_stCollideObstacle));
	DNM_M_vObstacleSetMyMaterial (p_stObstacle,DNM_M_hObstacleGetCollidedMaterial(p_stCollideObstacle));
}

#include "MEC/DNMRepor.h"
#include "MEC/DNMObsta.h"

/* 0x005385B0 */
void __cdecl MEC_fn_vFillCollisionReport (DNM_tdstDynamics *p_stDynamic)
{
	DNM_tdstReport *p_stReport;

	if (!DNM_M_bDynamicsIsCollisionReport(p_stDynamic)) return;
	if (DNM_M_ulReportGetSurfaceState(&g_stReport)==0) return;

	p_stReport = DNM_M_p_stDynamicsGetReport (p_stDynamic);

	DNM_M_ReportSetObstacle ( p_stReport, DNM_M_p_stReportGetObstacle(&g_stReport) );

	if ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulMobile )
	{
		DNM_M_ulReportAddSurfaceState (p_stReport,C_WOT_ulMobile);
		DNM_M_ReportSetCharacter ( p_stReport, DNM_M_p_stReportGetCharacter(&g_stReport) );
	}

	if ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulWater )
	{
		DNM_M_ulReportAddSurfaceState (p_stReport,C_WOT_ulWater);
		DNM_M_ReportSetWater ( p_stReport, DNM_M_p_stReportGetWater(&g_stReport) );
	}

	if ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulGround )
	{
		DNM_M_ulReportAddSurfaceState (p_stReport,C_WOT_ulGround);
		DNM_M_ReportSetGround ( p_stReport, DNM_M_p_stReportGetGround(&g_stReport) );
	}

	if ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulWall )
	{
		DNM_M_ulReportAddSurfaceState (p_stReport,C_WOT_ulWall);
		DNM_M_ReportSetWall ( p_stReport, DNM_M_p_stReportGetWall(&g_stReport) );
	}

	if ( DNM_M_ulReportGetSurfaceState(&g_stReport) & C_WOT_ulCeiling )
	{
		DNM_M_ulReportAddSurfaceState (p_stReport,C_WOT_ulCeiling);
		DNM_M_ReportSetCeil ( p_stReport, DNM_M_p_stReportGetCeil(&g_stReport) );
	}

}

/* 0x00539390 */
void __cdecl MEC_fn_vCrashAnalysis (DNM_tdstDynamics *p_stDynamic, long lObstacle, DNM_tdstMecObstacle *p_stObstacle)
{
	long lCounter;
	DNM_tdstMecObstacle *p_stTmpObstacle;
	DNM_tdstMecObstacle *p_stGroundObstacle, *p_stCeilObstacle;

	p_stGroundObstacle = NULL;
	p_stCeilObstacle = NULL;
	DNM_M_vDynamicsSetCrash(p_stDynamic, FALSE);

	p_stTmpObstacle = p_stObstacle;
	for (lCounter= 0 ; lCounter < lObstacle ; lCounter++)
	{
		if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) )
		{
			if (!p_stGroundObstacle && MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
				p_stGroundObstacle = p_stTmpObstacle;

			if (!p_stCeilObstacle && MEC_fn_bCeilObstacle(p_stDynamic,p_stTmpObstacle))
				p_stCeilObstacle = p_stTmpObstacle;
		}
		p_stTmpObstacle++;
	}

	if ((p_stCeilObstacle == NULL) || (p_stGroundObstacle == NULL))
		return;

	if (((DNM_M_eObstacleGetType(p_stGroundObstacle) & DNM_ObsType_Mobile) && MEC_fn_bCanCrashActor(p_stGroundObstacle))
		||
		((DNM_M_eObstacleGetType(p_stCeilObstacle) & DNM_ObsType_Mobile) && MEC_fn_bCanCrashActor(p_stCeilObstacle)))
			DNM_M_vDynamicsSetCrash(p_stDynamic,TRUE);
}

#include "acp_base.h"
#ifdef ACP_PC_RETAIL_LAYOUT
typedef char DNM_ct_assert_Obstacle[(sizeof(DNM_tdstObstacle) == 0x28) ? 1 : -1];
typedef char DNM_ct_assert_MecObstacle[(sizeof(DNM_tdstMecObstacle) == 0x68) ? 1 : -1];
#endif
