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

void Erm_fn_v_PrintErrMsg(char *p_cTxt1, char *p_cTxt2)
{
}

void Erm_fn_v_PrintErrMsgWithPersonalMsg(char *p_cTxt1, char *p_cTxt2, char *p_cTxt3)
{
}

void FUN_00402EA0(void)
{
}
