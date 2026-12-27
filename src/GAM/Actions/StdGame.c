
















#include <stddef.h>

#include "GAM.h"
#include "ERM/CpaError.h"
#include "SAI/SAI.h"
#include "GAM/PlayAnim.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "GAM/InitEnum.h"
#include "GAM/Always.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Actions/SectInfo.h"
#include <string.h>

#include "GAM/Actions/3dData.h"
#include "GAM/MainChar.h"


#define C_TRANSPARENCY_ZONE_MIN     70
#define C_TRANSPARENCY_ZONE_MAX     80
#define C_TOOFARLIMIT_INIT          70








ACP_tdxBool   __cdecl fn_bIsInFix(struct tdstEngineObject_ *p_stObject);



unsigned long fn_ulStdGameSizeOf()
{
    return(sizeof(struct tdstStandardGame_));
}

/* 0x0042F3F0 */
void __cdecl fn_vStdGameAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_StandardGame!=NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_StandardGame = fn_h_StdGameRealAlloc();
    fn_vStdGameInitValueSAI(p_stObject->h_StandardGame);
}


void __cdecl fn_vStdGamePlayerFreeInitValueSAI(MS_tdxHandleToStandardGame h_StdGame);


void __cdecl fn_vStdGamePlayerSavedValueSAI(MS_tdxHandleToStandardGame h_StdGame);


MS_tdxHandleToStandardGame __cdecl fn_h_StdGameRealAlloc(void)
{
    MS_tdxHandleToStandardGame h_StdGame;

    h_StdGame = (MS_tdxHandleToStandardGame)M_p_GameMallocInHLM(fn_ulStdGameSizeOf());
    fn_vStandardGameSetAICustomBits(h_StdGame,0);
    fn_vStandardGameSetTransparencyZoneMin(h_StdGame,C_TRANSPARENCY_ZONE_MIN);
    fn_vStandardGameSetTransparencyZoneMax(h_StdGame,C_TRANSPARENCY_ZONE_MAX);
    fn_vStandardGameSetIsDesactivateAtAll(h_StdGame,0);
    fn_vStandardGameSetIsActivable(h_StdGame,1);
    fn_vStandardGameSetHitPoints(h_StdGame,0);
    fn_vStandardGameSetHitPointsMax(h_StdGame,0);
    fn_vStandardGameSetTooFarLimit(h_StdGame,C_TOOFARLIMIT_INIT);
    fn_vStandardGameSetInitFlagWhenOutOfZone(h_StdGame,5);
    fn_vStandardGameSetInitFlagWhenDeadOrTaken(h_StdGame,2);
    return(h_StdGame);
}


void fn_vStdGameFree(tdstEngineObject* p_stObject)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_StandardGame) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    fn_vStdGameFreeInitValueSAI(p_stObject->h_StandardGame);
    if (p_stObject == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->hLinkedObject.p_stCharacter)
        fn_vStdGamePlayerFreeInitValueSAI(p_stObject->h_StandardGame);
}

