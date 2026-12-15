#pragma once

#ifdef WIN32
#include <windows.h>
#endif

#define INO_C_wNbMaxDevice      20
#define INO_C_wNbMaxAxis         6
#define INO_C_wMaxKeyDown        8
#define INO_C_wStringMaxLength  32

#define INO_C_uwUnknown         0x00
#define INO_C_uwMouse           0x04
#define INO_C_uwKeyboard        0x08
#define INO_C_uwJoystick        0x10
#define INO_C_uwAnyType         0xFF

#define INO_C_ucConnected       0x01
#define INO_C_ucAcquired        0x02
#define INO_C_ucAccessError     0x04
#define INO_C_ucGLDLink         0x08
#define INO_C_ucActivated       0x10

#define INO_C_wAllDevices       1
#define INO_C_wConnectedDevices 2

#define INO_C_ucButtonDown      0x80
#define INO_C_ucKeyDown         INO_C_ucButtonDown
#define INO_C_ucKeyToggled      0x01

typedef struct INO_tdstDevCaps_ {
    unsigned char  m_ucNbButtons;
    unsigned long  m_ulCapsFlags;
} INO_tdstDevCaps;

typedef struct INO_tdstDevState_ {
    unsigned char  m_ucStatus;
} INO_tdstDevState;

typedef struct INO_tdstAxisCaps_ {
    long m_lCenter;
    long m_lRange;
    long m_lThreshold;
} INO_tdstAxisCaps;

struct INO_tdstDevice_;
typedef short (*INO_tdfn_wMethod)(struct INO_tdstDevice_ *tdstDevice);

typedef struct INO_tdstDevice_ {
    unsigned short    m_uwType;
    INO_tdstDevCaps  *m_p_stCaps;
    INO_tdstDevState *m_p_stState;
    unsigned long     m_ulLastTimeCount;
    short             m_wHistoricSize;
    short             m_wHistoricHead;
    short             m_wRecordNumber;
    void             *m_pvHistoric;
    INO_tdfn_wMethod  m_pfnRead;
} INO_tdstDevice;

typedef INO_tdstDevice *INO_tdhDevice;

typedef struct INO_tdstKeyboardCaps_ {
    unsigned char  ucNbButtons;
    unsigned long  ulCapsFlags;
    unsigned short wIsAzerty;
} INO_tdstKeyboardCaps;

typedef struct INO_tdstKeyboardState_ {
    unsigned char m_ucStatus;
    unsigned char  a_ucTabKey[2][256];
    unsigned short wCurrentTab;
    unsigned short wLastKey;
    unsigned short wLastASCII;
    unsigned short wStateHasChanged;
    char           szCurrentString[INO_C_wStringMaxLength];
    unsigned short wCurrentStringLength;
} INO_tdstKeyboardState;

typedef struct INO_tdstKeyboardRecord_ {
    unsigned short wNbKeyDown;
    unsigned short a_wKeyDown[INO_C_wMaxKeyDown];
    unsigned int   ulDate;
} INO_tdstKeyboardRecord;

typedef struct INO_PC_tdstAxisDeviceCaps_ {
    INO_tdstDevCaps  stDev;
    unsigned char    ucNbAxes;
    unsigned char    ucNbPOVs;
    unsigned char    aucPadA[2];
    INO_tdstAxisCaps a_stAxis[INO_C_wNbMaxAxis];
} INO_PC_tdstAxisDeviceCaps;

typedef struct INO_PC_tdstJoyState_ {
    unsigned char  m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned long   ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPadA[2];
    long            a_lAxis[INO_C_wNbMaxAxis];
} INO_PC_tdstJoyState;

typedef struct INO_PC_tdstJoyRecord_ {
    unsigned long   ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPad6[2];
    unsigned long   ulTimeCount;
} INO_PC_tdstJoyRecord;

typedef struct INO_PC_tdstMouseRecord_ {
    unsigned long   ulButtons;
    unsigned long   ulTimeCount;
} INO_PC_tdstMouseRecord;

struct INO_tdstDevice_;
typedef struct INO_PC_tdstMouseState_
{
    unsigned char  m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned long   ulButtons;
    long            lRawX;
    long            lRawY;
    long            lRawZ;
    unsigned char   aucPad2[0x0C];
    short           hGLDDevice;
    unsigned char   aucPad3[2];
    float           fScale;
    float           fPosX;
    float           fPosY;
    short (__cdecl *p_fnInitMouseState)(struct INO_tdstDevice_ *pDevice, short hDev);
    float           fAxis;
} INO_PC_tdstMouseState;

#define INO_M_uwType(hDev)       ((hDev)->m_uwType & 0xFF)
#define INO_M_uwSubType(hDev)    ((hDev)->m_uwType)
#define INO_M_ucNbButtons(hDev)  ((hDev)->m_p_stCaps->m_ucNbButtons)
#define INO_M_wReadDevice(hDev)  ((hDev)->m_pfnRead(hDev))
#define INO_M_bIsConnected(hDev) (((hDev)->m_p_stState->m_ucStatus & INO_C_ucConnected) != 0)
#define INO_M_bIsFocused(hDev)   (((hDev)->m_p_stState->m_ucStatus & INO_C_ucAcquired) != 0)
#define INO_M_bDeviceReady(hDev) (((hDev)->m_p_stState->m_ucStatus & (INO_C_ucConnected | INO_C_ucAcquired)) \
                                  == (INO_C_ucConnected | INO_C_ucAcquired))

short __cdecl INO_fn_wInit(HINSTANCE hInstance, HWND hWindow);
INO_tdhDevice __cdecl INO_fn_hCreateDevice(unsigned short uwType, short wHistoricSize);
short __cdecl INO_fn_wReleaseDevice(INO_tdhDevice hDevice);
short __cdecl INO_fn_wIsHandleValid(INO_tdhDevice hDev);
short __cdecl INO_fn_wReadAllDevices(unsigned short uwType, short wMode);
short __cdecl INO_fn_wActivateDevice(INO_tdhDevice hDev);
short __cdecl INO_fn_wGetNbDevices(unsigned short uwType);
short __cdecl INO_fn_wReadKeyboard(INO_tdstDevice *hDevice);

short __cdecl INO_PC_bInitDirectInput(HINSTANCE hInstance, HWND hWindow);

short __cdecl INO_PC_wAssignDeviceSlot(INO_tdstDevice *pDevice);

short __cdecl INO_fn_wAddActiveKey(short wKey);

short __cdecl INO_PC_wReadMouseDI(INO_tdstDevice *hDevice);

unsigned long __cdecl INO_PC_ulGetHistoricRecordFirstDword(INO_tdstDevice *pDevice, short wHistoryNum);

unsigned short __cdecl INO_PC_uwGetHistoricRecordSecondWord(INO_tdstDevice *pDevice, short wHistoryNum);

void __cdecl INO_PC_fn_vShutdown(void);

short __cdecl INO_PC_wCheckInitReturnZero(void *_pvIgnored);

INO_tdhDevice __cdecl INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize);

short __cdecl INO_PC_wInitMouseState(INO_tdstDevice *pDevice, short hDev);
