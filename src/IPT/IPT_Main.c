

#define __ERROR_STRINGS__


#define D_IPT_Input_VariableDefine
#include "IPT/IPT.h"
#undef D_IPT_Input_VariableDefine
#include "IPT/Specif/PC_Kwan.h"
#include "IPT/Specif/PC_Main.h"
#include "IPT/Specif/PC_Anal.h"
#include "IPT/IPT_Scpt.h"
#define D_IPT_Input_VariableDefine
#include "IPT/ErrIPT.h"
#undef D_IPT_Input_VariableDefine
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"
#include "IPT/IPT_KDef.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "IPT/MemIPT.h"
#include "cdapfn.h"
#include "IPT/IPT_Cmd.h"
#include <string.h>







struct IPT_tdstConvertValue_ IPT_g_ConvertAZERTYtoQWERTY[] =
{
    16, 30,
    17, 44,
    30, 16,
    39, 51,
    44, 17,
    50, 39,
    51, 50,
    -1, -1
};


struct IPT_tdstScriptValue_ IPT_g_hScriptKeyValue[] =
{
    "\262", 41,
    "1", 2,
    "2", 3,
    "3", 4,
    "4", 5,
    "5", 6,
    "6", 7,
    "7", 8,
    "8", 9,
    "9", 10,
    "0", 11,
    ")", 12,
    "=", 13,
    "A", 16,
    "Z", 17,
    "E", 18,
    "R", 19,
    "T", 20,
    "Y", 21,
    "U", 22,
    "I", 23,
    "O", 24,
    "P", 25,
    "^", 26,
    "$", 27,
    "Q", 30,
    "S", 31,
    "D", 32,
    "F", 33,
    "G", 34,
    "H", 35,
    "J", 36,
    "K", 37,
    "L", 38,
    "M", 39,
    "%", 40,
    "*", 43,
    "<", 86,
    "W", 44,
    "X", 45,
    "C", 46,
    "V", 47,
    "B", 48,
    "N", 49,
    ",", 50,
    ";", 51,
    ":", 52,
    "!", 53,
    "F1", 59,
    "F2", 60,
    "F3", 61,
    "F4", 62,
    "F5", 63,
    "F6", 64,
    "F7", 65,
    "F8", 66,
    "F9", 67,
    "F10", 68,
    "F11", 87,
    "F12", 88,
    "PrintScreen", 183,
    "Scroll", 70,
    "Pause", 105,
    " ", 57,
    "Esc", 1,
    "Tab", 15,
    "Caps", 58,
    "LeftShift", 42,
    "RightShift", 54,
    "LeftCtrl", 29,
    "RightCtrl", 157,
    "LeftAlt", 56,
    "RightAlt", 184,
    "Enter", 28,
    "Back", 14,
    "Ins", 210,
    "Del", 211,
    "Home", 199,
    "End", 207,
    "Prior", 201,
    "Next", 209,
    "Up", 200,
    "Down", 208,
    "Left", 203,
    "Right", 205,
    "VerrNum", 197,
    "Pad/", 181,
    "Pad*", 55,
    "Pad-", 74,
    "Pad+", 78,
    "Pad.", 83,
    "Pad0", 82,
    "Pad1", 79,
    "Pad2", 80,
    "Pad3", 81,
    "Pad4", 75,
    "Pad5", 76,
    "Pad6", 77,
    "Pad7", 71,
    "Pad8", 72,
    "Pad9", 73,
    "PadEnter", 156,
    "--Last--", -1
};


