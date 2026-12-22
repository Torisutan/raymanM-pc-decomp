#ifndef _MEC_MECOPT_H_
#define _MEC_MECOPT_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "POS.h"
#include "MTH/MTH3D.h"

void __cdecl MEC_fn_vGravitySpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT);
void __cdecl MEC_fn_vInertia (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void __cdecl MEC_fn_vAddTiltSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDt);

void __cdecl MEC_fn_vCancelTilt(DNM_tdstDynamics *p_stDynamic);
void __cdecl MEC_fn_vPositionLimit (DNM_tdstDynamics *p_stDynamic, MTH3D_tdstVector *p_stSafePreviousPosition);
void __cdecl MEC_fn_vSpeedLimit (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void __cdecl MEC_fn_vImposeSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void __cdecl MEC_fn_vAddSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void __cdecl MEC_fn_vProposeSpeed (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void __cdecl MEC_fn_vAdjustScaleData (DNM_tdstDynamics *p_stDynamic, POS_tdxHandleToPosition hMatrix, POS_tdxHandleToPosition hInvMatrix);
void __cdecl MEC_fn_vAddStream (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT, ACP_tdxBool bSlide);
void __cdecl MEC_fn_vImposeRotation (DNM_tdstDynamics *p_stDynamic);
void __cdecl MEC_fn_vAdditionnalTranslation (DNM_tdstDynamics *p_stDynamic);

#endif
