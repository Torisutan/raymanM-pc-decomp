#ifndef NET_NETSESSION_HPP
#define NET_NETSESSION_HPP

#include <stddef.h>

#include <math.h>
#include "NET/netmap.hpp"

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
    char *f_szUnknown14(void) { return m_szUnknown10[1]; }
    int   m_iUnknown0;
    int   m_iUnknown4;
    int   m_iUnknown8;
    char  m_cUnknownC;
    char *m_szUnknown10[2];
    int   m_aiUnknown18[5];
    int   m_iUnknown2C;
};

class CUnknown0049F290
{
public:
    NET_M_UnknownNewDelete
    CUnknown0049F290(void);
    virtual ~CUnknown0049F290();
    virtual void fv_vUnknown4(void);
    virtual void fv_vUnknown8(void);
    virtual void fv_vUnknownC(void);
    virtual void fv_vUnknown10(void);
    virtual void fv_vUnknown14(void);
    int  FUN_0049F800(void);
    void FUN_0049F820(char *szText1, char *szText2, int iNbPlayers);
    void FUN_0049F930(char *szText1, char *szText2);
    int                              m_aiUnknown4[3];
    int                              m_iUnknown10;
    _STL::vector<CUnknown0049FD40 *> m_oGames;
    int                              m_aiUnknown20[12];
    bool                             m_bUnknown50;
    int                              m_iUnknown54;
};

