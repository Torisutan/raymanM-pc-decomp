#include "NET/netgamehost.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <iostream>

CUnknown0055BC50 *g_poUnknown00766214;
extern CUnknown0056EDA0 *g_poUnknown0076621C;

void __stdcall FUN_0055B960(unsigned char ucReason, const char *szReason)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D030(ucReason, szReason);
}

void __stdcall FUN_0055B980(void)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D0A0();
}

void __stdcall FUN_0055B990(const char *szName)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D110(szName);
}

void __stdcall FUN_0055B9B0(const char *szMaster)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D0C0(szMaster);
}

bool __stdcall FUN_0055B9D0(const char *szUnknown0, const char *szUnknown1, int iUnknown2, const char *szUnknown3, int iUnknown4, bool bMessages, const char *szUnknown6, int iUnknown7) throw()
{
    CUnknown0055BC50 *po_New = new CUnknown0055BC50(szUnknown0, szUnknown1, iUnknown2, szUnknown3, iUnknown4, bMessages, szUnknown6, iUnknown7);

    g_poUnknown00766214 = po_New;
    return true;
}

unsigned short __stdcall FUN_0055BA30(const char *szUnknown0, const char *szUnknown1, const char *szUnknown2, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iUnknown8) throw()
{
    g_poUnknown00766214 = new CUnknown0055BC50(szUnknown0, szUnknown1, szUnknown2, iPort, iTimeout, szLog, iLevel, bMessages, iUnknown8);
    return g_poUnknown00766214->m_uwPort;
}

bool __stdcall FUN_0055BAA0(void)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    return g_poUnknown00766214->FUN_0055CFE0() ? true : false;
}

bool __stdcall FUN_0055BAC0(void)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    delete g_poUnknown00766214;
    g_poUnknown00766214 = NULL;
    return true;
}

bool __stdcall FUN_0055BAF0(int iPlayer, char *szName, unsigned short *p_uwId)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    return g_poUnknown00766214->FUN_0055ED50(iPlayer, szName, p_uwId);
}

bool __stdcall FUN_0055BB10(unsigned long ulPlayer)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    return g_poUnknown00766214->FUN_0055ED60((unsigned short)ulPlayer);
}

bool __stdcall FUN_0055BB40(int iChannel, unsigned long ulPlayer, unsigned char ucMode, const unsigned char *p_ucData, unsigned long ulNbBytes)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    if (ucMode == 1)
        return g_poUnknown00766214->FUN_0055EC50(iChannel, ulPlayer, 1, false, p_ucData, ulNbBytes);
    return g_poUnknown00766214->FUN_0055EC50(iChannel, ulPlayer, ucMode, true, p_ucData, ulNbBytes);
}

unsigned char *__stdcall FUN_0055BBA0(unsigned short *p_uwPlayer, unsigned char *p_ucType, unsigned long *p_ulNbBytes)
{
    if (g_poUnknown00766214 == NULL)
        return NULL;
    return (unsigned char *)g_poUnknown00766214->FUN_0055E9F0(p_uwPlayer, p_ucType, (int *)p_ulNbBytes);
}

void __stdcall FUN_0055BBC0(unsigned char *p_ucData)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055EA60((char *)p_ucData);
}

bool CUnknown0055BC50::FUN_0055CFE0(void)
{
    if (FUN_00567AC0() && m_iArenaEnd == 0 && !FUN_00567AF0())
        m_iArenaEnd = time(NULL) + 5;
    FUN_0055E520();
    FUN_0055F6D0();
    return FUN_0055D1C0() >= 0 ? true : false;
}

void CUnknown0055BC50::FUN_0055D030(unsigned char ucReason, const char *szReason)
{
    char szText[256];

    if (ucReason == 39)
    {
        sprintf(szText, "Connection to arena refused: %s", szReason);
        g_poUnknown0076621C->FUN_0056F8F0(0, m_a33_cName, "", "COMMENTS", szText);
        m_iArenaEnd = time(NULL) + 5;
    }
}

void CUnknown0055BC50::FUN_0055D0A0(void)
{
    m_iArenaEnd = time(NULL) + 5;
}

void CUnknown0055BC50::FUN_0055D0C0(const char *szMaster)
{
    m_uwMaster = 0;
    strcpy(m_a18_cMaster, szMaster);
    if (m_poPlayers->FUN_00560430(szMaster, &m_uwMaster))
        FUN_0055F610(m_uwMaster);
}

