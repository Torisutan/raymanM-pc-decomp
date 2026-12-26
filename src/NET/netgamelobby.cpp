#include <winsock2.h>
#include "NET/netgamelobby.hpp"
#include <string.h>
#include <iostream>

CUnknown00567BE0 *g_poUnknown00766240;

bool __stdcall FUN_005679E0(const char *szName, int iId, CUnknown0056EDA0 *po_Log)
{
    if (g_poUnknown00766240)
        return false;
    g_poUnknown00766240 = new CUnknown00567BE0(po_Log);
    g_poUnknown00766240->FUN_00567C90(szName, iId);
    return true;
}

bool __stdcall FUN_00567A70(void)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->FUN_00567D20();
    delete g_poUnknown00766240;
    g_poUnknown00766240 = NULL;
    return true;
}

bool __stdcall FUN_00567AC0(void)
{
    return g_poUnknown00766240 ? true : false;
}

bool __stdcall FUN_00567AD0(const char *szAddress, int iPort, int iUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567CE0(szAddress, iPort, iUnknown);
}

bool __stdcall FUN_00567AF0(void)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567D30();
}

bool __stdcall FUN_00567B10(tdfnUnknown30 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown30 = pfnUnknown;
    return true;
}

bool __stdcall FUN_00567B30(tdfnUnknown34 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown34 = pfnUnknown;
    return true;
}

bool __stdcall FUN_00567B50(tdfnUnknown38 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown38 = pfnUnknown;
    return true;
}

bool __stdcall FUN_00567B70(tdfnUnknown38 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown3C = pfnUnknown;
    return true;
}

bool __stdcall FUN_00567B90(char *szName)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567D40(szName);
}

bool __stdcall FUN_00567BB0(char *szName)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567D60(szName);
}

CUnknown00567BE0::CUnknown00567BE0(CUnknown0056EDA0 *po_Log)
{
    m_iId = 0;
    m_poConnect = new CUnknown005684D0;
    m_poLog = po_Log;
}

void CUnknown00567BE0::FUN_00567C90(const char *szName, int iId)
{
    strncpy(m_a33_cName, szName, sizeof(m_a33_cName));
    m_iId = iId;
    if (m_poLog)
        m_poLog->FUN_0056F8F0(0, szName, "", "LOBBY SERVER", "Initialized");
}

bool CUnknown00567BE0::FUN_00567CE0(const char *szAddress, int iPort, int iUnknown)
{
    if (m_poConnect && m_poConnect->FUN_005684D0(szAddress, iPort))
    {
        FUN_00568110(iUnknown);
        return true;
    }
    return false;
}

bool CUnknown00567BE0::FUN_00567D20(void)
{
    if (m_poConnect)
        return m_poConnect->FUN_0056CCF0();
    return false;
}

bool CUnknown00567BE0::FUN_00567D30(void)
{
    if (m_poConnect)
        return FUN_00567D80();
    return false;
}

bool CUnknown00567BE0::FUN_00567D40(char *szName)
{
    if (m_poConnect)
        return FUN_00568230(szName);
    return false;
}

bool CUnknown00567BE0::FUN_00567D60(char *szName)
{
    if (m_poConnect)
        return FUN_00568340(szName);
    return false;
}

bool CUnknown00567BE0::FUN_00567D80(void)
{
    unsigned char ucWay;
    unsigned char ucType;
    unsigned char ucReason;
    char          szText[1025];
    clGSMessage  *po_Message;

    if (m_poConnect == NULL)
        return false;
    if (!m_poConnect->FUN_0056CD00())
    {
        m_pfnUnknown34();
        return false;
    }
    while ((po_Message = (clGSMessage *)m_poConnect->FUN_0056D110(&ucWay)) != NULL)
    {
        if (m_poLog)
            m_poLog->FUN_0056EEA0(5, "ARENA", "ARENA", "RCV", po_Message);
        switch (po_Message->m_ucType)
        {
        case 0x27:
        {
            clDataList oList;

            ucReason = po_Message->m_ucType;
            po_Message->m_poData->FUN_00558740(&ucType, sizeof(ucType), 0);
            po_Message->m_poData->FUN_00558140(&oList, 1);
            oList.FUN_005582D0(szText, 0, sizeof(szText));
            break;
        }
        case 0x26:
            ucReason = po_Message->m_ucType;
            po_Message->m_poData->FUN_00558740(&ucType, sizeof(ucType), 0);
            strcpy(szText, "");
            break;
        default:
            ucType = po_Message->m_ucType;
            ucReason = 0;
            break;
        }
        switch (ucType)
        {
        case 3:
        case 15:
            FUN_00568090(po_Message->m_poData);
            break;
        case 0x30:
            FUN_005680E0(po_Message->m_poData);
            break;
        case 2:
            FUN_00568070(ucReason, szText);
            break;
        default:
            po_Message->fv_vUnknown2(_STL::cout);
            break;
        }
        delete po_Message;
    }
    return true;
}

bool CUnknown00567BE0::FUN_00568070(unsigned char ucReason, const char *szReason)
{
    m_pfnUnknown30(ucReason, szReason);
    return true;
}

bool CUnknown00567BE0::FUN_00568090(clDataList *po_Data)
{
    char szName[16];
    int  iPos = 0;

    while (po_Data->FUN_005581C0(szName, iPos++))
        m_pfnUnknown38(szName);
    return true;
}

bool CUnknown00567BE0::FUN_005680E0(clDataList *po_Data)
{
    char szName[16];

    if (po_Data->FUN_005581C0(szName, 0))
        m_pfnUnknown3C(szName);
    return true;
}

bool CUnknown00567BE0::FUN_00568110(int iUnknown)
{
    clDataList oList;

    oList.FUN_00557C50(m_a33_cName);
    oList.FUN_00557DB0(&m_iId, sizeof(m_iId));
    oList.FUN_00557DB0(&iUnknown, sizeof(iUnknown));
    if (m_poConnect)
        m_poConnect->FUN_00568510(2, &oList);
    return true;
}

bool CUnknown00567BE0::FUN_00568230(char *szName)
{
    clDataList oList;

    oList.FUN_00557C50(szName);
    oList.FUN_00557DB0(&m_iId, sizeof(m_iId));
    if (m_poConnect)
        m_poConnect->FUN_00568510(3, &oList);
    return true;
}

bool CUnknown00567BE0::FUN_00568340(char *szName)
{
    clDataList oList;

    oList.FUN_00557C50(szName);
    oList.FUN_00557DB0(&m_iId, sizeof(m_iId));
    if (m_poConnect)
        m_poConnect->FUN_00568510(4, &oList);
    return true;
}
