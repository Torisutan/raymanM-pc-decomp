#include <math.h>
#include <stddef.h>
#include "IPT/IPT.h"
#include "IPT/Specif/PC_Kwan.h"
#include "IPT/Specif/PC_Main.h"
#include "IPT/IPT_Anal.h"
#include "IPT/Specif/PC_Anal.h"
#include "IPT/ErrIPT.h"
#include "IPT/IPT_KDef.h"
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"

#define IPT_PC_M_pKbState(hDev)       ((INO_tdstKeyboardState *)(hDev)->m_p_stState)
#define IPT_PC_M_wKbTab(hDev)         (IPT_PC_M_pKbState(hDev)->wCurrentTab)

extern IPT_tdstKeyWordElement *IPT_g_hNextParameter;
#define IPT_PC_M_ucKbKey(hDev, wTab)  \
    (IPT_PC_M_pKbState(hDev)->a_ucTabKey[wTab][IPT_g_hNextParameter->u_ElementUnion.swKey])
#define IPT_PC_M_ucKbKeyNow(hDev)     IPT_PC_M_ucKbKey(hDev, IPT_PC_M_wKbTab(hDev))
#define IPT_PC_M_ucKbKeyBefore(hDev)  IPT_PC_M_ucKbKey(hDev, 1 - IPT_PC_M_wKbTab(hDev))

#define IPT_PC_pfnPadReadDirs(pDev, n) \
    INO_PC_uwGetHistoricRecordSecondWord((pDev), (short)(n))

#define IPT_PC_pfnPadReadButtons(pDev, n) \
    INO_PC_ulGetHistoricRecordFirstDword((pDev), (short)(n))

#define IPT_PC_M_swAction()             (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
#define IPT_PC_M_ulButtonFlag()         (IPT_g_ulPadAndJoyButtonFlag[IPT_PC_M_swAction() - IPT_E_PadFirstButton])
#define IPT_PC_M_bButtonOn(ulButtons)   (((ulButtons) & IPT_PC_M_ulButtonFlag()) == IPT_PC_M_ulButtonFlag())
#define IPT_PC_M_bButtonOff(ulButtons)  (((ulButtons) & IPT_PC_M_ulButtonFlag()) != IPT_PC_M_ulButtonFlag())
#define IPT_PC_M_bIsButtonAction()      \
    (IPT_PC_M_swAction() >= IPT_E_PadFirstButton && IPT_PC_M_swAction() <= IPT_E_PadLastButton)
#define IPT_PC_M_ucPadCounter(ulPad)    \
    (IPT_g_hInputStructure.a_stDevice[ulPad].ucPadAndJoyCounter[IPT_PC_M_swAction()])
#define IPT_PC_M_bPadCounterInRange(ulPad)                                   \
    (IPT_PC_M_ucPadCounter(ulPad) >= IPT_g_hNextParameter->ucMinCounterInput  \
     && IPT_PC_M_ucPadCounter(ulPad) <= IPT_g_hNextParameter->ucMaxCounterInput)

#define IPT_PC_M_uwPadDirs(pState)      ((pState)->uwDirection)
#define IPT_PC_M_ulPadButtons(pState)   ((pState)->ulButtons)

#define IPT_KW_xJoyAxisScale  (100.0f)

#define IPT_PC_M_lJoyPos(hDev, n)    (((INO_PC_tdstJoyState *)(hDev)->m_p_stState)->a_lAxis[n])
#define IPT_PC_M_lJoyRange(hDev, n)  (((INO_PC_tdstAxisDeviceCaps *)(hDev)->m_p_stCaps)->a_stAxis[n].m_lRange)

#define IPT_M_JoyOrPadActive(n) \
    (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+(n)].ucValideAndActiveDevice == IPT_C_JoyKeywordDeviceActive || \
     IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+(n)].ucValideAndActiveDevice == IPT_C_ActivatePadDevice)

