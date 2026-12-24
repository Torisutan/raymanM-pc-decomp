#define _CRTIMP
#include "SND/sndcunknown0046db60.hpp"

using namespace usnd;

bool usnd::CUnknown0046DB60::fs_bUnknown0046DA30(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result)
{
    return *poDirectory == ro_Name;
}

bool usnd::CUnknown0046DB60::fs_bUnknown0046DA60(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result)
{
    return poDirectory->FUN_004626A0(ro_Name, ro_Result);
}

bool usnd::CUnknown0046DB60::FUN_0046DCE0(CUnknown00462A20 &ro_Result, const CUnknown00462A20 &ro_Name, tdfnCallback pfnCallback)
{
    bool bFound = false;

    for (slist<CUnknown00462A20 *>::iterator o_It = m_oDirectories.begin(); o_It != m_oDirectories.end(); ++o_It)
    {
        if (pfnCallback(*o_It, ro_Name, ro_Result))
        {
            bFound = true;
            break;
        }
    }
    return bFound;
}

void usnd::CUnknown0046DB60::FUN_0046E000(void)
{
    for (slist<CUnknown00462A20 *>::iterator o_It = m_oDirectories.begin(); o_It != m_oDirectories.end(); ++o_It)
        delete *o_It;
    m_oDirectories.clear();
}

bool usnd::CUnknown0046DB60::FUN_0046E060(CUnknown00462A20 &ro_Name)
{
    CUnknown00462A20 o_Result = sstring("");
    bool             bRemoved = false;

    if (f_bSearch(o_Result, ro_Name))
    {
        for (slist<CUnknown00462A20 *>::iterator o_It = m_oDirectories.begin(); o_It != m_oDirectories.end(); ++o_It)
        {
            if (**o_It == o_Result)
            {
                delete *o_It;
                m_oDirectories.erase(o_It);
                bRemoved = true;
            }
        }
    }
    return bRemoved;
}
