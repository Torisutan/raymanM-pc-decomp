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
extern int g_bTestInputDuringDemo;
extern char g_szMapNameToLoadWhenDemoFinished[20];
extern void fn_vChangeEngineMode(tdeEngineMode eNewMode);

typedef struct tdstDemoCompressedTransform_
{
    unsigned short uwType;
    short a_sCoef[20];
} tdstDemoCompressedTransform;

typedef struct tdstDemoSOList_ *DEMO_tdxHandleToDemoSOElement;
LST2_M_StaticUseListOf(DEMO_tdxHandleToDemoSOElement);
typedef struct tdstDemoSOList_
{
    LST2_M_StaticElementDeclaration(DEMO_tdxHandleToDemoSOElement)
    HIE_tdstSuperObject *hCharacterSupObject;
    unsigned char ucReInit;
    unsigned char ucDeltaCounter;
    MTH3D_tdstVector _stTrs;
    tdstDemoCompressedTransform stCompressedTransform;
    short wStateNumber;
    unsigned short uwCurrentFrame;
    unsigned char ucActivate;
    unsigned char ucTransparence;
} tdstDemoSOList;

extern LST2_M_StaticAnchorDeclaration(DEMO_tdxHandleToDemoSOElement) *g_hDemoSOList;

#include "GAM/Family.h"
#include "TMR/TMR.h"
#include "TMR/Timer.h"
extern int g_bAnimConstantSpeed;
extern HIE_tdstSuperObject* fn_p_stDemoAllocateAlways(int otObjectModelType, HIE_tdstSuperObject* p_stFatherSuperObject, HIE_tdstSuperObject* _hGenerator, unsigned short uwAction, MAT_tdstTransformation* p_stMatrix, short wAlwaysNumber);
extern char *g_aRemindedMoveModule[];
extern int g_iNbMoveModule;
extern int gl_DEMO_ConstantSpeed;
extern unsigned long gl_DEMO_NumberOfFrames;
extern unsigned long gl_DEMO_CurrentFrame;
extern unsigned long g_ulDEMO_ElapsedDemoTimerCount;
extern void fn_vDemoReadCompressedTransform(tdstDemoCompressedTransform *);
extern void fn_vDecompressTransform(MAT_tdstTransformation *, tdstDemoCompressedTransform *);
extern void DEMO_fn_vReadAndTreatAllExtendedFlag(unsigned short Demo_Flag);
extern void fn_vTreatCharactersInSector(HIE_tdstSuperObject *, long);
extern void FUN_0043B4F0(void);
extern struct IPT_tdstEntryElement_ *IPT_fn_hGetEntryActionHandle(char *);
extern unsigned char IPT_fn_bIsJustValidated(struct IPT_tdstEntryElement_ *);
extern void AGO_vClearUnwanted110AGOsForDemos(void);
extern void SND_fn_vSynchroSound(void);
extern void HIE_fn_SO_vSetSuperimposedFlag(HIE_tdstSuperObject *);
extern void PLA_fn_vUpdateTransparencyForModules(HIE_tdstSuperObject *);
extern void PLA_fn_vSetCurrFrame(HIE_tdstSuperObject *, short);
extern void GAM_fn_vAskToChangeLevel(char *, unsigned char);
void DEMO_fn_vReadAndChangeActivationDesactivation(HIE_tdstSuperObject *hSO);
void DEMO_fn_vReadAlwaysActivationDesactivation(HIE_tdstSuperObject *hSO);
tdstDemoSOList *DEMO_p_stFindSO(HIE_tdstSuperObject *hSO);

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

float FUN_004390D0(short sValue)
{
    unsigned int ulValue;
    unsigned int sign_bit;
    int expf;
    unsigned int mantissa;

    sign_bit = sValue & 0xFFFF8000;
    expf = (sValue >> 10) & 0x1F;
    mantissa = sValue & 0x3FF;
    sign_bit <<= 16;
    if (expf != 0)
    {
        expf += 0x70;
        expf <<= 23;
    }
    ulValue = (mantissa << 13);
    ulValue |= expf;
    ulValue |= sign_bit;
    return *(float *)&ulValue;
}

