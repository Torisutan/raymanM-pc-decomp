#include "NET/netshared.hpp"

inline void fn_vUnknownInlined(CUnknown00544A40 *po_Bits, const MTH3D_tdstVector &r_stVector, int iBitsX, int iDecimalsX, int iBitsY, int iDecimalsY, int iBitsZ, int iDecimalsZ)
{
    FUN_00544F10(po_Bits, r_stVector.xX, iBitsX, iDecimalsX);
    FUN_00544F10(po_Bits, r_stVector.xY, iBitsY, iDecimalsY);
    FUN_00544F10(po_Bits, r_stVector.xZ, iBitsZ, iDecimalsZ);
}

inline void fn_vUnknownInlined(CUnknown00544800 *po_Bits, MTH3D_tdstVector &r_stVector, int iBitsX, int iDecimalsX, int iBitsY, int iDecimalsY, int iBitsZ, int iDecimalsZ)
{
    r_stVector.xX = FUN_00544EC0(po_Bits, iBitsX, iDecimalsX);
    r_stVector.xY = FUN_00544EC0(po_Bits, iBitsY, iDecimalsY);
    r_stVector.xZ = FUN_00544EC0(po_Bits, iBitsZ, iDecimalsZ);
}

inline float fn_fUnknownInlined(CUnknown00544800 *po_Bits, int iBits, int iDecimals)
{
    return FUN_00544EC0(po_Bits, iBits, iDecimals);
}

inline void fn_vUnknownInlined(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiBits)
{
    if (uiBits > 24)
        FUN_00544B00(po_Bits, ulValue);
    else
        FUN_00544B30(po_Bits, ulValue, uiBits);
}

