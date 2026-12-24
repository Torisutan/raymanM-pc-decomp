#include "NET/netserver.hpp"

CUnknown0059855C::CUnknown0059855C(void)
{
}

void CUnknown0059855C::fv_vUnknown4(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    char szText[256];

    FUN_005449C0(po_Bits, szText, 8);

    CUnknown005984E0 *po_Player = DAT_00766200->CUnknown00598678::fv_poUnknown8(ulPlayer);
    CUnknown005451A0 *po_New = new CUnknown005451A0(strlen(szText) + po_Player->m_oName.size() + 4);

    FUN_00544D20(po_New, po_Player->m_oName.c_str(), 8);
    FUN_00544D20(po_New, szText, 8);
    DAT_00766200->FUN_0054F040(m_ulType, 0, po_New);
}