void fn_vDecompressVector(MTH3D_tdstVector *_p_stVector, signed char *_p_cCompressedVector, MTH3D_tdstVector *_p_stPreviousVector)
{
    _p_stVector->xX = _p_stPreviousVector->xX + _p_cCompressedVector[0] / 128.0f;
    _p_stVector->xY = _p_stPreviousVector->xY + _p_cCompressedVector[1] / 128.0f;
    _p_stVector->xZ = _p_stPreviousVector->xZ + _p_cCompressedVector[2] / 128.0f;
}

void DEMO_fn_vAllocateMemory(void)
{
    gp_DEMO_AllocatedMemory = HMU_fn_p_vMalloc(0x1F4000, 1);
    if (gp_DEMO_AllocatedMemory == NULL)
    {
        __asm int 3
    }
    g_szMapNameToLoadWhenDemoFinished[0] = 0;
}

void DEMO_fn_vPrepareForReadNow(void)
{
    gp_DEMO_CurrentPosInMemory = gp_DEMO_AllocatedMemory;
    gl_DEMO_CurrentFrame = 0;
    g_ulDEMO_ElapsedDemoTimerCount = 0;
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

extern short DAT_00626350;

void FUN_00439D50(void)
{
    DAT_00626350 = 0;
}

extern int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle);
extern void GLI_FatalExitOrSleep(void);
extern char g_szCDRomPath[];

void DEMO_fn_vAskToLoadDemo(char *szDemoName)
{
    char szName[256];
    unsigned long ulSize;
    FILE *p_stFile;

    p_stFile = fopen(szDemoName, "rb");
    if (p_stFile == NULL)
    {
        strcpy(szName, szDemoName);
        sprintf(szDemoName, "%s\\%s", g_szCDRomPath, szName);
        while ((p_stFile = fopen(szDemoName, "rb")) == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", 0x40035) == 2)
                GLI_FatalExitOrSleep();
        }
        strcpy(szDemoName, szName);
    }
    if (p_stFile != NULL)
    {
        fread(&gl_DEMO_NumberOfFrames, 4, 1, p_stFile);
        fread(&ulSize, 4, 1, p_stFile);
        fread(gp_DEMO_AllocatedMemory, ulSize, 1, p_stFile);
        fclose(p_stFile);
    }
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

void DEMO_fn_vReadAlwaysActivationDesactivation(HIE_tdstSuperObject *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    short wAlwaysNumber;
    int otObjectModelType;
    MTH3D_tdstVector stTempVector;
    MAT_tdstTransformation p_stPosMatrix;

    wSO_Number = 0;
    Demo_Flag = 0;
    MAT_fn_vSetIdentity(&p_stPosMatrix);
    printf("DEMO_fn_vReadAlwaysActivationDesactivation(0x%08x)\n", hSO);
    if (g_DEMO_KeybTest == 2)
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wAlwaysNumber, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        if ((Demo_Flag & 0x100) == 0x100)
        {
            memcpy(&otObjectModelType, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&stTempVector, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            printf("activate\n");
            POS_fn_vSetTranslationVector(&p_stPosMatrix, &stTempVector);
            fn_p_stDemoAllocateAlways(otObjectModelType, gp_stDynamicWorld, MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), 0, &p_stPosMatrix, wAlwaysNumber);
            hSO->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags |= 2;
        }
        if ((Demo_Flag & 0x200) == 0x200)
        {
            printf("desactivate\n");
            fn_vKillEngineObjectOrAlwaysByPointer(hSO->hLinkedObject.p_stCharacter);
        }
    }
}

