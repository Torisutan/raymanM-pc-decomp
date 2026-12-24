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

/* 0x0056FD50 */
void usnd::CDefPrgDbgInterf::fv_vNewPrgObj(CResObj *po_ResObj)
{
}

/* 0x0049A5D0 */
usnd::CPrgDbgInterf::~CPrgDbgInterf()
{
}
