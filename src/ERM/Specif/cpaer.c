#ifdef WIN32
#include <windows.h>
#endif

#include "ERM/CpaError.h"

HWND g_hWndHdl4Request = C_hNoWindowTreatment;

int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle)
{
    return MessageBox(NULL, _szText, _szTitle, _uiStyle | MB_SETFOREGROUND);
}

/* 0x00402E90 */
void Erm_fn_vSetWndHdl4Request(HWND hWin)
{
    g_hWndHdl4Request = hWin;
}
