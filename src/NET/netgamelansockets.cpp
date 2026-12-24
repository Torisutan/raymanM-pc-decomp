#include "NET/netgamelan.hpp"
#include <string.h>

CUnknown004B0B90::CUnknown004B0B90(void)
{
    memset(m_a129_cBroadcast, 0, sizeof(m_a129_cBroadcast));
    memset(m_a129_cAddress, 0, sizeof(m_a129_cAddress));
    m_poReceive = new CUnknown005545F0;
    m_poBroadcast = new CUnknown005545F0;
    m_poSend = new CUnknown005545F0;
    m_uwPort = 0;
}

CUnknown004B0B90::~CUnknown004B0B90()
{
    if (m_poReceive != NULL)
    {
        delete m_poReceive;
        m_poReceive = NULL;
    }
    if (m_poBroadcast != NULL)
    {
        delete m_poBroadcast;
        m_poBroadcast = NULL;
    }
    if (m_poSend != NULL)
    {
        delete m_poSend;
        m_poSend = NULL;
    }
}

int CUnknown004B0B90::FUN_004B0D00(const char *szBroadcast, const char *szAddress, unsigned short uwPort)
{
    strncpy(m_a129_cBroadcast, szBroadcast, 128);
    strncpy(m_a129_cAddress, szAddress, 128);
    m_uwPort = uwPort;
    return FUN_004B0D50(uwPort) != 0;
}

int CUnknown004B0B90::FUN_004B0D50(unsigned short uwPort)
{
    if (m_poReceive->m_iState != 0)
        m_poReceive->FUN_00554F10();
    if (m_poBroadcast->m_iState != 0)
        m_poBroadcast->FUN_00554F10();
    if (m_poReceive->FUN_00554970(uwPort, m_a129_cAddress) && m_poBroadcast->FUN_00554D00(m_a129_cBroadcast, uwPort))
        return 1;
    return 0;
}

char *CUnknown004B0B90::FUN_004B0DC0(void)
{
    if (m_poReceive->m_iState != 0)
    {
        int            iSize = 0;
        unsigned short uwPort = 0;
        unsigned long  ulAddress = 0;
        char          *p_cReceived;
        char          *p_cData;

        p_cReceived = m_poReceive->FUN_00555050(&ulAddress, &uwPort, &iSize);
        if (p_cReceived != NULL)
        {
            p_cData = (char *)FUN_0049CB30(iSize);
            memcpy(p_cData, p_cReceived, iSize);
            FUN_0049CB70(p_cReceived);
            return p_cData;
        }
    }
    return NULL;
}

int CUnknown004B0B90::FUN_004B0E40(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort)
{
    if (m_poSend->FUN_00554A60(szAddress, uwPort) && m_poSend->FUN_00554F20(p_cData, iSize, 0, 0))
    {
        m_poSend->FUN_00554F10();
        return 1;
    }
    return 0;
}

int CUnknown004B0B90::FUN_004B0EA0(const char *p_cData, int iSize)
{
    if (m_poBroadcast->m_iState == 0)
        return 0;
    return m_poBroadcast->FUN_00554F20(p_cData, iSize, 0, 0) ? 1 : 0;
}

char *CUnknown004AF1A0::FUN_004B0850(clDataList *po_List, int *p_iSize)
{
    clDataBin oData;
    char     *p_cData;
    int       iSize;

    if (m_poSerialize == NULL)
        return NULL;
    m_poSerialize->FUN_00559020(po_List, &oData);
    iSize = oData.size() + 3;
    *p_iSize = iSize;
    p_cData = (char *)FUN_0049CB30(iSize);
    memset(p_cData, 0, 3);
    FUN_00570030(p_cData, iSize);
    _STL::copy(oData.begin(), oData.end(), p_cData + 3);
    return p_cData;
}