void DEMO_fn_vGetACompleteCharacterPosition(HIE_tdstSuperObject *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    unsigned char ucSO_Number;
    unsigned short uwDelta;
    short wStateNumber;
    unsigned short uwForcedFrame;
    signed char a3_cCoef[3];
    MTH3D_tdstVector stTranslation;
    tdstDemoCompressedTransform stCompressedTransform;
    tdstDemoSOList *p_stListElement;
    tdst3dData *h3dData;
    MAT_tdstTransformation *hMatrix;
    tdxHandleToState p_stTmpState;
    unsigned char bNoDisplay;
    int lOldConstantSpeed;
    long i;

    h3dData = hSO->hLinkedObject.p_stCharacter->h_3dData;
    if (g_DEMO_KeybTest == 2 && g_iNbFramesToWaitBeforePlaying == 0)
    {
        p_stListElement = DEMO_p_stFindSO(hSO);
        hMatrix = hSO->hLocalMatrix;
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        if ((Demo_Flag & 0x2000) == 0x2000)
        {
            memcpy(&ucSO_Number, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            wSO_Number = ucSO_Number;
        }
        else
        {
            memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
        }
        if ((Demo_Flag & 1) == 1)
        {
            char szOutputMsg[8];

            memcpy(&uwDelta, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
            g_ulDEMO_ElapsedDemoTimerCount += uwDelta;
            gl_DEMO_CurrentFrame++;
            sprintf(szOutputMsg, "CF:%4d\n", gl_DEMO_CurrentFrame);
        }
        if ((Demo_Flag & 0x10) == 0x10)
        {
            memcpy(&p_stListElement->_stTrs, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            POS_fn_vSetTranslationVector(hMatrix, &p_stListElement->_stTrs);
        }
        if ((Demo_Flag & 0x20) == 0x20)
        {
            memcpy(a3_cCoef, gp_DEMO_CurrentPosInMemory, 3);
            gp_DEMO_CurrentPosInMemory += 3;
            fn_vDecompressVector(&p_stListElement->_stTrs, a3_cCoef, &p_stListElement->_stTrs);
            POS_fn_vSetTranslationVector(hMatrix, &p_stListElement->_stTrs);
        }
        if ((Demo_Flag & 0x40) == 0x40)
        {
            memcpy(&stTranslation, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
            memcpy(&p_stListElement->stCompressedTransform, &stCompressedTransform, 42);
            fn_vDecompressTransform(hMatrix, &stCompressedTransform);
            POS_fn_vSetTranslationVector(hMatrix, &stTranslation);
            MTH3D_M_vCopyVector(&p_stListElement->_stTrs, &stTranslation);
        }
        if ((Demo_Flag & 0x80) == 0x80)
        {
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
            memcpy(&p_stListElement->stCompressedTransform, &stCompressedTransform, 42);
            fn_vDecompressTransform(hMatrix, &stCompressedTransform);
            MAT_fn_vTranslate(hMatrix, &p_stListElement->_stTrs);
            p_stListElement->_stTrs.xX = hMatrix->stTransformMatrix.stCol_3.xX;
            p_stListElement->_stTrs.xY = hMatrix->stTransformMatrix.stCol_3.xY;
            p_stListElement->_stTrs.xZ = hMatrix->stTransformMatrix.stCol_3.xZ;
        }
        if ((Demo_Flag & 2) == 2)
        {
            memcpy(&wStateNumber, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
            p_stListElement->wStateNumber = wStateNumber;
        }
        else
            wStateNumber = p_stListElement->wStateNumber;
        if ((Demo_Flag & 4) == 4)
        {
            char szOutputMsg[8];

            memcpy(&uwForcedFrame, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
            sprintf(szOutputMsg, "%4d\n", uwForcedFrame);
            p_stListElement->uwCurrentFrame = uwForcedFrame;
        }
        else
            uwForcedFrame = p_stListElement->uwCurrentFrame;
        *hSO->hGlobalMatrix = *hSO->hLocalMatrix;
        if ((Demo_Flag & 4) == 4 || (Demo_Flag & 2) == 2)
        {
            bNoDisplay = FALSE;
            LST2_M_StaticGetNthBrother(LST2_M_StaticGetFirstElement(&h3dData->h_Family->hForStateArray), p_stTmpState, (unsigned short)wStateNumber, i);
            if (p_stTmpState != h3dData->h_CurrentState || uwForcedFrame == 0)
            {
                PLA_fn_bSetNewState(hSO, p_stTmpState, TRUE, FALSE, TRUE, FALSE, FALSE);
                if (hSO->hLinkedObject.p_stCharacter->h_Micro == NULL)
                    PLA_fn_vSetCurrFrame(hSO, uwForcedFrame);
            }
            else
            {
                lOldConstantSpeed = g_bAnimConstantSpeed;
                if (h3dData->h_CurrentState->p_stAnim)
                {
                    if (uwForcedFrame > *(unsigned short *)h3dData->h_CurrentState->p_stAnim)
                    {
                        uwForcedFrame = 1;
                        printf("forcing to %d\n", uwForcedFrame);
                        bNoDisplay = TRUE;
                    }
                }
                h3dData->xCurrentFrame = (float)(unsigned short)(uwForcedFrame - 1);
                g_bAnimConstantSpeed = 1;
                PLA_fn_bDoAnimPlayerForCharacter(hSO, bNoDisplay, FALSE);
                g_bAnimConstantSpeed = lOldConstantSpeed;
            }
        }
        if ((Demo_Flag & 8) == 8)
        {
            memcpy(&p_stListElement->ucTransparence, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hSO->fTransparenceLevel = p_stListElement->ucTransparence;
            if (p_stListElement->ucTransparence == 0xFF)
                hSO->lDrawModeMask |= 8;
            else
            {
                hSO->lDrawModeMask &= ~8;
                PLA_fn_vUpdateTransparencyForModules(hSO);
            }
        }
    }
}

tdstDemoSOList *DEMO_p_stFindSO(HIE_tdstSuperObject *hSO)
{
    tdstDemoSOList *p_stElement;

    for (p_stElement = g_hDemoSOList->hFirstElementSLk; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherSLk)
    {
        if (p_stElement->hCharacterSupObject == hSO)
            return p_stElement;
    }
    return NULL;
}

__inline void DEMO_fn_vMoveModuleDelayedHandling(void)
{
    unsigned short Demo_Flag;
    unsigned short wSO_Number;
    unsigned char ucChannelNumber;
    tdstDemoSOList *p_stListElement;
    tdstDemoCompressedTransform stCompressedTransform;
    MTH3D_tdstVector stTranslationVector;
    int ii;
    long i;
    char *p_cCurrentDemoPosition;
    HIE_tdstSuperObject *hChild;
    MAT_tdstTransformation *hMatrix;

    memset(&stTranslationVector, 0, 12);
    p_cCurrentDemoPosition = gp_DEMO_CurrentPosInMemory;
    for (ii = 0; ii < g_iNbMoveModule; ii++)
    {
        gp_DEMO_CurrentPosInMemory = g_aRemindedMoveModule[ii];
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        Demo_Flag &= 0x7FFF;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        if (Demo_Flag == 8)
        {
            memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
        }
        else if (Demo_Flag == 0x1A)
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        if (p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels)
        {
            hChild = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject;
            if (hChild)
            {
                hMatrix = hChild->hLocalMatrix;
                if (Demo_Flag != 9)
                {
                    if (Demo_Flag == 0x1A)
                        fn_vDecompressTransform(hMatrix, &stCompressedTransform);
                    else
                        POS_fn_vSetTranslationVector(hMatrix, &stTranslationVector);
                }
                HIE_fn_vInvalidateOneGlobalMatrix(hChild);
                for (hChild = p_stListElement->hCharacterSupObject->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
                    HIE_fn_vInvalidateHierarchy(hChild);
                HIE_fn_vRefreshHierarchy(p_stListElement->hCharacterSupObject);
            }
        }
    }
    gp_DEMO_CurrentPosInMemory = p_cCurrentDemoPosition;
    g_iNbMoveModule = 0;
}

unsigned char DEMO_fn_bUpdateDynamicHierarchy(void)
{
    unsigned long ulDEMO_ElapsedEngineTimerCount;
    unsigned short Demo_Flag;
    unsigned short wCurrentSO_Number;
    unsigned char ucCurrentSO_Number;
    int bSuperimposedSO;
    tdstDemoSOList *p_stListElement;
    tdstEngineObject *p_stObj;
    long i;
    int bNewFrame;
    int bLate;
    int bEnd;

    if (g_iNbFramesToWaitBeforePlaying)
    {
        if (--g_iNbFramesToWaitBeforePlaying == 0)
            DEMO_fn_vPrepareForReadNow();
        return TRUE;
    }
    if (gl_DEMO_CurrentFrame < gl_DEMO_NumberOfFrames && !(g_bTestInputDuringDemo && gl_DEMO_CurrentFrame > 60 && IPT_fn_bIsJustValidated(IPT_fn_hGetEntryActionHandle("StopVideo"))))
    {
        ulDEMO_ElapsedEngineTimerCount = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - g_ulDEMO_StartDEMO_EngineTimerCount;
        if (!gl_DEMO_ConstantSpeed && g_ulDEMO_ElapsedDemoTimerCount > ulDEMO_ElapsedEngineTimerCount)
            TMR_fn_wWait(g_ulDEMO_ElapsedDemoTimerCount - ulDEMO_ElapsedEngineTimerCount);
        do
        {
            memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
            if ((Demo_Flag & 0x8000) == 0x8000)
                DEMO_fn_vReadAndTreatAllExtendedFlag(Demo_Flag);
            else
            {
                if ((Demo_Flag & 0x2000) == 0x2000)
                {
                    memcpy(&ucCurrentSO_Number, gp_DEMO_CurrentPosInMemory + 2, 1);
                    wCurrentSO_Number = ucCurrentSO_Number;
                }
                else
                    memcpy(&wCurrentSO_Number, gp_DEMO_CurrentPosInMemory + 2, 2);
                if (wCurrentSO_Number < 0x4000)
                    bSuperimposedSO = FALSE;
                else
                {
                    bSuperimposedSO = TRUE;
                    wCurrentSO_Number -= 0x4000;
                }
                LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wCurrentSO_Number, i);
                if (bSuperimposedSO)
                    HIE_fn_SO_vSetSuperimposedFlag(p_stListElement->hCharacterSupObject);
                if ((Demo_Flag & 0x100) == 0x100 || (Demo_Flag & 0x200) == 0x200 || (Demo_Flag & 0x400) == 0x400 || (Demo_Flag & 0x800) == 0x800)
                {
                    if ((Demo_Flag & 0x1000) == 0x1000)
                        DEMO_fn_vReadAlwaysActivationDesactivation(p_stListElement->hCharacterSupObject);
                    else
                        DEMO_fn_vReadAndChangeActivationDesactivation(p_stListElement->hCharacterSupObject);
                }
                else if (p_stListElement->hCharacterSupObject->ulTypeOfLinkedObject == 2)
                {
                    p_stObj = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter;
                    p_stObj->h_StandardGame->ucMiscFlags |= 4;
                    p_stObj->h_StandardGame->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber - 1;
                    fn_vTreatCharactersInSector(p_stListElement->hCharacterSupObject, 0);
                }
            }
            if (gl_DEMO_CurrentFrame >= gl_DEMO_NumberOfFrames)
                break;
            bNewFrame = (Demo_Flag & 0x8000) != 0x8000 && (Demo_Flag & 1) == 1;
            bLate = !gl_DEMO_ConstantSpeed && g_ulDEMO_ElapsedDemoTimerCount < ulDEMO_ElapsedEngineTimerCount;
            bEnd = bNewFrame && !bLate;
            if (bNewFrame && !bEnd)
            {
                AGO_vClearUnwanted110AGOsForDemos();
                SND_fn_vSynchroSound();
                g_iNbMoveModule = 0;
            }
        } while (!bEnd);
        DEMO_fn_vMoveModuleDelayedHandling();
        return TRUE;
    }
    FUN_0043B4F0();
    if (g_szMapNameToLoadWhenDemoFinished[0])
    {
        GAM_fn_vAskToChangeLevel(g_szMapNameToLoadWhenDemoFinished, FALSE);
        g_szMapNameToLoadWhenDemoFinished[0] = 0;
    }
    return FALSE;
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
