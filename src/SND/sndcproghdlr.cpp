#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CProgHdlr::CProgHdlr(tdstNamedHandlerHdr &ro_Hdr, CResObj *po_ResObj, const char *sz_Name) : CHandler(po_ResObj), m_p_stHdr(&ro_Hdr), m_szName(sz_Name)
{
}

/* 0x0049A490 */
usnd::CProgHdlr::~CProgHdlr()
{
}

void usnd::CProgHdlr::fv_vUnknown1(void *pv_Sender, void *pv_Param)
{
    CResObj *po_ResObj = f_poGetResObj();

    if (po_ResObj)
        po_ResObj->fv_vExecCmd(0x3EC, 0);
}
