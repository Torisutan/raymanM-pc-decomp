#include "NET/netonline.hpp"
#include <stdlib.h>
#include <string.h>

#define M_poLan ((CUnknown0049F290 *)DAT_006276AC)

void __stdcall FUN_0049F030(char *szAddress, char *, char *szName, unsigned short uwPort, char *szSettings, int iUnknown10, int, int iUnknownC, int)
{
    if (_stricmp(szAddress, M_poLan->m_oUnknown20.c_str()) != 0)
        return;

    CUnknown0049F290 *po_Lan = M_poLan;
    CUnknown0049FD40 *po_Game = M_poLan->FUN_0049F770(szName);

    if (po_Game == NULL)
    {
        po_Game = new CUnknown0049FD40;
        po_Lan->fn_vAddInlined(po_Game);
        po_Game->m_oUnknown14 = szName;
    }
    po_Game->m_iUnknownC = iUnknownC;
    po_Game->m_iUnknown10 = iUnknown10;
    po_Game->m_iUnknown2C = uwPort;
    po_Game->m_oUnknown0 = szAddress;
    po_Game->m_oUnknown20 = szSettings;
}

CUnknown0049F290::CUnknown0049F290(void) : m_iUnknown10(0xA028)
{
    char szAddress[129];

    FUN_004AEF20(szAddress, m_iUnknown10, NULL, NULL);
    m_oUnknown4 = szAddress;
    FUN_0049CFD0()->FUN_0049D030(szAddress);
    FUN_004AF160(FUN_0049F030);
    m_bUnknown50 = false;
}

CUnknown0049F290::~CUnknown0049F290()
{
    FUN_0049F800();
    FUN_004AF070();
    FUN_004AF030();
    FUN_0049F5D0();
}

void CUnknown0049F290::FUN_0049F5D0(void)
{
    for (CUnknownVector<CUnknown0049FD40 *>::iterator oIt = m_oGames.begin(); oIt != m_oGames.end(); ++oIt)
        delete *oIt;
    m_oGames.clear();
    for (CUnknownVector<tdstUnknown0049F6F0 *>::iterator oIt2 = m_oSettings.begin(); oIt2 != m_oSettings.end(); ++oIt2)
        delete *oIt2;
    m_oSettings.clear();
}

void CUnknown0049F290::fv_vUnknown4(void)
{
    FUN_004AF070();
}

bool CUnknown0049F290::fv_bUnknown18(int *, int *, tdNetString *)
{
    return true;
}

int CUnknown0049F290::FUN_0049F760(void)
{
    return FUN_004AF140();
}

CUnknown0049FD40 *CUnknown0049F290::FUN_0049F770(const char *szName)
{
    for (CUnknownVector<CUnknown0049FD40 *>::iterator oIt = m_oGames.begin(), oEnd = m_oGames.end(); oIt != oEnd; ++oIt)
    {
        if ((*oIt)->m_oUnknown14.compare(szName) == 0)
            return *oIt;
    }
    return NULL;
}

int CUnknown0049F290::FUN_0049F800(void)
{
    int iResult = 0;

    if (m_bUnknown50)
    {
        iResult = FUN_004AF100();
        if (iResult > 0)
            m_bUnknown50 = false;
    }
    return iResult;
}

void CUnknown0049F290::FUN_0049F820(char *szText1, char *szText2, int iNbPlayers)
{
    m_oUnknown20 = szText2;
    m_iNbMaxPlayers = iNbPlayers;
    m_oUnknown2C = szText1;
    FUN_004AF0A0(szText1, szText2, m_oUnknown38.c_str(), iNbPlayers, 0, m_iUnknown10, 10);
}

void CUnknown0049F290::FUN_0049F930(char *szName, char *szValue)
{
    if (_stricmp(szName, "Name") == 0)
        m_oUnknown20 = szValue;
    else if (_stricmp(szName, "IP") != 0 && _stricmp(szName, "Port") != 0 && _stricmp(szName, "NbPlayer") != 0)
    {
        if (_stricmp(szName, "NbMaxPlayer") == 0)
            m_iNbMaxPlayers = atoi(szValue);
        else
        {
            tdstUnknown0049F6F0 *p_stSetting = FUN_0049FCB0(szName);

            if (p_stSetting == NULL)
            {
                p_stSetting = new tdstUnknown0049F6F0;
                p_stSetting->m_oName = szName;
                m_oSettings.push_back(p_stSetting);
            }
            p_stSetting->m_oValue = szValue;
            FUN_0049FBA0();
        }
    }
}

void CUnknown0049F290::FUN_0049FBA0(void)
{
    m_oUnknown38 = "";
    for (CUnknownVector<tdstUnknown0049F6F0 *>::iterator oIt = m_oSettings.begin(); oIt != m_oSettings.end(); ++oIt)
    {
        m_oUnknown38 += (*oIt)->m_oName.c_str();
        m_oUnknown38 += "=";
        m_oUnknown38 += (*oIt)->m_oValue.c_str();
        if (oIt != m_oSettings.end())
            m_oUnknown38 += "|";
    }
    if (m_bUnknown50)
    {
        FUN_004AF120(m_oUnknown2C.c_str(), m_oUnknown20.c_str(), m_oUnknown38.c_str(), m_iNbMaxPlayers, 0);
        FUN_004AF180();
    }
}

tdstUnknown0049F6F0 *CUnknown0049F290::FUN_0049FCB0(const char *szName)
{
    for (CUnknownVector<tdstUnknown0049F6F0 *>::iterator oIt = m_oSettings.begin(), oEnd = m_oSettings.end(); oIt != oEnd; ++oIt)
    {
        if ((*oIt)->m_oName.compare(szName) == 0)
            return *oIt;
    }
    return NULL;
}

bool CUnknown0049FD40::FUN_0049FD40(const char *szName, tdNetString &r_oValue)
{
    char a256_cNumber[256];

    if (!stricmp(szName, "Name"))
    {
        r_oValue = m_oUnknown0;
        return true;
    }
    if (!stricmp(szName, "IP"))
    {
        r_oValue = m_oUnknown14;
        return true;
    }
    if (!stricmp(szName, "Port"))
    {
        itoa(m_iUnknown2C, a256_cNumber, 10);
        r_oValue.resize(strlen(a256_cNumber) + 1);
        r_oValue = a256_cNumber;
        return true;
    }
    if (!stricmp(szName, "NbPlayer"))
    {
        itoa(m_iUnknown10, a256_cNumber, 10);
        r_oValue.resize(strlen(a256_cNumber) + 1);
        r_oValue = a256_cNumber;
        return true;
    }
    if (!stricmp(szName, "NbMaxPlayer"))
    {
        itoa(m_iUnknownC, a256_cNumber, 10);
        r_oValue.resize(strlen(a256_cNumber) + 1);
        r_oValue = a256_cNumber;
        return true;
    }

    int iPos = m_oUnknown20.find_first_of(szName);

    if (iPos != -1)
    {
        int iStart = m_oUnknown20.find('=', iPos);

        if (iStart != -1)
        {
            int iEnd = m_oUnknown20.find('|', iStart);

            if (iEnd != -1 && iEnd > iStart)
            {
                r_oValue = m_oUnknown20.substr(iStart + 1, iEnd - iStart - 1);
                return true;
            }
        }
    }
    r_oValue = "";
    return false;
}