struct IPT_tdstScriptValue_ IPT_g_hScriptPadValue[] =
{
    "PadUp", IPT_E_PadUp,
    "PadDown", IPT_E_PadDown,
    "PadLeft", IPT_E_PadLeft,
    "PadRight", IPT_E_PadRight,
    "PadXValue", IPT_E_JoyXValue,
    "PadYValue", IPT_E_JoyYValue,
    "PadZValue", IPT_E_JoyZValue,
    "PadRValue", IPT_E_JoyRValue,
    "PadUValue", IPT_E_JoyUValue,
    "PadVValue", IPT_E_JoyVValue,
    "PadS0Value", IPT_E_JoyS0Value,
    "PadS1Value", IPT_E_JoyS1Value,
    "PadButton0", IPT_E_PadButton0,
    "PadButton1", IPT_E_PadButton1,
    "PadButton2", IPT_E_PadButton2,
    "PadButton3", IPT_E_PadButton3,
    "PadButton4", IPT_E_PadButton4,
    "PadButton5", IPT_E_PadButton5,
    "PadButton6", IPT_E_PadButton6,
    "PadButton7", IPT_E_PadButton7,
    "PadButton8", IPT_E_PadButton8,
    "PadButton9", IPT_E_PadButton9,
    "PadButton10", IPT_E_PadButton10,
    "PadButton11", IPT_E_PadButton11,
    "PadButton12", IPT_E_PadButton12,
    "PadButton13", IPT_E_PadButton13,
    "PadButton14", IPT_E_PadButton14,
    "PadButton15", IPT_E_PadButton15,
    "PadButton16", IPT_E_PadButton16,
    "PadButton17", IPT_E_PadButton17,
    "PadButton18", IPT_E_PadButton18,
    "PadButton19", IPT_E_PadButton19,
    "PadButton20", IPT_E_PadButton20,
    "PadButton21", IPT_E_PadButton21,
    "PadButton22", IPT_E_PadButton22,
    "PadButton23", IPT_E_PadButton23,
    "PadButton24", IPT_E_PadButton24,
    "PadButton25", IPT_E_PadButton25,
    "PadButton26", IPT_E_PadButton26,
    "PadButton27", IPT_E_PadButton27,
    "PadButton28", IPT_E_PadButton28,
    "PadButton29", IPT_E_PadButton29,
    "PadButton30", IPT_E_PadButton30,
    "PadButton31", IPT_E_PadButton31,
    "JoyButton0", IPT_E_JoyButton0,
    "JoyButton1", IPT_E_JoyButton1,
    "JoyButton2", IPT_E_JoyButton2,
    "JoyButton3", IPT_E_JoyButton3,
    "JoyButton4", IPT_E_JoyButton4,
    "JoyButton5", IPT_E_JoyButton5,
    "JoyButton6", IPT_E_JoyButton6,
    "JoyButton7", IPT_E_JoyButton7,
    "JoyButton8", IPT_E_JoyButton8,
    "JoyButton9", IPT_E_JoyButton9,
    "JoyButton10", IPT_E_JoyButton10,
    "JoyButton11", IPT_E_JoyButton11,
    "JoyButton12", IPT_E_JoyButton12,
    "JoyButton13", IPT_E_JoyButton13,
    "JoyButton14", IPT_E_JoyButton14,
    "JoyButton15", IPT_E_JoyButton15,
    "JoyButton16", IPT_E_JoyButton16,
    "JoyButton17", IPT_E_JoyButton17,
    "JoyButton18", IPT_E_JoyButton18,
    "JoyButton19", IPT_E_JoyButton19,
    "JoyButton20", IPT_E_JoyButton20,
    "JoyButton21", IPT_E_JoyButton21,
    "JoyButton22", IPT_E_JoyButton22,
    "JoyButton23", IPT_E_JoyButton23,
    "JoyButton24", IPT_E_JoyButton24,
    "JoyButton25", IPT_E_JoyButton25,
    "JoyButton26", IPT_E_JoyButton26,
    "JoyButton27", IPT_E_JoyButton27,
    "JoyButton28", IPT_E_JoyButton28,
    "JoyButton29", IPT_E_JoyButton29,
    "JoyButton30", IPT_E_JoyButton30,
    "JoyButton31", IPT_E_JoyButton31,
    "MouseXValue", 0,
    "MouseYValue", 1,
    "MouseZValue", 2,
    "LeftMouseButton", 3,
    "RightMouseButton", 4,
    "MiddleMouseButton", 5,
    "OtherMouseButton", 6,
    "AnyMouseButton", 7,
    "AllMouseButtons", 8,
    "--Last--", -1
};


unsigned long IPT_g_ulPadAndJoyButtonFlag[] =
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};


struct IPT_tdstScriptValue_ IPT_g_hScriptKeyWordValue[] =
{
    "And", IPT_E_KeyWord_And,
    "Or", IPT_E_KeyWord_Or,
    "Not", IPT_E_KeyWord_Not,
    "KeyJustPressed", IPT_E_KeyWord_KeyJustPressed,
    "KeyJustReleased", IPT_E_KeyWord_KeyJustReleased,
    "KeyPressed", IPT_E_KeyWord_KeyPressed,
    "KeyReleased", IPT_E_KeyWord_KeyReleased,
    "ActionJustValidated", IPT_E_KeyWord_ActionJustValidated,
    "ActionJustInvalidated", IPT_E_KeyWord_ActionJustInvalidated,
    "ActionValidated", IPT_E_KeyWord_ActionValidated,
    "ActionInvalidated", IPT_E_KeyWord_ActionInvalidated,
    "PadJustPressed", IPT_E_KeyWord_PadJustPressed,
    "PadJustReleased", IPT_E_KeyWord_PadJustReleased,
    "PadPressed", IPT_E_KeyWord_PadPressed,
    "PadReleased", IPT_E_KeyWord_PadReleased,
    "JoyAxeValue", IPT_E_KeyWord_JoystickAxeValue,
    "JoyAngularValue", IPT_E_KeyWord_JoystickAngularValue,
    "JoyTrueNormValue", IPT_E_KeyWord_JoystickTrueNormValue,
    "JoyCorrectedNormValue", IPT_E_KeyWord_JoystickCorrectedNormValue,
    "JoyJustPressed", IPT_E_KeyWord_JoystickJustPressed,
    "JoyJustReleased", IPT_E_KeyWord_JoystickJustReleased,
    "JoyPressed", IPT_E_KeyWord_JoystickPressed,
    "JoyReleased", IPT_E_KeyWord_JoystickReleased,
    "JoyOrPadJustPressed", IPT_E_KeyWord_JoystickOrPadJustPressed,
    "JoyOrPadJustReleased", IPT_E_KeyWord_JoystickOrPadJustReleased,
    "JoyOrPadPressed", IPT_E_KeyWord_JoystickOrPadPressed,
    "JoyOrPadReleased", IPT_E_KeyWord_JoystickOrPadReleased,
    "MouseAxeValue", IPT_E_KeyWord_MouseAxeValue,
    "MouseAxePos", IPT_E_KeyWord_MouseAxePosition,
    "MouseJustPressed", IPT_E_KeyWord_MouseJustPressed,
    "MouseJustReleased", IPT_E_KeyWord_MouseJustReleased,
    "MousePressed", IPT_E_KeyWord_MousePressed,
    "Sequence", IPT_E_KeyWord_Sequence,
    "Key", IPT_E_KeyWord_SequenceKey,
    "Pad", IPT_E_KeyWord_SequencePad,
    "--Last--", -1
};