extern "C" void *FUN_0049B880(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, MTH3D_tdstVector *p_stVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
    {
        switch (ulNumber)
        {
        case 1:
            return new CUnknown0049BC00(new CUnknown00595630(14, 6, 14, 6, 14, 6, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        case 2:
            return new CUnknown0049BC00(new CUnknown00595630(4, 10, 4, 10, 4, 10, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        default:
            return new CUnknown0049BC00(new CUnknown00595630(8, 8, 8, 8, 8, 8, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        }
    }
    switch (ulNumber)
    {
    case 1:
        return new CUnknown0049BB30(new CUnknown00595630(14, 6, 14, 6, 14, 6, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    case 2:
        return new CUnknown0049BB30(new CUnknown00595630(4, 10, 4, 10, 4, 10, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    default:
        return new CUnknown0049BB30(new CUnknown00595630(8, 8, 8, 8, 8, 8, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    }
}

int CUnknown00595640::fv_iUnknown0(void)
{
    return 0;
}

bool CUnknown00595640::fv_bUnknown4(void)
{
    return false;
}

void CUnknown00595640::fv_vUnknown8(CUnknown00544A40 *po_Bits)
{
}

void CUnknown00595640::fv_vUnknownC(CUnknown00544800 *po_Bits)
{
}

CUnknown0049BB30::CUnknown0049BB30(CUnknown00595640 *po_Value, unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut)
    : CUnknown004A2060(ulVarId, oFlag, ucNumber, iUnknown14, iTimeOut), m_poValue(po_Value)
{
}

int CUnknown0049BB30::fv_iUnknown10(void)
{
    return m_poValue->fv_iUnknown0();
}

bool CUnknown0049BB30::fv_bHasChanged(void)
{
    return m_bUnknown21;
}

void CUnknown0049BB30::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_poValue->fv_vUnknown8(po_Bits);
}

void CUnknown0049BB30::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    m_poValue->fv_vUnknownC(po_Bits);
}

CUnknown0049BB30::~CUnknown0049BB30()
{
    if (m_poValue)
        delete m_poValue;
}

CUnknown0049BC00::CUnknown0049BC00(CUnknown00595640 *po_Value, unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut)
    : CUnknown004A2060(ulVarId, oFlag, ucNumber, iUnknown14, iTimeOut), m_poValue(po_Value)
{
}

int CUnknown0049BC00::fv_iUnknown10(void)
{
    return m_poValue->fv_iUnknown0();
}

bool CUnknown0049BC00::fv_bHasChanged(void)
{
    if (m_bUnknown21)
        return m_poValue->fv_bUnknown4();
    return false;
}

void CUnknown0049BC00::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_poValue->fv_vUnknown8(po_Bits);
}

void CUnknown0049BC00::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    m_poValue->fv_vUnknownC(po_Bits);
}

CUnknown0049BC00::~CUnknown0049BC00()
{
    if (m_poValue)
        delete m_poValue;
}

int CUnknown00595630::fv_iUnknown0(void)
{
    return m_iBitsX + m_iDecimalsX + m_iBitsY + m_iDecimalsY + m_iBitsZ + m_iDecimalsZ;
}

bool CUnknown00595630::fv_bUnknown4(void)
{
    return !(m_p_stVector->xX == m_stOld.xX && m_p_stVector->xY == m_stOld.xY && m_p_stVector->xZ == m_stOld.xZ);
}

void CUnknown00595630::fv_vUnknown8(CUnknown00544A40 *po_Bits)
{
    m_stOld = *m_p_stVector;
    fn_vUnknownInlined(po_Bits, *m_p_stVector, m_iBitsX, m_iDecimalsX, m_iBitsY, m_iDecimalsY, m_iBitsZ, m_iDecimalsZ);
}

void CUnknown00595630::fv_vUnknownC(CUnknown00544800 *po_Bits)
{
    fn_vUnknownInlined(po_Bits, *m_p_stVector, m_iBitsX, m_iDecimalsX, m_iBitsY, m_iDecimalsY, m_iBitsZ, m_iDecimalsZ);
}

extern "C" void *FUN_0049BE10(unsigned long ulVarId, unsigned long ulFlag, long l1a, long l1b, long l2a, long l2b, long l3a, long l3b, unsigned long ulMode, long l4, long lTimeOut, MTH3D_tdstVector *p_stVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CUnknown0049BC00(new CUnknown00595630(l1a, l1b, l2a, l2b, l3a, l3b, p_stVariable), ulVarId, ulFlag, 0, l4, lTimeOut);
    return new CUnknown0049BB30(new CUnknown00595630(l1a, l1b, l2a, l2b, l3a, l3b, p_stVariable), ulVarId, ulFlag, ulMode, l4, lTimeOut);
}

extern "C" void *FUN_0049BF80(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, float *p_fVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
    {
        switch (ulNumber)
        {
        case 1:
            return new CUnknown0049BC00(new CUnknown00595680(14, 6, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        case 2:
            return new CUnknown0049BC00(new CUnknown00595680(4, 10, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        default:
            return new CUnknown0049BC00(new CUnknown00595680(8, 8, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        }
    }
    switch (ulNumber)
    {
    case 1:
        return new CUnknown0049BB30(new CUnknown00595680(14, 6, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    case 2:
        return new CUnknown0049BB30(new CUnknown00595680(4, 10, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    default:
        return new CUnknown0049BB30(new CUnknown00595680(8, 8, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    }
}

int CUnknown00595680::fv_iUnknown0(void)
{
    return m_iBits + m_iDecimals;
}

bool CUnknown00595680::fv_bUnknown4(void)
{
    return *m_p_fValue != m_fOld;
}

void CUnknown00595680::fv_vUnknown8(CUnknown00544A40 *po_Bits)
{
    m_fOld = *m_p_fValue;
    fn_vUnknownInlined(po_Bits, *m_p_fValue, m_iBits, m_iDecimals);
}

void CUnknown00595680::fv_vUnknownC(CUnknown00544800 *po_Bits)
{
    *m_p_fValue = fn_fUnknownInlined(po_Bits, m_iBits, m_iDecimals);
}

extern "C" void *FUN_0049C270(unsigned long ulVarId, unsigned long ulFlag, long l1, long l2, unsigned long ulMode, long l3, long lTimeOut, float *p_fVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CUnknown0049BC00(new CUnknown00595680(l1, l2, p_fVariable), ulVarId, ulFlag, 0, l3, lTimeOut);
    return new CUnknown0049BB30(new CUnknown00595680(l1, l2, p_fVariable), ulVarId, ulFlag, 0, l3, lTimeOut);
}

extern "C" void *FUN_0049C380(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
    {
        switch (lNbBits)
        {
        case 8:
            return new CUnknown0049BC00(new CUnknown00595690(8, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        case 16:
            return new CUnknown0049BC00(new CUnknown00595690(16, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        default:
            return new CUnknown0049BC00(new CUnknown00595690(32, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        }
    }
    switch (lNbBits)
    {
    case 8:
        return new CUnknown0049BB30(new CUnknown00595690(8, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    case 16:
        return new CUnknown0049BB30(new CUnknown00595690(16, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    default:
        return new CUnknown0049BB30(new CUnknown00595690(32, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    }
}

int CUnknown00595690::fv_iUnknown0(void)
{
    return m_uiBits;
}

bool CUnknown00595690::fv_bUnknown4(void)
{
    return *m_p_lValue != m_lOld;
}

void CUnknown00595690::fv_vUnknown8(CUnknown00544A40 *po_Bits)
{
    m_lOld = *m_p_lValue;
    fn_vUnknownInlined(po_Bits, *m_p_lValue, m_uiBits);
}

void CUnknown00595690::fv_vUnknownC(CUnknown00544800 *po_Bits)
{
    if (m_uiBits > 24)
        *m_p_lValue = FUN_00544830(po_Bits);
    else
        *m_p_lValue = FUN_00544870(po_Bits, m_uiBits);
}

extern "C" void *FUN_0049C670(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CUnknown0049BC00(new CUnknown00595690(lNbBits, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    return new CUnknown0049BB30(new CUnknown00595690(lNbBits, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
}

extern "C" void *FUN_0049C770(unsigned long ulVarId, unsigned long ulFlag, long *p_lVariable)
{
    return new CUnknown004A20E0(ulVarId, ulFlag, (HIE_tdxHandleToSuperObject *)p_lVariable);
}

extern "C" void *FUN_0049C7B0(unsigned long ulVarId, unsigned long ulFlag, char *p_cVariable)
{
    return new CUnknown004A21C0(ulVarId, ulFlag, p_cVariable);
}
