#include "CPA_std.h"
#include <string.h>
#include "GAM.h"
#include "GAM/CINE.h"
#include "SPO/HieExt.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/ChanList.h"
#include "GAM/Micros.h"
#include "MEC.h"
#include "GAM/Actions/Brain.h"
#include "MEC/MecBase.h"
#include "SND/SND.h"
#include "AI/AI_Struc.h"
#include "AI/StrIntel.h"

extern unsigned char fn_ucChangeComportIntell(struct tdstMind_ *hMind, struct tdstComport_ *hComport);

unsigned char CINE_fn_bIsCinePlaying(CINE_tdstCine *hCine)
{
    CINE_tdstCineActor *hActor;

    for (hActor = hCine->hActorList.hFirstElementDyn; hActor != NULL; hActor = hActor->hNextBrotherDyn)
    {
        if (hActor->bPlayingAnim)
            return TRUE;
    }
    return FALSE;
}

CINE_tdstCine *CINE_fn_pFindCine(char *szName)
{
    CINE_tdstCine *hElement;

    hElement = g_stEngineStructure.stCineManager->hCineList.hFirstElementDyn;
    while (hElement != NULL)
    {
        if (_stricmp(szName, hElement->szName) == 0)
            return hElement;
        hElement = hElement->hNextBrotherDyn;
    }
    return NULL;
}

void CINE_fn_pResetCineList(void)
{
    g_stEngineStructure.stCineManager = NULL;
}

static __inline HIE_tdstSuperObject *CINE_GetChannelSupObject(MS_tdxHandleTo3dData h_3dData, unsigned short usChannel)
{
    if (h_3dData->hArrayOfChannels != NULL)
        return h_3dData->hArrayOfChannels[usChannel].hSupObject;
    return NULL;
}
extern void FUN_00442500(struct tdstIntelligence_ *p_stIntelligence, struct tdstComport_ *p_stComport);

