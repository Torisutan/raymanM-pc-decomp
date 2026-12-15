#include <stddef.h>
#include <string.h>
#include "ACP/ACP_types.h"
#include "DNM/DNM_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS/POS_types.h"
#include "GAM/GAM_types.h"
#include "AI/AI_types.h"
#include "DNM/DNM.h"
#include "MEC/MECTools.h"
#include "MEC/MECCol.h"
#include "MEC/MECDef.h"
#include "GAM/Collisio.h"
#include "GAM/Actions/Brain.h"
#include "MEC/DNMSurSt.h"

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
