#include <stdint.h>

#define D_IPT_Input_VariableDefine
#include "IPT/IPT.h"
#undef D_IPT_Input_VariableDefine
#include "IPT/Specif/PC_Kwan.h"
#include "IPT/Specif/PC_Main.h"
#include "IPT/Specif/PC_Anal.h"
#include "IPT/IPT_Scpt.h"
#include "IPT/ErrIPT.h"
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"
#include "IPT/IPT_KDef.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "IPT/MemIPT.h"

unsigned char g_ucIPTModuleId = 0xFF;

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
    41, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21, 22,
    23, 24, 25, 26, 27, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 43, 86, 44, 45,
    46, 47, 48, 49, 50, 51, 52, 53, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 87, 88,
    183, 70, 105, 57, 1, 15, 58, 42, 54, 29, 157, 56, 184, 28, 14, 210, 211, 199, 207, 201,
    209, 200, 208, 203, 205, 197, 181, 55, 74, 78, 83, 82, 79, 80, 81, 75, 76, 77, 71, 72,
    73, 156, -1
};

struct IPT_tdstScriptValue_ IPT_g_hScriptPadValue[] =
{
    IPT_E_PadUp, IPT_E_PadDown, IPT_E_PadLeft, IPT_E_PadRight,
    IPT_E_JoyXValue, IPT_E_JoyYValue, IPT_E_JoyZValue, IPT_E_JoyRValue, IPT_E_JoyUValue, IPT_E_JoyVValue,
    IPT_E_PadButton0, IPT_E_PadButton1, IPT_E_PadButton2, IPT_E_PadButton3,
    IPT_E_PadButton4, IPT_E_PadButton5, IPT_E_PadButton6, IPT_E_PadButton7,
    IPT_E_PadButton8, IPT_E_PadButton9, IPT_E_PadButton10, IPT_E_PadButton11,
    IPT_E_PadButton12, IPT_E_PadButton13, IPT_E_PadButton14, IPT_E_PadButton15,
    IPT_E_PadButton16, IPT_E_PadButton17, IPT_E_PadButton18, IPT_E_PadButton19,
    IPT_E_PadButton20, IPT_E_PadButton21, IPT_E_PadButton22, IPT_E_PadButton23,
    IPT_E_PadButton24, IPT_E_PadButton25, IPT_E_PadButton26, IPT_E_PadButton27,
    IPT_E_PadButton28, IPT_E_PadButton29, IPT_E_PadButton30, IPT_E_PadButton31,
    IPT_E_JoyButton0, IPT_E_JoyButton1, IPT_E_JoyButton2, IPT_E_JoyButton3,
    IPT_E_JoyButton4, IPT_E_JoyButton5, IPT_E_JoyButton6, IPT_E_JoyButton7,
    IPT_E_JoyButton8, IPT_E_JoyButton9, IPT_E_JoyButton10, IPT_E_JoyButton11,
    IPT_E_JoyButton12, IPT_E_JoyButton13, IPT_E_JoyButton14, IPT_E_JoyButton15,
    IPT_E_JoyButton16, IPT_E_JoyButton17, IPT_E_JoyButton18, IPT_E_JoyButton19,
    IPT_E_JoyButton20, IPT_E_JoyButton21, IPT_E_JoyButton22, IPT_E_JoyButton23,
    IPT_E_JoyButton24, IPT_E_JoyButton25, IPT_E_JoyButton26, IPT_E_JoyButton27,
    IPT_E_JoyButton28, IPT_E_JoyButton29, IPT_E_JoyButton30, IPT_E_JoyButton31,
    0, 1, 2, 3, 4, 5, 6, 7, 8,
    -1
};

unsigned long IPT_g_ulPadAndJoyButtonFlag[] =
{
    0x00000001, 0x00000002, 0x00000040, 0x00000080, 0x00000010, 0x00000020, 0x00000004, 0x00000008,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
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

void __cdecl IPT_PC_fn_vCreateMouseDevice(long _lParam)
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

void IPT_fn_vDesinitInput(void)
{
    int i;
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        INO_fn_wInvalidateHandle(&IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    INO_fn_vRelease();
}

/* 0x00403C70 */
IPT_tdstEntryElement *__cdecl IPT_PC_fn_p_stFindEntryByName(char *szName)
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

/* 0x00403D70 */
void __cdecl IPT_PC_fn_vDesactivateAllEntryElements(void)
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

#if !defined(_AI_EXCLUDE_NEVER_USED_) && !defined(_FIRE_DEADCODE_U64_)
#endif

void IPT_fn_vActivateEntryElement(IPT_tdstEntryElement* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 1;
        _hEntryElement->lState = -2;
    }
}

void IPT_fn_vDesactivateEntryElement(IPT_tdstEntryElement* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 0;
        _hEntryElement->lState = -2;
    }
}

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
#ifdef ACP_PC_RETAIL_LAYOUT
typedef char IPT_ct_assert_HistoricElement_size[(sizeof(IPT_tdstHistoricElement) == 6) ? 1 : -1];
typedef char IPT_ct_assert_KeyWordElement_size[(sizeof(IPT_tdstKeyWordElement) == 0xC) ? 1 : -1];
typedef char IPT_ct_assert_EntryElement_size[(sizeof(IPT_tdstEntryElement) == 0x1C) ? 1 : -1];
typedef char IPT_ct_assert_lState_off[(offsetof(IPT_tdstEntryElement, lState) == 0x10) ? 1 : -1];
typedef char IPT_ct_assert_xAnalog_off[(offsetof(IPT_tdstEntryElement, xAnalogicValue) == 0x14) ? 1 : -1];
typedef char IPT_ct_assert_Input_KeyboardType[(offsetof(IPT_tdstInput, ucKeyboardType) == 0x16B0) ? 1 : -1];
typedef char IPT_ct_assert_Input_EventHistoric[(offsetof(IPT_tdstInput, hEventHistoric) == 0x16D0) ? 1 : -1];
typedef char IPT_ct_assert_Device_size[(sizeof(IPT_tdstDevice) == 0x124) ? 1 : -1];
#endif

void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime)
{
    unsigned int i;
    if (ulCurrentTime != 0) {
        for (i = 1; i < IPT_E_NumberOfDeviceEvent; i++)
            INO_fn_vForceFeedBackRunTime(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    }
}
