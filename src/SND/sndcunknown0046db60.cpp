#undef _DLL
#include "SND/sndcunknown0046db60.hpp"
#include "SND/sndfile.h"

using namespace usnd;

bool usnd::CUnknown0046DB60::fs_bUnknown0046DA30(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result)
{
    return *poDirectory == ro_Name;
}

bool usnd::CUnknown0046DB60::fs_bUnknown0046DA60(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result)
{
    return poDirectory->FUN_004626A0(ro_Name, ro_Result);
}

usnd::CUnknown0046DB60::CUnknown0046DB60(void) : m_oUnknown4(sstring(""))
{
    char szDirectory[0x100];

    if (SND_fn_bGetCurrentDirectory(szDirectory, sizeof(szDirectory)))
        FUN_004622D0(szDirectory);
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

bool usnd::CUnknown0046DB60::FUN_0046DD30(CUnknown00462A20 &ro_Name)
{
    CUnknown00462A20 o_Result = sstring("");
    bool             bAdded = false;
    char             cLast = ro_Name.at(ro_Name.size() - 1);

    if (cLast != '.')
    {
        if (cLast != '\\')
            ro_Name.append(1, '\\');
        ro_Name.append(1, '.');
    }
    if (f_bSearch(o_Result, ro_Name))
    {
        o_Result.erase(o_Result.size() - 1, 1);
        if (!fn_bUnknownInlinedIsKnown(o_Result))
            m_oDirectories.push_back(new CUnknown00462A20(o_Result));
        bAdded = true;
    }
    return bAdded;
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

const size_t &usnd::FUN_0046E190(const size_t &ro_A, const size_t &ro_B) { return ro_B < ro_A ? ro_B : ro_A; }