void CUnknown0055BC50::FUN_0055D110(const char *szName)
{
    m_oExpected.push_back(new clExpectedPlayer(szName));
    m_uwNbMax++;
}

bool CUnknown0055BC50::FUN_0055D1B0(const char *szName)
{
    return m_oExpected.FUN_00562BE0(szName);
}

int CUnknown0055BC50::FUN_0055D1C0(void)
{
    if (m_iPlayersEnd > 0 && m_iPlayersEnd < time(NULL))
    {
        g_poUnknown0076621C->FUN_0056F8F0(0, m_a33_cName, "", "COMMENTS", "No more players connected");
        return -1;
    }
    if (m_iArenaEnd > 0 && m_iArenaEnd < time(NULL))
    {
        g_poUnknown0076621C->FUN_0056F8F0(0, m_a33_cName, "", "COMMENTS", "No more arena connected");
        return -1;
    }
    return 0;
}

bool CUnknown0055BC50::FUN_0055E520(void)
{
    char           szText[256];
    char           szAddress[132];
    char           szName[16];
    int            iId;
    unsigned char  ucWay;
    clGameMessage *po_Message;

    while ((iId = m_poPlayers->FUN_0056D5F0()) != 0)
    {
        sprintf(szText, "Disconnection of player Id=%d", iId);
        g_poUnknown0076621C->FUN_0056F8F0(0, "PLAYER", "PLAYER", "COMMENTS", szText);
        FUN_0055ED60(iId);
    }
    if (m_uwNb == 0 && !(m_iFlags & 4) && m_iPlayersEnd == 0)
        m_iPlayersEnd = time(NULL) + 60;
    iId = m_poPlayers->FUN_0056D420(m_iUnknown148);
    if (iId != 0)
    {
        m_poPlayers->FUN_0056D6C0(iId, szAddress);
        sprintf(szText, "Player connection from %s  Id=%d", szAddress, iId);
        g_poUnknown0076621C->FUN_0056F8F0(0, szAddress, "PLAYER", "COMMENTS", szText);
    }
    while ((po_Message = (clGameMessage *)m_poPlayers->FUN_0056D880(&iId, &ucWay)) != NULL)
    {
        if (po_Message->m_ucUnknown8 == 1)
        {
            unsigned short uwId = iId;

            if (m_poPlayers->FUN_005603E0(uwId, szName) || (po_Message->m_ucType == 4 && (po_Message->m_p_ucData[0] == 0xFA || po_Message->m_p_ucData[0] == 0xED)))
            {
                if (ucWay == 2)
                    g_poUnknown0076621C->FUN_0056F8F0(5, szName, "PLAYER", "COMMENTS", "RCV: TCP");
                if (ucWay == 8)
                    g_poUnknown0076621C->FUN_0056F8F0(5, szName, "PLAYER", "COMMENTS", "RCV: UDP");
                g_poUnknown0076621C->FUN_0056EEA0(5, szName, "PLAYER", "RCV", po_Message);
                switch (po_Message->m_ucType)
                {
                case 4:
                    FUN_00576520("******* SENT TO SERVER ***********\n");
                    FUN_0055E7F0(uwId, po_Message);
                    break;
                case 1:
                    FUN_00576520("****** SEND TO ALL OTHER PLAYERS *******\n");
                    m_poPlayers->FUN_005601F0(uwId, po_Message);
                    break;
                case 5:
                    FUN_00576520("****** SEND TO ALL PLAYERS *******\n");
                    m_poPlayers->FUN_005601F0(0, po_Message);
                    break;
                case 3:
                    FUN_00576520("***** SEND TO ONE PLAYER **********\n");
                    FUN_0055EB20(uwId, po_Message);
                    break;
                case 2:
                    FUN_00576520("***** SEND TO PLAYER GROUP ********\n");
                    FUN_0055EBC0(uwId, po_Message);
                    break;
                }
            }
        }
        delete po_Message;
    }
    clInternetSocket::FUN_00555370();
    return true;
}

char *CUnknown0055BC50::FUN_0055E9F0(unsigned short *p_uwPlayer, unsigned char *p_ucType, int *p_iSize)
{
    clPointerList<clServerMessage *>::iterator oIt = m_oMessages.begin();

    if (oIt != m_oMessages.end())
    {
        *p_uwPlayer = (*oIt)->m_uwPlayer;
        *p_ucType = (*oIt)->m_ucType;
        *p_iSize = (*oIt)->m_iSize;

        char *p_cData = (*oIt)->m_p_cData;

        (*oIt)->m_p_cData = NULL;
        m_oMessages.erase(oIt);
        return p_cData;
    }
    return NULL;
}

