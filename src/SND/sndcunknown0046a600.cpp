#include "SND/sndcunknown0046bf00.hpp"

using namespace usnd;

usnd::CUnknown0046A600::~CUnknown0046A600()
{
    FUN_0046A900();
    m_oUnknownC.FUN_004694A0();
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