IPT_tdfn_bIsKeyWordValid *IPT_p_fn_bIsKeyWordValid[38] =
{

    NULL,

    IPT_fn_bIsKeyWordValid_And,
    IPT_fn_bIsKeyWordValid_Or,
    IPT_fn_bIsKeyWordValid_Not,

    IPT_fn_bIsKeyWordValid_KeyJustPressed,
    IPT_fn_bIsKeyWordValid_KeyJustReleased,
    IPT_fn_bIsKeyWordValid_KeyPressed,
    IPT_fn_bIsKeyWordValid_KeyReleased,

    IPT_fn_bIsKeyWordValid_ActionJustValidated,
    IPT_fn_bIsKeyWordValid_ActionJustInvalidated,
    IPT_fn_bIsKeyWordValid_ActionValidated,
    IPT_fn_bIsKeyWordValid_ActionInvalidated,

    IPT_fn_bIsKeyWordValid_PadJustPressed,
    IPT_fn_bIsKeyWordValid_PadJustReleased,
    IPT_fn_bIsKeyWordValid_PadPressed,
    IPT_fn_bIsKeyWordValid_PadReleased,

    IPT_fn_bIsKeyWordValid_JoystickAxeValue,
    IPT_fn_bIsKeyWordValid_JoystickAngularValue,
    IPT_fn_bIsKeyWordValid_JoystickTrueNormValue,
    IPT_fn_bIsKeyWordValid_JoystickCorrectedNormValue,
    IPT_fn_bIsKeyWordValid_JoystickJustPressed,
    IPT_fn_bIsKeyWordValid_JoystickJustReleased,
    IPT_fn_bIsKeyWordValid_JoystickPressed,
    IPT_fn_bIsKeyWordValid_JoystickReleased,

    IPT_fn_bIsKeyWordValid_JoystickOrPadJustPressed,
    IPT_fn_bIsKeyWordValid_JoystickOrPadJustReleased,
    IPT_fn_bIsKeyWordValid_JoystickOrPadPressed,
    IPT_fn_bIsKeyWordValid_JoystickOrPadReleased,

    IPT_fn_bIsKeyWordValid_MouseAxeValue,
    IPT_fn_bIsKeyWordValid_MouseAxePosition,
    IPT_fn_bIsKeyWordValid_MouseJustPressed,
    IPT_fn_bIsKeyWordValid_MouseJustReleased,
    IPT_fn_bIsKeyWordValid_MousePressed,

    IPT_fn_bIsKeyWordValid_Sequence,
    IPT_fn_bIsKeyWordValid_SequenceKey,
    IPT_fn_bIsKeyWordValid_SequenceKeyEnd,
    IPT_fn_bIsKeyWordValid_SequencePad,
    IPT_fn_bIsKeyWordValid_SequencePadEnd
};


#include "IPT/IPT_Def.h"


#define IPT_PC_ulMemSizeStash LST2_M_DynamicGetNumberOfElements(&IPT_g_hInputStructure.hEntryElement)







#include "GLI/Memory.h"





extern void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);

unsigned long DAT_007C8FE0;



CDAPFN_DECLARE_GLOBAL(IPT_fn_vResetInputEntry);

unsigned char IPT_g_bInputEnabled = 1;
CDAPFN_DEFINE_RECORDS(IPT_fn_vResetInputEntry);


char *IPT_g_p_szValidKey = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
char *IPT_g_p_szValidKeyForChat = " ,.;:?/-+&!";

void * __cdecl HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char bTempMalloc);


void __cdecl IPT_fn_vFirstInitInput(void)
{
#line 42 "X:\\CPA\\tempgrp\\Ipt\\IPT_Main.c"
    Erm_M_InitErrMsg(IPT);
}


void __cdecl IPT_fn_vInitInput(short sHistoricSize, HINSTANCE hInstance, HWND hWindow, long lParam)
{
    INO_tdhDevice hDevice;
    long          i;
    long          j;

    IPT_fn_vInitCommandLines();


    IPT_g_hInputStructure.sEventHistoricSize = sHistoricSize;
    IPT_g_hInputStructure.hEventHistoric = (IPT_tdxHandleToHistoricElement)HMU_fn_p_vMalloc(sHistoricSize * sizeof(IPT_tdstHistoricElement), 0);
    memset(IPT_g_hInputStructure.hEventHistoric, 0, sHistoricSize * sizeof(IPT_tdstHistoricElement));

    memset(IPT_g_hInputStructure.p_ucKeyboardCounter, 0, sizeof(IPT_g_hInputStructure.p_ucKeyboardCounter));
    memset(IPT_g_hInputStructure.a_stDevice, 0, sizeof(IPT_g_hInputStructure.a_stDevice));
    memset(IPT_g_hInputStructure.p_ucMouseButtonsCounter, 0, sizeof(IPT_g_hInputStructure.p_ucMouseButtonsCounter));
    IPT_g_hInputStructure.ucOnePadActivate = 0;

    if (INO_fn_wInit(hInstance, hWindow))
    {
        hDevice = INO_fn_hCreateDevice(INO_C_uwKeyboard, 2);
        if (hDevice != NULL)
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice = IPT_C_ValideDevice;
            IPT_g_hInputStructure.ucKeyboardType = (unsigned char)(INO_PC_M_pKeyboardCaps(hDevice)->wIsAzerty ? 1 : 2);
        }
        IPT_g_hInputStructure.ucOnePadActivate = IPT_C_ValideDevice;
        for (i = 0; i < INO_fn_wGetNbDevices(INO_C_uwJoystick); i++)
        {
            hDevice = INO_fn_hCreateDevice(INO_C_uwJoystick, 2);
            if (hDevice != NULL)
            {
                if (INO_M_bIsConnected(hDevice))
                {
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hDeviceHandle = hDevice;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].ucValideAndActiveDevice = IPT_C_ValideDevice;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmin = -50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmax = 50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmin = -50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmax = 50;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXcenter = 0;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYcenter = 0;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeX = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeY = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyUp = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyDown = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyLeft = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyRight = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeySpeedUp = NULL;
                    IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].bCancelKeyboardInertia = 0;
                    for (j = 0; j < 16; j++)
                    {
                        IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickButtons[j] = 0;
                        IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyButtons[j] = 0;
                    }
                }
                else
                    INO_fn_wReleaseDevice(hDevice);
            }
        }
        IPT_fn_vCreateMouseDevice(lParam);
    }
}