void CUnknown0055BC50::FUN_0055EA60(char *p_cData)
{
    FUN_0049CB70(p_cData);
}

void CUnknown0055BC50::FUN_0055EA70(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize)
{
    if (m_bUnknownFC)
        m_oMessages.push_back(new clServerMessage(uwPlayer, ucType, p_cData, iSize));
}

bool CUnknown0055BC50::FUN_0055EB20(unsigned short uwPlayer, clGameMessage *po_Message)
{
    int iSize = po_Message->m_iSize;

    if (iSize < sizeof(unsigned char) + sizeof(unsigned short))
        return false;

    const unsigned char *p_ucData = po_Message->m_p_ucData;
    unsigned char        ucType = *p_ucData++;
    unsigned short       uwTo = *(unsigned short *)p_ucData;

    p_ucData += 2;

    int iData = iSize - 2;

    char *p_cData = (char *)FUN_0049CB30(iData);

    p_cData[0] = ucType;
    memcpy(p_cData + 1, p_ucData, iData - 1);
    m_poPlayers->FUN_005600A0(uwTo, 3, uwPlayer, po_Message->m_ucUnknownA, p_cData, iData);
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055EBC0(unsigned short uwPlayer, clGameMessage *po_Message)
{
    int iSize = po_Message->m_iSize;

    if (iSize < 2 * sizeof(unsigned char))
        return false;

    const unsigned char *p_ucData = po_Message->m_p_ucData;
    unsigned char        ucType = *p_ucData++;
    unsigned char        ucGroup = *p_ucData++;

    iSize--;

    char *p_cData = (char *)FUN_0049CB30(iSize);

    p_cData[0] = ucType;
    memcpy(p_cData + 1, p_ucData, iSize - 1);
    m_poPlayers->FUN_00560240(uwPlayer, ucGroup, 3, po_Message->m_ucUnknownA, p_cData, iSize);
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055EC50(unsigned char ucType, unsigned short uwPlayer, unsigned char ucFlags, bool bUnknown, const void *p_vData, int iSize)
{
    unsigned char ucUnknown = bUnknown ? 0x20 : 0;
    char         *p_cData = (char *)FUN_0049CB30(iSize + 1);

    p_cData[0] = ucType;
    if (p_cData)
        memcpy(p_cData + 1, p_vData, iSize);
    ucUnknown |= ucFlags;
    m_poPlayers->FUN_005600A0(uwPlayer, 3, 0, ucUnknown, p_cData, iSize + 1);
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055ECD0(unsigned char ucType, unsigned short uwSender, unsigned char ucFlags, bool bUnknown, const void *p_vData, int iSize)
{
    unsigned char ucUnknown = bUnknown ? 0x20 : 0;
    char         *p_cData = (char *)FUN_0049CB30(iSize + 1);

    p_cData[0] = ucType;
    if (p_cData)
        memcpy(p_cData + 1, p_vData, iSize);
    ucUnknown |= ucFlags;
    m_poPlayers->FUN_005601A0(uwSender, 3, ucUnknown, p_cData, iSize + 1);
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055ED50(int iPlayer, char *szName, unsigned short *p_uwId)
{
    return m_poPlayers->FUN_00560370(iPlayer, szName, p_uwId);
}

bool CUnknown0055BC50::FUN_0055ED60(int iPlayer)
{
    char           szName[16];
    unsigned short uwId;

    uwId = iPlayer;
    m_poPlayers->FUN_0056D660(iPlayer);
    if (m_poPlayers->FUN_005603E0(uwId, szName))
    {
        if (FUN_00567AC0() && !FUN_00567BB0(szName))
            g_poUnknown0076621C->FUN_0056F8F0(0, "DEBUG", "DEBUG", "LOBBY", "Could not send PlayerLeave");
        if (!m_poPlayers->FUN_00560480(uwId))
            FUN_0055F5B0(uwId);
        FUN_0055EA70(0, 0xF2, (char *)&uwId, sizeof(uwId));
        m_poPlayers->FUN_00560320(uwId);
        if (m_poScores)
            m_poScores->FUN_00561530(uwId);
        if (m_uwMaster == uwId)
        {
            m_uwMaster = m_poPlayers->FUN_005604A0();
            if (m_uwMaster)
                FUN_0055F610(m_uwMaster);
        }
        m_uwNb--;
        return true;
    }
    if (m_poPlayers->FUN_00560460(-uwId))
    {
        m_poPlayers->FUN_00560320(-uwId);
        return true;
    }
    return false;
}

bool CUnknown0055BC50::FUN_0055EEA0(unsigned short uwPlayer, const char *p_cData, int iSize)
{
    char           szName[16];
    char           szOther[16];
    char           szText[256];
    unsigned short uwId;
    unsigned char  ucInvisible;
    bool           bExpected;

    if (iSize == 16)
        ucInvisible = 0;
    else if (iSize == 17)
        ucInvisible = p_cData[16];
    else
        return false;
    memcpy(szName, p_cData, sizeof(szName));
    bExpected = FUN_0055D1B0(szName);
    if (!FUN_00567AC0())
        bExpected = true;
    sprintf(szText, "bExpected=%d bInvisible=%d", bExpected, ucInvisible);
    g_poUnknown0076621C->FUN_0056F8F0(0, szName, "PLAYER", "COMMENTS", szText);
    if (bExpected)
        m_uwNb++;
    FUN_0055F340(uwPlayer);
    m_iPlayersEnd = 0;
    if (bExpected)
    {
        if (FUN_00567AC0() && !FUN_00567B90(szName))
            g_poUnknown0076621C->FUN_0056F8F0(0, "DEBUG", "DEBUG", "LOBBY", "Could not send PlayerJoin");
        FUN_0055EA70(0, 0xF3, (char *)&uwPlayer, sizeof(uwPlayer));
        if (!ucInvisible)
        {
            FUN_0055F540(uwPlayer, szName);
            for (int iPlayer = 1; m_poPlayers->FUN_00560370(iPlayer, szOther, &uwId); iPlayer++)
            {
                if (uwId > 0 && !m_poPlayers->FUN_00560480(uwId))
                    FUN_0055F390(uwPlayer, uwId, szOther);
            }
        }
        m_poPlayers->FUN_005602B0(szName, uwPlayer, ucInvisible ? true : false);
    }
    else
        m_poPlayers->FUN_005602B0(szName, -uwPlayer, true);
    if (bExpected)
    {
        if (m_poScores)
            m_poScores->FUN_005614A0(uwPlayer, szName);
        if (m_poBases)
            FUN_0055D240(m_poValues->FUN_00560EF0(m_poBases, uwPlayer, szName));
        if (!ucInvisible)
        {
            if (FUN_00567AC0())
            {
                if (strcmp(szName, m_a18_cMaster) == 0)
                {
                    m_uwMaster = uwPlayer;
                    FUN_0055F610(uwPlayer);
                }
                else if (m_uwMaster)
                    FUN_0055F470(uwPlayer, m_uwMaster);
            }
            else if (!m_uwMaster)
            {
                m_uwMaster = uwPlayer;
                FUN_0055F610(uwPlayer);
            }
            else
                FUN_0055F470(uwPlayer, m_uwMaster);
        }
    }
    return true;
}

bool CUnknown0055BC50::FUN_0055F1D0(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 1)
        return false;

    unsigned char ucGroup;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    m_poPlayers->FUN_005604D0(uwPlayer, ucGroup);
    return true;
}

bool CUnknown0055BC50::FUN_0055F200(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 1)
        return false;

    unsigned char ucGroup;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    m_poPlayers->FUN_00560560(uwPlayer, ucGroup);
    return true;
}

bool CUnknown0055BC50::FUN_0055F230(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 3)
        return false;

    unsigned char  ucGroup;
    unsigned short uwOther;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    memcpy(&uwOther, p_ucData + 1, sizeof(uwOther));
    m_poPlayers->FUN_00560500(uwPlayer, ucGroup, uwOther);
    return true;
}

bool CUnknown0055BC50::FUN_0055F270(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 3)
        return false;

    unsigned char  ucGroup;
    unsigned short uwOther;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    memcpy(&uwOther, p_ucData + 1, sizeof(uwOther));
    m_poPlayers->FUN_00560530(uwPlayer, ucGroup, uwOther);
    return true;
}

