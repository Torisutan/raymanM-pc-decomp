#include "NET/netshared.hpp"

CUnknown004A2060::CUnknown004A2060(unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut)
    : m_ulVarId(ulVarId), m_oFlag(oFlag), m_iNumber(ucNumber), m_iUnknown14(iUnknown14), m_iTimeOut(iTimeOut), m_iUnknown1C(0), m_bUnknown21(true)
{
}

CUnknown004A2060::~CUnknown004A2060()
{
}

CUnknown004A20E0::CUnknown004A20E0(unsigned long ulVarId, CUnknown005480F0 oFlag, long *p_lValue)
    : CUnknown004A2060(ulVarId, oFlag, 0, 0, 0), m_p_lValue(p_lValue), m_lOld(*p_lValue)
{
}

int CUnknown004A20E0::fv_iUnknown10(void)
{
    return 17;
}

bool CUnknown004A20E0::fv_bHasChanged(void)
{
    if (m_bUnknown21)
        return *m_p_lValue != m_lOld;
    return false;
}

void CUnknown004A20E0::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_lOld = *m_p_lValue;
    FUN_004A2A70(po_Bits, m_lOld);
}

void CUnknown004A20E0::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    FUN_004A2BB0(po_Bits, m_p_lValue);
}

CUnknown004A21C0::CUnknown004A21C0(unsigned long ulVarId, CUnknown005480F0 oFlag, char *p_cValue)
    : CUnknown004A2060(ulVarId, oFlag, 0, 0, 0), m_p_cValue(p_cValue), m_cOld(*p_cValue)
{
}

bool CUnknown004A21C0::fv_bHasChanged(void)
{
    if (m_bUnknown21)
        return *m_p_cValue != m_cOld;
    return false;
}

inline void fn_vUnknownInlined(CUnknown00544A40 *po_Bits, bool bValue)
{
    FUN_00544B60(po_Bits, bValue, 1);
}

void CUnknown004A21C0::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_cOld = *m_p_cValue;
    fn_vUnknownInlined(po_Bits, m_cOld != 0);
}

void CUnknown004A21C0::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    *m_p_cValue = FUN_005448A0(po_Bits, 1) != 0;
}
