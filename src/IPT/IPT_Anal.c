#define IPT_ANAL_DEFINES_PREDICATES
#include "IPT/IPT.h"
#include "IPT/Specif/PC_Kwan.h"
#include "IPT/IPT_Anal.h"
#include "IPT/IPT_Kwan.h"
#include "IPT/Specif/PC_Anal.h"
#include "IPT/IPT_Hist.h"
#include "GAM.h"
#include "ERM/CpaError.h"

IPT_tdstEntryElement   *IPT_g_h_ActualEntryInput;
IPT_tdstKeyWordElement *IPT_g_hNextParameter;

#include "INO/INO.h"

#define IPT_PC_wPollDevice(hDevice) INO_M_wReadDevice((INO_tdstDevice *)(hDevice))

#include <stdio.h>
#include <stdlib.h>
#include "GLI/GLD.h"
#include "FIL/FIL_Pub.h"
#include <limits.h>
#include <stdlib.h>
#include "IPT/IPT_KDef.h"
#include "INO/Specif/PC_INO.h"
#include "IPT/IPT_Main.h"

long __cdecl IPT_fn_bIsJustValidated(IPT_tdstEntryElement *_hEntryElement);

void __cdecl IPT_fn_vReadInput(unsigned int ulCurrentTime)
{
    unsigned long          i;
    IPT_tdstEntryElement  *hEntryElement;
    unsigned char          ucIsActionValid;
    unsigned char          ucAnyDeviceHasInput = IPT_C_FALSE;
    long                   lState;

    if (IPT_g_hInputStructure.ucOnePadActivate == IPT_C_ActivateDevice)
    {
        if ((short)INO_fn_wReadAllDevices(INO_C_uwJoystick, INO_C_wConnectedDevices) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_wPollDevice(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_PC_g_bMouseEnabled != 0 &&
        IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_wPollDevice(IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_fn_bIsEnabled())
    {
        if (ucAnyDeviceHasInput == IPT_C_TRUE)
        {

            IPT_fn_vActualizeHistoric();
            IPT_g_hInputStructure.bAtLeastOneActionIsValidated = 0;

            for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
            {
                hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
                if (hEntryElement->bIsActivate == IPT_C_TRUE)
                {
                    ucIsActionValid = IPT_fn_bIsEntryActionValid(hEntryElement);
                    IPT_g_hInputStructure.bAtLeastOneActionIsValidated |= ucIsActionValid;

                    if (ucIsActionValid == IPT_C_TRUE && (unsigned char)IPT_fn_bIsValidated(hEntryElement))
                    {
                        lState = hEntryElement->lState + 1;
                        if (lState > LONG_MAX)
                            lState = LONG_MAX;
                        hEntryElement->lState = lState;
                    }
                    else if (ucIsActionValid == IPT_C_FALSE && (unsigned char)IPT_fn_bIsInvalidated(hEntryElement))
                    {
                        lState = hEntryElement->lState - 1;
                        if (lState < LONG_MIN)
                            lState = LONG_MIN;
                        hEntryElement->lState = lState;
                    }
                    else if (ucIsActionValid == IPT_C_FALSE && (unsigned char)IPT_fn_bIsValidated(hEntryElement))
                        hEntryElement->lState = -1;
                    else if (ucIsActionValid == IPT_C_TRUE && (unsigned char)IPT_fn_bIsInvalidated(hEntryElement))
                        hEntryElement->lState = 1;
                }
            }
        }
        IPT_fn_vForceFeedBackRunTime(ulCurrentTime);
    }
}

long __cdecl IPT_fn_bIsJustValidated(IPT_tdstEntryElement *_hEntryElement)
{
    if (_hEntryElement != NULL && _hEntryElement->lState == 1)
        return IPT_C_TRUE;
    return IPT_C_FALSE;
}

/* 0x00406FD0 */
unsigned char IPT_fn_bIsJustInvalidated(IPT_tdstEntryElement* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState == -1)) ?
        (unsigned char)1 : (unsigned char)0;
}

long IPT_fn_lHowManyFrame(IPT_tdstEntryElement *hEntryElement)
{
    return hEntryElement != NULL ? hEntryElement->lState : -2;
}

unsigned long IPT_fn_ulHowManyAbsoluteFrame(IPT_tdstEntryElement *hEntryElement)
{
    return hEntryElement != NULL ? (hEntryElement->lState >= 0 ? hEntryElement->lState : -hEntryElement->lState) : 0;
}

/* 0x00407050 */
float IPT_fn_xGetAnalogicValue(IPT_tdstEntryElement* _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->xAnalogicValue;
    return 0.0f;
}

#include "GAM/STRUCTUR/Engmode.h"
#include <limits.h>

long __cdecl IPT_fn_bIsValidated(IPT_tdstEntryElement *_hEntryElement);
long __cdecl IPT_fn_bIsInvalidated(IPT_tdstEntryElement *_hEntryElement);

/* 0x00406FB0 */
long __cdecl IPT_fn_bIsValidated(IPT_tdstEntryElement *_hEntryElement)
{
    if (_hEntryElement != NULL && _hEntryElement->lState > 0)
        return IPT_C_TRUE;
    return IPT_C_FALSE;
}

/* 0x00406FF0 */
long __cdecl IPT_fn_bIsInvalidated(IPT_tdstEntryElement *_hEntryElement)
{

    if (_hEntryElement != NULL && _hEntryElement->lState >= 0)
        return IPT_C_FALSE;
    return IPT_C_TRUE;
}

extern unsigned int INO_PC_ulGetHistoricRecordFirstDword(struct stDevice* _hDev);

unsigned char __cdecl IPT_fn_bAKeyJustPressed(void)
{
    INO_tdstDevice          *pDevice;
    IPT_tdxHandleToScriptValue hKeyList;
    IPT_tdstKeyAndPadDefine *hDefine;

    hKeyList = IPT_g_hScriptKeyValue;
    pDevice  = IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    for (; hKeyList->swKeyValue != -1; hKeyList++)
    {
        if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(pDevice), hKeyList->swKeyValue))
        {
            for (hDefine = IPT_gd_hKeyAndPadDefine; hDefine->uwBasedKey != 0xffff; hDefine++)
            {
                if ((unsigned short)hKeyList->swKeyValue == hDefine->uwBasedKey)
                    return IPT_C_TRUE;
            }
        }
    }
    return IPT_C_FALSE;
}

unsigned char IPT_fn_bAButtonPadJustPressed(void)
{
    int j;
    int i;
    struct stDevice* hPad;

    if (IPT_g_hInputStructure.ucOnePadActivate == 2)
    {
        for (i = 2; i < IPT_E_NumberOfDeviceEvent; i++)
        {
            j = 12;
            hPad = IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle;
            do
            {
                if (((IPT_g_ulPadAndJoyButtonFlag[j - 12] & *(unsigned int*)((char*)hPad->m_p_stState + 4)) == IPT_g_ulPadAndJoyButtonFlag[j - 12]) &&
                    !((IPT_g_ulPadAndJoyButtonFlag[j - 12] & INO_PC_ulGetHistoricRecordFirstDword(hPad, 1)) == IPT_g_ulPadAndJoyButtonFlag[j - 12]))
                {
                    return 1;
                }
                j++;
            } while (j <= 43);
        }
    }
    return 0;
}

unsigned char IPT_fn_bAtLeastOneActionIsValidated(void)
{
    return IPT_g_hInputStructure.bAtLeastOneActionIsValidated;
}
