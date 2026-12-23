#include "CPA_std.h"
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "GAM/Actions/3dData.h"
#include "GAM/PlayAnim.h"

extern char *gp_DEMO_AllocatedMemory;
extern char *gp_DEMO_CurrentPosInMemory;
extern unsigned long g_ulDEMO_StartDEMO_EngineTimerCount;
extern int g_iNbFramesToWaitBeforePlaying;
extern unsigned short g_DEMO_KeybTest;
extern unsigned short DAT_00626352;
extern long DAT_00626330;
extern long DAT_00626334;
extern struct DEMO_tdstSOList_ *g_hDemoSOList;
extern int g_bTestInputDuringDemo;
extern char g_szMapNameToLoadWhenDemoFinished[20];
extern void fn_vChangeEngineMode(tdeEngineMode eNewMode);

typedef struct DEMO_tdstSOElement_
{
    struct DEMO_tdstSOElement_ *hNextBrother;
    HIE_tdstSuperObject *hCharacterSupObject;
} DEMO_tdstSOElement;

struct DEMO_tdstSOList_
{
    DEMO_tdstSOElement *hFirstElement;
};

short fn_sCompressNumber(float xValue)
{
    char szBuffer[80];
    unsigned int ulValue;
    unsigned int sign_bit;
    int expf;
    unsigned int mantissa;

    ulValue = *(unsigned int *)&xValue;
    sign_bit = ulValue & 0x80000000;
    mantissa = ulValue & 0x7FFFFF;
    expf = (ulValue >> 23) & 0xFF;
    if (expf != 0)
    {
        expf -= 0x7F;
        if (expf < -15)
        {
            sprintf(szBuffer, "float abs val too small to be compressed %f -> 0\n", xValue);
            expf = -15;
            mantissa = 1;
        }
        else if (expf > 16)
        {
            expf = 16;
            mantissa = 0x3FF;
        }
        expf += 15;
        expf <<= 10;
    }
    ulValue = (mantissa >> 13);
    ulValue |= (sign_bit >> 16);
    ulValue |= expf;
    return (short)ulValue;
}

void fn_vDecompressVector(MTH3D_tdstVector *_p_stVector, signed char *_p_cCompressedVector, MTH3D_tdstVector *_p_stPreviousVector)
{
    _p_stVector->xX = _p_stPreviousVector->xX + _p_cCompressedVector[0] / 128.0f;
    _p_stVector->xY = _p_stPreviousVector->xY + _p_cCompressedVector[1] / 128.0f;
    _p_stVector->xZ = _p_stPreviousVector->xZ + _p_cCompressedVector[2] / 128.0f;
}

void DEMO_fn_vPrepareForReadNow(void)
{
    gp_DEMO_CurrentPosInMemory = gp_DEMO_AllocatedMemory;
    DAT_00626330 = 0;
    DAT_00626334 = 0;
    g_ulDEMO_StartDEMO_EngineTimerCount = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

void DEMO_fn_vPrepareForRead(int _iNbFramesToWait)
{
    g_DEMO_KeybTest = 2;
    if (_iNbFramesToWait == 0)
        DEMO_fn_vPrepareForReadNow();
    else
        g_iNbFramesToWaitBeforePlaying = _iNbFramesToWait;
}

void FUN_00439E60(void)
{
    DAT_00626352 = 0;
    fn_vChangeEngineMode(2);
}

void DEMO_fn_vSetTestInputDuringDemo(int _bTestInput)
{
    g_bTestInputDuringDemo = _bTestInput;
}

void DEMO_fn_vSetMapToLoadWhenDemoFinished(char *_szMapName)
{
    strncpy(g_szMapNameToLoadWhenDemoFinished, _szMapName, 20);
    g_szMapNameToLoadWhenDemoFinished[19] = 0;
}

void DEMO_fn_vReadAndChangeActivationDesactivation(HIE_tdstSuperObject *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    tdstEngineObject *p_stObj;
    unsigned char ucChannelNumber;
    HIE_tdstSuperObject *hChannelSO;

    wSO_Number = 0;
    Demo_Flag = 0;
    if (g_DEMO_KeybTest == 2)
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        p_stObj = (tdstEngineObject *)hSO->hLinkedObject.p_stCharacter;
        if ((Demo_Flag & 0x100) == 0x100)
        {
            p_stObj->h_StandardGame->ucMiscFlags |= 4;
            PLA_fn_bDoAnimPlayerForCharacter(hSO, 0, 0);
        }
        if ((Demo_Flag & 0x200) == 0x200)
        {
            p_stObj->h_StandardGame->ucMiscFlags &= ~4;
            PLA_fn_vDesInitAllChildOfCharacter(hSO, p_stObj);
        }
        if ((Demo_Flag & 0x400) == 0x400)
        {
            memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hChannelSO = ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels ? ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
            if (hChannelSO)
                hChannelSO->ulFlags &= ~0x83;
        }
        if ((Demo_Flag & 0x800) == 0x800)
        {
            memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hChannelSO = ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels ? ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
            if (hChannelSO)
                hChannelSO->ulFlags |= 0x83;
        }
    }
}

DEMO_tdstSOElement *DEMO_p_stFindSO(HIE_tdstSuperObject *hSO)
{
    DEMO_tdstSOElement *p_stElement;

    for (p_stElement = g_hDemoSOList->hFirstElement; p_stElement != NULL; p_stElement = p_stElement->hNextBrother)
    {
        if (p_stElement->hCharacterSupObject == hSO)
            return p_stElement;
    }
    return NULL;
}

void FUN_0043B4F0(void)
{
    g_DEMO_KeybTest = 0;
    if (DAT_00626352 == 1)
        FUN_00439E60();
}

void FUN_0043B510(void)
{
    g_hDemoSOList = 0;
}

void DEMO_fn_vDesInitGame(void)
{
    FUN_0043B510();
}
