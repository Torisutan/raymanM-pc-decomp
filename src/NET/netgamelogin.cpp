#include "NET/netgame.hpp"

CUnknown00595900::~CUnknown00595900()
{
    if (m_poMessage)
        delete m_poMessage;
    if (!m_bUnknown14)
        delete m_poCallbacks;
}

void CUnknown00595900::FUN_004A9EB0(unsigned char ucType)
{
    if (m_poMessage)
    {
        delete m_poMessage;
        m_poMessage = NULL;
    }
    m_poMessage = m_poQueue->FUN_00564D90(ucType);
}

void CUnknown00595900::FUN_004A9EF0(char *szDest, const char *szSource)
{
    strcpy(szDest, szSource);
}

bool CUnknown00595900::FUN_004AA0D0(CUnknown00598E04 *po_Connection, CMsgQueue *po_Queue)
{
    if (m_poConnection)
        return false;
    m_poConnection = po_Connection;
    m_poQueue = po_Queue;
    return true;
}

bool CUnknown00595900::FUN_004AA0F0(const char *szAddress, int iPort)
{
    if (!m_poConnection)
        return false;
    if (!m_poConnection->FUN_005653C0(szAddress, iPort, 1, 30, 0, 0))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AA120(void)
{
    if (!m_poConnection)
        return false;
    if (!m_poConnection->FUN_00565490())
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AA450(void (__stdcall *pf_vUnknown)(unsigned char, int, unsigned char, int))
{
    m_poCallbacks->FUN_004A6370(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA470(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A63C0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA490(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A63D0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA4B0(void (__stdcall *pf_vUnknown)(int, int))
{
    m_poCallbacks->FUN_004A63A0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA4D0(void (__stdcall *pf_vUnknown)(void))
{
    m_poCallbacks->FUN_004A63B0(pf_vUnknown);
    return true;
}
