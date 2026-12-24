#include "NET/netserver.hpp"

void CUnknown005956A0::fv_vUnknown0(unsigned long ulTime)
{
    CUnknown005451A0 *po_Bits = new CUnknown005451A0(8);

    FUN_00544B60(po_Bits, 0, 3);
    DAT_00766200->FUN_0054EE10(m_ulType, 0, po_Bits, 1, 0);
}

void CUnknown005956A0::fv_vUnknown8(unsigned long ulPlayer, unsigned long ulUnknown)
{
    m_oPlayers.insert(_STL::pair<const unsigned long, CUnknown00547710 *>(ulPlayer, new CUnknown00547710));

    CUnknown005451A0 *po_Bits = new CUnknown005451A0(8);

    FUN_00544B60(po_Bits, 2, 3);
    DAT_00766200->FUN_0054F040(m_ulType, ulPlayer, po_Bits);
    po_Bits = new CUnknown005451A0(72);
    FUN_00544B60(po_Bits, 3, 3);
    FUN_00544B00(po_Bits, ulPlayer);
    FUN_00544B00(po_Bits, ulUnknown);
    DAT_00766200->FUN_0054F040(m_ulType, 0, po_Bits);
}

void CUnknown005956A0::fv_vUnknown10(unsigned long ulPlayer)
{
    fv_vUnknown8(ulPlayer, 0);
}
