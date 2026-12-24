#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x0048E170 */
usnd::CCmdDescr::CCmdDescr(unsigned int uiId, const sstring &ro_Declaration, bool bUnknown)
    : m_uiId(uiId), m_oDeclaration(ro_Declaration), m_bUnknown10(bUnknown)
{
}

/* 0x0048E2B0 */
usnd::CCmdDescr::CCmdDescr(const CCmdDescr &ro_Command)
    : m_uiId(ro_Command.m_uiId), m_oDeclaration(ro_Command.m_oDeclaration), m_bUnknown10(ro_Command.m_bUnknown10)
{
}

/* 0x00482550 */
usnd::CCmdInterface::CCmdInterface(const sstring &ro_Name) : m_oName(ro_Name)
{
}

/* 0x00482660 */
void usnd::CCmdInterface::f_vAddCommand(unsigned int uiId, const sstring &ro_Declaration, bool bUnknown)
{
    CCmdDescr o_Command(uiId, ro_Declaration, bUnknown);

    FUN_004828E0(o_Command);
}

void usnd::CCmdInterface::FUN_004828E0(const CCmdDescr &ro_Command)
{
    m_oCommands.insert(spair<const unsigned int, CCmdDescr>(ro_Command.f_uiGetId(), ro_Command));
}

void usnd::CCmdInterface::FUN_00482A00(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (!ro_Command.f_bGetUnknown10())
            ro_List.push_back(&ro_Command);
    }
}

void usnd::CCmdInterface::FUN_00482A80(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (ro_Command.f_bGetUnknown10())
            ro_List.push_back(&ro_Command);
    }
}

const CCmdInterface *usnd::CCmdInterface::FUN_00482B00(const sstring &ro_Name) const
{
    if (m_oName == ro_Name)
        return this;

    CCmdInterfacePtrMap::iterator it;

    it = m_oInterfaces.find(ro_Name);
    if (it != m_oInterfaces.end())
        return (*it).second;
    it = m_oSubInterfaces.find(ro_Name);
    if (it != m_oSubInterfaces.end())
        return (*it).second;
    return 0;
}
