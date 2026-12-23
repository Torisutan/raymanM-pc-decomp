#include "CPA_std.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"

extern tdstA3dGENERAL* gp_stA3dGENERAL;

/* 0x00445A50 */
tdstA3dGENERAL* fn_p_GetA3dGENERAL(unsigned short _uwNumOfA3dGENERAL)
{
    return gp_stA3dGENERAL + _uwNumOfA3dGENERAL;
}

/* 0x00448EC0 */
float fn_xRModulus(float xValue, float xModulus)
{
    register float xTempo;

    xTempo = xModulus;
    if (xModulus <= xValue)
    {
        do
        {
            xTempo = xTempo + xModulus;
        } while (xTempo <= xValue);
    }
    return xValue - (xTempo - xModulus);
}
