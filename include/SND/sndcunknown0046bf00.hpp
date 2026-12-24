#ifndef SND_SNDCUNKNOWN0046BF00_HPP
#define SND_SNDCUNKNOWN0046BF00_HPP

#include "SND/sndcunknown00479b70.hpp"

namespace usnd
{

class CUnknown0046BF00
{
public:
    SND_M_UsndNewDelete
    CUnknown0046BF00(const char *szName, CUnknown00468100 &ro_Source) : m_roUnknownC(ro_Source), m_oName(szName) {}
    ~CUnknown0046BF00();
    CIdObj *FUN_0046BF00(const CUUID &ro_Id);

    struct tdoIds : public sset<CUUID, less<CUUID> >
    {
        tdoIds(void) : sset<CUUID, less<CUUID> >(0) {}
    };
    tdoIds            m_oIds;
    CUnknown00468100 &m_roUnknownC;
    sstring           m_oName;
};

class CUnknown0046A600
{
public:
    CUnknown0046A600(void) {}
    ~CUnknown0046A600();
    static CUnknown0046A600 &fs_roGetInst(void)
    {
        static CUnknown0046A600 o_Inst;

        return o_Inst;
    }
    CUnknown0046BF00 *FUN_0046A6C0(const char *szName);
    bool FUN_0046A800(const char *szName);
    bool FUN_0046A900(void);
    typedef smap<sstring, CUnknown0046BF00 *, less<sstring> > tdoBanks;
    tdoBanks         m_oBanks;
    CUnknown00468100 m_oUnknownC;
};
}

#endif
