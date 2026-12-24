#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CHdlrMgr::CHdlrMgr(void) : m_d_oHdlrs(0), m_poHdr(0)
{
}

/* 0x0048FF50 */
usnd::CHdlrMgr::~CHdlrMgr()
{
    unsigned int uiNb = m_poHdr->m_oHandlerIds.size();

    for (unsigned int ui = 0; ui < uiNb; ui++)
        m_d_oHdlrs[ui].~CProgHdlr();
    usnd_free(m_d_oHdlrs);
    m_d_oHdlrs = 0;
}

/* 0x0048FF90 */
CProgHdlr *usnd::CHdlrMgr::fv_poGetHdlr(const sstring &ro_Name)
{
    CProgramHdr &ro_Hdr = *m_poHdr;
    CHandlerMap::iterator it = ro_Hdr.m_oHandlerIds.find(ro_Name);
    unsigned int uiHandler = it == ro_Hdr.m_oHandlerIds.end() ? ro_Hdr.m_oHandlerIds.size() : (*it).second;

    if (uiHandler == m_poHdr->m_oHandlerIds.size())
        return 0;
    return &m_d_oHdlrs[uiHandler];
}
