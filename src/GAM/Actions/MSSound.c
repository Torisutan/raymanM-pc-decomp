#define D_MSSound_StructureDefine
#include "GAM.h"
#include "SND/SND.h"
#include "SND/sound3D.h"
#include "GAM/Actions/MSSound.h"

#include "GAM/Actions/MS_Micro.h"

#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"

#define C_Sound_SAIInitFlags ((unsigned short)0x0032)

#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"

void __cdecl fn_vMSSoundInitValueSAI(MS_tdxHandleToMSSound h_MSSound);

void __cdecl fn_vMSSoundFreeInitValueSAI(MS_tdxHandleToMSSound h_MSSound);

#include "GAM/InitEnum.h"

void __cdecl fn_vMSSoundSavedValueSAI(MS_tdxHandleToMSSound h_MSSound);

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
