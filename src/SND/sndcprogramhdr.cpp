#include "SND/sndcprogramhdr.hpp"

/* 0x0047FF30 */
usnd::CProgramHdr::CProgramHdr(void)
{
    f_vSetDefaultValues();
}

/* 0x00480040 */
void usnd::CProgramHdr::f_vSetDefaultValues(void)
{
    m_uiUnknown00 = 24;
    m_uiUnknown04 = 8;
    m_uiMainStackSize = 0;
    m_uiConstrStackSize = 0;
    m_uiDestrStackSize = 0;
    m_uiNbHandlers = 0;
    m_uiNbFns = 0;
    m_uiGlobalsSize = 0;
    m_uiStringsPos = -1;
    m_uiStringsSize = 0;
    m_uiDestrPos = -1;
    m_uiDestrSize = 0;
    m_uiConstrPos = -1;
    m_uiConstrSize = 0;
    m_uiMainPos = -1;
    m_uiMainSize = 0;
    m_uiHandlersPos = -1;
    m_uiHandlersSize = 0;
    m_uiUnknown48 = -1;
    m_uiUnknown4C = 0;
    m_uiUnknown50 = -1;
    m_uiUnknown54 = 0;
    m_uiUnknown58 = -1;
    m_uiUnknown5C = 0;
}

unsigned int usnd::CProgramHdr::FUN_004804C0(const sstring &ro_Name)
{
    CHandlerMap::iterator it = m_oHandlerIds.find(ro_Name);

    if (it == m_oHandlerIds.end())
        return m_oHandlerIds.size();
    return (*it).second;
}
