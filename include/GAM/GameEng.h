#if !defined(__GAMEENG_H__)
#define __GAMEENG_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "GAM/Header.h"
#include "SPO/HieHand.h"
#include "acp_base.h"
#include "MTH/MTH_flt.h"

#if defined(__cplusplus)
extern "C"
{
#endif

EXTERN HIE_tdxHandleToSuperObject gp_stActualWorld;

EXTERN HIE_tdxHandleToSuperObject gp_stDynamicWorld;
EXTERN HIE_tdxHandleToSuperObject SECT_hFatherSector;
EXTERN HIE_tdxHandleToSuperObject gp_stInactiveDynamicWorld;

EXTERN unsigned char g_ucIsEdInGhostMode;
EXTERN struct GLI_tdstLight_ *gp_stLight;

EXTERN HIE_tdxHandleToSuperObject g_a_hSOCurrentMainSector[4];
EXTERN HIE_tdxHandleToSuperObject g_hSOPreviousMainSector;

void fn_vDisplayAll();
void fn_vBuildWorldTree();
void fn_vEngine();

extern CPA_EXPORT void fn_vReputCharacterSuperObjectAtTheWorld(HIE_tdxHandleToSuperObject h_SupObject);
extern CPA_EXPORT void fn_vDestructAllFatherSonLinks(void);
extern CPA_EXPORT ACP_tdxBool fn_bMoveCharacterAtPosition(HIE_tdxHandleToSuperObject _hCharacter,MTH_tdxReal _xX,MTH_tdxReal _xY,MTH_tdxReal _xZ);
extern CPA_EXPORT ACP_tdxBool GAM_fn_bIsPersoUnderWater(HIE_tdxHandleToSuperObject _hCharacter);
extern CPA_EXPORT void GAM_fn_vMoveCharacterOneAtCharacterTwoPosition(HIE_tdxHandleToSuperObject _hCharacterOne,HIE_tdxHandleToSuperObject _hCharacterTwo);

extern CPA_EXPORT void fn_vTreatCameraHierarchy(HIE_tdxHandleToSuperObject hSuperObj,ACP_tdxBool bForcedActivity);

extern CPA_EXPORT long GAM_fn_lGetNbPersoActive();
extern CPA_EXPORT unsigned char GAM_fn_bIsCharacterActive(HIE_tdxHandleToSuperObject hSuperObj);

#if defined(USE_PROFILER)
extern void GAM_fn_vShowRasters();
#endif

#if defined(ACTIVE_EDITOR)
extern CPA_EXPORT void GAM_fn_vFillHierarchyBeforeEditor(void);
extern CPA_EXPORT void GAM_fn_vFillHierarchyAfterEditor(void);
#endif

#if defined(__cplusplus)
}
#endif

#endif
