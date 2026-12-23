#include <stdint.h>
#include "INO/INO.h"
#include "GEO.h"
#include "GLI.h"
#include "INO/Specif/PC_INO.h"
#include "INO/Keyboard.h"
#include "GLI/Memory.h"
#ifdef USE_SDL
#else
#include "INO/Specif/dinput.h"
#define INO_PC_M_bInitInput(hInstance, hWindow)    INO_PC_bInitDirectInput((hInstance), (hWindow))
#define INO_PC_M_vReleaseInput()                   INO_PC_fn_vReleaseDirectInput()
#define INO_PC_M_wReadMouse(pDevice)               INO_PC_wReadMouseDI(pDevice)
#define INO_PC_M_wReadJoystick(pDevice)            INO_PC_wReadJoystickDI(pDevice)
#endif

INO_tdhDevice INO_PC_g_a_hDevices[INO_C_wNbMaxDevice];

#include <stdlib.h>
#include <string.h>
#include <time.h>

HWND      INO_PC_g_hWnd;
HINSTANCE INO_PC_g_hInstance;

#ifndef USE_SDL
typedef struct INO_PC_tdstDeviceSlot_ {
    DIDEVICEINSTANCEA   stInstance;
    LPDIRECTINPUTDEVICEA  lpDIDevice;
    LPDIRECTINPUTDEVICE2A lpDIDevice2;
    short               wUseDevice2;
    INO_tdstDevice     *p_stDevice;
} INO_PC_tdstDeviceSlot;

INO_PC_tdstDeviceSlot INO_PC_g_aSlotTable[INO_C_wNbMaxDevice];

#define INO_PC_SLOT_SUBTYPE(i)    GET_DIDEVICE_TYPE(INO_PC_g_aSlotTable[i].stInstance.dwDevType)
#define INO_PC_SLOT_DIDEV_A(i)    (INO_PC_g_aSlotTable[i].lpDIDevice)
#define INO_PC_SLOT_DIDEV_B(i)    (INO_PC_g_aSlotTable[i].lpDIDevice2)
#define INO_PC_SLOT_SELECTOR(i)   (INO_PC_g_aSlotTable[i].wUseDevice2)
#define INO_PC_SLOT_RECORD(i)     (INO_PC_g_aSlotTable[i].p_stDevice)
#endif

short __cdecl INO_PC_wRefreshDeviceCaps(INO_tdstDevice *pDevice);
short __cdecl INO_PC_ReadMouse(INO_tdstDevice *pDevice);
short __cdecl INO_PC_ReadKeyboard(INO_tdstDevice *pDevice);
short __cdecl INO_PC_ReadJoystick(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wReadMouseDemo(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wReadJoystickDemo(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wReadJoystickDI(INO_tdstDevice *pDevice);

#define INO_PC_C_wMaxActiveKey    0x80

unsigned short INO_g_a_wActiveKey[INO_PC_C_wMaxActiveKey];

#include "INO/Joystick.h"

float __cdecl INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice);
#define INO_PC_MOUSE_STATE_BYTES  sizeof(INO_PC_tdstMouseState)

#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"

short __cdecl INO_PC_wReleaseDeviceSlot(INO_tdstDevice *pDevice);

DIDEVCAPS     INO_PC_stDevCapsDX5;
DIDEVCAPS_DX3 INO_PC_stDevCapsDX3;
unsigned char INO_PC_aucScanToVK[0x100];
unsigned char INO_PC_aucToAsciiKeyState[0x100];
unsigned char INO_PC_aucKeyboardLayoutName[0x20];
HKL           INO_PC_g_hKeyboardLayout;
unsigned char INO_PC_ucShiftDown;
unsigned char INO_PC_ucCtrlDown;
unsigned char INO_PC_ucAltDown;
unsigned char INO_PC_ucCapsOn;

#define INO_PC_M_lClampMouseAxis(pDevice, lAxis) \
    max(-0xff, min(0xff, (long)(INO_PC_xGetMouseAxis(pDevice) * (lAxis))))

int __cdecl INO_PC_lGetStoredValue(void);

#include "IPT/IPT.h"
#include "IPT/Specif/PC_Anal.h"

short INO_PC_g_bInited;
int INO_PC_g_lDInputVersion;
unsigned short INO_PC_g_uwActiveKeyCount;

short INO_PC_g_wDeviceCount = 0;
int INO_PC_g_lStoredValue = 0;
int INO_PC_g_bInputProduced = 0;
struct IDirectInputA *INO_PC_g_pDirectInput = NULL;
short INO_PC_g_wEnumDeviceCount = 0;
int IPT_PC_g_bMouseEnabled = 0;

void __cdecl INO_PC_fn_vReleaseDirectInput(void);

extern void FUN_004C2E30(long lError);

short __cdecl INO_PC_bIsInited(void)
{
    if (INO_PC_g_bInited == 0)
    {
        FUN_004C2E30(4);
        return 0;
    }

    return 1;
}

/* 0x004C3030 */
void __cdecl INO_fn_vRelease(void)
{
    int i;

    if (INO_PC_g_bInited != 0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] != (INO_tdhDevice)0) {
                INO_fn_wReleaseDevice(INO_PC_g_a_hDevices[i]);
            }
        }
        INO_PC_M_vReleaseInput();
    }
    INO_PC_g_bInited = 0;
}

