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

void CUnknown00598620::fv_vUnknown4(CUnknown00544800 *po_Bits)
{
    switch (po_Bits->FUN_00542600(3))
    {
    case 0:
        if (m_poUnknown18)
            m_poUnknown18->fv_vUnknown4();
        break;
    case 2:
        m_bUnknown1C = true;
        if (m_poUnknown18)
            m_poUnknown18->fv_vUnknown0();
        break;
    case 3:
        {
            long lPlayer = DAT_007661E4->fv_lUnknown10();
            long lOther = FUN_00544830(po_Bits);
            long lUnknown = FUN_00544830(po_Bits);

            if (lPlayer != lOther)
            {
                if (lOther != 0xFF)
                {
                    CUnknown005984E0 *po_Player = DAT_007661E4->fv_poUnknown8(lOther);

                    if (po_Player)
                        po_Player->FUN_0054DA70(lOther, lUnknown);
                }

                long        lOwn = DAT_007661E4->fv_lUnknown14();
                CUnknown00598480 *po_Session = m_poSession;
                CUnknown0059852C *po_Way = po_Session->m_poWay;
                const char *szName = po_Way->m_oName.c_str();
                CUnknown005451A0 *po_New = new CUnknown005451A0(104);

                FUN_00544B60(po_New, 4, 3);
                FUN_00544B00(po_New, lOther);
                FUN_00544B00(po_New, lPlayer);
                FUN_00544B00(po_New, lOwn);
                FUN_00544B00(po_New, strlen(szName));
                FUN_00544C90(po_New, (const unsigned char *)szName, strlen(szName) * 8);
                FUN_00548080(po_New);
            }
            else
                DAT_007661E4->fv_vUnknown18(lUnknown);
        }
        break;
    case 4:
        {
            char a256_cName[256];
            long lPlayer = FUN_00544830(po_Bits);
            long lUnknown = FUN_00544830(po_Bits);
            long lLength = FUN_00544830(po_Bits);

            FUN_00544920(po_Bits, (unsigned char *)a256_cName, lLength * 8);
            if (lPlayer != 0xFF)
            {
                CUnknown005984E0 *po_Player = DAT_007661E4->fv_poUnknown8(lPlayer);

                if (po_Player)
                    po_Player->FUN_0054DA70(lPlayer, lUnknown);
            }
            else
                DAT_007661E4->FUN_0054E150(0xFF, lUnknown, a256_cName);
        }
        break;
    }
}

void CUnknown00598620::fv_vUnknown8(void)
{
    m_oFlags.m_ulFlags = 0;
    m_bUnknown1C = false;
}
