#include "CPA_std.h"
#include "IPT/IPT_Str.h"

extern IPT_tdstInput IPT_g_hInputStructure;

void IPT_fn_vSetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.stGlobalVector = *p_stGlobalVector;
}

void IPT_fn_vGetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector)
{
    *p_stGlobalVector = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.stGlobalVector;
}

void IPT_fn_vSetHAxisForPadNumber(unsigned char ucPadNumber, short wHorizontalAxis)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wHorizontalAxis = wHorizontalAxis;
}

short IPT_fn_vGetHAxisForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wHorizontalAxis;
}

void IPT_fn_vSetVAxisForPadNumber(unsigned char ucPadNumber, short wVerticalAxis)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wVerticalAxis = wVerticalAxis;
}

short IPT_fn_wGetVAxisForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wVerticalAxis;
}

void IPT_fn_vSetAnalogForceForPadNumber(unsigned char ucPadNumber, float xAnalogForce)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xAnalogForce = xAnalogForce;
}

float IPT_fn_xGetAnalogForceForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xAnalogForce;
}

void IPT_fn_vSetTrueAnalogForceForPadNumber(unsigned char ucPadNumber, float xTrueAnalogForce)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xTrueAnalogForce = xTrueAnalogForce;
}

float IPT_fn_xGetTrueAnalogForceForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xTrueAnalogForce;
}

void IPT_fn_vSetRotationAngleForPadNumber(unsigned char ucPadNumber, float xRotationAngle)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xRotationAngle = xRotationAngle;
}

float IPT_fn_xGetRotationAngleForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xRotationAngle;
}

void IPT_fn_vSetSectorForPadNumber(unsigned char ucPadNumber, int lSector)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.lSector = lSector;
}

int IPT_fn_xGetSectorForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.lSector;
}

void IPT_fn_vSetKeyAndPadButtonForPadNumber(unsigned char ucPadNumber, unsigned char ucButtonNumber, IPT_tdstEntryElement* hPadButton, IPT_tdstEntryElement* hKeyButton)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber] = (int)hPadButton;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber] = (int)hKeyButton;
}

unsigned char IPT_fn_bIsValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber)
{
    IPT_tdstEntryElement* hPadButton;
    IPT_tdstEntryElement* p_stEntryElement;

    hPadButton = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber];
    p_stEntryElement = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber];

    return (((hPadButton != NULL) && (hPadButton->lState > 0)) || ((p_stEntryElement != NULL) && (p_stEntryElement->lState > 0))) ? (unsigned char)1 : (unsigned char)0;
}

unsigned char IPT_fn_bIsJustInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber)
{
    IPT_tdstEntryElement* hPadButton;
    IPT_tdstEntryElement* p_stEntryElement;

    hPadButton = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber];
    p_stEntryElement = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber];

    if (hPadButton && p_stEntryElement)
    {
        return (((hPadButton->lState == -1) && (p_stEntryElement->lState < 0)) || ((hPadButton->lState < 0) && (p_stEntryElement->lState == -1))) ? (unsigned char)1 : (unsigned char)0;
    }
    else if (hPadButton != NULL)
    {
        return (hPadButton->lState == -1) ? (unsigned char)1 : (unsigned char)0;
    }
    else if (p_stEntryElement != NULL)
    {
        return (p_stEntryElement->lState == -1) ? (unsigned char)1 : (unsigned char)0;
    }
    return (unsigned char)0;
}

unsigned char IPT_fn_bIsInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber)
{
    IPT_tdstEntryElement* hPadButton;
    IPT_tdstEntryElement* p_stEntryElement;

    hPadButton = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber];
    p_stEntryElement = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber];

    return (((hPadButton != NULL) && (hPadButton->lState < 0)) && ((p_stEntryElement != NULL) && (p_stEntryElement->lState < 0))) ? (unsigned char)1 : (unsigned char)0;
}
