#undef _DLL
#include "SND/sndcunknown0046bf00.hpp"

using namespace usnd;

usnd::CUnknown0046A600::~CUnknown0046A600()
{
    FUN_0046A900();
    m_oUnknownC.FUN_004694A0();
}

CUnknown0046BF00 *usnd::CUnknown0046A600::FUN_0046A6C0(const char *szName)
{
    CUnknown0046BF00  *po_Bank;
    tdoBanks::iterator o_It;
    sstring            o_Name(szName);

    o_It = m_oBanks.find(o_Name);
    if (o_It == m_oBanks.end())
    {
        po_Bank = new CUnknown0046BF00(szName, m_oUnknownC);
        m_oBanks.insert(tdoBanks::V(o_Name, po_Bank));
    }
    else
        po_Bank = (*o_It).second;
    return po_Bank;
}

bool usnd::CUnknown0046A600::FUN_0046A800(const char *szName)
{
    bool               bAnswer = false;
    tdoBanks::iterator o_It;

    o_It = m_oBanks.find(szName);

    if (o_It != m_oBanks.end())
    {
        CUnknown0046BF00 *po_Bank = (*o_It).second;

        if (po_Bank)
        {
            m_oBanks.erase(o_It);
            delete po_Bank;
            bAnswer = true;
        }
    }
    return bAnswer;
}

bool usnd::CUnknown0046A600::FUN_0046A900(void)
{
    for (tdoBanks::iterator o_It = m_oBanks.begin(); o_It != m_oBanks.end(); o_It++)
        delete (*o_It).second;
    m_oBanks.clear();
    return true;
}
