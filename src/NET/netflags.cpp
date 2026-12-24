#include "NET/netserver.hpp"

CUnknown00598620 *DAT_007661F4 = NULL;

CUnknown0054CEA0::CUnknown0054CEA0(void) : m_ulFlags(0)
{
}

CUnknown00544800 *FUN_0054CEB0(CUnknown00544800 *po_Bits, CUnknown0054CEA0 &r_oFlags)
{
    r_oFlags.m_ulFlags = FUN_00544830(po_Bits);
    return po_Bits;
}

CUnknown00544A40 *FUN_0054CED0(CUnknown00544A40 *po_Bits, CUnknown0054CEA0 &r_oFlags)
{
    FUN_00544B00(po_Bits, r_oFlags.m_ulFlags);
    return po_Bits;
}

CUnknown00598620::CUnknown00598620(CUnknown0054D5D0 *po_Unknown18) : m_poUnknown18(po_Unknown18), m_bUnknown1C(false)
{
    DAT_007661F4 = this;
}

CUnknown00598620::~CUnknown00598620()
{
    DAT_007661F4 = NULL;
}

void CUnknown00598620::FUN_0054CF80(const CUnknown0054CEA0 &r_oFlags)
{
    if (m_oFlags.m_ulFlags != r_oFlags.m_ulFlags)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(40);

        m_oFlags = r_oFlags;
        FUN_00544B60(po_Bits, 1, 3);
        FUN_0054CED0(po_Bits, m_oFlags);
        FUN_00548080(po_Bits);
    }
}

void CUnknown00598620::fv_vUnknown0(unsigned long ulTime)
{
    if (m_bUnknown1C)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(8);

        FUN_00544B60(po_Bits, 0, 3);
        FUN_00547FE0(po_Bits, 0, 0);
    }
}

void CUnknown00598620::fv_vUnknown8(void)
{
    m_oFlags.m_ulFlags = 0;
    m_bUnknown1C = false;
}
