#include "NET/netgamehost.hpp"
#include "NET/netgameconfig.hpp"
#include "NET/netgamelobby.hpp"
#include <stdio.h>
#include <string.h>
#include "NET/netgameplayers.hpp"
#include <iostream>

CUnknown0056EDA0 *g_poUnknown0076621C = NULL;
bool __stdcall FUN_005679E0(const char *szName, int iId, CUnknown0056EDA0 *po_Log);
bool __stdcall FUN_00567AD0(const char *szAddress, int iPort, int iUnknown);
bool __stdcall FUN_00567B10(tdfnUnknown30 pfnUnknown);
bool __stdcall FUN_00567B30(tdfnUnknown34 pfnUnknown);
bool __stdcall FUN_00567B50(tdfnUnknown38 pfnUnknown);
bool __stdcall FUN_00567B70(tdfnUnknown38 pfnUnknown);
void __stdcall FUN_0055B960(unsigned char ucReason, const char *szReason);
void __stdcall FUN_0055B980(void);
void __stdcall FUN_0055B990(const char *szName);
void __stdcall FUN_0055B9B0(const char *szMaster);

CUnknown0055BC50::CUnknown0055BC50(const char *szGame, const char *szName, int iId, const char *szArenaAddress, int iArenaPort, bool bMessages, const char *szConfig, int iUnknown7)
{
    char          szText[4096];
    char          szDBText[256];
    char          szDBName[256];
    char          szFile[129];
    char          szAddress[129];
    char          szGetInfo[30];
    char          szUpdate[30];
    char          szArg[33];
    char          szSection[33];
    char          szField[33];
    char          szType[33];
    int           iIndex;
    int           iSize;
    int           iType;
    int           iTimeout;
    clStoredProc *po_Proc;
    bool          bArena;

    strcpy(m_a33_cName, szName);
    strcpy(m_a33_cGame, szGame);
    m_bUnknownFC = bMessages;
    m_iUnknown148 = iUnknown7;
    m_iUnknown14C = iId;

    clConfigFile oConfig(szConfig);

    strcpy(szText, "DATABASE");
    oConfig.FUN_005735E0(szText, "Name", "", szDBName, 256);
    oConfig.FUN_005735E0(szText, "IPAddress", "", szAddress, 129);

    int iDBPort = oConfig.FUN_005736E0("DATABASE", "Port", 0);

    oConfig.FUN_005735E0("DATABASE", "UpdateProc", "", szUpdate, 30);
    oConfig.FUN_005735E0("DATABASE", "GetInfoProc", "", szGetInfo, 30);
    FUN_00576520("##################################################################\n");
    FUN_00576520("   GAMEMODULE: %s     Game=%s\n", szName, szGame);
    FUN_00576520("##################################################################\n");
    oConfig.FUN_005735E0("TRACES", "Enable", "no", szText, 4);
    if (strcmp(szText, "yes") == 0)
    {
        oConfig.FUN_005735E0("TRACES", "Directory", ".", m_a128_cDirectory, 129);

        int iLevel = oConfig.FUN_005736E0("TRACES", "Level", 0);

        oConfig.FUN_005735E0("TRACES", "DisplayScreen", "no", szText, sizeof(szText));
        if (strcmp(szText, "yes") == 0)
            iLevel = -iLevel;
        FUN_00576520("Traces file=%s\n", m_a128_cDirectory);
        sprintf(szFile, "%s/%s.log", m_a128_cDirectory, szName);
        g_poUnknown0076621C = new CUnknown0056EDA0(szFile, iLevel, 0);
    }
    else
        g_poUnknown0076621C = new CUnknown0056EDA0(NULL, 0, 0);
    sprintf(szText, "Name=%s  Game=%s", szName, szGame);
    g_poUnknown0076621C->FUN_0056F8F0(0, szName, "", "START_PROCESS", szText);
    iTimeout = oConfig.FUN_005736E0("SYSTEM", "ClientTimeout", 90);
    FUN_00576520("Read timeout %d Default %d\n", iTimeout, 90);
    oConfig.FUN_005735E0("SYSTEM", "ArenaConnected", "yes", szText, 32);
    bArena = strcmp(szText, "yes") == 0;
    oConfig.FUN_005735E0("SYSTEM", "Eternel", "no", szText, 32);
    if (strcmp(szText, "yes") == 0)
        m_iFlags = 4;
    else
        m_iFlags = 0;
    m_uwPort = oConfig.FUN_005736E0("SYSTEM", "PlayerStartPort", 41500);
    if (strcmp(szAddress, "") != 0 && iDBPort > 0)
    {
        FUN_00576520("DB Address: %s\tDB Port:  %d\nDB Update Proc: %s\nDB Get Info Proc: %s\n", szAddress, iDBPort, szUpdate, szGetInfo);
        sprintf(szDBText, "creating DB object name= %s address=%s port=%d", szDBName, szAddress, iDBPort);
        g_poUnknown0076621C->FUN_0056F8F0(0, "", "DATABASE", "COMMENTS", szDBText);
        m_poBases = new clBaseList;
        m_poBases->FUN_00562450(szDBName, szAddress, iDBPort, true);
        m_poValues = new CUnknown00560D60(szUpdate, szGetInfo);
        m_poScores = new clScoreList;
        iIndex = 1;
        do
        {
            sprintf(szSection, "FIELD%d", iIndex);
            oConfig.FUN_005735E0(szSection, "Name", "", szField, 33);
            oConfig.FUN_005735E0(szSection, "Type", "LONG", szType, 32);
            iType = 1;
            if (strcmp(szType, "FLOAT") == 0)
                iType = 2;
            if (strcmp(szType, "STRING") == 0)
                iType = 3;
            if (strcmp(szType, "BIN") == 0)
                iType = 4;
            iSize = oConfig.FUN_005736E0(szSection, "Size", 0);
            oConfig.FUN_005735E0(szSection, "Default", "", szText, 4090);
            if (strcmp(szField, "") != 0)
            {
                m_poValues->FUN_00560E30(szField, iType, szText, iSize);
                FUN_00576520("FIELD: %s  Type=%s  Size=%d  Default=%s\n", szField, szType, iSize, szText);
            }
            iIndex++;
        } while (strcmp(szField, "") != 0);
        m_poProcs = new clStoredProcList;
        iIndex = 1;
        do
        {
            sprintf(szSection, "PROC%d", iIndex);
            oConfig.FUN_005735E0(szSection, "Name", "", szField, 33);
            if (strcmp(szField, "") != 0)
            {
                po_Proc = m_poProcs->FUN_00560A80(szField);
                FUN_00576520("Stored proc: %d) %s\tArguments: ", iIndex, szField);

                int iArg = 1;

                do
                {
                    iType = 0;
                    sprintf(szArg, "Type%d", iArg);
                    oConfig.FUN_005735E0(szSection, szArg, "", szType, 33);
                    if (strcmp(szType, "") != 0)
                    {
                        if (strcmp(szType, "LONG") == 0)
                            iType = 1;
                        if (strcmp(szType, "FLOAT") == 0)
                            iType = 2;
                        if (strcmp(szType, "STRING") == 0)
                            iType = 3;
                        if (strcmp(szType, "BIN") == 0)
                            iType = 4;
                    }
                    sprintf(szArg, "Size%d", iArg);
                    iSize = oConfig.FUN_005736E0(szSection, szArg, 0);
                    if (iType && iSize)
                    {
                        po_Proc->FUN_00560A50(iType, iSize);
                        FUN_00576520("%s (%d)\t", szType, iSize);
                    }
                    iArg++;
                } while (iType || iSize);
            }
            iIndex++;
        } while (strcmp(szField, "") != 0);
        m_poProcs->FUN_00560AE0();
    }
    else
    {
        FUN_00576520("No Database required\n");
        m_poValues = NULL;
        m_poBases = NULL;
        m_poScores = NULL;
        m_poProcs = NULL;
    }
    m_poPlayers = new clPlayerList(0x1A, 0, 0, 4, iTimeout);
    m_uwPort = m_poPlayers->FUN_00560080(m_uwPort);
    sprintf(szText, "Port %d reserved for players connections", m_uwPort);
    g_poUnknown0076621C->FUN_0056F8F0(0, m_a33_cName, "", "COMMENTS", szText);
    if (bArena)
    {
        FUN_005679E0(m_a33_cName, m_iUnknown14C, g_poUnknown0076621C);
        FUN_00567B10(FUN_0055B960);
        FUN_00567B30(FUN_0055B980);
        FUN_00567B50(FUN_0055B990);
        FUN_00567B70(FUN_0055B9B0);
        if (!FUN_00567AD0(szArenaAddress, iArenaPort, m_uwPort))
        {
            sprintf(szText, "Connection with arena impossible   Address=%s  Port=%d\n", szArenaAddress, iArenaPort);
            g_poUnknown0076621C->FUN_0056F8F0(0, m_a33_cName, "", "COMMENTS", szText);
            FUN_00567A70();
        }
    }
    else
        FUN_00576520("DO NOT NEED CONNECTION ON A ARENA\n");
    strcpy(m_a18_cMaster, "");
    m_uwMaster = 0;
    m_uwNbMax = 0;
    m_uwNb = 0;
    m_iPlayersEnd = 0;
    m_iArenaEnd = 0;
    m_iUnknown130 = 0;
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

CUnknown0055BC50::~CUnknown0055BC50()
{
    if (m_poPlayers)
    {
        delete m_poPlayers;
        m_poPlayers = NULL;
    }
    if (m_poScores)
    {
        delete m_poScores;
        m_poScores = NULL;
    }
    if (m_poValues)
    {
        delete m_poValues;
        m_poValues = NULL;
    }
    if (m_poBases)
    {
        delete m_poBases;
        m_poBases = NULL;
    }
    if (m_poProcs)
    {
        delete m_poProcs;
        m_poProcs = NULL;
    }
    if (g_poUnknown0076621C)
    {
        delete g_poUnknown0076621C;
        g_poUnknown0076621C = NULL;
    }
    FUN_00567A70();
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

bool CUnknown0055BC50::FUN_0055D240(clAsyncDBQuery *po_Query)
{
    m_oQueries.push_back(po_Query);
    return true;
}

bool CUnknown0055BC50::FUN_0055D280(clSimpleResultSet *po_Result)
{
    m_oResults.push_back(po_Result);
    return true;
}
