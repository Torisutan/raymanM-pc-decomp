#include <stddef.h>
#include "ACP/ACP_types.h"
#include "GAM/GAM_types.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/MEC.h"
#include "MEC/MECTools.h"
#include "MEC/MECOpt.h"
#include "MEC/MECBhv.h"
#include "MEC/MECPfm.h"
#include "DNM/DNM.h"
#include "DNM/DNM_types.h"
#include "HIE/HIE_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS/POS_types.h"
#include "MEC/MECDef.h"
#include "MEC/DNMSurSt.h"
#include "MEC/DNMMth.h"
#include "MEC/mbase.h"
#include "GAM/Actions/CollSet.h"

/* 0x00529A30 */
void __cdecl MEC_vImposeTranslation(DNM_tdstDynamics *p_stDynamic,
                                    MTH3D_tdstVector *p_stVector)
{
    MTH3D_tdstVector stVector;
    MTH3D_tdstVector *p_stCurrentTranslation;
    POS_tdxHandleToPosition hCurrentMatrix;

    if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;

    DNM_M_vDynamicsSetImposeTranslation(p_stDynamic, 1  );
    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    p_stCurrentTranslation = POS_fn_p_stGetTranslationVector(hCurrentMatrix);

    MTH3D_M_vSubVector(&stVector, p_stVector, p_stCurrentTranslation);
    MTH3D_M_vCopyVector(DNM_M_pDynamicsGetAddTranslation(p_stDynamic), &stVector);
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
}

/* 0x00529C10 */
void __cdecl MEC_fn_vImposeActorMatrix(HIE_tdstSuperObject *hSupObj)
{
    POS_tdxHandleToPosition hCurrentMatrix, hPreviousMatrix;
    POS_tdxHandleToPosition hAbsolutePreviousMatrix, hPrevPreviousMatrix;
    POS_tdxHandleToPosition hGlobalMatrix;
    DNM_tdstDynamics *p_stDynamic;

    p_stDynamic = fn_p_stDynamGetDynamicsSO(hSupObj);
    if (!p_stDynamic) return;

    hCurrentMatrix  = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    hGlobalMatrix   = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj);

    POS_fn_vCopyMatrix(hCurrentMatrix, hGlobalMatrix);
    POS_fn_vCopyMatrix(hPreviousMatrix, hGlobalMatrix);
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
    DNM_M_vDynamicsSetActorMove(p_stDynamic, 1  );

    if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
    {
        hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(p_stDynamic);
        hPrevPreviousMatrix     = DNM_M_p_stDynamicsGetPrevPreviousMatrix(p_stDynamic);

        POS_fn_vCopyMatrix(hAbsolutePreviousMatrix, hGlobalMatrix);
        POS_fn_vCopyMatrix(hPrevPreviousMatrix, hGlobalMatrix);
    }
}

/* 0x00529FD0 */
void __cdecl DNM_fn_vSetHangingLimit(DNM_tdstDynamics *p_stDynamic,
                                     MTH_tdxReal xValue)
{
    if (MEC_fn_bIsPlatform(p_stDynamic))
    {
        HIE_tdstSuperObject *hPlatformSO = DNM_M_hDynamicsGetPlatformSO(p_stDynamic);
        POS_tdxHandleToPosition hGlobal = HIE_fn_hGetSuperObjectGlobalMatrix(hPlatformSO);
        MTH_tdxReal xPlatformZ = MTH3D_M_xGetZofVector(
            POS_fn_p_stGetTranslationVector(hGlobal));
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, MTH_M_xSub(xValue, xPlatformZ));
    }
    else
    {
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, xValue);
    }
}
