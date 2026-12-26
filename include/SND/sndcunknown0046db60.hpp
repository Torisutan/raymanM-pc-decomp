#ifndef SND_SNDCUNKNOWN0046DB60_HPP
#define SND_SNDCUNKNOWN0046DB60_HPP

#include <windows.h>
#include <string.h>
#include "SND/sndcflowcontext.hpp"
#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndfile.h"

namespace usnd
{

class CUnknown00462A20 : public sstring
{
public:
    SND_M_UsndNewDelete
    CUnknown00462A20(const sstring &ro_Name) : sstring(ro_Name) {}
    CUnknown00462A20 &operator=(const CUnknown00462A20 &ro_Name) { sstring::operator=(ro_Name); return *this; }

    bool FUN_004626A0(const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result) const
    {
        bool bFound = SearchPathA(c_str(), ro_Name.c_str(), NULL, 0, NULL, NULL) > 0;

        if (bFound)
        {
            if (find(ro_Name) != (size_t)-1)
                ro_Result = *this;
            else if (ro_Name.find(*this) != (size_t)-1)
                ro_Result = ro_Name;
            else
            {
                ro_Result = *this;
                ro_Result += ro_Name;
            }
        }
        return bFound;
    }
};

class CUnknown0046DB60
{
public:
    typedef bool (*tdfnCallback)(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result);
    CUnknown0046DB60(void);
    ~CUnknown0046DB60() { FUN_0046E000(); }

    void fn_vUnknownInlinedAddCurrentDirectory(void)
    {
        char szDirectory[0x100];

        if (SND_fn_bGetCurrentDirectory(szDirectory, sizeof(szDirectory)))
            FUN_004622D0(szDirectory);
    }
    bool FUN_004622D0(const char *szDirectory) { return FUN_0046DD30(CUnknown00462A20(sstring(szDirectory))); }
    bool FUN_004623F0(const char *szDirectory) { return FUN_0046E060(CUnknown00462A20(sstring(szDirectory))); }
    bool FUN_00462510(char *szPath, const char *szName)
    {
        CUnknown00462A20 o_Result = sstring("");

        return f_bSearch(o_Result, CUnknown00462A20(sstring(szName))) && strcpy(szPath, o_Result.c_str());
    }

    bool fn_bUnknownInlinedIsKnown(const CUnknown00462A20 &ro_Name) { return FUN_0046DCE0(CUnknown00462A20(""), ro_Name, fs_bUnknown0046DA30); }
    bool FUN_004628C0(const char *szDirectory)
    {
        return fn_bUnknownInlinedIsKnown(CUnknown00462A20(sstring(szDirectory)));
    }
    static bool fs_bUnknown0046DA30(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result);
    static bool fs_bUnknown0046DA60(CUnknown00462A20 *poDirectory, const CUnknown00462A20 &ro_Name, CUnknown00462A20 &ro_Result);
    bool FUN_0046DCE0(CUnknown00462A20 &ro_Result, const CUnknown00462A20 &ro_Name, tdfnCallback pfnCallback);
    bool FUN_0046DD30(CUnknown00462A20 &ro_Name);
    void FUN_0046E000(void);

    bool f_bSearch(CUnknown00462A20 &ro_Result, const CUnknown00462A20 &ro_Name)
    {
        return FUN_0046DCE0(ro_Result, ro_Name, fs_bUnknown0046DA60) || m_oUnknown4.FUN_004626A0(ro_Name, ro_Result);
    }
    bool FUN_0046E060(CUnknown00462A20 &ro_Name);
    slist<CUnknown00462A20 *> m_oDirectories;
    CUnknown00462A20          m_oUnknown4;
};
}

#endif
