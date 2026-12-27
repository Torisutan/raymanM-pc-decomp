#include "GAM/STRUCTUR/State.h"

tdxHandleToState __cdecl fn_hGetTargetStateInTransition(tdxHandleToTransition h_Transition);

tdxHandleToState fn_hGetNextStateInState(tdxHandleToState h_State)
{
 return(h_State->h_NextState);
}

DNM_tdxHandleToMecIdentityCard fn_hGetStateMechanicsIdCard(tdxHandleToState h_State)
{
 return(h_State->h_LinkedMechanicsIdCard);
}

unsigned char fn_ucGetStateCustomBits(tdxHandleToState h_State)
{
 return(h_State->ucCustomBits);
}

tdxHandleToState fn_hGetStateToGoInTransition(tdxHandleToTransition h_Transition)
{
 return(h_Transition->h_StateToGo);
}

tdxHandleToState fn_hGetTargetStateInTransition(tdxHandleToTransition h_Transition)
{
 return(h_Transition->h_TargetState);
}

tdxHandleToTransition fn_hIfExistTransitionalWithTargetState(tdxHandleToState  h_State, tdxHandleToState h_TargetState)
{
  struct tdstTransition_ *p_stTransition;

	for (p_stTransition = LST2_M_StaticGetFirstElement(&h_State->hForTransitionArray); p_stTransition != NULL; p_stTransition = LST2_M_StaticGetNextElement(p_stTransition))
	{
		if	(fn_hGetTargetStateInTransition(p_stTransition) == h_TargetState)
		{
			return	p_stTransition;
		}
	}
	return NULL;
}

/* 0x00447FE0 */
long __cdecl fn_hIfExistProhibitedState(tdxHandleToState h_State, tdxHandleToState h_TargetState)
{
  struct tdstProhibit_ *p_stProhibit;
	int i,max;

  p_stProhibit =  (struct tdstProhibit_ *) LST2_M_StaticGetFirstElement(&h_State->hForProhibitArray);
	max=LST2_M_StaticGetNumberOfElements(&h_State->hForProhibitArray);
	i=0;
	while((p_stProhibit != NULL)&&(i<max))
  {
		if(p_stProhibit->h_ProhibitedState == h_TargetState)
		{
			return(1);
		}
    p_stProhibit =  (struct tdstProhibit_ *) LST2_M_StaticGetNextElement(p_stProhibit);
		++i;
	}

  return(0);
}

#include <string.h>
extern unsigned long FUN_00447f00(void);
extern void *HMU_fn_p_vMalloc(unsigned long ulSize, int eMode);
tdxHandleToState fn_h_TmpStateAlloc(void)
{
    tdxHandleToState h_State;
    unsigned long ulSize;

    ulSize = FUN_00447f00();
    h_State = (tdxHandleToState)HMU_fn_p_vMalloc(ulSize, 1);
    if (h_State == NULL)
        return NULL;
    memset(h_State, 0, ulSize);
    LST2_M_StaticInitAnchor(&h_State->hForTransitionArray);
    LST2_M_StaticInitAnchor(&h_State->hForProhibitArray);
    h_State->ucTransitionStatusFlag = 0;
    h_State->scSpeedAnim = 1;
    return h_State;
}

struct tdstAnim3d_ *fn_p_stGetAnimInState(tdxHandleToState h_State)
{
    return h_State->p_stAnim;
}

void fn_h_TmpStateFree(tdxHandleToState h_State)
{
    HMU_fn_vFree((void **)&h_State, 1);
}
