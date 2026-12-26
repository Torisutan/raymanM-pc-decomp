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

/* 0x0048FFE0 */
bool usnd::CHdlrMgr::f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CResObj *po_ResObj)
{
    m_poHdr = &ro_Hdr;
    if (ro_Hdr.m_uiHandlersPos == -1)
        return true;

    unsigned int         uiNb = ro_Hdr.m_uiNbHandlers;
    tdstNamedHandlerHdr *p_stHdr = (tdstNamedHandlerHdr *)&p_ucProgram[ro_Hdr.m_uiHandlersPos];

    m_d_oHdlrs = (CProgHdlr *)usnd_malloc(uiNb * sizeof(CProgHdlr));
    for (unsigned int ui = 0; ui < uiNb; ui++)
    {
        CProgHdlr  *po_Hdlr = &m_d_oHdlrs[ui];
        const char *szName = (const char *)&p_ucProgram[p_stHdr[ui].m_uiNamePos + ro_Hdr.m_uiStringsPos];

        ::new (po_Hdlr) CProgHdlr(p_stHdr[ui], po_ResObj, szName);
    }
    return true;
}