bool CUnknown0055BC50::FUN_0055F2B0(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize < 2)
        return false;

    unsigned short uwId;

    memcpy(&uwId, p_ucData, sizeof(uwId));
    if (m_poScores)
        m_poScores->FUN_005615B0(uwId, uwPlayer, (const char *)p_ucData + sizeof(uwId), iSize - sizeof(uwId));
    return true;
}

bool CUnknown0055BC50::FUN_0055F2F0(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (m_poScores)
        m_poScores->FUN_005615E0();
    return true;
}

bool CUnknown0055BC50::FUN_0055F310(unsigned short uwPlayer)
{
    char cData = 0;

    FUN_0055EC50(0xED, uwPlayer, 0, true, &cData, 1);
    return true;
}

bool CUnknown0055BC50::FUN_0055F340(unsigned short uwPlayer)
{
    unsigned short *p_uwData = (unsigned short *)FUN_0049CB30(3 * sizeof(unsigned short));

    p_uwData[0] = uwPlayer;
    p_uwData[1] = m_uwNb;
    p_uwData[2] = m_uwNbMax;
    FUN_0055EC50(0xF9, uwPlayer, 0, false, p_uwData, 3 * sizeof(unsigned short));
    FUN_0049CB70(p_uwData);
    return true;
}

