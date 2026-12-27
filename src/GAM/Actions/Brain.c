
















































#include <stddef.h>

#include "acp_base.h"
#include "HDL/HDL.h"
#include "SPO.h"
#include "AI.h"
#include "AI/AI_Proto.h"
#include "GAM/Actions/Brain.h"
#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "GAM/Actions/StdGame.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"

#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "GAM/InitEnum.h"

















extern ACP_tdxBool  fn_bIsInFix(struct tdstEngineObject_ *p_stObject);

void __cdecl fn_vFirstInitBrain(MS_tdxHandleToBrain h_Brain);


unsigned long fn_ulBrainSizeOf()
{
    return(sizeof(struct tdstBrain_));
}


void fn_vBrainFree(struct tdstEngineObject_ *p_stObject)
{
}

/* 0x00444EF0 */
void __cdecl fn_vBrainAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Brain != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_Brain = fn_h_BrainRealAlloc();
}

/* 0x00444F60 */
MS_tdxHandleToBrain __cdecl fn_h_BrainRealAlloc(void)
{
    MS_tdxHandleToBrain h_Brain;

    h_Brain = (MS_tdxHandleToBrain)M_p_GameMallocInHLM(fn_ulBrainSizeOf());
    fn_vFirstInitBrain(h_Brain);

    return(h_Brain);
}

/* 0x00444F80 */
void __cdecl fn_vFirstInitBrain(MS_tdxHandleToBrain h_Brain)
{
    AI_tdstMind *p_stMind = fn_pstAllocMind();
    h_Brain->p_stMind = p_stMind;
    h_Brain->hLastCollidedGoThroughMaterial = GMT_C_ulInvalidHandle;
    h_Brain->bWarnMechanicsFlag = 0;
}


void fn_vBrainInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Brain == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    M_vSetLastCollidedGoThroughMaterialOfBrain(p_stObject->h_Brain, GMT_C_ulInvalidHandle);
    M_vSetWarnMechanicsFlagOfBrain(p_stObject->h_Brain, 0);

    switch (eObjectInit)
    {
    case OTI_AlwaysCreated:
        break;
    case OTI_PlayerDead:
    case OTI_ReinitTheMap:
    case OTI_LoadSavedGame:
        fn_vReinitAIWithFlags(M_pstGetMindOfBrain(p_stObject->h_Brain), eObjectInit);
        break;
    case OTI_WhenGameStart:
        p_stObject->h_Brain->bActiveDuringTransition = 0;
    case OTI_MapLoaded:
        if ((p_stObject->h_StandardGame->ucMiscFlags & GAM_C_AllSecondPassDone) == 0)
            fn_vSecondPassOfMindLoading(M_pstGetMindOfBrain(p_stObject->h_Brain),
        fn_bIsInFix(p_stObject), eObjectInit);
        else
            fn_vReinitAI(M_pstGetMindOfBrain(p_stObject->h_Brain));
        AI_fn_vInsertDsgVarInSAI(M_pstGetMindOfBrain(p_stObject->h_Brain));
        break;
    }
}

/* 0x004450A0 */
void __cdecl fn_vBrainDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Brain == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);




}

/* 0x00445110 */
void __cdecl fn_vBrainCopyClone(struct tdstEngineObject_ *p_stObjectDest,
                                   struct tdstEngineObject_ *p_stObjectSrc)
{
    AI_tdstMind *hMindSrc, *hMindDest;
    hMindSrc  = M_pstGetMindOfBrain(p_stObjectSrc->h_Brain);
    hMindDest = M_pstGetMindOfBrain(p_stObjectDest->h_Brain);
    fn_vSimulateMindAllocationFromAnotherMind(hMindSrc, hMindDest);
}

extern unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void);
extern void GLI_TEX_vKillMemoryChannel(unsigned char ucChannel);
extern void FUN_0053BE10(void);
extern void PLD_fn_vUnLoadLevel(void);
extern void HMU_fn_vSetMemoriesInFixMode(void);


void fn_vFreeLevelAllowedMemory(void)
{
    GLI_TEX_vKillMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    FUN_0053BE10();
    PLD_fn_vUnLoadLevel();
    HMU_fn_vSetMemoriesInFixMode();
}
