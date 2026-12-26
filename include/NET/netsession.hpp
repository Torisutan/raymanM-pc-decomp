#ifndef NET_NETSESSION_HPP
#define NET_NETSESSION_HPP

#include <stddef.h>

#include <math.h>
#include "NET/netbits.hpp"

extern "C"
{
#include "GAM.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/Actions/MSUnk2C.h"
#include "HMU.h"
}

#define NET_M_UnknownNewDelete \
    void *operator new(size_t uiSize) { return HMU_fn_p_vMalloc(uiSize, 1); } \
    void operator delete(void *p_vMem) { if (p_vMem) HMU_fn_vFree(&p_vMem, 1); }

struct tdstUnknown0049B360
{
    tdstUnknown0049B360(unsigned long ulValue) : m_ulValue(ulValue) {}
    unsigned long m_ulValue;
};

class CUnknown006275C0
{
public:
    CUnknown006275C0(void);
    ~CUnknown006275C0();
    int   FUN_0049D020(void);
    void  FUN_0049D030(const char *szText);
    char *FUN_0049D050(void);
    int   FUN_0049D060(void);
    void  FUN_0049D070(char cValue);
    char  FUN_0049D080(void);
    char *FUN_0049D090(void);
    void  FUN_0049D0A0(const char *szText);
    void  FUN_0049D0C0(char cValue);
    int   FUN_0049D0D0(void);
    void  FUN_0049D0E0(int iMode);
    void  FUN_0049D110(void);
    void  FUN_0049D160(int iMode);
    void  FUN_0049D180(int iMode);
    bool  FUN_0049D210(int iUnknown);
    bool  FUN_0049D970(int iUnknown);
    void  FUN_0049DAC0(void);
    void  FUN_0049DB10(int iUnknown);
    void  FUN_004A5EA0(int iUnknown);
    int  m_iMode;
    char m_cUnknown4;
    char m_szUnknown5[35];
    int  m_iUnknown28;
    char m_szUnknown2C[128];
    int  m_iUnknownAC;
    char m_cUnknownB0;
    char m_cUnknownB1;
    char m_szUnknownB2[1];
};
CUnknown006275C0 *FUN_0049CFD0(void);

class CUnknown0049FD40
{
public:
    NET_M_UnknownNewDelete
    bool FUN_0049FD40(const char *szName, tdNetString &r_oValue);
    char *f_szUnknown14(void) { return (char *)m_oUnknown14.c_str(); }
    tdNetString m_oUnknown0;
    int         m_iUnknownC;
    int         m_iUnknown10;
    tdNetString m_oUnknown14;
    tdNetString m_oUnknown20;
    int         m_iUnknown2C;
};

struct tdstUnknown0049F6F0
{
    NET_M_UnknownNewDelete
    tdNetString m_oName;
    tdNetString m_oValue;
};

extern class CUnknown005956FC *DAT_006276AC;

class CUnknown005956FC
{
public:
    NET_M_UnknownNewDelete
    CUnknown005956FC(void) { DAT_006276AC = this; }
    virtual ~CUnknown005956FC() { DAT_006276AC = NULL; }
    virtual void fv_vUnknown4(void) = 0;
    virtual void fv_vUnknown8(char *szAddress, unsigned short uwPort, char *szName, char *szPassword) = 0;
    virtual void fv_vUnknownC(void) = 0;
    virtual void fv_vUnknown10(void) = 0;
    virtual void fv_vUnknown14(void) = 0;
    virtual bool fv_bUnknown18(int *p_iType, int *p_iValue, tdNetString *p_oText) = 0;
};