INO_tdhDevice __cdecl FUN_00403980(long i)
{
    INO_tdhDevice hDevice;
    long          j;

    hDevice = INO_fn_hCreateDevice(INO_C_uwJoystick, 2);
    if (hDevice != NULL)
    {
        if (INO_M_bIsConnected(hDevice))
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].ucValideAndActiveDevice = IPT_C_ActivateDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmin = -50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXmax = 50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmin = -50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYmax = 50;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickXcenter = 0;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].cJoystickYcenter = 0;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeX = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickAxeY = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyUp = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyDown = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyLeft = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyRight = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeySpeedUp = NULL;
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].bCancelKeyboardInertia = 0;
            for (j = 0; j < 16; j++)
            {
                IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hJoystickButtons[j] = 0;
                IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].hKeyButtons[j] = 0;
            }
            IPT_g_hInputStructure.ucOnePadActivate = IPT_C_ActivateDevice;
        }
        else
            INO_fn_wReleaseDevice(hDevice);
    }
    return hDevice;
}


void __cdecl FUN_00403A50(HINSTANCE hInstance, HWND hWindow, long lParam)
{
    INO_tdhDevice hDevice;
    long          i;

    if (INO_fn_wInit(hInstance, hWindow))
    {
        hDevice = INO_fn_hCreateDevice(INO_C_uwKeyboard, 2);
        if (hDevice != NULL)
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice = IPT_C_ActivateDevice;
            IPT_g_hInputStructure.ucKeyboardType = (unsigned char)(INO_PC_M_pKeyboardCaps(hDevice)->wIsAzerty ? 1 : 2);
        }
        IPT_g_hInputStructure.ucOnePadActivate = IPT_C_ValideDevice;

        for (i = 0; i < IPT_E_MouseDeviceEvent; i++)
            IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + i].ucValideAndActiveDevice = 0;
        for (i = 0; i < INO_fn_wGetNbDevices(INO_C_uwJoystick); i++)
            FUN_00403980(i);
        IPT_PC_g_bMouseEnabled = 1;
        IPT_fn_vCreateMouseDevice(lParam);
    }
}


void __cdecl IPT_fn_vCreateMouseDevice(long _lParam)
{
    INO_tdhDevice hDevice;

    if (IPT_PC_g_bMouseEnabled != 0 && IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle == (void *)0)
    {
        hDevice = INO_PC_hCreateMouseDevice(2);
        if (hDevice != (INO_tdhDevice)0 && INO_M_bIsConnected(hDevice))
        {
            IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle = hDevice;
            IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice = IPT_C_ActivateDevice;
            ((INO_PC_tdstMouseState *)hDevice->m_p_stState)->p_fnInitMouseState = INO_PC_wInitMouseState;
            ((INO_PC_tdstMouseState *)hDevice->m_p_stState)->p_fnInitMouseState(hDevice, (short)_lParam);
        }
    }
}