void CINE_CheckEndCineActor(CINE_tdstCineActor *hCineActor)
{
    HIE_tdstSuperObject *hSuperObj;
    HIE_tdstSuperObject *hChild;
    struct tdstStandardGame_ *hStdGame;
    tdxHandleToSubAnimInUse hSubAnimInUse;
    MS_tdxHandleTo3dData h_Current3dData;
    tdxHandleToSubAnimInUse hNextSubAnimInUse;
    unsigned char bEnd;
    HIE_tdstSuperObject *hCharacter;
    MS_tdxHandleToDynam hDynam;
    unsigned char bSubAnimRun;
    SND_tduRefEvt stEvt;

    bEnd = FALSE;
    hCharacter = fn_h_StandardGameGetSuperObject(hCineActor->p_stActor->h_StandardGame);
    h_Current3dData = M_GetMSHandle(hCharacter, 3dData);
    if (hCineActor->bIsASubAnim)
    {
        bSubAnimRun = FALSE;
        for (hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn, hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL; hSubAnimInUse != NULL; hSubAnimInUse = hNextSubAnimInUse, hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL)
        {
            if (hSubAnimInUse == h_Current3dData->h_CurrentCineActor->hSubAnimInUse)
                bSubAnimRun = TRUE;
        }
        if (!bSubAnimRun)
        {
            h_Current3dData->h_CurrentCineActor->bPlayingAnim = FALSE;
            bEnd = TRUE;
        }
    }
    else if (h_Current3dData->ucFlagEndOfAnim && !h_Current3dData->ucRepeatAnimation)
    {
        hStdGame = M_GetMSHandle(hCharacter, StandardGame);
        h_Current3dData->h_CurrentCineActor->bPlayingAnim = FALSE;
        bEnd = TRUE;
        if (g_stEngineStructure.stCineManager->gp_stSPOHandleCamera == hCharacter)
            g_stEngineStructure.stCineManager->gp_stSPOHandleCamera = NULL;
        if (!h_Current3dData->h_CurrentCineActor->bPreviousIAState && h_Current3dData->h_CurrentCineActor->bSkipIA)
            hStdGame->ulCustomBits &= ~0x10000;
        if (!h_Current3dData->h_CurrentCineActor->bPreviousMecaState && h_Current3dData->h_CurrentCineActor->bSkipMeca)
            hStdGame->ulCustomBits &= ~0x8000;
        hStdGame->ulAICustomBits &= ~0x400000;
        if (h_Current3dData->h_CurrentCineActor->bMoveActorAtTheEnd)
        {
            hSuperObj = CINE_GetChannelSupObject(h_Current3dData, h_Current3dData->h_CurrentCineActor->usChannel);
            if (hSuperObj != NULL)
            {
                hDynam = M_GetMSHandle(hCharacter, Dynam);
                HIE_fn_vUpdateGlobalMatrix(hCharacter);
                HIE_fn_vUpdateGlobalMatrix(hSuperObj);
                *hCharacter->hGlobalMatrix = *hSuperObj->hGlobalMatrix;
                HIE_fn_vComputeNewRelativeMatrix(hCharacter);
                for (hChild = hCharacter->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
                    HIE_fn_vInvalidateHierarchy(hChild);
                HIE_fn_vRefreshHierarchy(hCharacter);
                if (hDynam != NULL)
                    MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), HIE_fn_hGetSuperObjectGlobalMatrix(hCharacter));
            }
        }
        if (h_Current3dData->h_CurrentCineActor->bChangeComportEnd && h_Current3dData->h_CurrentCineActor->p_stIntelEnd != NULL)
            FUN_00442500(M_GetMSHandle(hCharacter, Brain)->p_stMind->p_stIntelligence, h_Current3dData->h_CurrentCineActor->p_stIntelEnd);
        if (h_Current3dData->h_CurrentCineActor->bChangeReflexEnd && h_Current3dData->h_CurrentCineActor->p_stReflexBegin != NULL)
            FUN_00442500(M_GetMSHandle(hCharacter, Brain)->p_stMind->p_stReflex, h_Current3dData->h_CurrentCineActor->p_stReflexEnd);
    }
    if (bEnd)
    {
        if (h_Current3dData->h_CurrentCineActor->bUseSoundRequestEnd && h_Current3dData->h_CurrentCineActor->pSoundRequestEnd != NULL)
        {
            stEvt.pstPtr = (SND_tdstBlockEvent *)h_Current3dData->h_CurrentCineActor->pSoundRequestEnd;
            SND_fn_s32SendRequestSound((long)hCharacter, -1, g_lSoundObjectTypeAnim, stEvt, 0, 0);
        }
        if (h_Current3dData->h_CurrentCineActor->bUseMusicRequestEnd && h_Current3dData->h_CurrentCineActor->pMusicRequestEnd != NULL)
        {
            stEvt.pstPtr = (SND_tdstBlockEvent *)h_Current3dData->h_CurrentCineActor->pMusicRequestEnd;
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, stEvt, 0, 0);
        }
        if (h_Current3dData->h_CurrentCineActor->bUseVoiceRequestEnd && h_Current3dData->h_CurrentCineActor->pVoiceRequestEnd != NULL)
        {
            stEvt.pstPtr = (SND_tdstBlockEvent *)h_Current3dData->h_CurrentCineActor->pVoiceRequestEnd;
            SND_fn_s32SendRequestSound((long)hCharacter, -1, g_lSoundObjectTypeVoice, stEvt, 0, 0);
        }
        if (h_Current3dData->h_CurrentCineActor->bUseAmbianceRequestEnd && h_Current3dData->h_CurrentCineActor->pAmbianceRequestEnd != NULL)
        {
            stEvt.pstPtr = (SND_tdstBlockEvent *)h_Current3dData->h_CurrentCineActor->pSoundRequestEnd;
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAnim, stEvt, 0, 0);
        }
    }
}

void FUN_00442500(struct tdstIntelligence_ *p_stIntelligence, struct tdstComport_ *p_stComport)
{
    if (p_stIntelligence->p_stCurrentComport != p_stComport)
        fn_ucChangeComportIntell(p_stIntelligence, p_stComport);
}
