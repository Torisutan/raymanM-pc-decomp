#ifndef NET_NETSHARED_HPP
#define NET_NETSHARED_HPP

#include "NET/netsession.hpp"
#include "NET/netbits.hpp"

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

CUnknown00544800 *FUN_0054CEB0(CUnknown00544800 *po_Bits, CUnknown0054CEA0 &r_oFlags);
CUnknown00544A40 *FUN_0054CED0(CUnknown00544A40 *po_Bits, CUnknown0054CEA0 &r_oFlags);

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
    unsigned long FUN_004A2030(void);
    bool          fn_bUnknownInlined(void)
    {
        bool bUnknown = m_bUnknown20;

        m_bUnknown20 = false;
        return bUnknown;
    }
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
    CUnknown004A20E0(unsigned long ulVarId, CUnknown005480F0 oFlag, HIE_tdxHandleToSuperObject *p_hValue);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual int  fv_iUnknown10(void);
    HIE_tdxHandleToSuperObject *m_p_hValue;
    HIE_tdxHandleToSuperObject  m_hOld;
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

class CUnknown004A36E0
{
public:
    CUnknown004A36E0(MTH3D_tdstVector *p_stVector) : m_p_stVector(p_stVector) {}
    ~CUnknown004A36E0() {}
    MTH3D_tdstVector *m_p_stVector;
};

class CUnknown004A3520
{
public:
    CUnknown004A3520(void) : m_fX(0), m_fY(0), m_fZ(0) {}
    void FUN_004A3520(CUnknown004A3520 oVector);
    operator MTH3D_tdstVector &(void);
    float m_fX;
    float m_fY;
    float m_fZ;
};

class CUnknown004A3540
{
public:
    CUnknown004A3540(void);
    int  FUN_004A3570(void);
    void FUN_004A3580(void);
    void FUN_004A3590(CUnknown004A36E0 oPosition, CUnknown004A36E0 oSpeed, CUnknown004A36E0 oUnknown, unsigned long ulFrom, unsigned long ulTo);
    void FUN_004A3600(void);
    CUnknown004A3520 m_oPosition;
    CUnknown004A3520 m_oSpeed;
    CUnknown004A3520 m_oUnknown18;
    unsigned long    m_ulFrom;
    unsigned long    m_ulTo;
    int              m_iUnknown2C;
};

class CUnknown004A3660
{
public:
    CUnknown004A3660(void) { m_iMode = 0; }
    void FUN_004A3660(CUnknown004A36E0 oPosition, CUnknown004A36E0 oUnknown);
    void FUN_004A36E0(CUnknown004A36E0 oPosition, CUnknown004A36E0 oSpeed, CUnknown004A36E0 oUnknown, unsigned long ulFrom, unsigned long ulTo);
    void FUN_004A3740(unsigned char ucMode);
    void FUN_004A3760(void);
    void FUN_004A3770(unsigned long ulTime);
    void FUN_004A37B0(unsigned long ulTime);
    void FUN_004A3810(unsigned long ulTime);
    void FUN_0056FD50(unsigned long ulTime);
    void fn_vUnknownMode3(unsigned long ulTime);
    CUnknown004A3520 fn_oUnknownInlined34(void) { return m_oUnknown34; }
    CUnknown004A3520 fn_oUnknownInlined40(void) { return m_oUnknown40; }
    int              m_iMode;
    CUnknown004A3540 m_oUnknown4;
    CUnknown004A3520 m_oUnknown34;
    CUnknown004A3520 m_oUnknown40;
};

class CUnknown004A2280 : public CUnknown004A2060
{
public:
    CUnknown004A2280(unsigned long ulVarId, HIE_tdxHandleToSuperObject hSuperObject, int iType);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual int  fv_iUnknown10(void);
    HIE_tdxHandleToSuperObject m_hSuperObject;
    MAT_tdstTransformation     m_stOld;
    int                        m_iType;
};

class CUnknown004A24D0 : public CUnknown004A2060
{
public:
    CUnknown004A24D0(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stUnknown);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits);
    virtual void fv_vUnknown8(CUnknown00544800 *po_Bits);
    virtual int  fv_iUnknown10(void);
    virtual void fv_vUnknown14(void);
    void FUN_004A2580(unsigned char ucMode);
    CUnknown004A3660  m_oUnknown24;
    CUnknown004A36E0  m_oPosition;
    CUnknown004A36E0  m_oSpeed;
    CUnknown004A36E0  m_oUnknown;
};

inline void fn_vUnknownInlined(CUnknown00544A40 *po_Bits, float fValue, int iBits, int iDecimals)
{
    FUN_00544F10(po_Bits, fValue, iBits, iDecimals);
}

CUnknown00544A40 *FUN_004A2890(CUnknown00544A40 *po_Bits, const MAT_tdstTransformation &r_stMatrix);
CUnknown00544800 *FUN_004A2990(CUnknown00544800 *po_Bits, MAT_tdstTransformation &r_stMatrix);
CUnknown00544A40 *FUN_004A2A70(CUnknown00544A40 *po_Bits, HIE_tdxHandleToSuperObject hSuperObject);
CUnknown00544800 *FUN_004A2BB0(CUnknown00544800 *po_Bits, HIE_tdxHandleToSuperObject *p_hSuperObject);

#endif