/* 0x00403B50 */
void IPT_fn_vDesinitInput(void)
{
    int i;
    IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        INO_fn_wInvalidateHandle(&IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    INO_fn_vRelease();
}




void IPT_fn_vDesinitInputWhenLoadSnapshot()
{
    IPT_fn_vDesinitInput();
}


void __cdecl FUN_00403B90(IPT_tdstPadReadingOutput *p_stPadReadingOutput)
{
    p_stPadReadingOutput->wHorizontalAxis = 0;
    p_stPadReadingOutput->wVerticalAxis = 0;
    p_stPadReadingOutput->xAnalogForce = 0.0f;
    p_stPadReadingOutput->xRotationAngle = 0.0f;
    p_stPadReadingOutput->xTrueAnalogForce = 0.0f;
    p_stPadReadingOutput->lSector = 0;
}


void CDAPFN0506_X_IPT_fn_vResetInputEntry(void)
{
    if (CDAPFN0506_IPT_fn_vResetInputEntry.ulState == 0) CDAPFN0506_X_IPT_fn_vResetInputEntry();
    CDAPFN_ENDMARK(CDAPFN0506_X_IPT_fn_vResetInputEntry);
}


void IPT_fn_vResetInputEntry(void)
{
    unsigned long i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
    {
        IPT_g_hInputStructure.d_stEntryElementArray[i].lState = -2;
        IPT_g_hInputStructure.d_stEntryElementArray[i].xAnalogicValue = 0.0f;
    }
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        FUN_00403B90(&IPT_g_hInputStructure.a_stDevice[i].stPadReadingOutput);
    CDAPFN_ENDMARK(IPT_fn_vResetInputEntry);
}


unsigned char IPT_fn_bIsEnabled(void)
{
    return IPT_g_bInputEnabled;
}


IPT_tdstEntryElement *__cdecl IPT_fn_hGetEntryActionHandleForOptions(char *szName)
{
    IPT_tdstEntryElement *hFound;
    unsigned long         ulI;

    hFound = NULL;
    for (ulI = 0; ulI < IPT_g_hInputStructure.ulNumberOfEntryElement; ulI++)
    {
        if (IPT_g_hInputStructure.d_stEntryElementArray[ulI].p_szEntryName != NULL
            && _stricmp(IPT_g_hInputStructure.d_stEntryElementArray[ulI].p_szEntryName, szName) == 0)
        {
            hFound = &IPT_g_hInputStructure.d_stEntryElementArray[ulI];
        }
    }
    return hFound;
}


char *IPT_fn_szGetEntryActionName(IPT_tdxHandleToEntryElement hKeyActionHandle)
{
    if (hKeyActionHandle != NULL)
        return hKeyActionHandle->p_szActionName;
    return NULL;
}


unsigned char IPT_fn_bIsAValidEntryActionHandle(IPT_tdxHandleToEntryElement hKeyActionHandle)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    if (hKeyActionHandle != NULL)
        for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
            if (hKeyActionHandle == &IPT_g_hInputStructure.d_stEntryElementArray[i])
                bReturn = IPT_C_TRUE;
    return bReturn;
}


unsigned long IPT_fn_ulNumberOfEntryAction(void)
{
    return IPT_g_hInputStructure.ulNumberOfEntryElement;
}


void IPT_fn_vEnableInput(unsigned char bEnable)
{
    if (bEnable != IPT_g_bInputEnabled)
    {
        if (!bEnable)
            IPT_fn_vResetInputEntry();
        IPT_g_bInputEnabled = bEnable;
    }
}


char *IPT_fn_szEntryActionNumber(unsigned long _ulEntryAction)
{
    char *szName = NULL;

    if (_ulEntryAction < IPT_fn_ulNumberOfEntryAction())
        szName = IPT_fn_szGetEntryActionName(&IPT_g_hInputStructure.d_stEntryElementArray[_ulEntryAction]);
    return szName;
}

/* 0x00403D40 */
void __cdecl IPT_fn_vActivateAllEntryElements(void)
{
    IPT_tdstEntryElement *hEntryElement;
    unsigned long         ulI;

    for (ulI = 0, hEntryElement = IPT_g_hInputStructure.d_stEntryElementArray;
         ulI < IPT_g_hInputStructure.ulNumberOfEntryElement;
         ulI++, hEntryElement++)
    {
        IPT_fn_vActivateEntryElement(hEntryElement);
    }
}


#if !defined(_AI_EXCLUDE_NEVER_USED_) && !defined(_FIRE_DEADCODE_U64_)
#endif



void __cdecl IPT_fn_vDesactivateAllEntryElements(void)
{
    IPT_tdstEntryElement *hEntryElement;
    unsigned long         ulI;

    for (ulI = 0, hEntryElement = IPT_g_hInputStructure.d_stEntryElementArray;
         ulI < IPT_g_hInputStructure.ulNumberOfEntryElement;
         ulI++, hEntryElement++)
    {
        IPT_fn_vDesactivateEntryElement(hEntryElement);
    }
}

/* 0x00403DA0 */
void IPT_fn_vActivateEntryElement(IPT_tdstEntryElement* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 1;
        _hEntryElement->lState = -2;
    }
}

/* 0x00403DC0 */
void IPT_fn_vDesactivateEntryElement(IPT_tdstEntryElement* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 0;
        _hEntryElement->lState = -2;
    }
}


unsigned char IPT_fn_bGetActivationFlagOfEntryElement(IPT_tdxHandleToEntryElement _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->bIsActivate;
    return IPT_C_FALSE;
}


struct IPT_tdstCommandElement_ *IPT_fn_hGetCommandHandle(char *_szCommandName)
{
    struct IPT_tdstCommandElement_ *hCommand = NULL;
    unsigned long i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfCommandElement; i++)
        if (_stricmp(IPT_g_hInputStructure.d_stCommandElementArray[i].p_szCommandName, _szCommandName) == 0)
            hCommand = &IPT_g_hInputStructure.d_stCommandElementArray[i];
    return hCommand;
}


char *IPT_fn_szGetCommandActionName(struct IPT_tdstCommandElement_ *hCommand)
{
    return hCommand->p_szCommandName;
}


unsigned char IPT_fn_bIsMouseControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
        bReturn = IPT_C_TRUE;
    return bReturn;
}


unsigned char IPT_fn_bIsKeyboardControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
        bReturn = IPT_C_TRUE;
    return bReturn;
}


unsigned char IPT_fn_bIsPaddleControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    for (i = IPT_E_Pad00DeviceEvent; i <= IPT_E_Pad15DeviceEvent; i++)
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ActivateDevice)
            bReturn = IPT_C_TRUE;
    return bReturn;
}


unsigned char IPT_fn_bIsJoystickControlAvailable(void)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    for (i = IPT_E_Pad00DeviceEvent; i <= IPT_E_Pad15DeviceEvent; i++)
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ValideDevice
            || IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ActivateDevice)
            bReturn = IPT_C_TRUE;
    return bReturn;
}


