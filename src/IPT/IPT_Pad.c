#include "CPA_std.h"
#include "IPT/IPT_Str.h"
#include "IPT/IPT_Def.h"
#include "IPT/IPT_KDef.h"

extern IPT_tdstInput IPT_g_hInputStructure;

unsigned char IPT_fn_ucGetFirstValidJoystick(void)
{
    unsigned char ucReturn = 0xff;
    unsigned long i;

    for (i = IPT_E_Pad00DeviceEvent; i <= IPT_E_Pad15DeviceEvent && ucReturn == 0xff; i++)
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == IPT_C_ActivateDevice)
            ucReturn = (unsigned char)(i - IPT_E_Pad00DeviceEvent);
    return ucReturn;
}

unsigned char IPT_fn_bIsValidJoystick(unsigned char ucPadNumber)
{
    unsigned char bReturn = 0;

    if (IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].ucValideAndActiveDevice == IPT_C_ActivateDevice)
        bReturn = 1;
    return bReturn;
}

void IPT_fn_vSetJoystickAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement* hJoyAxeX, IPT_tdstEntryElement* hJoyAxeY)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeX = hJoyAxeX;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeY = hJoyAxeY;
}

void IPT_fn_vSetKeyboardAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement* hLeft, IPT_tdstEntryElement* hRight, IPT_tdstEntryElement* hUp, IPT_tdstEntryElement* hDown, IPT_tdstEntryElement* hSpeedUp)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyUp = hUp;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyDown = hDown;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyLeft = hLeft;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyRight = hRight;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeySpeedUp = hSpeedUp;
}

void IPT_fn_vSetKeyboardCancelInertiaForPadNumber(unsigned char ucPadNumber, unsigned char bCancelInertia)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].bCancelKeyboardInertia = bCancelInertia;
}

void IPT_fn_vGetJoystickAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement** p_hJoyAxeX, IPT_tdstEntryElement** p_hJoyAxeY)
{
    *p_hJoyAxeX = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeX;
    *p_hJoyAxeY = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeY;
}

void IPT_fn_vGetKeyboardAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement** p_hLeft, IPT_tdstEntryElement** p_hRight, IPT_tdstEntryElement** p_hUp, IPT_tdstEntryElement** p_hDown, IPT_tdstEntryElement** p_hSpeedUp)
{
    *p_hUp = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyUp;
    *p_hDown = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyDown;
    *p_hLeft = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyLeft;
    *p_hRight = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyRight;
    *p_hSpeedUp = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeySpeedUp;
}

unsigned char IPT_fn_bGetKeyboardCancelInertiaForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].bCancelKeyboardInertia;
}

void IPT_fn_vGetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXmin, signed char* p_cJoystickXmax)
{
    *p_cJoystickXmin = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickXmin;
    *p_cJoystickXmax = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickXmax;
}

void IPT_fn_vGetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickYmin, signed char* p_cJoystickYmax)
{
    *p_cJoystickYmin = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickYmin;
    *p_cJoystickYmax = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickYmax;
}

void IPT_fn_vGetCenterForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXCenter, signed char* p_cJoystickYCenter)
{
    *p_cJoystickXCenter = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickXcenter;
    *p_cJoystickYCenter = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickYcenter;
}

void IPT_fn_vSetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char cJoystickXmin, signed char cJoystickXmax)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickXmin = cJoystickXmin;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickXmax = cJoystickXmax;
}

void IPT_fn_vSetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char cJoystickYmin, signed char cJoystickYmax)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickYmin = cJoystickYmin;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickYmax = cJoystickYmax;
}

void IPT_fn_vSetCenterForPadNumber(unsigned char ucPadNumber, signed char cJoystickXCenter, signed char cJoystickYCenter)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickXcenter = cJoystickXCenter;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].cJoystickYcenter = cJoystickYCenter;
}

void IPT_fn_vSetAllOutputValueForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector, short wHorizontalAxis, short wVerticalAxis, float xAnalogForce, float xTrueAnalogForce, float xRotationAngle, long lSector)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.stGlobalVector = *p_stGlobalVector;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wHorizontalAxis = wHorizontalAxis;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wVerticalAxis = wVerticalAxis;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xAnalogForce = xAnalogForce;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xTrueAnalogForce = xTrueAnalogForce;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xRotationAngle = xRotationAngle;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.lSector = lSector;
}

void IPT_fn_vGetAllOutputValueForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector *p_stGlobalVector, short *p_wHorizontalAxis, short *p_wVerticalAxis, float *p_xAnalogForce, float *p_xTrueAnalogForce, float *p_xRotationAngle, long *p_lSector)
{
    *p_stGlobalVector = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.stGlobalVector;
    *p_wHorizontalAxis = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wHorizontalAxis;
    *p_wVerticalAxis = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wVerticalAxis;
    *p_xAnalogForce = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xAnalogForce;
    *p_xTrueAnalogForce = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xTrueAnalogForce;
    *p_xRotationAngle = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xRotationAngle;
    *p_lSector = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.lSector;
}

/* 0x00521510 */
void IPT_fn_vSetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.stGlobalVector = *p_stGlobalVector;
}

