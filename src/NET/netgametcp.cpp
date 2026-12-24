#include "NET/netgamesocket.hpp"

extern char *g_szLocalAddress;

clTCPProtocol::clTCPProtocol(void)
{
    m_iError = 0;
    m_iSendTime = time(NULL);
    m_iReceiveTime = time(NULL);
    m_bConnected = false;
}

clTCPProtocol::~clTCPProtocol()
{
    FUN_00575BA0();
}

bool clTCPProtocol::FUN_005759A0(int iTimeout)
{
    m_iTimeout = iTimeout;
    return true;
}

bool clTCPProtocol::FUN_005759B0(void)
{
    char a1000_cData[1000];
    int  iRead;
    int  iNow;

    do
    {
        iRead = m_oSocket.FUN_00555B20(a1000_cData, sizeof(a1000_cData), 0);
        if (iRead > 0)
        {
            m_oReceived.FUN_00576720(a1000_cData, iRead);
            m_iReceiveTime = time(NULL);
        }
    } while (iRead == sizeof(a1000_cData));
    iNow = time(NULL);
    if (m_iTimeout > 0 && iNow - m_iReceiveTime > m_iTimeout)
    {
        m_iError = 151;
        FUN_00576520("Timeout: %d : %d \n", iNow, m_iReceiveTime);
    }
    if (m_oSocket.FUN_00555300())
        m_iError = m_oSocket.FUN_00555300();
    return m_iError == 0 ? true : false;
}

bool clTCPProtocol::FUN_00575A60(void)
{
    char a1000_cData[1000];
    int  iSize;
    int  iPart;
    int  iSent;

    while (true)
    {
        iSize = m_oToSend.m_iSize;
        if (iSize == 0)
            break;
        iPart = iSize > 1000 ? 1000 : iSize;
        m_oToSend.FUN_00576860(iPart, a1000_cData);
        iSent = m_oSocket.FUN_005558C0(a1000_cData, iPart, 0);
        if (iSent <= 0)
            break;
        m_oToSend.FUN_005767D0(iSent, a1000_cData);
        m_iSendTime = time(NULL);
    }
    return m_iError == 0 ? true : false;
}

bool clTCPProtocol::FUN_00575AE0(const char *p_cData, int iSize)
{
    bool bSent = false;
    int  iDone;
    int  iLeft;
    int  iSent;

    if (m_oToSend.m_iSize == 0)
    {
        iDone = 0;
        iLeft = iSize;
        iSent = 1;
        while (iLeft > 0 && iSent > 0)
        {
            iSent = m_oSocket.FUN_005558C0(p_cData + iDone, iLeft > 1000 ? 1000 : iLeft, 0);
            if (iSent > 0)
            {
                iLeft -= iSent;
                iDone += iSent;
                bSent = true;
                m_iSendTime = time(NULL);
            }
        }
        if (bSent && iLeft)
            m_oToSend.FUN_00576720(p_cData + iDone, iSize - iDone);
    }
    else
    {
        m_oToSend.FUN_00576720(p_cData, iSize);
        bSent = true;
    }
    return bSent;
}

bool clTCPProtocol::FUN_00575BA0(void)
{
    bool bError = false;

    if (!m_oSocket.FUN_00556360())
    {
        m_iError = m_oSocket.FUN_00555300();
        bError = true;
    }
    m_bConnected = false;
    m_oToSend.FUN_005768C0();
    return bError ? false : true;
}

clTCPClient::clTCPClient(const clInternetSocket &r_oSocket, const tString &r_oAddress, unsigned short uwPort)
{
    m_oSocket = r_oSocket;
    m_oRemoteAddress = r_oAddress;
    m_uwRemotePort = uwPort;
}

