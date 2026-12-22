#ifdef WIN32
#include <windows.h>
#endif

#include "ERM/CpaError.h"

HWND g_hWndHdl4Request = C_hNoWindowTreatment;

/* 0x00402E90 */
void Erm_fn_vSetWndHdl4Request(HWND hWin)
{
    g_hWndHdl4Request = hWin;
}
