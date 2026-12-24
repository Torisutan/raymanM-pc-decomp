#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <string.h>
#include <time.h>

extern CUnknown0056EDA0 *g_poUnknown0076621C;

clDBInfo::clDBInfo(const char *szName, const char *szAddress, int iPort, int iType, const char *szUnknown24)
{
    strncpy(m_a32_cName, szName, sizeof(m_a32_cName));
    strncpy(m_a129_cAddress, szAddress, sizeof(m_a129_cAddress));
    strncpy(m_a33_cUnknown24, szUnknown24, sizeof(m_a33_cUnknown24));
    m_iType = iType;
    m_iPort = iPort;
}

clBaseList::~clBaseList()
{
    if (m_poMain)
        delete m_poMain;
    if (m_poBackup)
        delete m_poBackup;
}

bool clBaseList::FUN_005622C0(void)
{
    static int s_iTime;

    switch (m_ucMode)
    {
    case 4:
        g_poUnknown0076621C->FUN_0056FD50("DBMODE: PROBLEM");
        m_ucMode = 1;
        break;
    case 3:
        if (m_poMain)
            FUN_00562730(&m_poMain);
        if (time(NULL) - s_iTime > m_iDelay)
        {
            s_iTime = time(NULL);
            m_poMain = FUN_00562620(1);
            if (m_poMain)
            {
                m_ucMode = 1;
                break;
            }
            m_poMain = FUN_00562620(2);
            if (m_poMain)
                m_ucMode = 2;
        }
        break;
    case 2:
        g_poUnknown0076621C->FUN_0056FD50("DBMODE: BACKUP");
        if (!FUN_005625B0(m_poMain))
            m_ucMode = 4;
        if (time(NULL) - s_iTime > m_iDelay)
        {
            s_iTime = time(NULL);
            m_poBackup = FUN_00562620(1);
            if (m_poBackup)
            {
                FUN_00562730(&m_poBackup);
                m_poMain = FUN_00562620(1);
                if (m_poMain)
                    m_ucMode = 1;
            }
        }
        FUN_00562820();
        break;
    case 1:
        if (!FUN_005625B0(m_poMain))
            m_ucMode = 3;
        FUN_00562820();
        break;
    }
    return true;
}

unsigned char clBaseList::FUN_00562420(void)
{
    return m_ucMode;
}

void clBaseList::FUN_00562430(unsigned char ucMode)
{
    m_ucMode = ucMode;
}

bool clBaseList::FUN_00562440(void)
{
    if (m_poMain)
        m_poMain->FUN_00561E80();
    return true;
}

bool clBaseList::FUN_00562450(const char *szName, const char *szAddress, int iPort, int iType)
{
    clDBInfo *po_Info = new clDBInfo(szName, szAddress, iPort, iType, m_a33_cName);

    push_back(po_Info);
    return true;
}

int clBaseList::FUN_005624C0(unsigned char ucMode, unsigned char ucType, clDataList *po_Data)
{
    if (m_poMain)
        return m_poMain->FUN_00561CD0(ucMode, ucType, po_Data);
    return 0;
}

bool clBaseList::FUN_005624F0(int iId, unsigned char *p_ucType, clDataList *po_Data)
{
    if (m_poMain)
        return m_poMain->FUN_00562070(iId, p_ucType, po_Data);
    return false;
}

clDBInfo *clBaseList::FUN_00562510(int iFirst, int iType)
{
    m_iPos = 0;
    if (iFirst > (int)size())
        return NULL;

    iterator oIt = begin();

    while (m_iPos < iFirst)
    {
        m_iPos++;
        ++oIt;
    }
    for (; oIt != end(); ++oIt)
    {
        m_iPos++;
        if ((*oIt)->m_iType == iType)
            return *oIt;
    }
    return NULL;
}

clDBInfo *clBaseList::FUN_00562590(int iType)
{
    return FUN_00562510(m_iPos, iType);
}

bool clBaseList::FUN_005625B0(CUnknown005619D0 *po_Base)
{
    if (po_Base == NULL)
        return false;
    if (!po_Base->FUN_0056CD00())
    {
        if (po_Base->m_bConnected)
        {
            g_poUnknown0076621C->FUN_0056F8F0(0, po_Base->m_a32_cName, "DATABASE", "ERROR", "Disconnection with database");
            g_poUnknown0076621C->FUN_0056FD50("Disconnection with databases");
            po_Base->m_bConnected = false;
        }
        return false;
    }
    return true;
}

CUnknown005619D0 *clBaseList::FUN_00562620(int iType)
{
    clDBInfo *po_Info = FUN_00562510(0, iType);

    while (po_Info)
    {
        CUnknown005619D0 *po_Base = new CUnknown005619D0(po_Info->m_a32_cName, po_Info->m_a129_cAddress, po_Info->m_iPort, po_Info->m_iType, po_Info->m_a33_cUnknown24);

        if (po_Base->FUN_0056CD00())
            return po_Base;
        delete po_Base;
        po_Info = FUN_00562590(iType);
    }
    return NULL;
}

bool clBaseList::FUN_00562730(CUnknown005619D0 **p_po_Base)
{
    if (*p_po_Base)
    {
        (*p_po_Base)->FUN_0056CDA0();
        (*p_po_Base)->FUN_0056CCF0();
        delete *p_po_Base;
        *p_po_Base = NULL;
        return true;
    }
    return false;
}

void clBaseList::FUN_00562820(void)
{
    if (m_poMain)
        m_poMain->FUN_005620E0();
}