char IPT_fn_cGetValidAsciiKey(char *p_szValideKey)
{
    char cKey = (char)INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle)->wLastASCII;

    if (strchr(p_szValideKey, cKey) == NULL)
        cKey = 0;
    return cKey;
}

/* 0x00403F10 */
void IPT_fn_vDesactiveJoystickAndPadControl(void)
{
    unsigned int i;
    for (i = 2; i <= 17; i++) {
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == 2) {
            IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice = 1;
            INO_fn_wDeactivateDevice(IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
        }
    }
}


void IPT_fn_vActiveJoystickControl(void)
{
	unsigned long i;
	for (i=IPT_E_Pad00DeviceEvent;i<=IPT_E_Pad15DeviceEvent;i++)
	{
		if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice==IPT_C_ValideDevice)
		{
			IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice=IPT_C_ActivateDevice;
			INO_fn_wActivateDevice((INO_tdhDevice)IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
		}
	}
}


void IPT_fn_vActivePaddleControl(void)
{
	unsigned long i;
	for (i=IPT_E_Pad00DeviceEvent;i<=IPT_E_Pad15DeviceEvent;i++)
	{
		if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice==IPT_C_ValideDevice)
		{
			IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice=IPT_C_ActivateDevice;
			INO_fn_wActivateDevice((INO_tdhDevice)IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
		}
	}
}

/* 0x00403F90 */
IPT_tdxHandleToEntryElement __cdecl IPT_fn_hSearchElementInOptionWithKeyWord(signed short _swEntryType, signed short swPadNumber, signed short _swKeyValue)
{
    unsigned long i;
    IPT_tdxHandleToEntryElement hEntryElement;
    IPT_tdxHandleToEntryElement hAction = NULL;
    IPT_tdxHandleToKeyWordElement hNextElement;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
    {
        hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
        if (hEntryElement->p_szEntryName != NULL)
        {
            if (_swEntryType == IPT_E_KeyWord_KeyPressed)
            {
                hNextElement = &hEntryElement->d_stKeyWordElementArray[0];
                if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
                {
                    hNextElement = &hEntryElement->d_stKeyWordElementArray[1];
                    if (hNextElement->u_ElementUnion.swKey == _swKeyValue)
                        hAction = hEntryElement;
                }
            }
            else if (_swEntryType == IPT_E_KeyWord_JoystickOrPadPressed)
            {
                hNextElement = &hEntryElement->d_stKeyWordElementArray[0];
                if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
                {
                    hNextElement = &hEntryElement->d_stKeyWordElementArray[1];
                    if (hNextElement->u_ElementUnion.swPadNumber == swPadNumber)
                    {
                        hNextElement = &hEntryElement->d_stKeyWordElementArray[2];
                        if (hNextElement->u_ElementUnion.swKey == _swKeyValue)
                            hAction = hEntryElement;
                    }
                }
            }
        }
    }
    return hAction;
}

/* 0x00404000 */
unsigned char __cdecl IPT_fn_bModifyIPTAction(IPT_tdstEntryElement *_hElementToChange,
                                              IPT_tdstEntryElement *_hReplacingElement)
{
    long lI;


    for (lI = 0; lI < (long)_hElementToChange->ulNumberOfKeyWordElement; lI++)
        if (_hElementToChange->d_stKeyWordElementArray[lI].u_ElementUnion.swKeyWord == IPT_E_KeyWord_ActionValidated)
        {
            _hElementToChange->d_stKeyWordElementArray[lI + 1].u_ElementUnion.hEntryElement = _hReplacingElement;
            return IPT_C_TRUE;
        }
    return IPT_C_FALSE;
}

#if !defined(_AI_EXCLUDE_NEVER_USED_) && !defined(_FIRE_DEADCODE_U64_)
#endif



void IPT_fn_vResetIPTValueToDefault(IPT_tdxHandleToEntryElement _hElement)
{
    unsigned long i;

    for (i = 0; i < _hElement->ulNumberOfKeyWordElement; i++)
        _hElement->d_stKeyWordElementArray[i].u_ElementUnion = _hElement->d_stKeyWordElementArray[i].u_ElementUnionDefault;
}


