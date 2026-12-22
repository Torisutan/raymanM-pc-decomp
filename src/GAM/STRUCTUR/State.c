#include "GAM/STRUCTUR/State.h"

tdxHandleToState __cdecl fn_hGetTargetStateInTransition(tdxHandleToTransition h_Transition);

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