bool CUnknown0055BC50::FUN_0055F390(unsigned short uwPlayer, unsigned short uwId, const char *szName)
{
    char *p_cData = (char *)FUN_0049CB30(18);

    memset(p_cData, 0, 18);
    *(unsigned short *)p_cData = uwId;
    memcpy(p_cData + 2, szName, strlen(szName));
    FUN_0055EC50(0xF3, uwPlayer, 0, false, p_cData, 18);
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055F400(unsigned short uwPlayer)
{
    struct timeval stTime;

    FUN_0056FD60(&stTime);
    stTime.tv_usec /= 1000;

    int   iSize = sizeof(stTime);
    char *p_cData = (char *)FUN_0049CB30(iSize);

    memcpy(p_cData, &stTime, iSize);
    FUN_0055EC50(0xF0, uwPlayer, 0, false, p_cData, sizeof(stTime));
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055F470(unsigned short uwPlayer, unsigned short uwMaster)
{
    char *p_cData = (char *)FUN_0049CB30(sizeof(uwMaster));

    memset(p_cData, 0, sizeof(uwMaster));
    *(unsigned short *)p_cData = uwMaster;
    FUN_0055EC50(0xF1, uwPlayer, 0, false, p_cData, sizeof(uwMaster));
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055F4B0(unsigned short uwPlayer, unsigned short uwId)
{
    if (m_poScores)
    {
        int   iSize;
        char *p_cScore = m_poScores->FUN_00561690(uwId, &iSize);

        if (p_cScore)
        {
            char *p_cData = (char *)FUN_0049CB30(iSize + 2);

            *(unsigned short *)p_cData = uwId;
            memcpy(p_cData + 2, p_cScore, iSize);
            FUN_0055EC50(0xEF, uwPlayer, 0, false, p_cData, iSize + 2);
            FUN_0049CB70(p_cScore);
            FUN_0049CB70(p_cData);
            return true;
        }
    }
    return false;
}

bool CUnknown0055BC50::FUN_0055F540(unsigned short uwId, const char *szName)
{
    char *p_cData = (char *)FUN_0049CB30(18);

    memset(p_cData, 0, 18);
    *(unsigned short *)p_cData = uwId;
    memcpy(p_cData + 2, szName, strlen(szName));
    FUN_0055ECD0(0xF3, 0, 0, false, p_cData, 18);
    FUN_0049CB70(p_cData);
    return true;
}

bool CUnknown0055BC50::FUN_0055F5B0(unsigned short uwId)
{
    if (m_poPlayers->FUN_00560460(uwId))
    {
        char *p_cData = (char *)FUN_0049CB30(sizeof(uwId));

        memset(p_cData, 0, sizeof(uwId));
        *(unsigned short *)p_cData = uwId;
        FUN_0055ECD0(0xF2, 0, 0, false, p_cData, sizeof(uwId));
        FUN_0049CB70(p_cData);
        return true;
    }
    return false;
}

bool CUnknown0055BC50::FUN_0055F610(unsigned short uwId)
{
    char *p_cData = (char *)FUN_0049CB30(sizeof(uwId));

    memset(p_cData, 0, sizeof(uwId));
    *(unsigned short *)p_cData = uwId;
    FUN_0055ECD0(0xF1, 0, 0, false, p_cData, sizeof(uwId));
    FUN_0049CB70(p_cData);
    return true;
}