#define IPT_PC_M_ulJoyButtonFlag()        (IPT_g_ulPadAndJoyButtonFlag[IPT_g_hNextParameter->u_ElementUnion.swPadAction - IPT_E_JoyFirstButton])
#define IPT_PC_M_bJoyButtonOn(ulButtons)  (((ulButtons) & IPT_PC_M_ulJoyButtonFlag()) == IPT_PC_M_ulJoyButtonFlag())
#define IPT_PC_M_bJoyButtonOff(ulButtons) (((ulButtons) & IPT_PC_M_ulJoyButtonFlag()) != IPT_PC_M_ulJoyButtonFlag())
#define IPT_PC_M_bIsJoyButtonAction()     \
    (IPT_g_hNextParameter->u_ElementUnion.swJoyAction >= IPT_E_JoyFirstButton \
     && IPT_g_hNextParameter->u_ElementUnion.swJoyAction <= IPT_E_JoyLastButton)

#define IPT_PC_M_uwDevDirs(hDev)     IPT_PC_M_uwPadDirs((INO_PC_tdstJoyState *)(hDev)->m_p_stState)
#define IPT_PC_M_ulDevButtons(hDev)  IPT_PC_M_ulPadButtons((INO_PC_tdstJoyState *)(hDev)->m_p_stState)

extern long __cdecl _ftol(void);

float IPT_KW_a_xCorrectionTable[46] = {
    1.0f, 1.000247f, 1.000987f, 1.00222f, 1.003943f, 1.006154f, 1.00885f, 1.012026f,
    1.01568f, 1.019804f, 1.024394f, 1.029443f, 1.034945f, 1.040892f, 1.047277f, 1.054093f,
    1.061329f, 1.068979f, 1.077033f, 1.085482f, 1.094318f, 1.10353f, 1.113109f, 1.123047f,
    1.133333f, 1.143959f, 1.154914f, 1.16619f, 1.177778f, 1.189667f, 1.20185f, 1.214318f,
    1.227061f, 1.240072f, 1.253341f, 1.266862f, 1.280625f, 1.294623f, 1.308849f, 1.323296f,
    1.337955f, 1.352821f, 1.367886f, 1.383144f, 1.398588f, 1.414214f
};
unsigned long IPT_g_ulSequenceAnalyseNumber;

unsigned long IPT_g_ulAnyDeviceInputFlag;

#define IPT_C_KeyWordElementSize 8

enum { IPT_C_lAxisCapsRangeOffset = offsetof(INO_PC_tdstAxisDeviceCaps, a_stAxis)
                                  + offsetof(INO_tdstAxisCaps, m_lRange) };

/* 0x00404810 */
unsigned char __cdecl IPT_fn_bIsEntryActionValid(IPT_tdstEntryElement *_hEntryElement)
{
    unsigned char ucIsValid = IPT_C_FALSE;

    IPT_g_h_ActualEntryInput = _hEntryElement;
    _hEntryElement->xAnalogicValue = 0.0f;

    IPT_g_hNextParameter = _hEntryElement->d_stKeyWordElementArray;

    if (IPT_g_hNextParameter != NULL)
        ucIsValid = IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter);
    return ucIsValid;
}
#include "ERM/CpaError.h"

