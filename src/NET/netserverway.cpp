#include "NET/netserverway.hpp"
#include "NET/netgamemoduleapi.hpp"
#include "NET/netgameapi.hpp"
#include <iostream>

static tdstUnknown0049B360 DAT_007661F8(255);

CUnknown00598630::CUnknown00598630(const char *szUnknown14, const char *szUnknown20, int iUnknown2C, const char *szUnknown30, int iPort, const char *szName, bool bUnknown58, int iUnknown50) :
    m_oUnknown14(szUnknown14), m_oUnknown20(szUnknown20), m_iUnknown2C(iUnknown2C), m_oUnknown30(szUnknown30), m_iPort(iPort), m_iUnknown50(iUnknown50), m_ulAdmin(0)
{
    m_bUnknown58 = bUnknown58;
    if (!bUnknown58)
        m_oName = szName;
    else
        m_oUnknown44 = szName;
}

CUnknown00598630::~CUnknown00598630()
{
}

void CUnknown00598630::fv_vUnknown4(CUnknown00598678 *po_Session)
{
    FUN_004A3E60((char *)m_oUnknown30.c_str());
    CUnknown0059852C::fv_vUnknown4(po_Session);
    if (m_bUnknown58)
    {
        if (!FUN_0055B9D0(m_oUnknown14.c_str(), m_oUnknown20.c_str(), m_iUnknown2C, m_oUnknown30.c_str(), m_iPort, true, m_oUnknown44.c_str(), m_iUnknown50))
            FUN_0054E500("InitializeGame() failed");
    }
    else
        m_iPort = FUN_0055BA30(m_oUnknown14.c_str(), m_oUnknown20.c_str(), m_oUnknown30.c_str(), 41500, 90, 0, 0, 1, 0);
}

void CUnknown00598630::fv_vUnknown8(void)
{
    _STL::clog << "Stopping...\n";
    FUN_0055BAC0();
    _STL::clog << "Stopped.\n";
    FUN_004A3EB0();
}

bool CUnknown00598630::fv_bUnknown10(void)
{
    m_poSession->m_ulUnknown8 = DAT_007661F8.m_ulValue;
    m_poSession->m_bUnknown10 = false;
    return true;
}

void CUnknown00598630::fv_vUnknown14(void)
{
    unsigned short uwPlayer;
    unsigned char  ucType;
    unsigned long  ulNbBytes;
    unsigned char *p_ucData;

    if (!FUN_0055BAA0())
        FUN_0054E500("GameEngine() failed");
    while ((p_ucData = FUN_0055BBA0(&uwPlayer, &ucType, &ulNbBytes)) != NULL)
    {
        if (uwPlayer == 0)
        {
            switch (ucType)
            {
            case 0xF3:
                FUN_0054D8A0(*(unsigned short *)p_ucData);
                break;
            case 0xF2:
                FUN_0054D950(*(unsigned short *)p_ucData);
                break;
            }
        }
        else
        {
            CUnknown00544800 oBits(p_ucData, ulNbBytes);

            FUN_0054E4A0(uwPlayer, &oBits);
        }
        FUN_0055BBC0(p_ucData);
    }
}

void CUnknown00598630::fv_vUnknown28(unsigned long ulPlayer, CUnknown00544A40 *po_Bits)
{
    unsigned char *p_ucData = fn_p_ucUnknown00544A40Data(po_Bits);

    FUN_0055BB40(1, ulPlayer, 4, p_ucData, FUN_00544DC0(po_Bits));
}

void CUnknown00598630::fv_vUnknown2C(unsigned long ulPlayer, CUnknown00544A40 *po_Bits)
{
    unsigned char *p_ucData = fn_p_ucUnknown00544A40Data(po_Bits);

    FUN_0055BB40(1, ulPlayer, 1, p_ucData, FUN_00544DC0(po_Bits));
}

void CUnknown00598630::fv_vUnknown1C(unsigned long ulPlayer)
{
    FUN_0055BB10(ulPlayer);
}

void CUnknown00598630::FUN_0054D8A0(unsigned long ulPlayer)
{
    unsigned long ulId = 0;
    char          szName[64];

    for (int iPlayer = 1; FUN_0055BAF0(iPlayer, szName, (unsigned short *)&ulId); iPlayer++)
    {
        if ((unsigned short)ulId == (unsigned short)ulPlayer)
            break;
    }
    if (strcmp(szName, "ADMIN") == 0)
    {
        if (m_ulAdmin != 0)
            fv_vUnknown1C(ulPlayer);
        else
        {
            m_ulAdmin = ulPlayer;
            m_poSession->fv_vUnknown50(ulPlayer);
        }
    }
    else
        m_poSession->fv_vUnknown3C(ulPlayer, szName);
}

void CUnknown00598630::FUN_0054D950(unsigned long ulPlayer)
{
    if (ulPlayer == m_ulAdmin)
    {
        m_ulAdmin = 0;
        m_poSession->fv_vUnknown54(ulPlayer);
    }
    else
        m_poSession->fv_vUnknown44(ulPlayer);
}
