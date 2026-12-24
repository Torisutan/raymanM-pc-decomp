#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

/* 0x004900A0 */
void usnd::CBaseProgInstrs::fs_vErrorFn(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos = ro_Context.m_uiCodeSize + 2;
}

/* 0x004900B0 */
void usnd::CBaseProgInstrs::fs_vError(CProgExecContext &ro_Context, const sstring &ro_Message)
{
    sstring      oText = sstring("Program: ") + ro_Message;
    char         szText[200];
    unsigned int uiSize = oText.size();

    oText.c_str();
    if (uiSize > sizeof(szText) - 1)
        uiSize = sizeof(szText) - 1;
    szText[uiSize] = 0;
}

/* 0x004901A0 */
void usnd::CBaseProgInstrs::fs_vWarning(CProgExecContext &ro_Context, const sstring &ro_Message)
{
    sstring      oText = sstring("Program: ") + ro_Message;
    char         szText[200];
    unsigned int uiSize = oText.size();

    oText.c_str();
    if (uiSize > sizeof(szText) - 1)
        uiSize = sizeof(szText) - 1;
    szText[uiSize] = 0;
}
