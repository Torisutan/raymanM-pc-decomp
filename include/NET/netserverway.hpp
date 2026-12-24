#ifndef NET_NETSERVERWAY_HPP
#define NET_NETSERVERWAY_HPP

#include "NET/netserver.hpp"

class CUnknown00598630 : public CUnknown0059852C
{
public:
    CUnknown00598630(const char *szUnknown14, const char *szUnknown20, int iUnknown2C, const char *szUnknown30, int iPort, const char *szName, bool bUnknown58, int iUnknown50);
    virtual ~CUnknown00598630();
    virtual void fv_vUnknown4(CUnknown00598678 *po_Session);
    virtual void fv_vUnknown8(void);
    virtual void fv_vUnknownC(void) {}
    virtual bool fv_bUnknown10(void);
    virtual void fv_vUnknown14(void);
    virtual void fv_vUnknown18(void) {}
    virtual void fv_vUnknown1C(unsigned long ulPlayer);
    virtual void fv_vUnknown28(unsigned long ulPlayer, CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown2C(unsigned long ulPlayer, CUnknown00544A40 *po_Bits);
    void FUN_0054D8A0(unsigned long ulPlayer);
    void FUN_0054D950(unsigned long ulPlayer);
    tdNetString   m_oUnknown14;
    tdNetString   m_oUnknown20;
    int           m_iUnknown2C;
    tdNetString   m_oUnknown30;
    int           m_iPort;
    int           m_iUnknown40;
    tdNetString   m_oUnknown44;
    int           m_iUnknown50;
    unsigned long m_ulAdmin;
    bool          m_bUnknown58;
};

#endif
