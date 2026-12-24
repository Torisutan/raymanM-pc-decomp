#include "NET/netgamehost.hpp"

bool CUnknown0055BC50::FUN_0055D240(clAsyncDBQuery *po_Query)
{
    m_oQueries.push_back(po_Query);
    return true;
}

bool CUnknown0055BC50::FUN_0055D280(clSimpleResultSet *po_Result)
{
    m_oResults.push_back(po_Result);
    return true;
}

bool CUnknown0055BC50::FUN_0055F6D0(void)
{
    if (m_poBases == NULL)
        return false;
    m_poBases->FUN_005622C0();
    m_poBases->FUN_00562440();
    if (!FUN_0055F870())
        return false;
    return FUN_0055F710() ? true : false;
}
