#include "NET/netgamesocket.hpp"

extern char *g_szLocalAddress;

CUnknown005545F0::CUnknown005545F0(void)
{
    m_iState = 0;
}

CUnknown005545F0::~CUnknown005545F0()
{
    m_oSocket.FUN_00556360();
}

bool CUnknown005545F0::FUN_005546B0(unsigned short uwPort)
{
    unsigned long   ulNonBlocking;
    unsigned long   ulAddress;
    unsigned long   ulLocal;
    char            a16_cAddress[16];
    char            a256_cHost[256];
    struct hostent *p_stHost;
    int             i;

    if (m_iState == 2)
        return false;
    m_oSocket.FUN_00555430(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    m_oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);

    tString oAddress;

    if (g_szLocalAddress == NULL)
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
                    if (i > 1)
                        FUN_00576520("\n\n ** Beware: multiple local IP addresses were found but none was specified. Using: %s ** \n\n", a16_cAddress);
                    sprintf(g_szLocalAddress, "%s", a16_cAddress);
                }
            }
        }
    }
    oAddress = g_szLocalAddress;
    ulLocal = inet_addr(g_szLocalAddress);
    if (ulLocal == INADDR_NONE)
        ulLocal = 0;
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = ulLocal;
    m_stLocal.sin_port = htons(uwPort);
    if (!m_oSocket.FUN_00555520(uwPort, oAddress))
    {
        FUN_00576520("Udp bind error\n");
        m_iError = fn_iGetErrorInlined();
        return false;
    }
    FUN_00576520("Socket=%d\n", m_oSocket.fn_hGetSocketInlined());
    fn_vSetStateInlined(1);
    return true;
}