class CUnknown0049F290 : public CUnknown005956FC
{
public:
    NET_M_UnknownNewDelete
    CUnknown0049F290(void);
    virtual ~CUnknown0049F290();
    virtual void fv_vUnknown4(void);
    virtual void fv_vUnknown8(char *szAddress, unsigned short uwPort, char *szName, char *szPassword) {}
    virtual void fv_vUnknownC(void) {}
    virtual void fv_vUnknown10(void) {}
    virtual void fv_vUnknown14(void) {}
    virtual bool fv_bUnknown18(int *p_iType, int *p_iValue, tdNetString *p_oText);
    void                 fn_vAddInlined(CUnknown0049FD40 *po_Game) { m_oGames.push_back(po_Game); }
    void                 FUN_0049F5D0(void);
    int                  FUN_0049F760(void);
    CUnknown0049FD40    *FUN_0049F770(const char *szName);
    int                  FUN_0049F800(void);
    void                 FUN_0049F820(char *szText1, char *szText2, int iNbPlayers);
    void                 FUN_0049F930(char *szName, char *szValue);
    void                 FUN_0049FBA0(void);
    tdstUnknown0049F6F0 *FUN_0049FCB0(const char *szName);
    tdNetString                           m_oUnknown4;
    int                                   m_iUnknown10;
    CUnknownVector<CUnknown0049FD40 *>    m_oGames;
    tdNetString                           m_oUnknown20;
    tdNetString                           m_oUnknown2C;
    tdNetString                           m_oUnknown38;
    CUnknownVector<tdstUnknown0049F6F0 *> m_oSettings;
    bool                                  m_bUnknown50;
    int                                   m_iNbMaxPlayers;
};

class CUnknown005480F0
{
public:
    CUnknown005480F0(void) : m_ulFlag(0) {}
    CUnknown005480F0(unsigned long ulFlag);
    operator unsigned long() const { return m_ulFlag; }
    unsigned long m_ulFlag;
};

class CUnknown00546460
{
public:
    CUnknown00546460(unsigned long ulNumber) : m_ulNumber(ulNumber) {}
    operator unsigned long() const { return m_ulNumber; }
    unsigned long m_ulNumber;
};

struct tdstUnknown00548100
{
    tdstUnknown00548100(const CUnknown005480F0 &r_oType, class CUnknown00544A40 *po_Bits) : m_oType(r_oType), m_po_Bits(po_Bits) {}
    CUnknown005480F0        m_oType;
    class CUnknown00544A40 *m_po_Bits;
    void FUN_0054EF70(void);
    void fn_vUnknownInlinedDelete(void) { delete m_po_Bits; }
};

struct tdstUnknown00548240
{
    tdstUnknown00548240(const CUnknown005480F0 &r_oType, class CUnknown00544A40 *po_Bits, const CUnknown005480F0 &r_oUnknown8, unsigned long ulUnknownC)
        : m_oType(r_oType), m_po_Bits(po_Bits), m_oUnknown8(r_oUnknown8), m_ulUnknownC(ulUnknownC)
    {
    }
    CUnknown005480F0        m_oType;
    class CUnknown00544A40 *m_po_Bits;
    CUnknown005480F0        m_oUnknown8;
    unsigned long           m_ulUnknownC;
    void FUN_0054EF70(void);
    void FUN_005422C0(void) { delete m_po_Bits; }
    void fn_vUnknownInlinedDelete(void) { FUN_005422C0(); }
};

typedef CUnknownInlinedBits<24> CUnknownInlinedNumber;

class CUnknown005426B0
{
public:
    void fn_vUnknownInlinedAdd(const tdstUnknown00548100 &r_stMessage) { m_oUnknown8.push_back(r_stMessage); }
    void fn_vUnknownInlinedAdd(const tdstUnknown00548240 &r_stMessage) { m_oUnknown14.push_back(r_stMessage); }
    CUnknown005426B0(void);
    virtual ~CUnknown005426B0();
    virtual void fv_vUnknown4(class CUnknown00544A40 *po_Bits) = 0;
    virtual void fv_vUnknown8(class CUnknown00544A40 *po_Bits) = 0;
    virtual void fv_vUnknownC(unsigned long ulType, class CUnknown00544800 *po_Bits) = 0;
    unsigned long FUN_00541D90(void);
    void          FUN_00541DA0(void);
    void          FUN_00541EA0(void);
    void          fn_vUnknownInlinedReceived(CUnknownInlinedNumber oNumber);
    void          FUN_00542320(class CUnknown00544800 *po_Bits);
    unsigned long FUN_00542630(void);
    double FUN_005426B0(void);
    double FUN_00542730(void);
    double FUN_00542780(void);
    CUnknownVector<tdstUnknown00548100>  m_oUnknown8;
    CUnknownVector<tdstUnknown00548240>  m_oUnknown14;
    CUnknownInlinedNumber m_oUnknown20;
    CUnknownInlinedNumber m_oUnknown24;
    CUnknownInlinedNumber m_oUnknown28;
    unsigned long m_ulUnknown2C;
    unsigned long m_ulUnknown30;
    unsigned long m_ulUnknown34;
    int           m_iUnknown38;
    unsigned long m_ulUnknown3C;
    unsigned long m_ulUnknown40;
    unsigned long m_ulUnknown44;
    unsigned long m_ulUnknown48;
    unsigned long m_ulUnknown4C;
    unsigned long m_ulNbUnknown50;
    unsigned long m_ulNbUnknown54;
    unsigned long m_ulStart;
    unsigned long m_ulUnknown5C;
    double        m_dRate;
    unsigned long m_ulLastRead;
    unsigned long m_ulLastRead2;
    unsigned long m_ulNbUnknown70;
    unsigned long m_ulStart2;
    double        m_dRate2;
};

