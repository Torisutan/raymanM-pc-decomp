#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/3dData.h"
#include "GAM/STRUCTUR/State.h"
#include "AI/AI_types.h"
#include "AI/AI_globals.h"
#include "ACP/ACP_types.h"
#include "DNM/DNM.h"
#include "MTH/MTH3D.h"
#include "MEC/MEC.h"
#include "GMT/GmtFunct.h"
#include "GLI/VisuSet.h"
#include "PO/POProto.h"
#include "IPO/IPOProto.h"
#include "POS/POS_types.h"
#include "GLI/GLI_types.h"
#include "GAM/GAM_globals.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/DNMRepor.h"
#include "MEC/DNMSurSt.h"
#include "MEC/dnmdynam.h"
#include "HIE/HieSpObj.h"
#include "GAM/ia_dnm.h"
#include "MEC/MecBase.h"
#include "GLI/Material.h"
#include "INT/IntersGO.h"

/* 0x00441F40 */
void *__cdecl fn_h_GetCurrentDNMIdCard(HIE_tdstSuperObject *p_SuperObjPerso)
{
    tdxHandleToState hCurrentState =
        fn_h3dDataGetCurrentState(M_GetMSHandle(p_SuperObjPerso, 3dData));

    if (hCurrentState == NULL)
        return NULL;
    return fn_hGetStateMechanicsIdCard(hCurrentState);
}

/* 0x00441F60 */
void __cdecl fn_vTransferSpeedInformationPLA_DNM(HIE_tdstSuperObject *p_SuperObjPerso, short sLastFrame)
{
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics *p_stDynamics;
    MTH3D_tdstVector *p_MthVector;
    MTH3D_tdstMatrix *p_MthRotationMatrix;

    if ((h_Dynam = M_GetMSHandle(p_SuperObjPerso, Dynam)) == NULL)
        return;
    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    p_MthVector = PLA_fn_stGetLinearSpeedVector(p_SuperObjPerso, sLastFrame);
    p_MthRotationMatrix = PLA_fn_stGetAngularSpeedMatrix(p_SuperObjPerso, sLastFrame);

    if (p_MthVector)
    {

          DNM_M_vDynamicsSetSpeedAnim(p_stDynamics, p_MthVector);
    }

    if (p_MthRotationMatrix)
        MEC_vImposeRelativeRotation(p_stDynamics, p_MthRotationMatrix);
}