short __cdecl INO_PC_bIsInited(void);

/* 0x004C32E0 */
short __cdecl INO_fn_wIsHandleValid(INO_tdhDevice hDev)
{
    int i;

    if (INO_PC_bIsInited() && hDev != (INO_tdhDevice)0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] == hDev) {
                return 1;
            }
        }
    }
    return 0;
}

short __cdecl INO_PC_wSetupMouseDI(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wSetupKeyboardDI(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wSetupJoystickDI(INO_tdstDevice *pDevice);

void __cdecl INO_PC_fn_vAccumulateMouseAxes(INO_tdstDevice *pDevice);
void __cdecl INO_PC_fn_vPushSampleRecord(INO_tdstDevice *pDevice);

void __cdecl INO_PC_vSetStoredValue(int lValue);

INO_tdhDevice __cdecl INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize)
{
    if (IPT_PC_g_bMouseEnabled != 0)
        return INO_fn_hCreateDevice(0x12, (short)uwHistoricSize);
    return (INO_tdhDevice)0;
}

/* 0x004C4C40 */
short __cdecl INO_PC_ReadMouse(INO_tdstDevice *pDevice)
{
    short sRead;

    if (INO_PC_lGetStoredValue() != 0 && INO_PC_lGetStoredValue() != 1) {
        INO_PC_M_wReadMouse(pDevice);
        if (((INO_PC_tdstMouseState *)pDevice->m_p_stState)->ulButtons != 0UL) {
            INO_PC_vSetStoredValue(1);
        }
    }

    if ((INO_PC_lGetStoredValue() & 0x3) == 0x3) {
        sRead = INO_PC_wReadMouseDemo(pDevice);
    } else {
        sRead = INO_PC_M_wReadMouse(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_vAccumulateMouseAxes(pDevice);
        INO_PC_fn_vPushSampleRecord(pDevice);
    }
    return sRead;
}

#define INO_PC_M_xRangedRandom(lMin, lMax)                                                  \
    ((lMin) + ((float)rand() / (float)RAND_MAX) * ((float)((lMax) - (lMin))))

#define INO_PC_M_vDemoInput(lInput, lMin, lMax)                                             \
    ucDraw = (unsigned char)INO_PC_M_xRangedRandom(0, 130);                                 \
    if (ucDraw > 125)                                                                       \
        (lInput) = (long)INO_PC_M_xRangedRandom(lMin, lMax);                                \
    else if (ucDraw > 122)                                                                  \
        (lInput) = 0;

short __cdecl INO_PC_wReadMouseDemo(INO_tdstDevice *pDevice)
{
    INO_PC_tdstMouseState *pstMouse;
    unsigned char          ucDraw;

    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    pstMouse->m_ucStatus = (unsigned char)((pstMouse->m_ucStatus & (unsigned char)~INO_C_ucAccessError) | INO_C_ucAcquired);

    INO_PC_M_vDemoInput(pstMouse->lRawX, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->lRawY, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->lRawZ, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->ulButtons, 0, 255)

    return 1;
}

/* 0x004C5220 */
void __cdecl INO_PC_fn_vPushSampleRecord(INO_tdstDevice *pDevice)
{
    short                   wState;
    INO_PC_tdstMouseRecord *p_stDest;
    INO_PC_tdstMouseState  *pstMouse;

    wState = pDevice->m_wRecordNumber;
    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    p_stDest = (INO_PC_tdstMouseRecord *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstMouse->ulButtons;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstMouse->ulButtons;
}

float __cdecl INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice)
{
    return ((INO_PC_tdstMouseState *)pDevice->m_p_stState)->fAxis;
}

/* 0x004C52A0 */
unsigned short __cdecl INO_PC_uwGetHistoricRecordSecondWord(INO_tdstDevice *pDevice, short wHistoryNum)
{
    return ((INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].uwDirection;
}

/* 0x004C52D0 */
unsigned long __cdecl INO_PC_ulGetHistoricRecordFirstDword(INO_tdstDevice *pDevice, short wHistoryNum)
{
    return ((INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].ulButtons;
}

/* 0x004C5300 */
short __cdecl INO_PC_wTranslateScanCodeToAscii(short sScan, INO_tdstDevice *pDevice)
{
    unsigned int    uVirtKey;
    WORD            wChar;
    int             iResult;

    if ((((sScan <= DIK_NUMPAD7 - 1) || (sScan >= DIK_DECIMAL + 1)) && (sScan != DIK_DIVIDE)) ||
        !(GetKeyState(VK_NUMLOCK) & 1)) {
        uVirtKey = MapVirtualKeyExA(sScan, 1, INO_PC_g_hKeyboardLayout);
    } else {
        uVirtKey = INO_PC_aucScanToVK[sScan];
    }

    if (uVirtKey != 0 && uVirtKey != VK_CAPITAL && uVirtKey != VK_SCROLL && uVirtKey != VK_NUMLOCK &&
        uVirtKey != VK_SHIFT && uVirtKey != VK_CONTROL && uVirtKey != VK_MENU &&
        (uVirtKey < VK_F1 || uVirtKey > VK_F24)) {

        INO_PC_ucShiftDown = (unsigned char)((INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_LSHIFT]
                                            | INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_RSHIFT]) & INO_C_ucKeyDown);
        INO_PC_ucCtrlDown  = (unsigned char)((INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_RCONTROL]
                                            | INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_LCONTROL]) & INO_C_ucKeyDown);
        INO_PC_ucAltDown   = (unsigned char)((INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_RMENU]
                                            | INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_LMENU]) & INO_C_ucKeyDown);
        INO_PC_ucCapsOn    = (unsigned char)(GetKeyState(VK_CAPITAL) & 1);

        iResult = ToAsciiEx(uVirtKey, sScan, INO_PC_aucToAsciiKeyState, &wChar, 0, INO_PC_g_hKeyboardLayout);
        switch (iResult) {
        case 0:
            return 0;
        case 1:
            return wChar & 0xFF;
        case 2:
            return 0;
        default:
            return iResult;
        }
    }
    return 0;
}

