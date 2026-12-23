#include "CPA_std.h"
#include "GLI/Specif/PC_Globals.h"

extern int GLI_gs_lBackGroundColor;

int GLD_bSetBackgroundColorForDevice(short hDevice, unsigned int crRGB)
{
    (void)hDevice;
    GLI_gs_lBackGroundColor = crRGB;
    return 1;
}