/* 0x004048A0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_And(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE)
              & (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE))
             ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

/* 0x004048E0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_Or(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE)
              | (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE))
             ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

/* 0x00404920 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_Not(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_FALSE) ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

/* 0x004049A0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyJustReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    INO_tdstDevice *hDev = (INO_tdstDevice *)IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    unsigned char   ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (!IPT_PC_M_ucKbKeyNow(hDev) && IPT_PC_M_ucKbKeyBefore(hDev))
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

/* 0x00404A60 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    INO_tdstDevice *hDev = (INO_tdstDevice *)IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    unsigned char   ucReturn;
    unsigned char   ucCounter;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (!IPT_PC_M_ucKbKeyNow(hDev)
        && (ucCounter = IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hNextParameter->u_ElementUnion.swKey])
           >= IPT_g_hNextParameter->ucMinCounterInput
        && ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

/* 0x00405EB0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionJustValidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsJustValidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

/* 0x00405EE0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionValidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsValidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

/* 0x00405F10 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionJustInvalidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsJustInvalidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

/* 0x00405F40 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionInvalidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsInvalidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

/* 0x00405F70 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_Sequence(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_TRUE;
    unsigned long i;

    IPT_g_ulSequenceAnalyseNumber = 0;
    IPT_g_hNextParameter = _hKeyWordElement + 2;
    for (i = 0; ucReturn && i < _hKeyWordElement[1].u_ElementUnion.ulNumberOfSequence; i++)
        ucReturn = (unsigned char)(ucReturn &
                   ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE));

    return (ucReturn);
}

/* 0x00405FB0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequenceKey(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter = _hKeyWordElement + 1;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == IPT_E_KeyboardDeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopped)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swKey)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

/* 0x00406030 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequenceKeyEnd(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter = _hKeyWordElement + 1;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == IPT_E_KeyboardDeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopping)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swKey)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

/* 0x004060B0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequencePad(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    unsigned long ulPadNumber;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    IPT_g_hNextParameter++;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == ulPadNumber + IPT_E_Pad00DeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopped)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swPadAction)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

/* 0x00406130 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequencePadEnd(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    unsigned long ulPadNumber;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    IPT_g_hNextParameter++;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == ulPadNumber + IPT_E_Pad00DeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopping)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swPadAction)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseAxePosition(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    INO_tdstDevice *hDevice;
    long lAxis;
    float dfPosition = MTH_C_ZERO;
    INO_PC_tdstMouseState *p_stMouse;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 4;
        return IPT_C_FALSE;
    }

    hDevice = IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    lAxis = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;

    IPT_g_hNextParameter++;
    IPT_g_hNextParameter++;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (lAxis)
        {
            case 0:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = p_stMouse->fPosX;
                if ((float)p_stMouse->lRawX * (1.0f / 255.0f) != MTH_C_ZERO)
                    ucReturn = IPT_C_TRUE;
                break;
            case 1:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = p_stMouse->fPosY;
                if ((float)p_stMouse->lRawY * (1.0f / 255.0f) != MTH_C_ZERO)
                    ucReturn = IPT_C_TRUE;
                break;
        }
    }

    IPT_g_h_ActualEntryInput->xAnalogicValue = dfPosition * IPT_KW_xJoyAxisScale;

    IPT_g_hNextParameter++;

    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseAxeValue(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;
    INO_tdstDevice *hDevice;
    long lAxis, lMinValue, lMaxValue;
    float dfPosition = MTH_C_ZERO, dfTest;
    long lTest;
    INO_PC_tdstMouseState *p_stMouse;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 4;
        return IPT_C_FALSE;
    }

    hDevice = IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    lAxis = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;

    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;

    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (lAxis)
        {
            case 0:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawX * (1.0f / 255.0f);
                break;
            case 1:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawY * (1.0f / 255.0f);
                break;
            case 2:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawZ * (1.0f / 255.0f);
                break;
        }
    }

    dfTest = dfPosition * IPT_KW_xJoyAxisScale;
    lTest = (long)dfTest;
    ucReturn = (lTest >= lMinValue && lTest <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;

    if (ucReturn == IPT_C_TRUE)
        IPT_g_h_ActualEntryInput->xAnalogicValue = dfTest;

    IPT_g_hNextParameter++;

    return ucReturn;
}

/* 0x00406340 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseJustPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    if (IPT_PC_g_bMouseEnabled == 0)
        IPT_g_hNextParameter = _hKeyWordElement + 2;
    return IPT_C_FALSE;
}

#define IPT_PC_M_ulMouseButtons(hDev)  (((INO_PC_tdstMouseState *)(hDev)->m_p_stState)->ulButtons)
#define IPT_PC_M_ulMousePrevButtons(hDev)                                              \
    (((INO_PC_tdstMouseRecord *)(hDev)->m_pvHistoric)                                    \
        [((hDev)->m_wHistoricHead + (hDev)->m_wHistoricSize - 1) % (hDev)->m_wHistoricSize].ulButtons)
#define IPT_PC_M_bMouseJustReleased(hDev, ulBit) \
    (!(IPT_PC_M_ulMouseButtons(hDev) & (ulBit)) && (IPT_PC_M_ulMousePrevButtons(hDev) & (ulBit)))
#define IPT_PC_M_bMouseCounterInRange(uwAction)                                      \
    (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucPadAndJoyCounter[uwAction] >= IPT_g_hNextParameter->ucMinCounterInput \
     && IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucPadAndJoyCounter[uwAction] <= IPT_g_hNextParameter->ucMaxCounterInput)
