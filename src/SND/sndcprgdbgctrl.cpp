#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

CDefPrgDbgInterf usnd::CPrgDbgCtrl::ms_oUnknown00627450;
CPrgDbgInterf *usnd::CPrgDbgCtrl::ms_poInterf = &CPrgDbgCtrl::ms_oUnknown00627450;

usnd::CDefPrgDbgInterf::CDefPrgDbgInterf(void)
{
}

/* 0x004896F0 */
CPrgDbgCtrl &usnd::CPrgDbgCtrl::fs_roGetInst(void)
{
    static CPrgDbgCtrl o_Inst;

    return o_Inst;
}

/* 0x00490090 */
usnd::CDefPrgDbgInterf::~CDefPrgDbgInterf()
{
}

void usnd::CDefPrgDbgInterf::fv_vHdlrCall(CProgExecContext &ro_Context, const sstring &ro_Name)
{
}

/* 0x0056FD50 */
void usnd::CDefPrgDbgInterf::fv_vNewPrgObj(CResObj *po_ResObj)
{
}

void usnd::CDefPrgDbgInterf::fv_vSetPrgDbgMode(unsigned int uiMode)
{
}

void usnd::CDefPrgDbgInterf::fv_vOutput(CProgExecContext &ro_Context, const sstring &ro_Text)
{
}

/* 0x0049A5D0 */
usnd::CPrgDbgInterf::~CPrgDbgInterf()
{
}
