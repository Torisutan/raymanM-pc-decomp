#ifndef NET_NETLANWAY_HPP
#define NET_NETLANWAY_HPP

#include "NET/netserver.hpp"

int __stdcall FUN_0055A020(void);
int __stdcall FUN_0055A0C0(void);
int __stdcall FUN_0055A0F0(const char *szAddress, int iPort);
int __stdcall FUN_0055A100(void);
int __stdcall FUN_0055A110(void);
int __stdcall FUN_0055A120(const char *szName, int iUnknown);
int __stdcall FUN_0055A140(unsigned long ulChannel, unsigned long ulMode, const unsigned char *p_ucData, unsigned long ulNbBytes);
int __stdcall FUN_0055A200(void (__stdcall *pf_vUnknown)(unsigned short uwPlayer, unsigned char ucUnknown, bool bUnknown));
int __stdcall FUN_0055A210(void (__stdcall *pf_vUnknown)(unsigned short uwPlayer, const char *szName));
int __stdcall FUN_0055A220(void (__stdcall *pf_vUnknown)(unsigned short uwPlayer));
int __stdcall FUN_0055A230(void (__stdcall *pf_vUnknown)(void));
int __stdcall FUN_0055A240(void (__stdcall *pf_vUnknown)(unsigned short uwPlayer, unsigned char *p_ucData, unsigned long ulNbBytes), int iChannel);
int __stdcall FUN_0055A260(int iChannel);
int __stdcall FUN_0055A280(void);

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