bool clTCPClient::FUN_00575D60(const tString &r_oAddress, unsigned short uwPort)
{
    bool          bOk;
    bool          bError = false;
    unsigned long ulNonBlocking;

    bOk = m_oSocket.FUN_00555430(SOCK_STREAM, 0, AF_INET);
    ulNonBlocking = 1;
    if (bOk)
        bOk &= m_oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);
    if (bOk)
        bOk &= m_oSocket.FUN_005557C0(r_oAddress, uwPort);
    if (bOk)
    {
        int iNoDelay = 1;

        bOk &= m_oSocket.FUN_005562D0(IPPROTO_TCP, TCP_NODELAY, (const char *)&iNoDelay, sizeof(iNoDelay));
    }
    if (bOk)
    {
        m_oSocket.FUN_00555FF0(m_oRemoteAddress, &m_uwRemotePort);
        m_oSocket.FUN_00556140(m_oLocalAddress, &m_uwLocalPort);
        m_iError = 0;
        m_iSendTime = time(NULL);
        m_iReceiveTime = time(NULL);
        m_bConnected = true;
    }
    else
    {
        m_oSocket.FUN_00556360();
        bError = true;
    }
    return bError ? false : true;
}

bool clTCPServer::FUN_00575E50(unsigned short uwPort)
{
    bool            bError = false;
    int             iValue = 0;
    int             i;
    unsigned long   ulNonBlocking;
    unsigned long   ulAddress;
    tString         oUnused;
    tString         oAddress;
    struct hostent *p_stHost;
    char            a16_cAddress[16];
    char            a256_cHost[256];
    bool            bOk = true;

    m_oSocket.FUN_00555430(SOCK_STREAM, 0, AF_INET);
    ulNonBlocking = 1;
    bOk &= m_oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);
    if (bOk)
        bOk &= m_oSocket.FUN_005562D0(IPPROTO_TCP, TCP_NODELAY, (const char *)&iValue, sizeof(iValue));
    iValue = 1;
    if (bOk)
        m_oSocket.FUN_005562D0(SOL_SOCKET, SO_REUSEADDR, (const char *)&iValue, sizeof(iValue));
    iValue = 0;
    if (bOk && g_szLocalAddress == NULL)
    {
        g_szLocalAddress = (char *)FUN_0049CB30(0x81);
        if (gethostname(a256_cHost, 255) == 0)
        {
            if (strcmp(a256_cHost, "") != 0)
            {
                p_stHost = gethostbyname(a256_cHost);
                if (p_stHost)
                {
                    for (i = 0; p_stHost->h_addr_list[i]; i++)
                        ;
                    ulAddress = ntohl(*(unsigned long *)p_stHost->h_addr_list[0]);
                    sprintf(a16_cAddress, "%d.%d.%d.%d", ((unsigned char *)&ulAddress)[3], ((unsigned char *)&ulAddress)[2], ((unsigned char *)&ulAddress)[1], ((unsigned char *)&ulAddress)[0]);
                    sprintf(g_szLocalAddress, "%s", a16_cAddress);
                }
            }
        }
    }
    oAddress = g_szLocalAddress;
    if (bOk)
        bOk &= m_oSocket.FUN_00555520(uwPort, oAddress);
    if (bOk)
        bOk &= m_oSocket.FUN_00555580(SOMAXCONN);
    if (bOk)
        bOk &= m_oSocket.FUN_00556140(m_oAddress, &m_uwPort);
    if (bOk)
        m_bConnected = true;
    else
    {
        m_oSocket.FUN_00556360();
        bError = true;
    }
    return bError ? false : true;
}

clTCPClient *clTCPServer::FUN_00576130(void)
{
    clInternetSocket oSocket;
    tString          oAddress;
    unsigned short   uwPort;
    unsigned long    ulNonBlocking;
    clTCPClient     *po_Client;
    bool             bOk;

    if (m_oSocket.FUN_00556590(1, true))
    {
        bOk = m_oSocket.FUN_00555600(&oSocket, &oAddress, &uwPort);
        po_Client = new clTCPClient(oSocket, oAddress, uwPort);
        ulNonBlocking = 1;
        if (bOk)
            bOk &= oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);
        if (bOk)
        {
            int iNoDelay = 1;

            bOk &= po_Client->m_oSocket.FUN_005562D0(IPPROTO_TCP, TCP_NODELAY, (const char *)&iNoDelay, sizeof(iNoDelay));
        }
        if (bOk)
        {
            po_Client->FUN_005759A0(m_iTimeout);
            po_Client->m_bConnected = true;
            po_Client->m_iError = 0;
            return po_Client;
        }
        m_iError = fn_iGetErrorInlined();
        delete po_Client;
    }
    return NULL;
}
