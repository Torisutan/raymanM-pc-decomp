#include <winsock2.h>
#include "NET/netgamesocket.hpp"

CUnknown0056DC80::CUnknown0056DC80(int iFlags, int iUnknown34, unsigned char ucUnknown38, unsigned char ucUnknown39, int iTimeout)
{
    m_iFlags = iFlags;
    if (iFlags & 0x10)
    {
        if (iFlags & 2)
        {
            m_poProtocol = new clTCPServer;
            m_poProtocol->FUN_005759A0(iTimeout);
        }
    }
    else
    {
        if (iFlags & 2)
        {
            m_poProtocol = new clTCPClient;
            m_poProtocol->FUN_005759A0(iTimeout);
        }
    }
    if (iFlags & 8)
        m_poUDP = new CUnknown005545F0;
    else
        m_poUDP = NULL;
    m_bUnknown40 = iUnknown34 > 0 ? true : false;
    fn_vSetTimeInlined();
    m_iUnknown34 = iUnknown34;
    m_ucUnknown38 = ucUnknown38;
    m_ucUnknown39 = ucUnknown39;
}

CUnknown0056DC80::CUnknown0056DC80(int iFlags, clTCPClient *po_Client, int iUnknown34, unsigned char ucUnknown38, unsigned char ucUnknown39, int iTimeout)
{
    m_iFlags = iFlags;
    m_bUnknown40 = iUnknown34 > 0 ? true : false;
    m_iTime = time(NULL);
    m_iUnknown34 = iUnknown34;
    m_ucUnknown38 = ucUnknown38;
    m_ucUnknown39 = ucUnknown39;
    m_poProtocol = po_Client;
    m_poUDP = NULL;
    m_poProtocol->FUN_005759A0(iTimeout);
}

CUnknown0056DC80::~CUnknown0056DC80()
{
    FUN_0056E3F0();
    delete m_poProtocol;
    delete m_poUDP;
}

bool CUnknown0056DC80::FUN_0056E1B0(const char *szAddress, unsigned short uwPort)
{
    bool bOk;

    if (!(m_iFlags & 0x10) && (m_iFlags & 2))
    {
        bOk = ((clTCPClient *)m_poProtocol)->FUN_00575D60(szAddress, uwPort);
        if (bOk)
        {
            if (m_poUDP)
                bOk &= m_poUDP->FUN_00554A60(szAddress, uwPort + 1);
            if (!bOk)
            {
                FUN_0056E3F0();
                return false;
            }
            return true;
        }
    }
    return false;
}

int CUnknown0056DC80::FUN_0056E2A0(unsigned short uwPort, int iMode)
{
    unsigned short uwTCPPort;
    unsigned short uwUDPPort;

    if ((m_iFlags & 0x10) && (m_iFlags & 2))
    {
        uwTCPPort = uwPort;
        uwUDPPort = uwPort;
        while (true)
        {
            switch (iMode)
            {
            case 1:
                while (!((clTCPServer *)m_poProtocol)->FUN_00575E50(uwTCPPort))
                {
                    if (uwTCPPort >= 0xFFFF)
                        uwTCPPort = 0x401;
                    else
                        uwTCPPort++;
                }
                FUN_00576520("TCP port %d reserved\n", uwTCPPort);
                uwUDPPort = uwTCPPort + 1;
                break;
            case 2:
                if (!((clTCPServer *)m_poProtocol)->FUN_00575E50(uwPort))
                    return -1;
                break;
            }
            if (m_poUDP == NULL)
                break;
            FUN_00576520("Trying to reserve UPD port %d\n", uwUDPPort);
            if (m_poUDP->FUN_005546B0(uwUDPPort))
                break;
            switch (iMode)
            {
            case 1:
                m_poProtocol->FUN_00575BA0();
                FUN_00576520("TCP port %d closed\n", uwTCPPort);
                uwTCPPort = uwUDPPort + 1;
                continue;
            case 2:
                return -1;
            }
            break;
        }
        if (m_poProtocol)
            FUN_00576520("Port %d reserved for TCP connections\n", uwTCPPort);
        if (m_poUDP)
            FUN_00576520("Port %d reserved for UDP connections\n", uwUDPPort);
        return uwTCPPort;
    }
    return -1;
}

