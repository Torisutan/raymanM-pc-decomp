#ifndef NET_NETSERVER_HPP
#define NET_NETSERVER_HPP

#include "NET/netshared.hpp"

class CUnknown0054D5D0
{
public:
    virtual void fv_vUnknown0(void) = 0;
    virtual void fv_vUnknown4(void) = 0;
};

class CUnknown00598620 : public CUnknown00598460
{
public:
    CUnknown00598620(class CUnknown0054D5D0 *po_Unknown18);
    virtual void fv_vUnknown0(unsigned long ulTime);
    virtual void fv_vUnknown4(CUnknown00544800 *po_Bits);
    virtual void fv_vUnknown8(void);
    virtual ~CUnknown00598620();
    void FUN_0054CF80(const CUnknown0054CEA0 &r_oFlags);
    CUnknown0054CEA0        m_oFlags;
    class CUnknown0054D5D0 *m_poUnknown18;
    bool                    m_bUnknown1C;
};

class CUnknown005956A0;

class CUnknown005986F0 : public CUnknown00598678
{
public:
    CUnknown005986F0(CUnknown0059852C *po_Way);
    virtual ~CUnknown005986F0();
    virtual void fv_vUnknown34(unsigned long ulTime, bool bUnknown);
    virtual long fv_lUnknown38(void);
    virtual void fv_vUnknown3C(unsigned long ulPlayer, const char *szName);
    virtual CUnknown005984E0 *fv_poUnknown40(unsigned long ulPlayer, const char *szName);
    virtual void fv_vUnknown44(unsigned long ulPlayer);
    virtual void fv_vUnknown48(void);
    virtual void fv_vUnknown4C(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    virtual void fv_vUnknown50(unsigned long ulPlayer);
    virtual void fv_vUnknown54(unsigned long ulPlayer);
    long FUN_0054EB10(unsigned long ulPlayer);
    void FUN_0054EB40(unsigned long ulPlayer);
    void FUN_0054ECC0(unsigned long ulType, CUnknown005956A0 *po_Handler);
    void FUN_0054EE10(unsigned long ulType, unsigned long ulPlayer, CUnknown00544A40 *po_Bits, unsigned long ulUnknown1, unsigned long ulUnknown2);
    void FUN_0054F040(unsigned long ulType, unsigned long ulPlayer, CUnknown00544A40 *po_Bits);
    CUnknown005956A0 *FUN_0054F170(unsigned long ulType);
    CUnknownMap<unsigned long, CUnknown005956A0 *> m_oHandlers;
    unsigned long m_ulUnknown30;
    short         m_awPlayers[4];
    void fn_vUnknownInlinedClear(void)
    {
        for (long i = 0; i < 4; i++)
            m_awPlayers[i] = -1;
    }
};

class CUnknown005986D8 : public CUnknown005984E0, public CUnknown005426B0
{
public:
    CUnknown005986D8(unsigned long ulPlayer, const char *szName, CUnknown005986F0 *po_Server, CUnknown0059852C *po_Way);
    virtual ~CUnknown005986D8();
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknownC(unsigned long ulType, CUnknown00544800 *po_Bits);
    CUnknown005986F0 *m_poServer;
    unsigned long     m_ulPlayer;
    CUnknown0059852C *m_poWay;
};

class CUnknown00598750 : public CUnknown0059852C
{
public:
    CUnknown00598750(void);
    virtual ~CUnknown00598750();
    virtual void fv_vUnknown4(CUnknown00598678 *po_Session);
    virtual void fv_vUnknownC(void) {}
    virtual bool fv_bUnknown10(void) { return true; }
    virtual void fv_vUnknown14(void);
    virtual void fv_vUnknown18(void) {}
    virtual void fv_vUnknown20(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown28(unsigned long ulPlayer, CUnknown00544A40 *po_Bits);
    void FUN_0054F570(unsigned char *p_ucData, unsigned int uiNbBytes);
    CUnknownVector<unsigned char> m_oData;
    CUnknown00598750           *m_poOther;
};

class CUnknown005985C0 : public CUnknown005986F0
{
public:
    CUnknown005985C0(CUnknown0059852C *po_Way);
    virtual ~CUnknown005985C0();
    virtual long fv_lUnknown4(unsigned long ulPlayer);
    virtual CUnknown005984E0 *fv_poUnknown8(unsigned long ulPlayer);
    virtual bool fv_bUnknownC(unsigned long ulPlayer);
    virtual long fv_lUnknown10(void);
    virtual long fv_lUnknown14(void);
    virtual void fv_vUnknown18(unsigned long ulUnknown);
    virtual long fv_lUnknown1C(unsigned long ulPlayer);
    virtual long fv_lUnknown20(unsigned long ulUnknown);
    virtual bool fv_bUnknown24(void);
    virtual long fv_lUnknown28(void);
    virtual int fv_iUnknown2C(void);
    virtual bool fv_bUnknown30(void);
    virtual void fv_vUnknown34(unsigned long ulTime, bool bUnknown);
    virtual void fv_vUnknown3C(unsigned long ulPlayer, const char *szName);
    virtual CUnknown005984E0 *fv_poUnknown40(unsigned long ulPlayer, const char *szName);
    void FUN_0054CDC0(unsigned long ulType, CUnknown005956A0 *po_Handler, CUnknown00598460 *po_Message);
    CUnknown00598678 *fn_poUnknownInlinedSession(void) { return &m_oSession; }
    CUnknown0059852C *fn_poUnknownInlinedWay(void) { return &m_oWay; }
    CUnknown00598480 m_oSession;
    CUnknown00598750 m_oWay;
};

class CUnknown00547710 : public CUnknown0054CEA0
{
public:
    CUnknown00547710(void) {}
};

class CUnknown005956A0
{
public:
    void fn_vUnknownInlinedType(unsigned long ulType) { m_ulType = ulType; }
    void fn_vUnknownInlinedNop(void) {}
    virtual void fv_vUnknown0(unsigned long ulTime);
    virtual void fv_vUnknown4(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    virtual void fv_vUnknown8(unsigned long ulPlayer, unsigned long ulUnknown);
    virtual void fv_vUnknownC(unsigned long ulPlayer);
    virtual void fv_vUnknown10(unsigned long ulPlayer);
    virtual void fv_vUnknown14(unsigned long ulPlayer);
    virtual void fv_vUnknown18(unsigned long ulPlayer, CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New);
    virtual ~CUnknown005956A0() {}
    bool FUN_0054E610(unsigned long ulTime);
    unsigned long m_ulType;
    unsigned long m_ulUnknown8;
    unsigned long m_ulUnknownC;
    CUnknownMap<unsigned long, CUnknown00547710 *> m_oFlags;
};

extern CUnknown00598620 *DAT_007661F4;
extern CUnknown005986F0 *DAT_00766200;
extern unsigned long     DAT_007661F0;
extern unsigned long     DAT_00766204;

CUnknown00544A40 *FUN_0054CED0(CUnknown00544A40 *po_Bits, const CUnknown0054CEA0 &r_oFlags);

#endif
