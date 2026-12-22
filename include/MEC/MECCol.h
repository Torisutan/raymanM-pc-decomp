#ifndef _MEC_MECCOL_H_
#define _MEC_MECCOL_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "MTH/MTH3D.h"

#include "SPO.h"
#include "POS.h"

extern DNM_tdstMecObstacle *g_a_stObstacle;

ACP_tdxBool __cdecl MEC_fn_bCollision (long *p_lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic,
                                       HIE_tdstSuperObject *p_stSupObj, POS_tdstCompletePosition *p_stStartPosition,
                                       POS_tdstCompletePosition *p_stEndPosition, ACP_tdxBool bBackFace);
ACP_tdxBool __cdecl MEC_fn_vComputeAdjustVector (MTH3D_tdstVector *p_stAdjustVector, DNM_tdstDynamics *p_stDynamic,
                                                 long lObstacle, DNM_tdstMecObstacle *p_stObstacle, long lObstacleMin);
void __cdecl MEC_fn_vReportCollideActor (HIE_tdstSuperObject *hCollideSupObj, DNM_tdstMecObstacle *p_stCollideObstacle);
void __cdecl MEC_fn_vReportCollision (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj,
                                      long lNbObstacle, DNM_tdstMecObstacle *a_stObstacle, long lObstacle);

void __cdecl MEC_fn_vFillCollisionReport (DNM_tdstDynamics *p_stDynamic);
void __cdecl MEC_fn_vEdgeAnalysis (DNM_tdstDynamics *p_stDynamic, long lObstacle,
                                   DNM_tdstMecObstacle *p_stObstacle, DNM_tdstMecObstacle *p_stGround);
void __cdecl MEC_fn_vCrashAnalysis (DNM_tdstDynamics *p_stDynamic, long lObstacle, DNM_tdstMecObstacle *p_stObstacle);

#endif
