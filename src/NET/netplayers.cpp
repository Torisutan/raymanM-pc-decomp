#include "NET/netshared.hpp"

void CUnknown005984E0::FUN_0054DA70(unsigned long ulUnknown10, unsigned long ulUnknown14)
{
    m_ulUnknown10 = ulUnknown10;
    m_ulUnknown14 = ulUnknown14;
}

void CUnknown00598678::fv_vUnknown3C(unsigned long ulPlayer, const char *szName)
{
    CUnknown005984E0 *po_Player = fv_poUnknown40(ulPlayer, szName);

    if (!m_oPlayers.insert(_STL::pair<const unsigned long, CUnknown005984E0 *>(ulPlayer, po_Player)).second)
        delete po_Player;
}

CUnknown005984E0 *CUnknown00598678::fv_poUnknown40(unsigned long ulPlayer, const char *szName)
{
    return new CUnknown005984E0(szName);
}

long CUnknown00598678::fv_lUnknown4(unsigned long ulPlayer)
{
    CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.find(ulPlayer);

    if (oIt == m_oPlayers.end())
        FUN_0054E500("Client invalid or disconnected");
    CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oFirst = m_oPlayers.begin();
    long lNb = 0;

    while (oFirst != oIt)
    {
        ++oFirst;
        ++lNb;
    }
    return lNb;
}

bool CUnknown00598678::fv_bUnknownC(unsigned long ulPlayer)
{
    CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.find(ulPlayer);

    if (oIt == m_oPlayers.end())
        return false;
    return true;
}

CUnknown005984E0 *CUnknown00598678::fv_poUnknown8(unsigned long ulPlayer)
{
    CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.find(ulPlayer);

    if (oIt == m_oPlayers.end())
        FUN_0054E500("Client invalid or disconnected");
    return (*oIt).second;
}

long CUnknown00598678::fv_lUnknown14(void)
{
    return m_ulUnknownC;
}

void CUnknown00598678::fv_vUnknown18(unsigned long ulUnknown)
{
    m_ulUnknownC = ulUnknown;
}

long CUnknown00598678::fv_lUnknown1C(unsigned long ulPlayer)
{
    if (ulPlayer != 0xFF)
    {
        for (CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
        {
            if ((*oIt).first == ulPlayer)
                return (*oIt).second->m_ulUnknown14;
        }
        return 0;
    }
    return 1;
}

long CUnknown00598678::fv_lUnknown20(unsigned long ulUnknown)
{
    for (CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if ((*oIt).second->m_ulUnknown14 == ulUnknown)
            return (*oIt).first;
    }
    return 0;
}

void CUnknown00598678::fv_vUnknown44(unsigned long ulPlayer)
{
    CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.find(ulPlayer);

    if (oIt != m_oPlayers.end())
    {
        delete (*oIt).second;
        m_oPlayers.erase(oIt);
    }
}

void CUnknown00598678::fv_vUnknown48(void)
{
}

CUnknown00598678::CUnknown00598678(CUnknown0059852C *po_Way) : m_iState(0), m_ulUnknown8(0), m_ulUnknownC(0), m_poWay(po_Way)
{
    m_poWay->fv_vUnknown4(this);
}

CUnknown00598678::~CUnknown00598678()
{
    fn_vUnknownInlined(m_oPlayers);
    m_poWay->fv_vUnknown8();
    delete m_poWay;
}

void CUnknown00598678::FUN_0054E150(unsigned long ulPlayer, unsigned long ulUnknown, const char *szName)
{
    CUnknown005984E0 *po_Player = fv_poUnknown40(ulPlayer, szName);

    po_Player->FUN_0054DA70(ulPlayer, ulUnknown);
    if (!m_oPlayers.insert(_STL::pair<const unsigned long, CUnknown005984E0 *>(ulPlayer, po_Player)).second)
        delete po_Player;
}

int CUnknown00598678::fv_iUnknown2C(void)
{
    m_poWay->fv_vUnknown14();
    try
    {
        switch (m_iState)
        {
        case 0:
            m_poWay->fv_vUnknownC();
            m_iState = 1;
        case 1:
            if (m_poWay->fv_bUnknown10())
            {
                m_iState = 2;
                return 2;
            }
            return 1;
        case 2:
            if (m_ulUnknown8)
            {
                m_iState = 3;
                return 0;
            }
            return 2;
        }
        return 7;
    }
    catch (int iError)
    {
        m_iState = 0;
        return iError;
    }
}

bool CUnknown00598678::fv_bUnknown30(void)
{
    fv_vUnknown58();
    m_poWay->fv_vUnknown18();
    m_iState = 0;
    fv_vUnknown5C();
    return true;
}

void CUnknown00598678::fv_vUnknown5C(void)
{
    fn_vUnknownInlined(m_oPlayers);
    m_oPlayers.clear();
}

void CUnknown00598678::fv_vUnknown34(unsigned long ulTime, bool bUnknown)
{
    m_poWay->fv_vUnknown14();
}

void CUnknown0059852C::FUN_0054E4A0(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    try
    {
        m_poSession->fv_vUnknown4C(ulPlayer, po_Bits);
    }
    catch (const _STL::runtime_error &r_oError)
    {
    }
}

void FUN_0054E500(const char *szText)
{
    throw _STL::runtime_error(szText);
}
