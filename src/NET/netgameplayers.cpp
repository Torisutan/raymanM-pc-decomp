#include "NET/netgameplayers.hpp"
#include <string.h>
#include "NET/netgamehost.hpp"

extern CUnknown0056EDA0 *g_poUnknown0076621C;

CUnknown0055A290 *g_poPlayers;

int __stdcall FUN_0055A020(void)
{
    WSADATA stData;

    g_poPlayers = NULL;
    if (WSAStartup(2, &stData) != 0)
        return -1;
    g_poPlayers = new CUnknown0055A290;
    return 1;
}

int __stdcall FUN_0055A0C0(void)
{
    delete g_poPlayers;
    g_poPlayers = NULL;
    WSACleanup();
    return 1;
}

int __stdcall FUN_0055A0F0(const char *szAddress, unsigned int uiPort)
{
    return g_poPlayers->FUN_0055A860(szAddress, uiPort);
}

int __stdcall FUN_0055A100(void)
{
    return g_poPlayers->FUN_0055A8F0();
}

int __stdcall FUN_0055A110(void)
{
    return g_poPlayers->FUN_0055AB60();
}

int __stdcall FUN_0055A120(const char *szName, unsigned char ucUnknown)
{
    return g_poPlayers->FUN_0055AEC0(szName, ucUnknown);
}

int __stdcall FUN_0055A140(unsigned char ucType, unsigned char ucMode, const void *p_vData, int iSize)
{
    if (ucType > 200)
        return -9;
    switch (ucMode)
    {
    case 1:
        return g_poPlayers->FUN_0055A930(ucType, 0, false, p_vData, iSize);
    case 2:
        return g_poPlayers->FUN_0055A930(ucType, 0, true, p_vData, iSize);
    case 3:
        return g_poPlayers->FUN_0055A930(ucType, 1, true, p_vData, iSize);
    case 4:
        return g_poPlayers->FUN_0055A930(ucType, 2, true, p_vData, iSize);
    }
    return -11;
}

int __stdcall FUN_0055A200(tdfnConnected pfnConnected)
{
    return g_poPlayers->FUN_0055B020(pfnConnected);
}

int __stdcall FUN_0055A210(tdfnPlayer pfnPlayer)
{
    return g_poPlayers->FUN_0055B040(pfnPlayer);
}

int __stdcall FUN_0055A220(tdfnPlayerId pfnPlayer)
{
    return g_poPlayers->FUN_0055B060(pfnPlayer);
}

int __stdcall FUN_0055A230(tdfnVoid pfnDisconnected)
{
    return g_poPlayers->FUN_0055B0C0(pfnDisconnected);
}

int __stdcall FUN_0055A240(tdfnData pfnData, unsigned char ucType)
{
    return g_poPlayers->FUN_0055B080(pfnData, ucType);
}

int __stdcall FUN_0055A260(unsigned char ucType)
{
    return g_poPlayers->FUN_0055B0E0(ucType);
}

int __stdcall FUN_0055A280(void)
{
    return g_poPlayers->FUN_0055AFC0();
}

CUnknown0055A290::CUnknown0055A290(void)
{
    m_poConnection = new clConnectElem(0x2A, 30, 4, 9, 0);
    FUN_0056C820();
    m_iUnknown4C = -30000;
    m_pfnUnknown78 = NULL;
    m_pfnUnknown7C = NULL;
    m_pfnUnknown80 = NULL;
    m_pfnUnknown84 = NULL;
    m_pfnUnknown88 = NULL;
    m_pfnUnknown8C = NULL;
    m_bConnected = false;
    m_bUnknown50 = false;
    m_bUnknown51 = false;
    m_bUnknown52 = false;
    m_iUnknown54 = -1;
    m_iUnknown58 = 0;
    m_iUnknown5C = 0;
    m_iUnknown68 = 30000;
}

CUnknown0055A290::~CUnknown0055A290()
{
    m_poConnection->FUN_0056CCF0();
    delete m_poConnection;
}

int CUnknown0055A290::FUN_0055A860(const char *szAddress, unsigned int uiPort)
{
    if (uiPort < 0x400)
        return -7;
    if (!CUnknown0056DC80::FUN_0056E9C0(szAddress))
        return -14;
    if (m_bConnected)
        return -10;
    m_oPlayers.clear();
    m_poConnection->FUN_0056CDA0();
    if (!m_poConnection->FUN_0056CCA0(szAddress, uiPort))
        return -6;
    m_bConnected = true;
    m_iUnknown54 = FUN_0056C850();
    return 1;
}

int CUnknown0055A290::FUN_0055A8F0(void)
{
    if (m_bConnected)
    {
        m_poConnection->FUN_0056CCF0();
        m_bConnected = false;
        m_oPlayers.clear();
        m_poConnection->FUN_0056CDA0();
        return 1;
    }
    return -6;
}

