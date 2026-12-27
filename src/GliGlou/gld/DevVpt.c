#include "CPA_std.h"
#include "GLI/Specif/PC_Globals.h"

extern long GLI_gs_lBackGroundColor;

/* 0x0040D930 */
int GLD_bSetBackgroundColorForDevice(short hDevice, unsigned int crRGB)
{
    (void)hDevice;
    GLI_gs_lBackGroundColor = crRGB;
    return 1;
}