bool CUnknown005545F0::FUN_00554970(unsigned short uwPort, const char *szAddress)
{
    unsigned long ulNonBlocking;
    int           iReuse;

    if (m_iState == 2)
        return false;
    m_oSocket.FUN_00555430(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    iReuse = 1;
    m_oSocket.FUN_005562D0(SOL_SOCKET, SO_REUSEADDR, (const char *)&iReuse, sizeof(iReuse));
    m_oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = inet_addr(szAddress);
    m_stLocal.sin_port = htons(uwPort);
    if (!m_oSocket.FUN_005554E0((struct sockaddr *)&m_stLocal, sizeof(m_stLocal)))
    {
        FUN_00576520("Udp bind error\n");
        m_iError = m_oSocket.FUN_00555300();
        return false;
    }
    FUN_00576520("Socket=%d\n", m_oSocket.m_hSocket);
    m_iState = 1;
    return true;
}

bool CUnknown005545F0::FUN_00554A60(const char *szAddress, unsigned short uwPort)
{
    unsigned long   ulNonBlocking;
    unsigned long   ulAddress;
    unsigned long   ulLocal;
    char            a16_cAddress[16];
    char            a256_cName[256];
    struct hostent *p_stHost;
    int             i;

    if (m_iState == 1)
        return false;
    m_oSocket.FUN_00555430(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    m_oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);
    ulAddress = inet_addr(szAddress);
    if (ulAddress == INADDR_NONE)
    {
        p_stHost = gethostbyname(szAddress);
        if (p_stHost)
        {
            for (i = 0; p_stHost->h_addr_list[i]; i++)
                ;
            ulAddress = ntohl(*(unsigned long *)p_stHost->h_addr_list[0]);
            sprintf(a16_cAddress, "%d.%d.%d.%d", ((unsigned char *)&ulAddress)[3], ((unsigned char *)&ulAddress)[2], ((unsigned char *)&ulAddress)[1], ((unsigned char *)&ulAddress)[0]);
            FUN_00576520("UDPConnect to %s\n", a16_cAddress);
            ulAddress = htonl(ulAddress);
        }
        else
            FUN_00576520("Could not resolve hostname!\n");
    }
    memset(&m_stRemote, 0, sizeof(m_stRemote));
    m_stRemote.sin_family = AF_INET;
    m_stRemote.sin_addr.s_addr = ulAddress;
    m_stRemote.sin_port = htons(uwPort);
    if (!g_szLocalAddress)
    {
        g_szLocalAddress = (char *)FUN_0049CB30(129);
        if (gethostname(a256_cName, 255) == 0 && strcmp(a256_cName, "") != 0)
        {
            p_stHost = gethostbyname(a256_cName);
            if (p_stHost)
            {
                for (i = 0; p_stHost->h_addr_list[i]; i++)
                    ;
                ulAddress = ntohl(*(unsigned long *)p_stHost->h_addr_list[0]);
                sprintf(g_szLocalAddress, "%d.%d.%d.%d", ((unsigned char *)&ulAddress)[3], ((unsigned char *)&ulAddress)[2], ((unsigned char *)&ulAddress)[1], ((unsigned char *)&ulAddress)[0]);
                if (i > 1)
                    FUN_00576520("\n\n ** Beware: multiple local IP addresses were found but none was specified. Using: %s ** \n\n", g_szLocalAddress);
            }
        }
    }
    ulLocal = inet_addr(g_szLocalAddress);
    if (ulLocal == INADDR_NONE)
        ulLocal = 0;
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = ulLocal;
    m_stLocal.sin_port = htons(0);
    if (!m_oSocket.FUN_005554E0((struct sockaddr *)&m_stLocal, sizeof(m_stLocal)))
    {
        FUN_00576520("Erreur bind udp\n");
        m_iError = m_oSocket.FUN_00555300();
        return false;
    }
    m_iState = 2;
    return true;
}

bool CUnknown005545F0::FUN_00554D00(const char *szAddress, unsigned short uwPort)
{
    unsigned long   ulNonBlocking;
    int             iBroadcast;
    unsigned long   ulAddress;
    unsigned long   ulLocal;
    char            a16_cAddress[16];
    char            a256_cName[256];
    struct hostent *p_stHost;
    int             i;

    if (m_iState == 1)
        return false;
    m_oSocket.FUN_00555430(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    iBroadcast = 1;
    m_oSocket.FUN_005562D0(SOL_SOCKET, SO_BROADCAST, (const char *)&iBroadcast, sizeof(iBroadcast));
    m_oSocket.FUN_00556320(FIONBIO, &ulNonBlocking);
    ulAddress = inet_addr(szAddress);
    if (ulAddress == INADDR_NONE)
        ulAddress = 0;
    memset(&m_stRemote, 0, sizeof(m_stRemote));
    m_stRemote.sin_family = AF_INET;
    m_stRemote.sin_addr.s_addr = ulAddress;
    m_stRemote.sin_port = htons(uwPort);
    if (gethostname(a256_cName, 255) == 0 && strcmp(a256_cName, "") != 0)
    {
        p_stHost = gethostbyname(a256_cName);
        if (p_stHost)
        {
            for (i = 0; p_stHost->h_addr_list[i]; i++)
                ;
            ulLocal = ntohl(*(unsigned long *)p_stHost->h_addr_list[0]);
            sprintf(a16_cAddress, "%d.%d.%d.%d", ((unsigned char *)&ulLocal)[3], ((unsigned char *)&ulLocal)[2], ((unsigned char *)&ulLocal)[1], ((unsigned char *)&ulLocal)[0]);
            if (i > 1)
                FUN_00576520("\n\n ** Beware: multiple local IP addresses were found but none was specified. Using: %s ** \n\n", a16_cAddress);
        }
    }
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = htonl(ulLocal);
    m_stLocal.sin_port = htons(0);
    if (!m_oSocket.FUN_005554E0((struct sockaddr *)&m_stLocal, sizeof(m_stLocal)))
    {
        FUN_00576520("Erreur bind udp\n");
        m_iError = m_oSocket.FUN_00555300();
        return false;
    }
    m_iState = 2;
    return true;
}

bool CUnknown005545F0::FUN_00554F10(void)
{
    m_oSocket.FUN_00556360();
    return true;
}

bool CUnknown005545F0::FUN_00554F20(const char *p_cData, int iSize, unsigned long ulAddress, unsigned short uwPort)
{
    struct sockaddr_in stAddress;
    unsigned long      ulTo;
    char               a128_cAddress[128];

    FUN_00576520("SendUDPMessage to ");
    if (m_iState == 0)
        return false;
    if (ulAddress)
    {
        memset(&stAddress, 0, sizeof(stAddress));
        stAddress.sin_family = AF_INET;
        stAddress.sin_addr.s_addr = htonl(ulAddress);
        stAddress.sin_port = htons(uwPort);
    }
    else
        stAddress = m_stRemote;
    ulTo = ntohl(stAddress.sin_addr.s_addr);
    sprintf(a128_cAddress, "%d.%d.%d.%d", ((unsigned char *)&ulTo)[3], ((unsigned char *)&ulTo)[2], ((unsigned char *)&ulTo)[1], ((unsigned char *)&ulTo)[0]);
    FUN_00576520("%s %d\n", a128_cAddress, ntohs(stAddress.sin_port));
    return m_oSocket.FUN_005559D0(p_cData, iSize, (struct sockaddr *)&stAddress, sizeof(stAddress), 0) == iSize ? true : false;
}

char *CUnknown005545F0::FUN_00555050(unsigned long *p_ulAddress, unsigned short *p_uwPort, int *p_iSize)
{
    int                iAddressSize;
    struct sockaddr_in stAddress;
    char               a1024_cData[1024];
    char              *p_cData;

    if (m_iState != 0)
    {
        iAddressSize = sizeof(stAddress);
        *p_iSize = m_oSocket.FUN_00555C90(a1024_cData, sizeof(a1024_cData), (struct sockaddr *)&stAddress, &iAddressSize, 0);
        if (*p_iSize > 0)
        {
            p_cData = (char *)FUN_0049CB30(*p_iSize);
            memcpy(p_cData, a1024_cData, *p_iSize);
            *p_ulAddress = ntohl(stAddress.sin_addr.s_addr);
            *p_uwPort = ntohs(stAddress.sin_port);
            return p_cData;
        }
    }
    return NULL;
}
