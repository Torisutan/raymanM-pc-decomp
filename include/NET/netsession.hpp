#ifndef NET_NETSESSION_HPP
#define NET_NETSESSION_HPP

#include <stddef.h>

#include <math.h>
#include "NET/netstl.hpp"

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

class CUnknown004A2D50
{
public:
    virtual ~CUnknown004A2D50();
    bool  FUN_004A2D50(long lVarId);
    class CUnknown004A24D0 *FUN_004A2E90(unsigned long ulVarId);
    void  FUN_004A2F20(void);
    void  FUN_005455D0(void);
    void  FUN_00545660(void);
    int   m_iUnknown4;
    int   m_iUnknown8;
    int   m_aiUnknownC[2];
    int   m_iUnknown14;
    int   m_aiUnknown18[3];
    int   m_iUnknown24;
    bool  m_bUnknown28;
};

class CUnknown004A24D0
{
public:
    void *operator new(size_t uiSize) { return HMU_fn_p_vMalloc(uiSize, 1); }
    CUnknown004A24D0(unsigned char ucVarId, char *p_cVariable1, char *p_cVariable2, char *p_cVariable3);
    void FUN_004A2580(long lValue);
    int m_aiUnknown0[31];
};

class CUnknown004A1580
{
public:
    CUnknown004A1580(void);
    bool  FUN_004A1720(HIE_tdstSuperObject *hPerso);
    void  FUN_004A1A00(HIE_tdstSuperObject *hPerso, void *p_vRequest);
    struct tdstUnknown004A1A70 *FUN_004A1A70(HIE_tdstSuperObject *hPerso, unsigned char ucVarId);
    void  FUN_004A1B50(HIE_tdstSuperObject *hPerso);
    void  FUN_004A1D00(HIE_tdstSuperObject *hPerso, bool bUnknown);
};

struct tdstUnknown004A1A70
{
    char m_acUnknown0[33];
    bool m_bUnknown21;
};

class CUnknown006276B4
{
public:
    virtual ~CUnknown006276B4();
    virtual void fv_vUnknown4(void);
    virtual void fv_vUnknown8(void);
    virtual void fv_vUnknownC(void);
    virtual void fv_vUnknown10(char *szText);
};

extern CUnknown0049F290 *DAT_006276AC;
extern CUnknown004A1580 *DAT_006276B0;
extern CUnknown006276B4 *DAT_006276B4;
extern CUnknown0054C9F0 *DAT_0062757C;

extern CUnknown006275C0 *DAT_00627698;

unsigned long FUN_005426A0(void);
int __stdcall FUN_004A3E60(char *szText);
void FUN_004AE720(void);
int __stdcall FUN_004A3EB0(void);

#endif
