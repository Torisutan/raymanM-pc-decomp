#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x00484110 */
usnd::CStdCmdInterfaces::~CStdCmdInterfaces()
{
}

/* 0x004841B0 */
CStdCmdInterfaces &usnd::CStdCmdInterfaces::fs_roGetInst(void)
{
    static CStdCmdInterfaces s_oInst;

    return s_oInst;
}

/* 0x00484200 */
CCmdInterface *usnd::CStdCmdInterfaces::f_poGetInterface(const sstring &ro_Name)
{
    smap<sstring, CCmdInterface, less<sstring> >::iterator it = m_oInterfaces.find(ro_Name);

    return it == m_oInterfaces.end() ? 0 : &(*it).second;
}