struct tdstUnknownDelete
{
    template <class T> void operator()(T &r_oPair) { delete r_oPair.second; }
};

template <class M> inline void fn_vUnknownInlined(M &r_oMap)
{
    _STL::for_each(r_oMap.begin(), r_oMap.end(), tdstUnknownDelete());
}

class CUnknown005984E0
{
public:
    NET_M_UnknownNewDelete
    CUnknown005984E0(const char *szName) : m_oName(szName), m_ulUnknown10(0), m_ulUnknown14(0) {}
    virtual ~CUnknown005984E0() {}
    void FUN_0054DA70(unsigned long ulUnknown10, unsigned long ulUnknown14);
    tdNetString  m_oName;
    unsigned long m_ulUnknown10;
    unsigned long m_ulUnknown14;
};

class CUnknown00598678;

class CUnknown0059852C
{
public:
    NET_M_UnknownNewDelete
    CUnknown0059852C(void) : m_poSession(NULL) {}
    virtual ~CUnknown0059852C() {}
    virtual void fv_vUnknown4(CUnknown00598678 *po_Session) { m_poSession = po_Session; }
    virtual void fv_vUnknown8(void) { m_poSession = NULL; }
    virtual void fv_vUnknownC(void) = 0;
    virtual bool fv_bUnknown10(void) = 0;
    virtual void fv_vUnknown14(void) = 0;
    virtual void fv_vUnknown18(void) = 0;
    virtual void fv_vUnknown1C(unsigned long ulPlayer) {}
    virtual void fv_vUnknown20(class CUnknown00544A40 *po_Bits) {}
    virtual void fv_vUnknown24(class CUnknown00544A40 *po_Bits) {}
    virtual void fv_vUnknown28(unsigned long ulPlayer, class CUnknown00544A40 *po_Bits) {}
    virtual void fv_vUnknown2C(unsigned long ulPlayer, class CUnknown00544A40 *po_Bits) {}
    void FUN_0054E4A0(unsigned long ulPlayer, class CUnknown00544800 *po_Bits);

    void fn_vUnknownInlinedName(const char *szName) { m_oName = szName; }
    CUnknown00598678 *m_poSession;
    tdNetString      m_oName;
};

class CUnknown0049B500 : public CUnknown0059852C
{
public:
    int m_aiUnknown14[10];
    int m_iUnknown3C;
};

class CUnknown00598678
{
public:
    NET_M_UnknownNewDelete
    CUnknown00598678(CUnknown0059852C *po_Way);
    virtual ~CUnknown00598678();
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
    virtual long fv_lUnknown38(void) = 0;
    virtual void fv_vUnknown3C(unsigned long ulPlayer, const char *szName);
    virtual CUnknown005984E0 *fv_poUnknown40(unsigned long ulPlayer, const char *szName);
    virtual void fv_vUnknown44(unsigned long ulPlayer);
    virtual void fv_vUnknown48(void);
    virtual void fv_vUnknown4C(unsigned long ulPlayer, class CUnknown00544800 *po_Bits) = 0;
    virtual void fv_vUnknown50(unsigned long ulPlayer) {}
    virtual void fv_vUnknown54(unsigned long ulPlayer) {}
    virtual void fv_vUnknown58(void) {}
    virtual void fv_vUnknown5C(void);
    void FUN_0054E150(unsigned long ulPlayer, unsigned long ulUnknown, const char *szName);