unsigned char IPT_fn_bChangeIPTValue(IPT_tdstEntryElement *_hElement, unsigned char ucWhichTest)
{
    short                 swPadNumber;
    unsigned char         ucReturn = IPT_C_FALSE;
    unsigned long         i;
    unsigned char         bFlag = IPT_C_FALSE;
    INO_tdhDevice         hPad;
    INO_tdhDevice         hKeyboard = IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    IPT_tdstEntryElement *hExchangeEntry;
    IPT_tdstKeyWordElement *hNextElement;

    hNextElement = &_hElement->d_stKeyWordElementArray[0];
    if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboard), 1))
        ucReturn = IPT_C_TRUE;
    else if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
    {
        hNextElement++;
        for (i = 0; IPT_g_hScriptKeyValue[i].swKeyValue != -1 && !INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboard), IPT_g_hScriptKeyValue[i].swKeyValue); i++);
        if (IPT_g_hScriptKeyValue[i].swKeyValue != -1 && IPT_fn_p_szGetNameOfKeyName(IPT_g_hScriptKeyValue[i].swKeyValue, 0) != NULL)
        {
            hExchangeEntry = IPT_fn_hSearchElementInOptionWithKeyWord(IPT_E_KeyWord_KeyPressed, 0, IPT_g_hScriptKeyValue[i].swKeyValue);
            if (ucWhichTest == IPT_C_Duplicate)
                bFlag = IPT_C_TRUE;
            else if (ucWhichTest == IPT_C_NoDuplicate)
            {
                if (hExchangeEntry == NULL || hExchangeEntry == _hElement)
                    bFlag = IPT_C_TRUE;
            }
            else if (ucWhichTest == IPT_C_Exchange)
            {
                bFlag = IPT_C_TRUE;
                if (hExchangeEntry != NULL && hExchangeEntry != _hElement)
                    hExchangeEntry->d_stKeyWordElementArray[1].u_ElementUnion.swKey = hNextElement->u_ElementUnion.swKey;
            }
            if (bFlag)
            {
                hNextElement->u_ElementUnion.swKey = IPT_g_hScriptKeyValue[i].swKeyValue;
                ucReturn = IPT_C_TRUE;
            }
        }
    }
    else if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
    {
        hNextElement++;
        swPadNumber = hNextElement->u_ElementUnion.swPadNumber;
        hPad = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + swPadNumber].hDeviceHandle;
        if (hPad)
        {
            hNextElement++;
            for (i = IPT_E_PadFirstButton; i <= IPT_E_PadLastButton && !INO_PC_M_bJoystickButtonJustPressed(hPad, IPT_g_ulPadAndJoyButtonFlag[i - IPT_E_PadFirstButton]); i++);
            if (i <= IPT_E_PadLastButton)
            {
                hExchangeEntry = IPT_fn_hSearchElementInOptionWithKeyWord(IPT_E_KeyWord_JoystickOrPadPressed, swPadNumber, IPT_g_hScriptPadValue[i].swKeyValue);
                if (ucWhichTest == IPT_C_Duplicate)
                    bFlag = IPT_C_TRUE;
                else if (ucWhichTest == IPT_C_NoDuplicate)
                {
                    if (hExchangeEntry == NULL || hExchangeEntry == _hElement)
                        bFlag = IPT_C_TRUE;
                }
                else if (ucWhichTest == IPT_C_Exchange)
                {
                    bFlag = IPT_C_TRUE;
                    if (hExchangeEntry != NULL && hExchangeEntry != _hElement)
                        hExchangeEntry->d_stKeyWordElementArray[2].u_ElementUnion.swKey = hNextElement->u_ElementUnion.swKey;
                }
                if (bFlag)
                {
                    hNextElement->u_ElementUnion.swKey = IPT_g_hScriptPadValue[i].swKeyValue;
                    ucReturn = IPT_C_TRUE;
                }
            }
        }
        else
            ucReturn = IPT_C_TRUE;
    }
    return ucReturn;
}


char *__cdecl IPT_fn_szGetStringOf(IPT_tdxHandleToEntryElement hEntry)
{
    IPT_tdstKeyWordElement *p_stKeyWord;
    unsigned short          uwType;
    unsigned char           ucSelector;


    p_stKeyWord = hEntry->d_stKeyWordElementArray;
    uwType = (unsigned short)p_stKeyWord->u_ElementUnion.swKeyWord;
    if (uwType == (unsigned short)IPT_E_KeyWord_KeyPressed)
    {
        ucSelector = IPT_g_hInputStructure.ucKeyboardType;
        p_stKeyWord++;
        if (ucSelector == 1)
            return IPT_fn_p_szGetNameOfKeyName((unsigned short)p_stKeyWord->u_ElementUnion.swKey, 0);
        return IPT_fn_p_szGetNameOfKeyName((unsigned short)p_stKeyWord->u_ElementUnion.swKey, 1);
    }
    if (uwType == (unsigned short)IPT_E_KeyWord_JoystickOrPadPressed)
        return IPT_fn_p_szGetNameOfKeyName((unsigned short)(p_stKeyWord[2].u_ElementUnion.swKey | 0x8000), 0);
    return NULL;
}


unsigned long IPT_fn_ulGetUniqueValueForHandle(IPT_tdxHandleToEntryElement _hElement)
{
    unsigned long                 ulReturn;
    IPT_tdxHandleToKeyWordElement hNextElement;

    if (_hElement == NULL)
        return -1;
    hNextElement = _hElement->d_stKeyWordElementArray;
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MousePressed)
    {
        ulReturn = (hNextElement->u_ElementUnion.swKeyWord - 1) << 24;
        hNextElement++;
        if (_hElement->ulNumberOfKeyWordElement == 3)
        {
            ulReturn |= hNextElement->u_ElementUnion.swPadNumber << 16;
            hNextElement++;
        }
        ulReturn |= hNextElement->u_ElementUnion.swKey;
        return ulReturn;
    }
    return -1;
}


void IPT_fn_vSetUniqueValueForHandle(IPT_tdxHandleToEntryElement _hElement, unsigned long _ulValue)
{
    IPT_tdxHandleToKeyWordElement hNextElement;

    if (_hElement == NULL || _ulValue == 0 || _ulValue == -1)
        return;
    hNextElement = _hElement->d_stKeyWordElementArray;
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_PadReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustPressed ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MouseJustReleased ||
        hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_MousePressed)
    {
        hNextElement->u_ElementUnion.swKeyWord = (short)(((_ulValue & 0xff000000) >> 24) - 4095);
        hNextElement++;
        if (_hElement->ulNumberOfKeyWordElement == 3)
        {
            hNextElement->u_ElementUnion.swPadNumber = (short)((_ulValue & 0x00ff0000) >> 16);
            hNextElement++;
        }
        hNextElement->u_ElementUnion.swKey = (short)_ulValue;
    }
}


