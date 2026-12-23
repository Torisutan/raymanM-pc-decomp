#pragma once

#include <stddef.h>
#include "MTH/MTH3D.h"
#include "GAM/GAMLst.h"
#include "cpa_expt.h"

#ifdef __cplusplus
extern "C" {
#endif

#define C_ucAllowedState      0
#define C_ucProhibitedState   1
#define C_ucStandardLink      0
#define C_ucProportionalLink  1

#include "GAM/STRUCTUR/Anim_s.h"

typedef struct tdstTransition_
{
  LST2_M_StaticElementDeclaration(tdxHandleToTransition)
  tdxHandleToState h_TargetState;
  tdxHandleToState h_StateToGo;

  unsigned char ucLinkingType;

} tdstTransition;

typedef struct tdstProhibit_
{
  LST2_M_StaticElementDeclaration(tdxHandleToProhibit)
  tdxHandleToState h_ProhibitedState;
} tdstProhibit;

typedef struct tdstState_
{

	LST2_M_StaticElementDeclaration(tdxHandleToState)

	struct tdstAnim3d_ *p_stAnim;

	LST2_M_StaticAnchorDeclaration(tdxHandleToTransition) hForTransitionArray;

	LST2_M_StaticAnchorDeclaration(tdxHandleToProhibit) hForProhibitArray;

	tdxHandleToState h_NextState;

	void *h_LinkedMechanicsIdCard;

	char *szLevelList;
	char *szAnimationSectionName;

	unsigned char ucRepeatAnimation;

	signed char scSpeedAnim;

	unsigned char ucTransitionStatusFlag;

	unsigned char ucCustomBits;

} tdstState;

void            *__cdecl fn_hGetStateMechanicsIdCard(tdxHandleToState h_State);
unsigned char    __cdecl fn_ucGetStateCustomBits(tdxHandleToState h_State);
signed char      __cdecl fn_scGetSpeedInState(tdxHandleToState h_State);
tdxHandleToState __cdecl fn_hGetStateToGoInTransition(tdxHandleToTransition h_Transition);
unsigned char    __cdecl fn_ucGetLinkingTypeInTransition(tdxHandleToTransition h_Transition);
void             __cdecl fn_vSetLinkingTypeInTransition(tdxHandleToTransition h_Transition, unsigned char ucLinkingType);
tdxHandleToState __cdecl fn_hGetNextStateInState(tdxHandleToState h_State);
tdxHandleToTransition __cdecl fn_hIfExistTransitionalWithTargetState(
    tdxHandleToState h_State, tdxHandleToState h_TargetState);
long             __cdecl fn_hIfExistProhibitedState(
    tdxHandleToState h_State, tdxHandleToState h_TargetState);

extern CPA_EXPORT struct tdstAnim3d_* fn_p_stGetAnimInState(tdxHandleToState h_State);

#ifdef __cplusplus
}
#endif
