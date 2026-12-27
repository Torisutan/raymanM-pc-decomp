#include "NET/netgameplayers.hpp"
#include <string.h>

CPlayer::CPlayer(const char *szName, unsigned short uwId)
{
    m_szName = (char *)FUN_0049CB30(strlen(szName) + 1);
    strcpy(m_szName, szName);
    m_uwId = uwId;
    m_iUnknown14 = 1;
    m_iUnknown18 = 0;
    m_iUnknown1C = 0;
}

CPlayer::~CPlayer()
{
    FUN_0049CB70(m_szName);
}

bool CPlayerList::FUN_0055B6A0(const char *szName, unsigned short uwId)
{
    CPlayer *po_Player = FUN_0055B760(szName);

    if (po_Player)
    {
        po_Player->m_uwId = uwId;
        return true;
    }
    po_Player = new CPlayer(szName, uwId);
    push_back(po_Player);
    return true;
}

bool CPlayerList::FUN_0055B720(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
        {
            erase(oIt);
            return true;
        }
    }
    return false;
}

CPlayer *CPlayerList::FUN_0055B760(const char *szName)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (strcmp((*oIt)->m_szName, szName) == 0)
            return *oIt;
    }
    return NULL;
}

CCallback::CCallback(unsigned char ucType, tdfnData pfnData)
{
    m_pfnData = pfnData;
    m_ucType = ucType;
}

bool CCallbackList::FUN_0055B880(unsigned char ucType, tdfnData pfnData)
{
    if (FUN_0055B930(ucType))
        return false;
    push_back(new CCallback(ucType, pfnData));
    return true;
}

bool CCallbackList::FUN_0055B8F0(unsigned char ucType)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_ucType == ucType)
        {
            erase(oIt);
            return true;
        }
    }
    return false;
}

tdfnData CCallbackList::FUN_0055B930(unsigned char ucType)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_ucType == ucType)
            return (*oIt)->m_pfnData;
    }
    return NULL;
}

CData::~CData()
{
    if (m_p_cData)
        FUN_0049CB70(m_p_cData);
}