IPT_tdxHandleToKeyWordElement IPT_fn_hAllocKeyWord(void)
{
    return (IPT_tdxHandleToKeyWordElement)HMU_fn_p_vMalloc(sizeof(IPT_tdstKeyWordElement), 1);
}


unsigned long IPT_fn_ulGetNumberOfKeyAndPadDefine(void)
{
    unsigned long i;

    for (i = 0; IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff; i++);
    return i;
}

/* 0x004044B0 */
char *__cdecl IPT_fn_p_szGetNameOfKeyName(unsigned short uwKeyCode, unsigned char ucFrenchOrAmerican)
{
    long  i;
    char *p_szName = NULL;


    for (i = 0; IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff && uwKeyCode != IPT_gd_hKeyAndPadDefine[i].uwBasedKey; i++);
    if (IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff)
    {
        if (ucFrenchOrAmerican == 0)
            p_szName = IPT_gd_hKeyAndPadDefine[i].p_szFrenchKey;
        else if (ucFrenchOrAmerican == 1)
            p_szName = IPT_gd_hKeyAndPadDefine[i].p_szAmericanKey;
    }
    return p_szName;
}














#include "AI/GSParam.h"
#include "AI/ProtFild.h"





#include "acp_base.h"
#include "IPT/IPT_Str.h"
#include <stddef.h>
typedef char IPT_ct_assert_HistoricElement_size[(sizeof(IPT_tdstHistoricElement) == 6) ? 1 : -1];
typedef char IPT_ct_assert_KeyWordElement_size[(sizeof(IPT_tdstKeyWordElement) == 0xC) ? 1 : -1];
typedef char IPT_ct_assert_EntryElement_size[(sizeof(IPT_tdstEntryElement) == 0x1C) ? 1 : -1];
typedef char IPT_ct_assert_lState_off[(offsetof(IPT_tdstEntryElement, lState) == 0x10) ? 1 : -1];
typedef char IPT_ct_assert_xAnalog_off[(offsetof(IPT_tdstEntryElement, xAnalogicValue) == 0x14) ? 1 : -1];
typedef char IPT_ct_assert_Input_KeyboardType[(offsetof(IPT_tdstInput, ucKeyboardType) == 0x16B0) ? 1 : -1];
typedef char IPT_ct_assert_Input_EventHistoric[(offsetof(IPT_tdstInput, hEventHistoric) == 0x16D0) ? 1 : -1];
typedef char IPT_ct_assert_Device_size[(sizeof(IPT_tdstDevice) == 0x124) ? 1 : -1];

extern signed char INO_fn_cPreCreateConstantFFBEffect(INO_tdhDevice hDev, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
extern void INO_fn_vDeletePreCreatedConstantFFBEffect(INO_tdhDevice hDev, signed char cEffectNumber);
extern void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(INO_tdhDevice hDev);
extern void INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber);
extern void INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber);
extern signed char INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
extern void INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber);
extern void INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, INO_tdhDevice hDev);
extern void INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime);
extern signed char INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime);
extern void INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime);
extern void INO_fn_vResumeAllFFBEffectForAllDevice(void);


unsigned char IPT_fn_ucScanForAnASCIIKey(void)
{
    char cKey;

    cKey = INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle)->wLastASCII;
    if (cKey == 27 || cKey == 13 || cKey == 8)
        return cKey;
    if (strchr(IPT_g_p_szValidKey, cKey) == NULL)
        cKey = 0;
    return cKey;
}


unsigned char IPT_fn_ucGetLastKeyPressedForChat(void)
{
    unsigned char ucKey;

    ucKey = INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle)->wLastASCII;
    if (ucKey == 27 || ucKey == 13 || ucKey == 8 || (ucKey >= 'a' && ucKey <= 'z') || ucKey <= 9 || (ucKey >= 'A' && ucKey <= 'Z'))
        return ucKey;
    if (strchr(IPT_g_p_szValidKeyForChat, ucKey) == NULL)
        return -1;
    return ucKey;
}


signed char __cdecl IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cPreCreateConstantFFBEffect(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
}


void __cdecl IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vDeletePreCreatedConstantFFBEffect(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}


void __cdecl IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber)
{
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle);
}


void __cdecl IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
}


void __cdecl IPT_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStartPreCreatedFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}


void __cdecl IPT_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStopPreCreatedFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}


signed char __cdecl IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
}


void __cdecl IPT_fn_vStopFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStopFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}


void __cdecl IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned long ulCurrentTime, unsigned char ucPadNumber)
{
    INO_fn_vStopAllFFBEffectForDevice(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle);
}


void __cdecl IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime)
{
    INO_fn_vStopAllFFBEffectForAllDevice(ulCurrentTime);
}


signed char __cdecl IPT_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cStopFFBEffectWithFade(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber, xFadeOutStopValue, xFadeOutTime);
}


void __cdecl IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime)
{
    INO_fn_vPauseAllFFBEffectForAllDevice(ulCurrentTime);
}


void __cdecl IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime)
{
    INO_fn_vResumeAllFFBEffectForAllDevice();
}


void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime)
{
    unsigned int i;
    if (ulCurrentTime != 0) {
        for (i = 1; i < IPT_E_NumberOfDeviceEvent; i++)
            INO_fn_vForceFeedBackRunTime(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    }
}