/* 0x0042F540 */
void __cdecl fn_vStdGameInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    struct MTH3D_tdstVector_ hPosition;
    POS_tdstCompletePosition *hMatrix;
    ACP_tdxBool bIsAnAlways;

    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_StandardGame==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_vStandardGameSetLastTrame(p_stObject->h_StandardGame,0);

    bIsAnAlways = (ACP_tdxBool)fn_ucIsAnAlwaysObject(p_stObject);

    if (eObjectInit == OTI_ReinitTheMap || eObjectInit == OTI_PlayerDead ||
        (eObjectInit == OTI_MapLoaded && fn_bIsInFix(p_stObject)))
        {
        p_stObject->h_StandardGame->ulCustomBits = p_stObject->h_StandardGame->ulSaveCustomBits;
        p_stObject->h_StandardGame->ulAICustomBits = p_stObject->h_StandardGame->ulSaveAICustomBits;
    }

    switch (eObjectInit)
    {
    case OTI_ReinitTheMap:
        if (!fn_ucIsAnAlwaysModel(p_stObject))
        {
            fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame, 0);
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix, &hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject), &hPosition);
        }
        break;
    case OTI_AlwaysCreated:
        if (!fn_ucIsAnAlwaysModel(p_stObject))
        {
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix, &hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject), &hPosition);
        }
        break;
    case OTI_PlayerDead:
        if (!fn_ucIsAnAlwaysModel(p_stObject) &&
            (!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame) ||
             fn_bf1StandardGameGetIsActivable(p_stObject->h_StandardGame)))
        {
            fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame, 0);
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix, &hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject), &hPosition);
        }
        break;
    case OTI_LoadSavedGame:
        if (!fn_ucIsAnAlwaysModel(p_stObject))
        {
            if (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == OI_NeverBackWhenTaken)
            {
                fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,
                    (unsigned char)(!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame)));
            }
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix, &hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject), &hPosition);
        }
        break;
    case OTI_MapLoaded:
        fn_vStdGameSavedValueSAI(p_stObject->h_StandardGame);
        fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);

        if (fn_ulStandardGameGetCustomBits(p_stObject->h_StandardGame) & GAM_C_CustBitRayman)
            fn_vStdGamePlayerSavedValueSAI(p_stObject->h_StandardGame);

    case OTI_WhenGameStart:
        if (!fn_bIsAllSecondPassDone(p_stObject->h_StandardGame))
            fn_vStdGameInitValueSAI(p_stObject->h_StandardGame);
        break;
    }

    {
        MS_tdxHandleToStandardGame h_StdGame = p_stObject->h_StandardGame;


        if (fn_ulStandardGameGetCustomBits(h_StdGame) & GAM_C_CustBitRayman)
        {

            if (eObjectInit == OTI_WhenGameStart)
            {
                h_StdGame->ucHitPoints = h_StdGame->ucSaveHitPoints;
            }
        }
        else
        {
            if (eObjectInit == OTI_ReinitTheMap || eObjectInit == OTI_PlayerDead || eObjectInit == OTI_WhenGameStart)
                h_StdGame->ucHitPoints = h_StdGame->ucSaveHitPoints;
        }

        if (eObjectInit == OTI_ReinitTheMap || eObjectInit == OTI_MapLoaded)
        {
            h_StdGame->ucMiscFlags = (unsigned char)((h_StdGame->ucMiscFlags & ~GAM_C_SavedMiscFlags) | h_StdGame->ucSaveMiscFlags);
        }
    }
}

/* 0x0042F770 */
void __cdecl fn_vStdGameDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_StandardGame==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        p_stObject->h_StandardGame->ucMiscFlags &= (unsigned char)~GAM_C_Activable;
        break;
    default:
        break;
    }
}








void __cdecl fn_vStdGameInitValueSAI(MS_tdxHandleToStandardGame h_StdGame)
{
    h_StdGame->ucSaveHitPoints    = h_StdGame->ucHitPoints;
    h_StdGame->ucSaveHitPointsMax = h_StdGame->ucHitPointsMax;
    h_StdGame->ucSaveMiscFlags    = (unsigned char)(h_StdGame->ucMiscFlags & GAM_C_SavedMiscFlags);
    h_StdGame->ulSaveCustomBits   = h_StdGame->ulCustomBits;
    h_StdGame->ulSaveAICustomBits = h_StdGame->ulAICustomBits;
}

/* 0x0042F820 */
void __cdecl fn_vStdGameSavedValueSAI(MS_tdxHandleToStandardGame h_StdGame)
{

    if (h_StdGame->eInitFlagWhenDeadOrTaken == 5) {
        SAI_fn_bInsertBoolInTable(&h_StdGame->ucMiscFlags, 1, (SAI_tdeFlags)0x200);
    }
}