/* 0x00521540 */
void IPT_fn_vGetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector)
{
    *p_stGlobalVector = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.stGlobalVector;
}

/* 0x00521570 */
void IPT_fn_vSetHAxisForPadNumber(unsigned char ucPadNumber, short wHorizontalAxis)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wHorizontalAxis = wHorizontalAxis;
}

/* 0x00521590 */
short IPT_fn_vGetHAxisForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wHorizontalAxis;
}

/* 0x005215B0 */
void IPT_fn_vSetVAxisForPadNumber(unsigned char ucPadNumber, short wVerticalAxis)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wVerticalAxis = wVerticalAxis;
}

/* 0x005215D0 */
short IPT_fn_wGetVAxisForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.wVerticalAxis;
}

/* 0x005215F0 */
void IPT_fn_vSetAnalogForceForPadNumber(unsigned char ucPadNumber, float xAnalogForce)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xAnalogForce = xAnalogForce;
}

/* 0x00521610 */
float IPT_fn_xGetAnalogForceForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xAnalogForce;
}

/* 0x00521630 */
void IPT_fn_vSetTrueAnalogForceForPadNumber(unsigned char ucPadNumber, float xTrueAnalogForce)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xTrueAnalogForce = xTrueAnalogForce;
}

/* 0x00521650 */
float IPT_fn_xGetTrueAnalogForceForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xTrueAnalogForce;
}

/* 0x00521670 */
void IPT_fn_vSetRotationAngleForPadNumber(unsigned char ucPadNumber, float xRotationAngle)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xRotationAngle = xRotationAngle;
}

/* 0x00521690 */
float IPT_fn_xGetRotationAngleForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.xRotationAngle;
}

/* 0x005216B0 */
void IPT_fn_vSetSectorForPadNumber(unsigned char ucPadNumber, int lSector)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.lSector = lSector;
}

/* 0x005216D0 */
int IPT_fn_xGetSectorForPadNumber(unsigned char ucPadNumber)
{
    return IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].stPadReadingOutput.lSector;
}

/* 0x005216F0 */
void IPT_fn_vSetKeyAndPadButtonForPadNumber(unsigned char ucPadNumber, unsigned char ucButtonNumber, IPT_tdstEntryElement* hPadButton, IPT_tdstEntryElement* hKeyButton)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber] = (int)hPadButton;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber] = (int)hKeyButton;
}

unsigned char IPT_fn_bIsJustValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber)
{
    IPT_tdstEntryElement* hPadButton;
    IPT_tdstEntryElement* param0;

    hPadButton = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber];
    param0 = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber];

    if (hPadButton && param0)
    {
        return (((hPadButton->lState == 1) && (param0->lState < 1)) || ((hPadButton->lState < 1) && (param0->lState == 1))) ? (unsigned char)1 : (unsigned char)0;
    }
    else if (hPadButton != NULL)
    {
        return (hPadButton->lState == 1) ? (unsigned char)1 : (unsigned char)0;
    }
    else if (param0 != NULL)
    {
        return (param0->lState == 1) ? (unsigned char)1 : (unsigned char)0;
    }
    return (unsigned char)0;
}

/* 0x005217B0 */
unsigned char IPT_fn_bIsValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber)
{
    IPT_tdstEntryElement* hPadButton;
    IPT_tdstEntryElement* p_stEntryElement;

    hPadButton = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber];
    p_stEntryElement = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber];

    return (((hPadButton != NULL) && (hPadButton->lState > 0)) || ((p_stEntryElement != NULL) && (p_stEntryElement->lState > 0))) ? (unsigned char)1 : (unsigned char)0;
}

/* 0x00521800 */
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

/* 0x00521880 */
unsigned char IPT_fn_bIsInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber)
{
    IPT_tdstEntryElement* hPadButton;
    IPT_tdstEntryElement* p_stEntryElement;

    hPadButton = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickButtons[ucButtonNumber];
    p_stEntryElement = (IPT_tdstEntryElement*)IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hKeyButtons[ucButtonNumber];

    return (((hPadButton != NULL) && (hPadButton->lState < 0)) && ((p_stEntryElement != NULL) && (p_stEntryElement->lState < 0))) ? (unsigned char)1 : (unsigned char)0;
}

void IPT_fn_vSetJoystickAxesForPadNumber2(unsigned char ucPadNumber, IPT_tdstEntryElement* hJoyAxeX, IPT_tdstEntryElement* hJoyAxeY, IPT_tdstEntryElement* hJoyAxeX1, IPT_tdstEntryElement* hJoyAxeY1)
{
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeX = hJoyAxeX;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeY = hJoyAxeY;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeZ = hJoyAxeX1;
    IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeR = hJoyAxeY1;
}

void IPT_fn_vGetJoystickAxesForPadNumber2(unsigned char ucPadNumber, IPT_tdstEntryElement** p_hJoyAxeX, IPT_tdstEntryElement** p_hJoyAxeY)
{
    *p_hJoyAxeX = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeZ;
    *p_hJoyAxeY = IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hJoystickAxeR;
}
