#include "CPA_std.h"
#include "GAM/STRUCTUR/State.h"

unsigned long FUN_00447f00(void)
{
    return sizeof(tdstState);
}

/* 0x00447F10 */
void fn_vSetAnimInState(tdstState* h_State, tdstAnim3d* p_stAnim)
{
    h_State->p_stAnim = p_stAnim;
}

/* 0x00447F30 */
void fn_vSetNextStateInState(tdstState* h_State, tdstState* h_NextState)
{
    h_State->h_NextState = h_NextState;
}

/* 0x00447F40 */
void fn_vSetRepeatAnimationInState(tdstState* h_State, unsigned char ucRepeatAnimation)
{
    h_State->ucRepeatAnimation = ucRepeatAnimation;
}

/* 0x00447F50 */
signed char fn_scGetSpeedInState(tdstState* h_State)
{
    return h_State->scSpeedAnim;
}

/* 0x00447F60 */
void fn_vSetSpeedInState(tdstState* h_State, signed char scSpeedAnim)
{
    h_State->scSpeedAnim = scSpeedAnim;
}

/* 0x00447FA0 */
unsigned char fn_ucGetLinkingTypeInTransition(tdstTransition* h_Transition)
{
    return h_Transition->ucLinkingType;
}
