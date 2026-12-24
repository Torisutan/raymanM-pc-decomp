#include "NET/netgamehostlists.hpp"
#include <string.h>
#include <time.h>

clScore::clScore(unsigned short uwId, const char *p_cData, int iSize)
{
    m_uwId = uwId;
    if (p_cData)
    {
        m_p_cData = (char *)FUN_0049CB30(iSize);
        memcpy(m_p_cData, p_cData, iSize);
        m_iSize = iSize;
    }
    else
    {
        m_p_cData = NULL;
        m_iSize = 0;
    }
}

clScore::~clScore()
{
    if (m_p_cData)
        FUN_0049CB70(m_p_cData);
}

void clScore::FUN_00560FD0(const char *p_cData, int iSize)
{
    if (iSize == m_iSize)
    {
        if (iSize == 0)
        {
            if (m_p_cData)
            {
                FUN_0049CB70(m_p_cData);
                m_p_cData = NULL;
            }
        }
        else
            memcpy(m_p_cData, p_cData, iSize);
        return;
    }
    FUN_0049CB70(m_p_cData);
    if (iSize == 0)
    {
        m_p_cData = NULL;
        m_iSize = 0;
    }
    m_p_cData = (char *)FUN_0049CB30(iSize);
    memcpy(m_p_cData, p_cData, iSize);
    m_iSize = iSize;
}

clPlayerInfo::clPlayerInfo(unsigned short uwId, const char *szName)
{
    m_uwId = uwId;
    strcpy(m_a16_cName, szName);
    m_iTime = 0;
}

bool clPlayerInfo::FUN_005611A0(unsigned short uwId, const char *p_cData, int iSize)
{
    bool bFound = false;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId || uwId == 0)
        {
            (*oIt)->FUN_00560FD0(p_cData, iSize);
            bFound = true;
        }
    }
    if (!bFound)
        push_back(new clScore(uwId, p_cData, iSize));
    return true;
}

bool clPlayerInfo::FUN_00561240(unsigned short uwId)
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

char *clPlayerInfo::FUN_00561280(int *p_iSize)
{
    char    *p_cData = NULL;
    iterator oIt;

    for (oIt = begin(); oIt != end(); ++oIt)
    {
        if (p_cData == NULL && m_uwId != (*oIt)->m_uwId)
            p_cData = (*oIt)->m_p_cData;
    }
    if (p_cData == NULL && begin() != end())
        p_cData = (*begin())->m_p_cData;
    if (p_cData)
    {
        bool bSame = true;

        for (oIt = begin(); oIt != end(); ++oIt)
        {
            bSame &= memcmp(p_cData, (*oIt)->m_p_cData, (*oIt)->m_iSize) == 0;
            *p_iSize = (*oIt)->m_iSize;
        }
        if (bSame)
        {
            char *p_cCopy = (char *)FUN_0049CB30(*p_iSize);

            memcpy(p_cCopy, p_cData, *p_iSize);
            return p_cCopy;
        }
    }
    return NULL;
}

clScoreList::clScoreList(void)
{
    m_iNb = 0;
}

bool clScoreList::FUN_005614A0(unsigned short uwId, const char *szName)
{
    clPlayerInfo *po_Info = FUN_005616C0(uwId);

    if (po_Info == NULL)
    {
        po_Info = new clPlayerInfo(uwId, szName);
        push_back(po_Info);
        m_iNb++;
        FUN_00402EA0();
        return true;
    }
    return false;
}

bool clScoreList::FUN_00561530(unsigned short uwId)
{
    clPlayerInfo *po_Info = FUN_005616C0(uwId);

    if (po_Info)
    {
        m_iNb--;
        if (m_iNb)
            po_Info->m_iTime = time(NULL) + 2;
        else
            po_Info->m_iTime = time(NULL);
        for (iterator oIt = begin(); oIt != end(); ++oIt)
        {
            if ((*oIt)->m_uwId != uwId)
                (*oIt)->FUN_00561240(uwId);
        }
        FUN_00402EA0();
        return true;
    }
    return false;
}

bool clScoreList::FUN_005615B0(unsigned short uwPlayer, unsigned short uwId, const char *p_cData, int iSize)
{
    clPlayerInfo *po_Info = FUN_005616C0(uwPlayer);

    if (po_Info)
        return po_Info->FUN_005611A0(uwId, p_cData, iSize);
    return false;
}

bool clScoreList::FUN_005615E0(void)
{
    iterator oIt = begin();

    while (oIt != end())
        oIt = erase(oIt);
    return true;
}

char *clScoreList::FUN_00561610(char *szName, int *p_iSize)
{
    iterator oIt = begin();
    int      iTime = time(NULL);

    for (; oIt != end(); ++oIt)
    {
        if ((*oIt)->m_iTime != 0 && (*oIt)->m_iTime < iTime)
        {
            strcpy(szName, (*oIt)->m_a16_cName);

            char *p_cData = (*oIt)->FUN_00561280(p_iSize);

            erase(oIt);
            return p_cData;
        }
    }
    return NULL;
}

char *clScoreList::FUN_00561690(unsigned short uwId, int *p_iSize)
{
    clPlayerInfo *po_Info = FUN_005616C0(uwId);

    if (po_Info)
        return po_Info->FUN_00561280(p_iSize);
    return NULL;
}

clPlayerInfo *clScoreList::FUN_005616C0(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
            return *oIt;
    }
    return NULL;
}

clExpectedPlayer::clExpectedPlayer(const char *szName)
{
    strcpy(m_a16_cName, szName);
    m_iUnknown14 = 0;
}

bool clExpectedPlayers::FUN_00562BE0(const char *szName)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (strcmp((*oIt)->m_a16_cName, szName) == 0)
            return true;
    }
    return false;
}
