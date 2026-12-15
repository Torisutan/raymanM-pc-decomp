#include <stdint.h>
#include "INO/INO.h"
#include "GLI/Memory.h"
#include "INO/INO_globals.h"
#include "INO/Specif/dinput.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "INO/Joystick.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "IPT/IPT.h"

INO_tdhDevice INO_PC_g_a_hDevices[INO_C_wNbMaxDevice];

/* 0x004C3030 */
void __cdecl INO_PC_fn_vShutdown(void)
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

#define INO_PC_C_wMaxActiveKey    0x80

unsigned short INO_g_a_wActiveKey[INO_PC_C_wMaxActiveKey];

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
