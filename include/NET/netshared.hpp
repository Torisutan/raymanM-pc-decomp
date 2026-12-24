#ifndef NET_NETSHARED_HPP
#define NET_NETSHARED_HPP

#include "NET/netsession.hpp"
#include "NET/netbits.hpp"

class CUnknown005480F0
{
public:
    CUnknown005480F0(unsigned long ulFlag);
    unsigned long m_ulFlag;
};

class CUnknown00595640
{
public:
    NET_M_UnknownNewDelete
    virtual int  fv_iUnknown0(void);
    virtual bool fv_bUnknown4(void);
    virtual void fv_vUnknown8(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknownC(CUnknown00544800 *po_Bits);
};

class CUnknown00595630 : public CUnknown00595640
{
public:
    CUnknown00595630(int iBitsX, int iDecimalsX, int iBitsY, int iDecimalsY, int iBitsZ, int iDecimalsZ, MTH3D_tdstVector *p_stVector)
        : m_iBitsX(iBitsX), m_iDecimalsX(iDecimalsX), m_iBitsY(iBitsY), m_iDecimalsY(iDecimalsY), m_iBitsZ(iBitsZ), m_iDecimalsZ(iDecimalsZ),
          m_p_stVector(p_stVector), m_stOld(*p_stVector)
    {
    }
    virtual int  fv_iUnknown0(void);
    virtual bool fv_bUnknown4(void);
    virtual void fv_vUnknown8(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknownC(CUnknown00544800 *po_Bits);
    int               m_iBitsX;
    int               m_iDecimalsX;
    int               m_iBitsY;
    int               m_iDecimalsY;
    int               m_iBitsZ;
    int               m_iDecimalsZ;
    MTH3D_tdstVector *m_p_stVector;
    MTH3D_tdstVector  m_stOld;
};

class CUnknown00595680 : public CUnknown00595640
{
public:
    CUnknown00595680(int iBits, int iDecimals, float *p_fValue) : m_iBits(iBits), m_iDecimals(iDecimals), m_p_fValue(p_fValue), m_fOld(*p_fValue) {}
    virtual int  fv_iUnknown0(void);
    virtual bool fv_bUnknown4(void);
    virtual void fv_vUnknown8(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknownC(CUnknown00544800 *po_Bits);
    int    m_iBits;
    int    m_iDecimals;
    float *m_p_fValue;
    float  m_fOld;
};

class CUnknown00595690 : public CUnknown00595640
{
public:
    CUnknown00595690(unsigned int uiBits, long *p_lValue) : m_uiBits(uiBits), m_p_lValue(p_lValue), m_lOld(*p_lValue) {}
    virtual int  fv_iUnknown0(void);
    virtual bool fv_bUnknown4(void);
    virtual void fv_vUnknown8(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknownC(CUnknown00544800 *po_Bits);
    unsigned int m_uiBits;
    long        *m_p_lValue;
    long         m_lOld;
};

class CUnknown004A2060
{
public:
    NET_M_UnknownNewDelete
    CUnknown004A2060(unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut);
    virtual bool fv_bHasChanged(void) = 0;
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits) = 0;
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits) = 0;
    virtual ~CUnknown004A2060();
    virtual int  fv_iUnknown10(void) = 0;
    virtual void fv_vUnknown14(void);
    int              m_iUnknown4;
    unsigned long    m_ulVarId;
    CUnknown005480F0 m_oFlag;
    int              m_iNumber;
    int              m_iUnknown14;
    int              m_iTimeOut;
    int              m_iUnknown1C;
    bool             m_bUnknown20;
    bool             m_bUnknown21;
};

class CUnknown0049BB30 : public CUnknown004A2060
{
public:
    CUnknown0049BB30(CUnknown00595640 *po_Value, unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual ~CUnknown0049BB30();
    virtual int  fv_iUnknown10(void);
    CUnknown00595640 *m_poValue;
};

class CUnknown0049BC00 : public CUnknown004A2060
{
public:
    CUnknown0049BC00(CUnknown00595640 *po_Value, unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual ~CUnknown0049BC00();
    virtual int  fv_iUnknown10(void);
    CUnknown00595640 *m_poValue;
};

class CUnknown004A20E0 : public CUnknown004A2060
{
public:
    CUnknown004A20E0(unsigned long ulVarId, CUnknown005480F0 oFlag, long *p_lValue);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual int  fv_iUnknown10(void);
    long *m_p_lValue;
    long  m_lOld;
};

class CUnknown004A21C0 : public CUnknown004A2060
{
public:
    CUnknown004A21C0(unsigned long ulVarId, CUnknown005480F0 oFlag, char *p_cValue);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual int  fv_iUnknown10(void);
    char *m_p_cValue;
    char  m_cOld;
};

void FUN_004A2A70(CUnknown00544A40 *po_Bits, long lValue);
void FUN_004A2BB0(CUnknown00544800 *po_Bits, long *p_lValue);

#endif