clTCPClient *CUnknown0056DC80::FUN_0056E3D0(void)
{
    if (!(m_iFlags & 0x12))
        return NULL;
    return ((clTCPServer *)m_poProtocol)->FUN_00576130();
}

bool CUnknown0056DC80::FUN_0056E3F0(void)
{
    m_poProtocol->FUN_00575BA0();
    if (m_poUDP)
        m_poUDP->FUN_00554F10();
    return true;
}

bool CUnknown0056DC80::FUN_0056E410(clMessage *po_Message)
{
    if (po_Message == NULL)
        return false;
    switch (po_Message->m_ucUnknown8)
    {
    case 0:
        m_oToSend.FUN_00572BB0(0, po_Message);
        break;
    case 1:
        m_oToSend.FUN_00572BB0(((clGameMessage *)po_Message)->m_wSender, po_Message);
        break;
    }
    return true;
}

bool CUnknown0056DC80::FUN_0056E450(clMessage *po_Message, int iUnknown1, int iUnknown2, unsigned long ulAddress, unsigned short uwPort)
{
    clGameMessage *po_Game;
    clGameMessage *po_New;
    int           *p_iBuffer;
    char          *p_cData;
    int            iSize;

    if (m_poUDP && po_Message)
    {
        po_Message->m_ucUnknownA |= 0x1F;
        switch (po_Message->m_ucUnknown8)
        {
        case 0:
            m_oToSend.FUN_00572BB0(0, po_Message);
            break;
        case 1:
            if (m_poUDP)
            {
                po_Game = (clGameMessage *)po_Message;
                iSize = po_Game->m_iSize;
                p_iBuffer = (int *)FUN_0049CB30(iSize + 8);
                p_iBuffer[0] = iUnknown1;
                p_iBuffer[1] = iUnknown2;
                memcpy(&p_iBuffer[2], po_Game->m_p_ucData, iSize);
                iSize += 8;
                po_New = new clGameMessage(po_Game->m_wSender, po_Game->m_ucType, po_Game->m_ucUnknownA, (char *)p_iBuffer, iSize);
                FUN_0049CB70(p_iBuffer);
                p_cData = po_New->fv_p_cUnknown1(&iSize);
                m_poUDP->FUN_00554F20(p_cData, iSize, ulAddress, uwPort);
                FUN_0049CB70(p_cData);
                delete po_New;
                return true;
            }
            break;
        }
    }
    return false;
}

clMessage *CUnknown0056DC80::FUN_0056E5A0(unsigned char *p_ucUnknown)
{
    clMessage *po_Message;

    po_Message = m_oReceived.FUN_00572AA0();
    if (po_Message)
    {
        *p_ucUnknown = po_Message->m_ucUnknown8;
        return po_Message;
    }
    return NULL;
}

clMessage *CUnknown0056DC80::FUN_0056E5C0(int *p_iUnknown0, int *p_iUnknown1, unsigned long *p_ulAddress, unsigned short *p_uwPort)
{
    clGameMessage *po_Game;
    clMessage     *po_Message;
    unsigned char *p_ucData;
    char          *p_cData;
    int            iSize;

    if (m_poUDP)
    {
        p_cData = m_poUDP->FUN_00555050(p_ulAddress, p_uwPort, &iSize);
        if (p_cData)
        {
            switch (FUN_0056FDB0(p_cData))
            {
            case 0:
                po_Message = FUN_00570440(p_cData);
                FUN_0049CB70(p_cData);
                return po_Message;
            case 1:
                po_Game = FUN_00572360(p_cData);
                *p_iUnknown0 = ((int *)po_Game->m_p_ucData)[0];
                *p_iUnknown1 = ((int *)po_Game->m_p_ucData)[1];
                p_ucData = (unsigned char *)FUN_0049CB30(iSize - 8);
                po_Game->m_iSize -= 8;
                memcpy(p_ucData, po_Game->m_p_ucData + 8, po_Game->m_iSize);
                FUN_0049CB70(po_Game->m_p_ucData);
                po_Game->m_p_ucData = p_ucData;
                FUN_0049CB70(p_cData);
                return po_Game;
            }
            FUN_0049CB70(p_cData);
        }
    }
    return NULL;
}

