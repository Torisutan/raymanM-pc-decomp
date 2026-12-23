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

#define C_TRANSPARENCY_ZONE_MIN     70
#define C_TRANSPARENCY_ZONE_MAX     80
#define C_TOOFARLIMIT_INIT          70

ACP_tdxBool   __cdecl fn_bIsInFix(struct tdstEngineObject_ *p_stObject);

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

void fn_vSetHitPointsToInitValue(tdstEngineObject* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPoints = _p_stObject->h_StandardGame->ucSaveHitPoints;
}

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

unsigned char __cdecl fn_ucStdGameCheckValidity(struct HIE_tdstSuperObject_ *_h_SprObj)
{
    if (M_GetMSHandle(_h_SprObj, StandardGame))
        return (TRUE);
    return (FALSE);
}
