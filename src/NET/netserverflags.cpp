#include "NET/netserver.hpp"

struct tdstUnknownNewFlags
{
    tdstUnknownNewFlags(unsigned long ulPlayer, CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New) : m_ulPlayer(ulPlayer), m_poOld(po_Old), m_poNew(po_New) {}
    void operator()(_STL::pair<const unsigned long, CUnknown005956C0 *> &r_oPair) { r_oPair.second->fv_vUnknown18(m_ulPlayer, m_poOld, m_poNew); }
    unsigned long     m_ulPlayer;
    CUnknown00547710 *m_poOld;
    CUnknown0054CEA0 *m_poNew;
};

void CUnknown005956A0::fv_vUnknown4(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    switch (po_Bits->FUN_00542600(3))
    {
        case 1:
        {
            CUnknown0054CEA0 oFlags;

            FUN_0054CEB0(po_Bits, oFlags);

            CUnknownMap<unsigned long, CUnknown005956C0 *> &r_oHandlers = DAT_00766200->m_oHandlers;

            _STL::for_each(r_oHandlers.begin(), r_oHandlers.end(), tdstUnknownNewFlags(ulPlayer, fn_poUnknownInlinedPlayer(ulPlayer), &oFlags));
            break;
        }
        case 4:
        {
            unsigned long     ulTarget = FUN_00544830(po_Bits);
            unsigned long     ulUnknown1 = FUN_00544830(po_Bits);
            unsigned long     ulUnknown2 = FUN_00544830(po_Bits);
            unsigned long     ulLength = FUN_00544830(po_Bits);
            char              a256_cText[256];
            CUnknown005451A0 *po_New;

            FUN_00544920(po_Bits, (unsigned char *)a256_cText, ulLength * 8);
            po_New = new CUnknown005451A0(72);
            FUN_00544B60(po_New, 4, 3);
            FUN_00544B00(po_New, ulUnknown1);
            FUN_00544B00(po_New, ulUnknown2);
            FUN_00544B00(po_New, strlen(a256_cText));
            FUN_00544C90(po_New, (unsigned char *)a256_cText, strlen(a256_cText) * 8);
            fn_vUnknownInlinedSendTo(ulTarget, po_New);
            break;
        }
    }
}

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
