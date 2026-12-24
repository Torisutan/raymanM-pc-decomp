#ifndef NET_NETLANWAY_HPP
#define NET_NETLANWAY_HPP

#include "NET/netserver.hpp"
#include "NET/netgameplayersapi.hpp"

class CUnknown005984E8 : public CUnknown0059852C
{
public:
    CUnknown005984E8(const char *szAddress, unsigned long ulPort, const char *szName);
    virtual ~CUnknown005984E8();
    virtual void fv_vUnknown4(CUnknown00598678 *po_Session);
    virtual void fv_vUnknown8(void);
    virtual void fv_vUnknownC(void) {}
    virtual bool fv_bUnknown10(void);
    virtual void fv_vUnknown14(void);
    virtual void fv_vUnknown18(void);
    virtual void fv_vUnknown20(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown24(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown30(unsigned short uwPlayer, unsigned char ucUnknown, bool bUnknown);
    virtual void fv_vUnknown34(unsigned short uwPlayer, const char *szName);
    virtual void fv_vUnknown38(unsigned short uwPlayer);
    virtual void fv_vUnknown3C(void);
    virtual void fv_vUnknown40(unsigned short uwPlayer, unsigned char *p_ucData, unsigned long ulNbBytes);
    unsigned long m_ulOwn;
    tdNetString   m_oAddress;
    unsigned long m_ulPort;
};

#endif
