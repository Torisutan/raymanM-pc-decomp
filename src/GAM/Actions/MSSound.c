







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
#include "SND/sndspace.h"

void __cdecl fn_vMSSoundSavedValueSAI(MS_tdxHandleToMSSound h_MSSound);



void __cdecl fn_vMSSoundAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_MSSound = fn_h_MSSoundRealAlloc();
    fn_vMSSoundInitValueSAI(p_stObject->h_MSSound);
}


MS_tdxHandleToMSSound __cdecl fn_h_MSSoundRealAlloc(void)
{
    MS_tdxHandleToMSSound h_MSSound;

    h_MSSound = (MS_tdxHandleToMSSound)M_p_GameMallocInHLM(fn_ulMSSoundSizeOf());
    SND_fn_vGetDefaultRollOff(&h_MSSound->stRollOff);
    h_MSSound->hMechaCharacter = NULL;

    return(h_MSSound);
}


void __cdecl fn_vMSSoundDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    (void)eObjectInit;
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);
}


void __cdecl fn_vMSSoundCopyClone(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc)
{
    memcpy(p_stObjectDest->h_MSSound,
           p_stObjectSrc->h_MSSound,
           fn_ulMSSoundSizeOf());
}


void __cdecl fn_vMSSoundFree(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_vMSSoundFreeInitValueSAI(p_stObject->h_MSSound);
    M_GameFreeInHLM(p_stObject->h_MSSound);
}


void __cdecl fn_vMSSoundInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
        break;
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
        fn_vMSSoundInitValueSAI(p_stObject->h_MSSound);
        fn_vMSSoundSavedValueSAI(p_stObject->h_MSSound);
        p_stObject->h_MSSound->hMechaCharacter = NULL;
        break;
    case OTI_PlayerDead:
        break;
    default:
        break;
    }
}


void fn_vMSSoundSetMechaCharacter(MS_tdxHandleToMSSound h_MSSound, struct HIE_tdstSuperObject_ *hMechaCharacter)
{
    h_MSSound->hMechaCharacter = hMechaCharacter;
}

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


unsigned long fn_ulMSSoundSizeOf()
{
    return(sizeof(struct tdstMSSound_));
}


void __cdecl fn_vMSSoundSavedValueSAI(MS_tdxHandleToMSSound h_MSSound)
{
}


SndReal fn_xMSSoundGetSaturationDistance(MS_tdxHandleToMSSound h_MSSound)
{
    return h_MSSound->stRollOff.rDistSatur;
}

SndReal fn_xMSSoundGetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound)
{
    return h_MSSound->stRollOff.rDistBackGround;
}

HIE_tdstSuperObject *fn_hMSSoundGetMechaCharacter(MS_tdxHandleToMSSound h_MSSound)
{
    return h_MSSound->hMechaCharacter;
}


void fn_vMSSoundSetSaturationDistance(MS_tdxHandleToMSSound h_MSSound, SndReal _xSaturationDistance)
{
    h_MSSound->stRollOff.rDistSatur = _xSaturationDistance;
}

void fn_vMSSoundSetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound, SndReal _xBackGroundDistance)
{
    h_MSSound->stRollOff.rDistBackGround = _xBackGroundDistance;
}