    CUnknown0059852C *fn_poUnknownInlinedSessionWay(void) { return m_poWay; }
    int               m_iState;
    unsigned long     m_ulUnknown8;
    unsigned long     m_ulUnknownC;
    bool              m_bUnknown10;
    CUnknown0059852C *m_poWay;
    CUnknownMap<unsigned long, CUnknown005984E0 *> m_oPlayers;
};

class CUnknown00598460;

class CUnknown00598480 : public CUnknown00598678, public CUnknown005426B0
{
public:
    CUnknown00598480(CUnknown0059852C *po_Way);
    virtual ~CUnknown00598480();
    virtual long fv_lUnknown28(void);
    virtual void fv_vUnknown34(unsigned long ulTime, bool bUnknown);
    virtual long fv_lUnknown38(void);
    virtual CUnknown005984E0 *fv_poUnknown40(unsigned long ulPlayer, const char *szName);
    virtual void fv_vUnknown4C(unsigned long ulPlayer, class CUnknown00544800 *po_Bits);
    virtual void fv_vUnknown5C(void);
    virtual void fv_vUnknown4(class CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(class CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknownC(unsigned long ulType, class CUnknown00544800 *po_Bits);
    void FUN_00547E40(unsigned long ulType, CUnknown00598460 *po_Message);
    CUnknownMap<unsigned long, CUnknown00598460 *> m_oMessages;
};

class CUnknown004A20D0
{
public:
    CUnknown004A20D0(int iUnknown1, int iUnknown2, unsigned char ucUnknown, int iUnknown3, int iUnknown4);
    ~CUnknown004A20D0();
};

struct tdstUnknown00545740Element
{
    tdstUnknown00545740Element(const CUnknown005480F0 &r_oNbBits, unsigned long ulFlags, unsigned long ulUnknown8)
        : m_oNbBits(r_oNbBits), m_ulFlags(ulFlags), m_ulUnknown8(ulUnknown8)
    {
    }
    CUnknown005480F0 m_oNbBits;
    unsigned long    m_ulFlags;
    unsigned long    m_ulUnknown8;
};

class CUnknown0054CEA0
{
public:
    NET_M_UnknownNewDelete
    CUnknown0054CEA0(void);
    CUnknown0054CEA0(unsigned long ulFlags) : m_ulFlags(ulFlags) {}
    CUnknown0054CEA0 operator&(const CUnknown0054CEA0 &r_oOther) const
    {
        CUnknown0054CEA0 oFlags(m_ulFlags & r_oOther.m_ulFlags);

        return oFlags;
    }
    void fn_vUnknownInlinedRemoveDefault(void)
    {
        CUnknown0054CEA0 oDefault;

        oDefault.fn_vUnknownInlinedInvert();
        m_ulFlags &= oDefault.m_ulFlags;
    }
    void fn_vUnknownInlinedInvert(void) { m_ulFlags = ~m_ulFlags; }
    bool fn_bUnknownInlinedAny(void) const { return m_ulFlags != 0; }
    void fn_vUnknownInlinedSet(unsigned long ulFlags) { m_ulFlags |= ulFlags; }
    unsigned long m_ulFlags;
};

struct tdstUnknown00545740
{
    NET_M_UnknownNewDelete
    tdstUnknown00545740(unsigned long ulUnknown0, CUnknown0054CEA0 oFlags);
    int FUN_00546390(unsigned long ulNbBits, unsigned long ulFlags, unsigned long ulUnknown8, int iUnknown);
    unsigned long                            m_ulUnknown0;
    CUnknown0054CEA0                         m_oFlags;
    CUnknownVector<tdstUnknown00545740Element> m_oElements;
};

class CUnknown005450F0
{
public:
    NET_M_UnknownNewDelete
    CUnknown005450F0(void);
    CUnknown005450F0(unsigned long ulType, unsigned long ulId);
    virtual ~CUnknown005450F0() {}
    virtual void fv_vUnknown4(void) = 0;
    virtual void fv_vUnknown8(CUnknown005480F0 oVar, class CUnknown00544800 *po_Bits) = 0;
    virtual bool fv_bUnknownC(bool bUnknown) = 0;
    virtual void fv_vUnknown10(void) = 0;
    virtual void fv_vUnknown14(unsigned long ulTime) = 0;
    virtual void fv_vUnknown18(CUnknown005480F0 oVar, class CUnknown00544A40 *po_Bits) = 0;
    void FUN_00545160(void);
    void FUN_005451A0(void);
    void FUN_00545240(CUnknown005480F0 oType, CUnknown005480F0 oUnknown, class CUnknown0054CEA0 &r_oFlags, const char *szName);
    void FUN_00545470(class CUnknown00544A40 *po_Bits);
    void FUN_00545340(CUnknown005480F0 oType, CUnknown005480F0 oUnknown, class CUnknown0054CEA0 &r_oFlags, class CUnknown00544A40 *po_Bits);
    void FUN_005454E0(CUnknown005480F0 oVar);
    void FUN_005455D0(void);
    void FUN_00545660(void);
    int  FUN_00545700(long lPlayer);
    tdstUnknown00545740 *FUN_00545740(void);
    unsigned long        m_ulId;
    int                  m_iState;
    long                 m_lPlayer;
    bool                 m_bUnknown10;
    unsigned long        m_ulTime;
    unsigned long        m_ulType;
    tdstUnknown00545740 *m_p_stType;
};

class CUnknown004A1F30
{
public:
    NET_M_UnknownNewDelete
    CUnknown004A1F30(unsigned long ulType, unsigned long ulUnknown) : m_oType(ulType), m_p_stType(new tdstUnknown00545740(ulUnknown, 0)) {}
    unsigned long FUN_004A1F30(void);
    void FUN_004A1F60(class CUnknown00544A40 *po_Bits);
    void FUN_004A1F90(class CUnknown00544800 *po_Bits);
    void FUN_004A1FC0(CUnknown005450F0 *po_Object, unsigned long ulTime);
    void FUN_004A2040(void);
    void FUN_004A1DD0(class CUnknown004A2060 *po_Var);
    void fn_vUnknownInlined(unsigned long ulVarId, unsigned long ulIndex) { m_oIndices[ulVarId] = ulIndex; }
    class CUnknown004A2060 *fn_poUnknownInlined(unsigned long ulVarId);
    CUnknown00546460                        m_oType;
    _STL::auto_ptr<tdstUnknown00545740>     m_p_stType;
    CUnknownVector<class CUnknown004A2060 *>  m_oVars;
    CUnknownMap<unsigned long, unsigned long> m_oIndices;
};

class CUnknown004A2C40 : public CUnknown005450F0
{
public:
    CUnknown004A2C40(CUnknown004A1F30 *po_Vars, HIE_tdxHandleToSuperObject hPerso);
    CUnknown004A2C40(unsigned long ulType, unsigned long ulId, class CUnknown00544800 *po_Bits);
    virtual ~CUnknown004A2C40();
    virtual void fv_vUnknown4(void) {}
    virtual void fv_vUnknown8(CUnknown005480F0 oVar, class CUnknown00544800 *po_Bits);
    virtual void fv_vUnknown10(void) {}
    virtual void fv_vUnknown14(unsigned long ulTime);
    virtual void fv_vUnknown18(CUnknown005480F0 oVar, class CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown1C(CUnknown004A1F30 *po_Vars, struct tdstEngineObject_ *p_stObject);
    bool                     FUN_004A2D50(long lVarId);
    void                     FUN_004A2E20(class CUnknown00544800 *po_Bits);
    class CUnknown004A24D0  *FUN_004A2E90(unsigned long ulVarId);
    void                     FUN_004A2F20(void);
    bool                     fn_bUnknownInlined(void) { return m_p_stObject && m_poVars; }
    struct tdstEngineObject_ *FUN_004A30B0(void);
    CUnknown004A1F30         *m_poVars;
    struct tdstEngineObject_ *m_p_stObject;
    bool                      m_bUnknown28;
};

class CUnknown004A2F40 : public CUnknown004A2C40
{
public:
    CUnknown004A2F40(CUnknown004A1F30 *po_Vars, HIE_tdxHandleToSuperObject hPerso);
    CUnknown004A2F40(unsigned long ulType, unsigned long ulId, class CUnknown00544800 *po_Bits);
    virtual ~CUnknown004A2F40();
    virtual bool fv_bUnknownC(bool bUnknown);
    virtual void fv_vUnknown1C(CUnknown004A1F30 *po_Vars, struct tdstEngineObject_ *p_stObject);
    unsigned char *m_p_ucData;
    unsigned int   m_uiNbBytes;
    long           m_lAlways;
};

class CUnknown004A3320 : public CUnknown004A2C40
{
public:
    CUnknown004A3320(CUnknown004A1F30 *po_Vars, HIE_tdxHandleToSuperObject hPerso);
    virtual bool fv_bUnknownC(bool bUnknown);
};

class CSlaveSlotFactoryException
{
public:
    virtual ~CSlaveSlotFactoryException() {}
    virtual void fv_vUnknown4(void) {}
};

class NetserException : public CSlaveSlotFactoryException
{
public:
    NetserException(int iError) : m_iError(iError) {}
    virtual void fv_vUnknown4(void);
    int m_iError;
};

class CUnknown00598460
{
public:
    void fn_vUnknownInlinedSession(CUnknown00598480 *po_Session) { m_poSession = po_Session; }
    void fn_vUnknownInlinedType(unsigned long ulType) { m_iUnknown4 = ulType; }
    NET_M_UnknownNewDelete
    CUnknown00598460(void) : m_poSession(NULL), m_ulUnknownC(0), m_ulUnknown10(100) {}
    virtual void fv_vUnknown0(unsigned long ulTime) {}
    virtual void fv_vUnknown4(class CUnknown00544800 *po_Bits) = 0;
    virtual void fv_vUnknown8(void) = 0;
    virtual ~CUnknown00598460() {}
    bool FUN_005479E0(unsigned long ulTime);
    void FUN_00547FE0(class CUnknown00544A40 *po_Bits, unsigned long ulUnknown1, unsigned long ulUnknown2);
    void FUN_00548080(class CUnknown00544A40 *po_Bits);
    int               m_iUnknown4;
    CUnknown00598480 *m_poSession;
    unsigned long     m_ulUnknownC;
    unsigned long     m_ulUnknown10;
};

class CUnknown0059574C
{
public:
    NET_M_UnknownNewDelete
    virtual ~CUnknown0059574C() {}
    virtual CUnknown005450F0 *fv_poUnknown4(unsigned long ulType, unsigned long ulId, class CUnknown00544800 *po_Bits) = 0;
};

class CUnknown00595734 : public CUnknown0059574C
{
public:
    virtual CUnknown005450F0 *fv_poUnknown4(unsigned long ulType, unsigned long ulId, class CUnknown00544800 *po_Bits);
};

class CUnknown007661E0 : public CUnknown00598460
{
public:
    CUnknown007661E0(int iUnknown);
    virtual void fv_vUnknown0(unsigned long ulTime);
    virtual void fv_vUnknown4(class CUnknown00544800 *po_Bits);
    virtual void fv_vUnknown8(void);
    virtual ~CUnknown007661E0();
    void                 FUN_00545F30(unsigned long ulId, CUnknown005450F0 *po_Object);
    CUnknown005480F0     FUN_00545F80(CUnknown005450F0 *po_Object);
    void                 FUN_00546010(unsigned long ulId);
    CUnknownMap<unsigned long, CUnknown005450F0 *>::iterator fn_oUnknownInlined14(const CUnknown005480F0 &r_oId) { return m_oObjects.find(r_oId.m_ulFlag); }
    CUnknownMap<unsigned long, CUnknown0059574C *>::iterator fn_oUnknownInlined20(const CUnknown005480F0 &r_oId) { return m_oFactories.find(r_oId.m_ulFlag); }
    CUnknownMap<CUnknown005480F0, CUnknown005450F0 *>::iterator fn_oUnknownInlined2C(const CUnknown005480F0 &r_oId) { return m_oWaiting.find(r_oId); }
    void                 FUN_00546200(CUnknown005480F0 oKind, CUnknown0059574C *po_Factory);
    bool                 FUN_00546420(CUnknown00546460 oType);
    void                 FUN_00546460(CUnknown00546460 oType, tdstUnknown00545740 *p_stType);
    tdstUnknown00545740 *FUN_00546630(unsigned long ulType);
    void                 FUN_00546680(class CUnknown00544800 *po_Bits);
    void                 FUN_00546770(class CUnknown00544800 *po_Bits);
    void                 FUN_00546870(class CUnknown00544800 *po_Bits);
    void                 FUN_00546900(class CUnknown00544800 *po_Bits);
    void                 FUN_00546970(class CUnknown00544800 *po_Bits);
    void                 fn_vUnknownMode0(class CUnknown00544800 *po_Bits);
    void                 FUN_00546A10(class CUnknown00544800 *po_Bits);
    CUnknownMap<unsigned long, CUnknown005450F0 *>    m_oObjects;
    CUnknownMap<unsigned long, CUnknown0059574C *>    m_oFactories;
    CUnknownMap<CUnknown005480F0, CUnknown005450F0 *>    m_oWaiting;
    CUnknownMap<CUnknown00546460, tdstUnknown00545740 *> m_oTypes;
    CUnknown005480F0                                m_oLast;
    int                                             m_iUnknown48;
};

class CUnknown004A1580 : public CUnknown007661E0
{
public:
    CUnknown004A1580(void);
    virtual ~CUnknown004A1580();
    CUnknown004A2C40 *FUN_004A16D0(unsigned long ulId);
    bool  FUN_004A1720(HIE_tdstSuperObject *hPerso);
    void  FUN_004A1A00(HIE_tdstSuperObject *hPerso, class CUnknown004A2060 *po_Var);
    class CUnknown004A2060 *FUN_004A1A70(HIE_tdstSuperObject *hPerso, unsigned char ucVarId);
    void  FUN_004A1B50(HIE_tdstSuperObject *hPerso);
    void  FUN_004A1C20(HIE_tdstSuperObject *hPerso, CUnknown004A1F30 *po_Vars);
    void  FUN_004A1D00(HIE_tdstSuperObject *hPerso, bool bUnknown);
    CUnknown004A1F30    *m_poVars;
    HIE_tdstSuperObject *m_hPerso;
    CUnknown004A2C40    *m_poNew;
};

class CUnknown0054D980 : public CUnknown00598460
{
public:
    CUnknown0054D980(void);
    virtual void fv_vUnknown0(unsigned long ulTime) {}
    virtual void fv_vUnknown8(void) {}
    virtual ~CUnknown0054D980();
    virtual void fv_vUnknown10(char *szText);
};

class CUnknown006276B4 : public CUnknown0054D980
{
public:
    CUnknown006276B4(void);
    virtual void fv_vUnknown4(class CUnknown00544800 *po_Bits);
    virtual ~CUnknown006276B4();
    virtual void fv_vUnknown10(char *szText);
};

inline CUnknown004A2060 *CUnknown004A1F30::fn_poUnknownInlined(unsigned long ulVarId)
{
    return m_oVars[m_oIndices[ulVarId]];
}

extern CUnknown004A1580 *DAT_006276B0;
extern CUnknown006276B4 *DAT_006276B4;
extern CUnknown00598678 *DAT_0062757C;
extern CUnknown007661E0 *DAT_007661E0;
extern CUnknown00598480 *DAT_007661E4;

extern CUnknown006275C0 *DAT_00627698;

unsigned long FUN_005426A0(void);
void FUN_0054E500(const char *szText);
void FUN_00548500(int iError);
void FUN_0054E500(const char *szText);
extern "C" bool __stdcall FUN_004A3E60(char *szText);
void FUN_004AE720(void);
extern "C" bool __stdcall FUN_004A3EB0(void);

#endif
