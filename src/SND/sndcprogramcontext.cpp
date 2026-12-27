#include "SND/sndcprogramcontext.hpp"

using namespace usnd;

usnd::CProgramContext::CProgramContext(void) : m_poVarAccess04(0), m_poVarAccess08(0)
{
}

void usnd::CProgramContext::f_vSetVarAccess(CVarAccess *po_First, CVarAccess *po_Second)
{
    m_poVarAccess04 = po_First;
    m_poVarAccess08 = po_Second;
}

usnd::CVarAccess *usnd::CProgramContext::f_poGetVarAccess04(void)
{
    return m_poVarAccess04;
}

usnd::CVarAccess *usnd::CProgramContext::f_poGetVarAccess08(void)
{
    return m_poVarAccess08;
}
