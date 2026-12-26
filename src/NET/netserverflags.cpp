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
            po_New->FUN_00542290(4, 3);
            po_New->FUN_00542290(ulUnknown1, 32);
            po_New->FUN_00542290(ulUnknown2, 32);
            po_New->FUN_00542290(strlen(a256_cText), 32);
            FUN_00544C90(po_New, (unsigned char *)a256_cText, strlen(a256_cText) * 8);
            fn_vUnknownInlinedSendTo(ulTarget, po_New);
            break;
        }
    }
}

void CUnknown005956A0::fv_vUnknown0(unsigned long ulTime)
{
    CUnknown005451A0 *po_Bits = new CUnknown005451A0(8);

    po_Bits->FUN_00542290(0, 3);
    FUN_0054B610(0, po_Bits, 1, 0);
}

void CUnknown005956A0::fv_vUnknown8(unsigned long ulPlayer, unsigned long ulUnknown)
{
    CUnknown0059859C<CUnknown00547710>::fv_vUnknown8(ulPlayer, ulUnknown);

    CUnknown005451A0 *po_Bits = new CUnknown005451A0(8);

    po_Bits->FUN_00542290(2, 3);
    fn_vUnknownInlinedSendTo(ulPlayer, po_Bits);
    po_Bits = new CUnknown005451A0(72);
    po_Bits->FUN_00542290(3, 3);
    po_Bits->FUN_00542290(ulPlayer, 32);
    po_Bits->FUN_00542290(ulUnknown, 32);
    fn_vUnknownInlinedSendTo(0, po_Bits);
}

void CUnknown005956A0::fv_vUnknown10(unsigned long ulPlayer)
{
    fv_vUnknown8(ulPlayer, 0);
}