int CUnknown0055A290::FUN_0055A930(unsigned char ucType, unsigned char ucFlags, bool bUnknown, const void *p_vData, int iSize)
{
    if (!m_bConnected)
        return -6;

    unsigned char ucUnknown = bUnknown ? 0x20 : 0;
    char         *p_cData = (char *)FUN_0049CB30(iSize + 1);

    p_cData[0] = ucType;
    if (p_vData)
        memcpy(p_cData + 1, p_vData, iSize);
    ucUnknown |= ucFlags;
    m_poConnection->FUN_0056CE70(4, m_uwId, ucUnknown, p_cData, iSize + 1);
    FUN_0049CB70(p_cData);
    return 1;
}

int CUnknown0055A290::FUN_0055A9C0(void)
{
    if (!m_bConnected)
        return -6;

    unsigned char  ucUnknown;
    clGameMessage *po_Message;

    while ((po_Message = (clGameMessage *)m_poConnection->FUN_0056D110(&ucUnknown)) != NULL)
    {
        if (po_Message->m_ucType != 0x3A && po_Message->m_ucType != 0x3B)
        {
            unsigned char ucType = po_Message->m_p_ucData[0];

            switch (ucType)
            {
            case 0xED:
                m_iUnknown54 = -1;
                break;
            case 0xF9:
                FUN_0055AC00(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF3:
                FUN_0055AC60(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF2:
                FUN_0055ACC0(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF1:
                FUN_0055AD10(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF0:
                FUN_0055AD50(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xEF:
                FUN_0055ADF0(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            default:
                FUN_0055AE50(po_Message->m_wSender, ucType, po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            }
            delete po_Message;
        }
        else
            delete po_Message;
    }
    return 1;
}

int CUnknown0055A290::FUN_0055AB60(void)
{
    if (m_bConnected && !m_poConnection->FUN_0056CD00())
    {
        m_bConnected = false;
        if (m_pfnUnknown84)
            m_pfnUnknown84();
    }

    int iTime = FUN_0056C850();

    if (m_bUnknown50 && iTime - m_iUnknown4C > m_iUnknown68 && !m_bUnknown51)
    {
        if (FUN_0055AFA0() > 0)
        {
            m_iUnknown4C = iTime;
            m_bUnknown51 = true;
        }
    }
    if (m_iUnknown54 >= 0 && iTime - m_iUnknown54 > 500)
    {
        if (FUN_0055AE90() > 0)
            m_iUnknown54 = iTime;
    }
    if (m_bConnected)
    {
        FUN_0055A9C0();
        return 1;
    }
    return -6;
}

int CUnknown0055A290::FUN_0055AC00(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 6)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;

    m_uwId = uwId;

    unsigned short uwUnknown1 = *(unsigned short *)(p_ucData + 2);
    unsigned short uwUnknown2 = *(unsigned short *)(p_ucData + 4);

    m_oPlayers.FUN_0055B6A0(m_a17_cName, uwId);
    if (m_pfnUnknown78)
    {
        m_pfnUnknown78(uwId, uwUnknown1, uwUnknown2);
        return 1;
    }
    return -5;
}

int CUnknown0055A290::FUN_0055AC60(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 18)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;
    const char    *szName = (const char *)p_ucData + 2;

    m_oPlayers.FUN_0055B6A0(szName, uwId);
    if (m_pfnUnknown7C && uwId)
    {
        m_pfnUnknown7C(uwId, szName);
        return 1;
    }
    return -5;
}

int CUnknown0055A290::FUN_0055ACC0(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 2)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;

    if (m_pfnUnknown80)
    {
        m_pfnUnknown80(uwId);
        m_oPlayers.FUN_0055B720(uwId);
        return 1;
    }
    return -5;
}

int CUnknown0055A290::FUN_0055AD10(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 2)
        return -8;

    unsigned short uwId;

    memcpy(&uwId, p_ucData, sizeof(uwId));

    if (m_pfnUnknown88)
    {
        m_pfnUnknown88(uwId);
        return 1;
    }
    return -5;
}

int CUnknown0055A290::FUN_0055AD50(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 8)
        return -8;
    m_bUnknown51 = false;
    m_bUnknown52 = true;
    memcpy(&m_stTime, p_ucData, iSize);
    m_iUnknown48 = FUN_0056C850();

    int iDelay = (m_iUnknown48 - m_iUnknown4C) / 2;

    m_stTime.m_iSeconds += iDelay / 1000;
    m_stTime.m_iMilliseconds += iDelay % 1000;
    if (m_stTime.m_iMilliseconds > 999)
    {
        m_stTime.m_iSeconds++;
        m_stTime.m_iMilliseconds -= 1000;
    }
    memcpy(&m_stUnknown60, p_ucData, iSize);
    m_iUnknown58 += iDelay;
    m_iUnknown5C++;
    return 1;
}

int CUnknown0055A290::FUN_0055ADF0(const unsigned char *p_ucData, int iSize)
{
    if (iSize < 2)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;

    if (m_pfnUnknown8C)
    {
        if (iSize == 2)
            m_pfnUnknown8C(uwId, NULL, 0);
        else
            m_pfnUnknown8C(uwId, (void *)(p_ucData + 2), iSize - 2);
        return 1;
    }
    return -5;
}

int CUnknown0055A290::FUN_0055AE50(unsigned short uwPlayer, unsigned char ucType, unsigned char *p_ucData, int iSize)
{
    tdfnData pfnData = m_oCallbacks.FUN_0055B930(ucType);

    if (pfnData)
    {
        pfnData(uwPlayer, p_ucData, iSize);
        return 1;
    }
    return -5;
}

int CUnknown0055A290::FUN_0055AE90(void)
{
    char cData = 0;

    if (!m_bConnected)
        return -6;
    return FUN_0055A930(0xED, 3, true, &cData, 1);
}

int CUnknown0055A290::FUN_0055AEC0(const char *szName, unsigned char ucUnknown)
{
    if (m_bConnected && m_iUnknown54 == -1)
    {
        if (szName == NULL)
            return -2;
        if (strlen(szName) > 16)
            return -2;

        bool bUnknown = ucUnknown ? true : false;

        strcpy(m_a17_cName, szName);

        char *p_cData = (char *)FUN_0049CB30(17);

        memset(p_cData, 0, 17);
        memcpy(p_cData, szName, strlen(szName));
        p_cData[16] = bUnknown;

        int iResult = FUN_0055A930(0xFA, 0, false, p_cData, 17);

        FUN_0049CB70(p_cData);
        return iResult;
    }
    return -6;
}

int CUnknown0055A290::FUN_0055AFA0(void)
{
    if (!m_bConnected)
        return -6;
    return FUN_0055A930(0xF0, 0, false, NULL, 0);
}

int CUnknown0055A290::FUN_0055AFC0(void)
{
    m_bUnknown50 = false;
    if (m_iUnknown5C > 0)
    {
        m_iUnknown58 /= m_iUnknown5C;
        m_stTime.m_iSeconds = m_stUnknown60.m_iSeconds + m_iUnknown58 / 1000;
        m_stTime.m_iMilliseconds = m_stUnknown60.m_iMilliseconds + m_iUnknown58 % 1000;
        if (m_stTime.m_iMilliseconds > 999)
        {
            m_stTime.m_iSeconds++;
            m_stTime.m_iMilliseconds -= 1000;
        }
    }
    else
        m_iUnknown58 = 0;
    return 1;
}

int CUnknown0055A290::FUN_0055B020(tdfnConnected pfnConnected)
{
    m_pfnUnknown78 = pfnConnected;
    return m_pfnUnknown78 ? 1 : -5;
}

int CUnknown0055A290::FUN_0055B040(tdfnPlayer pfnPlayer)
{
    m_pfnUnknown7C = pfnPlayer;
    return m_pfnUnknown7C ? 1 : -5;
}

int CUnknown0055A290::FUN_0055B060(tdfnPlayerId pfnPlayer)
{
    m_pfnUnknown80 = pfnPlayer;
    return m_pfnUnknown80 ? 1 : -5;
}

int CUnknown0055A290::FUN_0055B080(tdfnData pfnData, unsigned char ucType)
{
    if (pfnData == NULL)
        return -5;
    if (ucType > 200)
        return -9;
    return m_oCallbacks.FUN_0055B880(ucType, pfnData) ? 1 : -13;
}

int CUnknown0055A290::FUN_0055B0C0(tdfnVoid pfnDisconnected)
{
    m_pfnUnknown84 = pfnDisconnected;
    return m_pfnUnknown84 ? 1 : -5;
}

int CUnknown0055A290::FUN_0055B0E0(unsigned char ucType)
{
    return m_oCallbacks.FUN_0055B8F0(ucType) ? 1 : -9;
}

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

CUnknown0055BC50::CUnknown0055BC50(const char *szGame, const char *szName, const char *szUnknown2, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iUnknown8)
{
    char           szText[4096];
    unsigned short uwPort;

    strcpy(m_a33_cName, szName);
    strcpy(m_a33_cGame, szGame);
    m_bUnknownFC = bMessages;
    m_iUnknown148 = iUnknown8;
    m_iUnknown14C = 0;
    g_poUnknown0076621C = new CUnknown0056EDA0(szLog, iLevel, 0);
    sprintf(szText, "Name=%s  Game=%s", szName, szGame);
    g_poUnknown0076621C->FUN_0056F8F0(0, szName, "", "START_PROCESS", szText);
    if (iTimeout < 0)
        iTimeout = 90;
    m_iFlags = 4;
    m_poPlayers = new clPlayerList(0x1A, 0, 0, 4, iTimeout);
    uwPort = iPort;
    m_uwPort = m_poPlayers->FUN_00560080(uwPort);
    sprintf(szText, "Port %d reserved for players connections", m_uwPort);
    g_poUnknown0076621C->FUN_0056F8F0(0, m_a33_cName, "", "COMMENTS", szText);
    m_poValues = NULL;
    m_poBases = NULL;
    m_poScores = NULL;
    m_poProcs = NULL;
    strcpy(m_a18_cMaster, "");
    m_uwMaster = 0;
    m_uwNbMax = 0;
    m_uwNb = 0;
    m_iPlayersEnd = 0;
    m_iArenaEnd = 0;
    m_iUnknown130 = 0;
}