void __cdecl fn_vStdGamePlayerSavedValueSAI(MS_tdxHandleToStandardGame h_StdGame)
{
    SAI_fn_bInsertCharInTable((void *)&h_StdGame->ucHitPoints, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bInsertCharInTable((void *)&h_StdGame->ucHitPointsMax, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bInsertCharInTable((void *)&h_StdGame->ucHitPointsMaxMax, SAI_ePlayerSaveCurrentValue);
}

/* 0x0042F880 */
void __cdecl fn_vStdGameFreeInitValueSAI(MS_tdxHandleToStandardGame h_StdGame)
{

    if (h_StdGame->eInitFlagWhenDeadOrTaken == 5) {
        SAI_fn_bRemoveValueFromTable(&h_StdGame->ucMiscFlags, (SAI_tdeFlags)0x200);
    }
}



void __cdecl fn_vStdGamePlayerFreeInitValueSAI(MS_tdxHandleToStandardGame h_StdGame)
{
    SAI_fn_bRemoveValueFromTable((void *)&h_StdGame->ucHitPoints, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bRemoveValueFromTable((void *)&h_StdGame->ucHitPointsMax, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bRemoveValueFromTable((void *)&h_StdGame->ucHitPointsMaxMax, SAI_ePlayerSaveCurrentValue);
}

/* 0x0042F8E0 */
void fn_vSetHitPointsToInitValue(tdstEngineObject* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPoints = _p_stObject->h_StandardGame->ucSaveHitPoints;
}

/* 0x0042F8F0 */
void fn_vSetHitPointsMaxToInitValue(tdstEngineObject* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _p_stObject->h_StandardGame->ucSaveHitPointsMax;
}

/* 0x0042F900 */
void __cdecl fn_vStdGameCopyClone(struct tdstEngineObject_ *_p_stObjectDest,
                                  struct tdstEngineObject_ *_p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_StandardGame, _p_stObjectSrc->h_StandardGame,
           fn_ulStdGameSizeOf());
}


/* 0x0042F930 */
struct HIE_tdstSuperObject_ *__cdecl fn_h_StandardGameGetSuperObject(
    MS_tdxHandleToStandardGame h_StdGame)
{
    return h_StdGame ? h_StdGame->h_SuperObject : NULL;
}


/* 0x0042F940 */
void fn_vStandardGameSetSuperObject(struct tdstStandardGame_* h_StdGame, struct HIE_tdstSuperObject_* h_SuperObject)
{
    h_StdGame->h_SuperObject = h_SuperObject;
    if (h_SuperObject != NULL)
    {
        h_SuperObject->hLinkedObject.p_stCharacter->h_3dData->p_stGLIObjectAbsoluteMatrix = h_SuperObject->hGlobalMatrix;
    }
}


/* 0x0042F960 */
unsigned long __cdecl fn_ulStandardGameGetCustomBitsSO(struct HIE_tdstSuperObject_ *hSupObj)
{
    return fn_ulStandardGameGetCustomBits(M_GetMSHandle(hSupObj,StandardGame));
}


/* 0x0042F970 */
void __cdecl fn_vStandardGameSetCustomBitsSO(struct HIE_tdstSuperObject_ *hSupObj, unsigned long ulCustomBits)
{
    fn_vStandardGameSetCustomBits(M_GetMSHandle(hSupObj,StandardGame),ulCustomBits);
}


/* 0x0042F990 */
ACP_tdxBool __cdecl fn_bStandardGameIsAPlatform(struct HIE_tdstSuperObject_ *hSupObj)
{
    return (ACP_tdxBool) (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hSupObj,StandardGame))==C_ucPlatFormType_StandardPlatForm);
}


/* 0x0042F9B0 */
unsigned char __cdecl fn_ucStandardGameGetTransparencyZoneMinSO(struct HIE_tdstSuperObject_ *hSupObj)
{
    register MS_tdxHandleToStandardGame hStdGame = M_GetMSHandle(hSupObj,StandardGame);
    return (unsigned char)(hStdGame ? fn_ucStandardGameGetTransparencyZoneMin(hStdGame) : C_TRANSPARENCY_ZONE_MIN);
}

/* 0x0042F9D0 */
unsigned char __cdecl fn_ucStandardGameGetTransparencyZoneMaxSO(struct HIE_tdstSuperObject_ *hSupObj)
{
    register MS_tdxHandleToStandardGame hStdGame = M_GetMSHandle(hSupObj,StandardGame);
    return (unsigned char)(hStdGame ? fn_ucStandardGameGetTransparencyZoneMax(hStdGame) : C_TRANSPARENCY_ZONE_MAX);
}


/* 0x0042F9F0 */
float fn_xStandardGameGetCustomFloatSO(HIE_tdstSuperObject* _hSO, long _lIndex)
{
    tdstEngineObject* p_stObject;
    float* p_xCustomFloat;
    struct tdstStandardGame_* p_stStandardGame;
    float xValue;
    if ((_lIndex < 2) && (_lIndex >= 0))

    { p_stObject = _hSO->hLinkedObject.p_stCharacter; p_stStandardGame = p_stObject->h_StandardGame; p_xCustomFloat = &p_stStandardGame->a_xCustomFloats[_lIndex]; xValue = *p_xCustomFloat; }

    else xValue = 0.0f; return xValue;
}

/* 0x0042FA20 */
void fn_vStandardGameSetCustomFloatSO(HIE_tdstSuperObject* _hSO, long _lIndex, float _xValue)
{
    tdstEngineObject* p_stObject;
    struct tdstStandardGame_* p_stStandardGame;
    if ((_lIndex < 2) && (_lIndex >= 0))
    {
        float* p_xCustomFloat;
        p_stStandardGame = _hSO->hLinkedObject.p_stCharacter->h_StandardGame; p_xCustomFloat = &p_stStandardGame->a_xCustomFloats[_lIndex]; *p_xCustomFloat = _xValue;
    }
}


int fn_lStandardGameGetCustomLongSO(HIE_tdstSuperObject* _hSO, long _lIndex)
{
    if ((_lIndex < 2) && (_lIndex >= 0))
        return _hSO->hLinkedObject.p_stCharacter->h_StandardGame->a_lCustomLongs[_lIndex];
    return 0;
}

/* 0x0042FA60 */
void fn_vStandardGameSetCustomLongSO(HIE_tdstSuperObject* _hSO, long _lIndex, int _lValue)
{
    tdstEngineObject* p_stObject;
    struct tdstStandardGame_* p_stStandardGame;
    if ((_lIndex < 2) && (_lIndex >= 0))
    {
        int* p_lCustomLong;
        p_stStandardGame = _hSO->hLinkedObject.p_stCharacter->h_StandardGame; p_lCustomLong = &p_stStandardGame->a_lCustomLongs[_lIndex]; *p_lCustomLong = _lValue;
    }
}

/* 0x0042FA80 */
void fn_vStandardGameGetCustomVectorSO(HIE_tdstSuperObject* _hSO, long _lIndex, MTH3D_tdstVector* _p_stVec)
{
    MTH3D_tdstVector* p_stTmpVec;

    if (_lIndex < 2 && _lIndex >= 0 && _p_stVec)
    {
        p_stTmpVec = &_hSO->hLinkedObject.p_stCharacter->h_StandardGame->a_stCustomVectors[_lIndex];
        MTH3D_M_vCopyVector(_p_stVec, p_stTmpVec);
    }
}

/* 0x0042FAC0 */
void fn_vStandardGameSetCustomVectorSO(HIE_tdstSuperObject* _hSO, long _lIndex, MTH3D_tdstVector* _p_stVec)
{
    MTH3D_tdstVector* p_stTmpVec;

    if (_lIndex < 2 && _lIndex >= 0 && _p_stVec)
    {
        p_stTmpVec = &_hSO->hLinkedObject.p_stCharacter->h_StandardGame->a_stCustomVectors[_lIndex];
        MTH3D_M_vCopyVector(p_stTmpVec, _p_stVec);
    }
}


unsigned char __cdecl fn_ucStdGameCheckValidity(struct HIE_tdstSuperObject_ *_h_SprObj)
{
    if (M_GetMSHandle(_h_SprObj, StandardGame))
        return (TRUE);
    return (FALSE);
}
