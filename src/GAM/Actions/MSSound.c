#define D_MSSound_StructureDefine
#include "GAM/GAM_types.h"
#include "SND/SND.h"
#include "SND/sound3D.h"
#include "GAM/Actions/MSSound.h"

#define C_Sound_SAIInitFlags ((unsigned short)0x0032)

/* 0x00443EE0 */
void __cdecl fn_vMSSoundInitValueSAI(MS_tdxHandleToMSSound h_MSSound)
{
    SAI_fn_bInsertLongInTable((void *)&h_MSSound->stRollOff.rDistSatur, C_Sound_SAIInitFlags);
    SAI_fn_bInsertLongInTable((void *)&h_MSSound->stRollOff.rDistBackGround, C_Sound_SAIInitFlags);
}

/* 0x00443F00 */
void __cdecl fn_vMSSoundFreeInitValueSAI(MS_tdxHandleToMSSound h_MSSound)
{
    SAI_fn_bRemoveValueFromTable((void *)&h_MSSound->stRollOff.rDistSatur, C_Sound_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&h_MSSound->stRollOff.rDistBackGround, C_Sound_SAIInitFlags);
}