bool CUnknown0056DC80::FUN_0056E690(void)
{
    if (m_poProtocol)
    {
        if (!m_poProtocol->m_bConnected)
            return false;
        if (!m_poProtocol->FUN_00575A60())
            return false;
        if (!m_poProtocol->FUN_005759B0())
        {
            FUN_0056E3F0();
            return false;
        }
        if (!FUN_0056E890())
            return false;
        FUN_0056E930();

        int iIdleTime = m_poProtocol->fn_iGetIdleTimeInlined();

        if (iIdleTime > m_iUnknown34 && m_bUnknown40)
        {
            clDataList   oList;
            clGSMessage *po_Message;

            po_Message = new clGSMessage(0x3A, 0, m_ucUnknown38, m_ucUnknown39, &oList);
            FUN_0056E410(po_Message);
            delete po_Message;
        }

        int iError = fn_iGetErrorInlined();

        if (iError)
            return false;
    }
    if (m_poUDP)
    {
        if (m_poUDP->fn_iGetStateInlined() == 0)
            return false;
    }
    return true;
}

bool CUnknown0056DC80::FUN_0056E890(void)
{
    char  a8_cHead[8];
    char *p_cData;
    int   iNb;
    int   iSize;

    while (true)
    {
        iNb = m_poProtocol->m_oReceived.m_iSize;
        if (iNb < 6)
            return true;
        if (iNb > 7)
            iNb = 7;
        if (!m_poProtocol->m_oReceived.FUN_00576860(iNb, a8_cHead))
            return true;
        iSize = FUN_004B0A70(a8_cHead);
        if (!FUN_00570100(a8_cHead, iNb))
            return false;
        if (m_poProtocol->m_oReceived.m_iSize < iSize)
            return true;
        p_cData = (char *)FUN_0049CB30(iSize);
        if (!m_poProtocol->m_oReceived.FUN_005767D0(iSize, p_cData))
        {
            FUN_0049CB70(p_cData);
            return false;
        }
        if (!m_oReceived.FUN_00572880(0, p_cData))
        {
            FUN_0049CB70(p_cData);
            return false;
        }
        FUN_0049CB70(p_cData);
    }
}

bool CUnknown0056DC80::FUN_0056E930(void)
{
    bool  bOk;
    char *p_cData;
    int   iSize;

    if (!m_poProtocol->m_bConnected)
        return false;
    bOk = true;
    while (m_oToSend.m_wNb && bOk)
    {
        p_cData = m_oToSend.FUN_00572DB0(1000, &iSize);
        bOk = m_poProtocol->FUN_00575AE0(p_cData, iSize);
        if (bOk)
            m_oToSend.FUN_00572EA0(iSize);
        FUN_0049CB70(p_cData);
    }
    return true;
}

bool CUnknown0056DC80::FUN_0056E9A0(void)
{
    m_oToSend.clear();
    m_oReceived.clear();
    return true;
}

bool CUnknown0056DC80::FUN_0056E9C0(const char *szAddress)
{
    if (inet_addr(szAddress) == INADDR_NONE)
        return gethostbyname(szAddress) != NULL ? true : false;
    return true;
}

void CUnknown0056DC80::FUN_0056E9F0(char *szAddress)
{
    if (m_iFlags & 0x10)
        strcpy(szAddress, "");
    else
        strcpy(szAddress, ((clTCPClient *)m_poProtocol)->m_oRemoteAddress.c_str());
}