class CUnknown005426B0
{
public:
    double FUN_005426B0(void);
    double FUN_00542730(void);
    double FUN_00542780(void);
    int           m_aiUnknown0[20];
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

struct tdstUnknown0049B500
{
    int m_aiUnknown0[15];
    int m_iUnknown3C;
};

struct tdstUnknown0049CA20
{
    int   m_iUnknown0;
    char *m_szUnknown4;
};

class CUnknown0054E860
{
public:
    virtual ~CUnknown0054E860();
    virtual void fv_vUnknown4(void);
    virtual tdstUnknown0049CA20 *fv_poUnknown8(long lPlayer);
    virtual bool fv_bUnknownC(long lPlayer);
    virtual long fv_lUnknown10(void);
    virtual long fv_lUnknown14(void);
    virtual void fv_vUnknown18(void);
    virtual void fv_vUnknown1C(void);
    virtual long fv_lUnknown20(long lPlayer);
    virtual void fv_vUnknown24(void);
    virtual long fv_lUnknown28(void);
    virtual void fv_vUnknown2C(void);
    virtual void fv_vUnknown30(void);
    virtual void fv_vUnknown34(unsigned long ulTime, bool bUnknown);
    virtual long fv_lUnknown38(void);
    int                  m_iUnknown4;
    int                  m_aiUnknown8[3];
    tdstUnknown0049B500 *m_p_stUnknown14;
    int                  m_aiUnknown18[4];
};

class CUnknown0054C9F0 : public CUnknown0054E860
{
public:
    virtual ~CUnknown0054C9F0();
    CUnknown005426B0 m_oUnknown28;
};

class CUnknown004A20D0
{
public:
    CUnknown004A20D0(int iUnknown1, int iUnknown2, unsigned char ucUnknown, int iUnknown3, int iUnknown4);
    ~CUnknown004A20D0();
};

class CUnknown005480F0
{
public:
    CUnknown005480F0(void) : m_ulFlag(0) {}
    CUnknown005480F0(unsigned long ulFlag);
    unsigned long m_ulFlag;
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

struct tdstUnknown00545740
{
    NET_M_UnknownNewDelete
    tdstUnknown00545740(CUnknown005480F0 oUnknown0, unsigned long ulUnknown4);
    int FUN_00546390(unsigned long ulNbBits, unsigned long ulFlags, unsigned long ulUnknown8, int iUnknown);
    CUnknown005480F0                         m_oUnknown0;
    unsigned long                            m_ulUnknown4;
    _STL::vector<tdstUnknown00545740Element> m_oElements;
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
    CUnknown004A1F30(unsigned long ulType, unsigned long ulUnknown) : m_ulType(ulType), m_p_stType(new tdstUnknown00545740(CUnknown005480F0(), ulUnknown)) {}
    unsigned long FUN_004A1F30(void);
    void FUN_004A1F60(class CUnknown00544A40 *po_Bits);
    void FUN_004A1F90(class CUnknown00544800 *po_Bits);
    void FUN_004A1FC0(CUnknown005450F0 *po_Object, unsigned long ulTime);
    void FUN_004A2040(void);
    void FUN_004A1DD0(class CUnknown004A2060 *po_Var);
    void fn_vUnknownInlined(unsigned long ulVarId, unsigned long ulIndex) { m_oIndices[ulVarId] = ulIndex; }
    class CUnknown004A2060 *fn_poUnknownInlined(unsigned long ulVarId);
    unsigned long                           m_ulType;
    _STL::auto_ptr<tdstUnknown00545740>     m_p_stType;
    _STL::vector<class CUnknown004A2060 *>  m_oVars;
    _STL::map<unsigned long, unsigned long> m_oIndices;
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
    NET_M_UnknownNewDelete
    CUnknown00598460(void) : m_poSession(NULL), m_iUnknownC(0), m_iUnknown10(100) {}
    virtual void fv_vUnknown0(unsigned long ulTime) {}
    virtual void fv_vUnknown4(class CUnknown00544800 *po_Bits) = 0;
    virtual void fv_vUnknown8(void) = 0;
    virtual ~CUnknown00598460() {}
    void FUN_00547FE0(class CUnknown00544A40 *po_Bits, unsigned long ulUnknown1, unsigned long ulUnknown2);
    void FUN_00548080(class CUnknown00544A40 *po_Bits);
    int               m_iUnknown4;
    CUnknown0054E860 *m_poSession;
    int               m_iUnknownC;
    int               m_iUnknown10;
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
    _STL::map<unsigned long, CUnknown005450F0 *>::iterator fn_oUnknownInlined14(const CUnknown005480F0 &r_oId) { return m_oObjects.find(r_oId.m_ulFlag); }
    _STL::map<unsigned long, CUnknown0059574C *>::iterator fn_oUnknownInlined20(const CUnknown005480F0 &r_oId) { return m_oFactories.find(r_oId.m_ulFlag); }
    _STL::map<unsigned long, CUnknown005450F0 *>::iterator fn_oUnknownInlined2C(const CUnknown005480F0 &r_oId) { return m_oWaiting.find(r_oId.m_ulFlag); }
    void                 FUN_00546200(CUnknown005480F0 oKind, CUnknown0059574C *po_Factory);
    bool                 FUN_00546420(unsigned long ulType);
    void                 FUN_00546460(unsigned long ulType, tdstUnknown00545740 *p_stType);
    tdstUnknown00545740 *FUN_00546630(unsigned long ulType);
    void                 FUN_00546680(class CUnknown00544800 *po_Bits);
    void                 FUN_00546770(class CUnknown00544800 *po_Bits);
    void                 FUN_00546870(class CUnknown00544800 *po_Bits);
    void                 FUN_00546900(class CUnknown00544800 *po_Bits);
    void                 FUN_00546970(class CUnknown00544800 *po_Bits);
    void                 fn_vUnknownMode0(class CUnknown00544800 *po_Bits);
    void                 FUN_00546A10(class CUnknown00544800 *po_Bits);
    _STL::map<unsigned long, CUnknown005450F0 *>    m_oObjects;
    _STL::map<unsigned long, CUnknown0059574C *>    m_oFactories;
    _STL::map<unsigned long, CUnknown005450F0 *>    m_oWaiting;
    _STL::map<unsigned long, tdstUnknown00545740 *> m_oTypes;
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
    virtual void fv_vUnknown0(unsigned long ulTime);
    virtual void fv_vUnknown8(void);
    virtual ~CUnknown0054D980();
};

class CUnknown0054D9E0 : public CUnknown0054D980
{
public:
    void FUN_0054D9E0(char *szText);
};

class CUnknown006276B4 : public CUnknown0054D9E0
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

extern CUnknown0049F290 *DAT_006276AC;
extern CUnknown004A1580 *DAT_006276B0;
extern CUnknown006276B4 *DAT_006276B4;
extern CUnknown0054C9F0 *DAT_0062757C;
extern CUnknown007661E0 *DAT_007661E0;
extern CUnknown0054E860 *DAT_007661E4;

extern CUnknown006275C0 *DAT_00627698;

unsigned long FUN_005426A0(void);
void FUN_0054E500(const char *szText);
int __stdcall FUN_004A3E60(char *szText);
void FUN_004AE720(void);
int __stdcall FUN_004A3EB0(void);

#endif
