#include "CPA_std.h"
#include "GAM/STRUCTUR/State.h"

void fn_vSetAnimInState(tdstState* h_State, tdstAnim3d* p_stAnim)
{
    h_State->p_stAnim = p_stAnim;
}

void fn_vSetNextStateInState(tdstState* h_State, tdstState* h_NextState)
{
    h_State->h_NextState = h_NextState;
}

void fn_vSetRepeatAnimationInState(tdstState* h_State, unsigned char ucRepeatAnimation)
{
    h_State->ucRepeatAnimation = ucRepeatAnimation;
}

signed char fn_scGetSpeedInState(tdstState* h_State)
{
    return h_State->scSpeedAnim;
}

void fn_vSetSpeedInState(tdstState* h_State, signed char scSpeedAnim)
{
    h_State->scSpeedAnim = scSpeedAnim;
}

unsigned char fn_ucGetLinkingTypeInTransition(tdstTransition* h_Transition)
{
    return h_Transition->ucLinkingType;
}
