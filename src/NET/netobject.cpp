#include "NET/netshared.hpp"

CUnknown005450F0::CUnknown005450F0(void)
    : m_ulId(0), m_iState(0), m_lPlayer(0), m_bUnknown10(false), m_ulTime(DAT_007661E4->fv_lUnknown38()), m_ulType(0), m_p_stType(NULL)
{
}

CUnknown005450F0::CUnknown005450F0(unsigned long ulType, unsigned long ulId)
    : m_ulId(ulId), m_iState(0), m_lPlayer(0), m_bUnknown10(false), m_ulTime(0), m_ulType(ulType), m_p_stType(NULL)
{
}

void CUnknown005450F0::FUN_00545160(void)
{
    if (m_iState == 0)
    {
        m_bUnknown10 = fv_bUnknownC(true);
        m_iState = 4;
    }
    else
    {
        FUN_005451A0();
        if (fv_bUnknownC(true))
            delete this;
        else
            m_iState = 4;
    }
}

void CUnknown005450F0::FUN_005451A0(void)
{
    CUnknown00544A40 *po_Bits = new CUnknown005451A0(19);
    unsigned long     ulId = m_ulId;

    FUN_00544B60(po_Bits, 4, 3);
    FUN_00544B60(po_Bits, ulId, 16);
    DAT_007661E0->FUN_00548080(po_Bits);
    DAT_007661E0->FUN_00546010(CUnknownInlinedBits<16>(m_ulId));
}

void CUnknown005450F0::FUN_00545240(CUnknown005480F0 oType, CUnknown005480F0 oUnknown, CUnknown0054CEA0 &r_oFlags, const char *szName)
{
    m_ulType = oType.m_ulFlag;

    CUnknown005480F0  oRank = DAT_007661E0->FUN_00545F80(this);
    CUnknown00544A40 *po_Bits = new CUnknown005451A0(strlen(szName) * 8 + 91);
    unsigned long     ulTime = m_ulTime;

    FUN_00544B60(po_Bits, 2, 3);
    FUN_00544B00(po_Bits, ulTime);
    FUN_00544B60(po_Bits, oRank.m_ulFlag, 8);
    FUN_00544B60(po_Bits, oType.m_ulFlag, 8);
    FUN_00544B60(po_Bits, oUnknown.m_ulFlag, 8);
    FUN_0054CED0(po_Bits, r_oFlags);
    FUN_00544D20(po_Bits, szName, 8);
    FUN_00545470(po_Bits);
    DAT_007661E0->FUN_00548080(po_Bits);
}

void CUnknown005450F0::FUN_00545340(CUnknown005480F0 oType, CUnknown005480F0 oUnknown, CUnknown0054CEA0 &r_oFlags, CUnknown00544A40 *po_Data)
{
    m_ulType = oType.m_ulFlag;

    CUnknown005480F0  oRank = DAT_007661E0->FUN_00545F80(this);
    CUnknown00544A40 *po_Bits = new CUnknown005451A0(385);
    unsigned long     ulNbBits = FUN_00544DA0(po_Data);
    unsigned long     ulTime = m_ulTime;

    FUN_00544B60(po_Bits, 1, 3);
    FUN_00544B00(po_Bits, ulTime);
    FUN_00544B60(po_Bits, oRank.m_ulFlag, 8);
    FUN_00544B60(po_Bits, oType.m_ulFlag, 8);
    FUN_00544B60(po_Bits, oUnknown.m_ulFlag, 8);
    fn_vUnknownInlinedPieces(FUN_0054CED0(po_Bits, r_oFlags), ulNbBits, 6);
    FUN_00544D60(po_Bits, po_Data);
    FUN_00545470(po_Bits);
    DAT_007661E0->FUN_00548080(po_Bits);
}

void CUnknown005450F0::FUN_00545470(CUnknown00544A40 *po_Bits)
{
    tdstUnknown00545740 *p_stType = FUN_00545740();

    for (unsigned int ui = 0; ui < p_stType->m_oElements.size(); ui++)
        fv_vUnknown18(ui, po_Bits);
}

void CUnknown005450F0::FUN_005454E0(CUnknown005480F0 oVar)
{
    CUnknown00544A40 *po_Bits = new CUnknown005451A0(280);
    unsigned long     ulId = m_ulId;

    FUN_00544B60(po_Bits, 3, 3);
    FUN_00544B60(po_Bits, ulId, 16);
    FUN_00544B60(po_Bits, oVar.m_ulFlag, 5);
    fv_vUnknown18(oVar, po_Bits);

    tdstUnknown00545740 *p_stType = FUN_00545740();

    if (p_stType && !(p_stType->m_oElements[oVar.m_ulFlag].m_ulFlags & 1))
        DAT_007661E0->FUN_00547FE0(po_Bits, p_stType->m_oElements[oVar.m_ulFlag].m_ulUnknown8, 0);
    else
        DAT_007661E0->FUN_00548080(po_Bits);
}

void CUnknown005450F0::FUN_005455D0(void)
{
    CUnknown00544A40 *po_Bits = new CUnknown005451A0(20);
    unsigned long     ulId = m_ulId;

    FUN_00544B60(po_Bits, 5, 3);
    FUN_00544B60(po_Bits, ulId, 16);
    FUN_00544B60(po_Bits, 1, 1);
    DAT_007661E0->FUN_00548080(po_Bits);
}

void CUnknown005450F0::FUN_00545660(void)
{
    CUnknown00544A40 *po_Bits = new CUnknown005451A0(21);
    unsigned long     ulId = m_ulId;

    FUN_00544B60(po_Bits, 5, 3);
    FUN_00544B60(po_Bits, ulId, 16);
    FUN_00544B60(po_Bits, 0, 1);
    DAT_007661E0->FUN_00548080(po_Bits);
    m_iState = 3;
    fv_vUnknown10();
}

int CUnknown005450F0::FUN_00545700(long lPlayer)
{
    m_lPlayer = lPlayer;
    if (lPlayer == 0)
        return m_iState = 3;
    return m_iState = lPlayer != DAT_007661E0->m_poSession->fv_lUnknown10() ? 2 : 1;
}

tdstUnknown00545740 *CUnknown005450F0::FUN_00545740(void)
{
    if (!m_p_stType)
        m_p_stType = DAT_007661E0->FUN_00546630(m_ulType);
    return m_p_stType;
}