/* 0x004C5460 */
short __cdecl INO_fn_wAddActiveKey(short wKey)
{
    int uCount;
    short i;

    if (INO_PC_g_uwActiveKeyCount <= (INO_PC_C_wMaxActiveKey - 1)) {
        uCount = (int)INO_PC_g_uwActiveKeyCount;
        for (i = 0; i < uCount; i++) {
            if ((unsigned int)INO_g_a_wActiveKey[i] == (unsigned int)(int)wKey) {
                return 0;
            }
        }
        INO_PC_g_uwActiveKeyCount = (unsigned short)(INO_PC_g_uwActiveKeyCount + 1);
        INO_g_a_wActiveKey[uCount] = (unsigned short)wKey;
    }
    return 0;
}

short __cdecl INO_PC_fn_wReadKeyboardFrame(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wFlipBufferIndex(INO_tdstDevice *pDevice);

/* 0x004C56C0 */
short __cdecl INO_PC_ReadKeyboard(INO_tdstDevice *pDevice)
{
    short sRead;

    if ((INO_PC_lGetStoredValue() & 0x9) == 0x9) {
        sRead = INO_PC_wFlipBufferIndex(pDevice);
    } else {
        sRead = INO_fn_wReadKeyboard(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_wReadKeyboardFrame(pDevice);
    }
    return sRead;
}

/* 0x004C5700 */
short __cdecl INO_PC_wFlipBufferIndex(INO_tdstDevice *pDevice)
{
    INO_tdstKeyboardState *pstKbd;

    pstKbd = INO_PC_M_pKeyboardState(pDevice);
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
    pDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAccessError;
    pDevice->m_ulLastTimeCount++;
    pstKbd->wCurrentTab = 1 - pstKbd->wCurrentTab;
    return 1;
}

/* 0x004C58A0 */
short __cdecl INO_PC_fn_wReadKeyboardFrame(INO_tdstDevice *pDevice)
{
    INO_tdstKeyboardState  *pState;
    INO_tdstKeyboardRecord *pRec;
    unsigned char          *pbCur;
    unsigned char          *pbOther;
    unsigned short          auPressed[INO_C_wMaxKeyDown];
    unsigned short          uwKey;
    unsigned short          uwIndex;
    short                   sChanged;
    short                   sPressed;
    short                   sCount;
    short                   sRecord;

    pState = INO_PC_M_pKeyboardState(pDevice);
    pRec = (INO_tdstKeyboardRecord *)pDevice->m_pvHistoric;
    pbCur = pState->a_ucTabKey[pState->wCurrentTab];
    pbOther = pState->a_ucTabKey[1 - pState->wCurrentTab];

    sChanged = 0;
    sPressed = 0;
    sCount = 0;
    for (uwIndex = 0; uwIndex < INO_PC_g_uwActiveKeyCount; uwIndex++) {
        uwKey = INO_g_a_wActiveKey[uwIndex];
        if (pbCur[uwKey] != pbOther[uwKey]) {
            sChanged = 1;
            if (pbCur[uwKey] != 0) {
                sPressed = 1;
                pState->wLastKey = uwKey;
            }
        }
        if (sCount < INO_C_wMaxKeyDown && pbCur[uwKey] != 0) {
            auPressed[sCount++] = uwKey;
        }
    }

    if (sPressed) {
        pState->wLastASCII = INO_PC_wTranslateScanCodeToAscii(pState->wLastKey, pDevice);
        if (pState->wLastASCII != 0) {
            if (pState->wCurrentStringLength == INO_C_wStringMaxLength) {
                for (uwIndex = 0; uwIndex < INO_C_wStringMaxLength - 1; uwIndex++) {
                    pState->szCurrentString[uwIndex] = pState->szCurrentString[uwIndex + 1];
                }
                pState->szCurrentString[INO_C_wStringMaxLength - 1] = (char)pState->wLastASCII;
            } else {
                pState->szCurrentString[pState->wCurrentStringLength] = (char)pState->wLastASCII;
                pState->wCurrentStringLength++;
            }
        }
    } else {
        pState->wLastASCII = 0;
    }

    sRecord = pDevice->m_wRecordNumber;
    if (sRecord == 0) {
        pRec[0].ulDate = pDevice->m_ulLastTimeCount;
        pRec[0].wNbKeyDown = 0;
        pDevice->m_wRecordNumber = 1;
        sChanged = 0;
    } else if (sChanged) {
        pDevice->m_wHistoricHead++;
        if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize) {
            pDevice->m_wHistoricHead = 0;
        }
        if (sRecord != pDevice->m_wHistoricSize) {
            pDevice->m_wRecordNumber = sRecord + 1;
        }
        pRec[pDevice->m_wHistoricHead].ulDate = pDevice->m_ulLastTimeCount;
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = 0;
        for (uwIndex = 0; uwIndex < sCount; uwIndex++) {
            pRec[pDevice->m_wHistoricHead].a_wKeyDown[uwIndex] = auPressed[uwIndex];
        }
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = sCount;
    }
    pState->wStateHasChanged = sChanged;
    return 1;
}

void __cdecl INO_PC_fn_vUpdateAxisFlags(INO_tdstDevice *pDevice);
void __cdecl INO_PC_fn_vPushTripleRecord(INO_tdstDevice *pDevice);

/* 0x004C5C70 */
short __cdecl INO_PC_ReadJoystick(INO_tdstDevice *pDevice)
{
    short sRead;

    if ((INO_PC_lGetStoredValue() & 0x5) == 0x5) {
        sRead = INO_PC_wReadJoystickDemo(pDevice);
    } else {
        sRead = INO_PC_M_wReadJoystick(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_vUpdateAxisFlags(pDevice);
        INO_PC_fn_vPushTripleRecord(pDevice);
    }
    return sRead;
}

/* 0x004C6150 */
void __cdecl INO_PC_fn_vUpdateAxisFlags(INO_tdstDevice *pDevice)
{
    INO_tdstAxisCaps    *pstAxis;
    INO_PC_tdstJoyState *pstJoy;

    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;

    pstAxis = ((INO_PC_tdstAxisDeviceCaps *)pDevice->m_p_stCaps)->a_stAxis;
    pstJoy->uwDirection = 0;
    if (pstJoy->a_lAxis[0] < -pstAxis[0].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyLeft;
    }
    else if (pstJoy->a_lAxis[0] > pstAxis[0].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyRight;
    }

    if (pstJoy->a_lAxis[1] > pstAxis[1].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyDown;
    }
    else if (pstJoy->a_lAxis[1] < -pstAxis[1].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyUp;
    }
    if (pstJoy->a_lAxis[2] < -pstAxis[2].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZDown;
        return;
    }
    if (pstJoy->a_lAxis[2] > pstAxis[2].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZUp;
    }
}

/* 0x004C61C0 */
void __cdecl INO_PC_fn_vPushTripleRecord(INO_tdstDevice *pDevice)
{
    short                 wState;
    INO_PC_tdstJoyRecord *p_stDest;
    INO_PC_tdstJoyState  *pstJoy;

    wState = pDevice->m_wRecordNumber;
    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;
    p_stDest = (INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstJoy->ulButtons;
        p_stDest[0].uwDirection = pstJoy->uwDirection;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstJoy->ulButtons;
    p_stDest[pDevice->m_wHistoricHead].uwDirection = pstJoy->uwDirection;
}

/* 0x004C33D0 */
short __cdecl INO_fn_wActivateDevice(INO_tdhDevice hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus |= INO_C_ucActivated;
        return 1;
    }
    return 0;
}

/* 0x004C3410 */
short __cdecl INO_fn_wDeactivateDevice(INO_tdhDevice hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucActivated;
        return 1;
    }
    return 0;
}
