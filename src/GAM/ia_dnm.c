#include "GAM.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/3dData.h"
#include "GAM/STRUCTUR/State.h"
#include "AI.h"
#include "AI/CFast.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "MTH/MTH3D.h"
#include "MEC/dnmcame.h"
#include "GMT/GmtFunct.h"
#include "GLI/VisuSet.h"
#include "PO/POProto.h"
#include "IPO/IPOFunct.h"
#include "POS.h"
#include "GLI.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/DNMRepor.h"

#include "MEC/DNMSurSt.h"

#include "MEC/dnmdynam.h"
#include "HIE/HieSpObj.h"

#include "GAM/PlayAnim/PlayAnim.h"

#include "GAM/ia_dnm.h"
#include "MEC/MecBase.h"

#include "GLI/Material.h"
#include "INT/IntersGO.h"
#include "GEO/GeoObj.h"

/* 0x00441E80 */
void __cdecl fn_vSuperObjectSetLastCollidedCharacter(HIE_tdstSuperObject *hCharacter,
                                                     HIE_tdstSuperObject *_h_LastCollidedCharacter)
{
    DNM_tdstReport   *p_stDynamReport;
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics *p_stDynamics;

    if ((h_Dynam = M_GetMSHandle(hCharacter,Dynam)) == NULL )
        return;

    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    p_stDynamReport = DNM_M_p_stDynamicsGetReport(p_stDynamics);
    if (!p_stDynamReport)
        return;

    DNM_M_p_stObstacleSetObject(DNM_M_p_stReportGetCharacter(p_stDynamReport),_h_LastCollidedCharacter);

    if (!_h_LastCollidedCharacter)
        DNM_M_ulReportSetSurfaceState (p_stDynamReport, (DNM_M_ulReportGetSurfaceState(p_stDynamReport) & ~C_WOT_ulMobile));
}

/* 0x00441EC0 */
HIE_tdstSuperObject *fn_hSuperObjectGetLastCollidedCharacter(HIE_tdstSuperObject *hCharacter) {
	DNM_tdstReport * p_stDynamReport;
	MS_tdxHandleToDynam h_Dynam;
	DNM_tdstDynamics *p_stDynamics;
	HIE_tdstSuperObject *p_stObjectCollided;

	if((h_Dynam = M_GetMSHandle(hCharacter,Dynam)) == NULL )
		return NULL;

	if((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
		return NULL;

	p_stDynamReport = DNM_M_p_stDynamicsGetReport(p_stDynamics);
	if (!p_stDynamReport)
		return NULL;

	p_stObjectCollided=DNM_M_p_stObstacleGetObject(DNM_M_p_stReportGetCharacter(p_stDynamReport));

	while (p_stObjectCollided && (HIE_fn_ulGetSuperObjectType(p_stObjectCollided) != HIE_C_ulActor)) {

		p_stObjectCollided = HIE_fn_hGetSuperObjectFather(p_stObjectCollided);
	}

	if (p_stObjectCollided && !M_GetMSHandle(p_stObjectCollided,StandardGame)) {
		p_stObjectCollided = NULL;
		DNM_M_p_stObstacleSetObject(DNM_M_p_stReportGetCharacter(p_stDynamReport),NULL);
	}

	return p_stObjectCollided;
}

void InitArrayOfDynamicFunction(DNM_tdstDynamics* (**p_fnDynamicFunction)(DNM_tdstDynamics*, HIE_tdstSuperObject*, DNM_tdstParsingDatas*, void*, float))
{
    p_fnDynamicFunction[0] = DNM_p_stDynamicsCameraMechanics;
    p_fnDynamicFunction[1] = MEC_p_stDynamicsBaseMechanics;
}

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

extern void FUN_004E8510(void);
extern void fn_vInitDistanceAct(void);
extern void fn_vInitRecherchePerso(void);

void __cdecl fn_vMakeCharacterThink(HIE_tdstSuperObject *p_stSuperObj)
{
    AI_tdstMind         *p_stMind;
    MS_tdxHandleToBrain  h_Brain;

    fn_v3dDataUpdateBrainCounter(p_stSuperObj);

    if (!fn_b3dDataCanComputeBrain(p_stSuperObj))
        return;
    if ((h_Brain = M_GetMSHandle(p_stSuperObj, Brain)) == NULL)
        return;
    if ((p_stMind = M_pstGetMindOfBrain(h_Brain)) == NULL)
        return;

    fn_v3dDataUpdateMainBrainCounter(M_GetMSHandle(p_stSuperObj, 3dData));
    gcGlobAleat = (char)fn_uw3dDataGetMainBrainCounter(M_GetMSHandle(p_stSuperObj, 3dData));

    FUN_004E8510();
    fn_vInitDistanceAct();
    fn_vInitRecherchePerso();

    if (!fn_bDoReflexPerso(p_stSuperObj))
    {

        if ((h_Brain = M_GetMSHandle(p_stSuperObj, Brain)) != NULL)
            if ((p_stMind = M_pstGetMindOfBrain(h_Brain)) != NULL)
                fn_bDoIntelligencePerso(p_stSuperObj);
    }
}

/* 0x00442050 */
void __cdecl fn_vMakeCharacterMechanicallyReact(HIE_tdstSuperObject *p_stSuperObj)
{
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics *p_stDynamics;
    void *h_IdentityCard;

    if ((h_Dynam = M_GetMSHandle(p_stSuperObj, Dynam)) == NULL)
        return;
    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    h_IdentityCard = fn_h_GetCurrentDNMIdCard(p_stSuperObj);

    if (DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != h_IdentityCard)
        DNM_fn_vChangeIdCard(p_stDynamics, h_IdentityCard);

    if (h_IdentityCard != NULL)
    {
        g_a_pfnDynamicFunction[DNM_fn_eIdentityCardGetType(h_IdentityCard)]
        (
            p_stDynamics,
            p_stSuperObj,
            fn_p_stDynamGetParsingDatas(M_GetMSHandle(p_stSuperObj, Dynam)),
            h_IdentityCard,
            M_xGetUsefulDeltaTimeInSeconds(g_stEngineStructure.stEngineTimer)
        );

        if (DNM_M_bDynamicsIsCollisionReport(p_stDynamics)) DNM_M_ReportStateTranslate(DNM_M_p_stDynamicsGetReport(p_stDynamics));
        fn_vDynamSetUsedMechanics(h_Dynam, DNM_fn_eIdentityCardGetType(h_IdentityCard));
    }
}

char gcGlobAleat = 0;
