#ifndef NET_NETGAMESOCKET_HPP
#define NET_NETGAMESOCKET_HPP

#include <time.h>
#include "NET/netgame.hpp"

extern "C" void __cdecl FUN_00576520(const char *szFormat, ...);

class clInternetSocket : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clInternetSocket(void);
    virtual ~clInternetSocket() {}
    virtual bool FUN_00555430(int iType, int iProtocol, int iFamily);
    virtual bool FUN_00555520(unsigned short uwPort, const tString &r_oAddress);
    virtual bool FUN_005554E0(const struct sockaddr *p_stAddress, int iSize);
    virtual bool FUN_00555490(unsigned short uwPort, const char *szAddress);
    virtual bool FUN_00555580(int iBacklog);
    virtual bool FUN_00555600(clInternetSocket *po_Socket, tString *po_Address, unsigned short *p_uwPort);
    virtual bool FUN_005555B0(clInternetSocket *po_Socket, struct sockaddr *p_stAddress, int *p_iSize);
    virtual bool FUN_005557C0(const tString &r_oAddress, unsigned short uwPort);
    virtual bool FUN_00555780(const struct sockaddr *p_stAddress, int iSize);
    virtual bool FUN_00555720(const char *szAddress, unsigned short uwPort);
    virtual int  FUN_00555900(const tBytes &r_oData, int iFlags);
    virtual int  FUN_005558C0(const char *p_cData, int iSize, int iFlags);
    virtual int  FUN_00555AB0(const tBytes &r_oData, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags);
    virtual int  FUN_00555A10(const tBytes &r_oData, const tString &r_oAddress, unsigned short uwPort, int iFlags);
    virtual int  FUN_005559D0(const char *p_cData, int iSize, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags);
    virtual int  FUN_00555970(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort, int iFlags);
    virtual int  FUN_00555BF0(tBytes &r_oData, int iFlags);
    virtual int  FUN_00555B20(char *p_cData, int iSize, int iFlags);
    virtual int  FUN_00555E90(tBytes &r_oData, tString &r_oAddress, unsigned short *p_uwPort, int iFlags);
    virtual int  FUN_00555DF0(tBytes &r_oData, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags);
    virtual int  FUN_00555CD0(char *p_cData, int iSize, tString &r_oAddress, unsigned short *p_uwPort, int iFlags);
    virtual int  FUN_00555C90(char *p_cData, int iSize, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags);
    virtual bool FUN_00556100(struct sockaddr *p_stAddress, int *p_iSize);
    virtual bool FUN_00555FF0(tString &r_oAddress, unsigned short *p_uwPort);
    virtual bool FUN_00556250(struct sockaddr *p_stAddress, int *p_iSize);
    virtual bool FUN_00556140(tString &r_oAddress, unsigned short *p_uwPort);
    virtual bool FUN_00556290(int iLevel, int iName, char *p_cValue, int *p_iSize);
    virtual bool FUN_005562D0(int iLevel, int iName, const char *p_cValue, int iSize);
    virtual int  FUN_00556310(int iUnknown0, int iUnknown1);
    virtual bool FUN_00556320(long lCommand, unsigned long *p_ulValue);
    virtual bool FUN_00556360(void);
    virtual bool FUN_005563A0(void);
    virtual bool FUN_00556560(int iHow);
    virtual int  FUN_00555300(void);
    bool FUN_00555480(SOCKET hSocket);
    bool FUN_00556590(unsigned int uiSeconds, int iWhat);
    SOCKET fn_hGetSocketInlined(void) { return m_hSocket; }
    static bool FUN_00556630(const char *szAddress, unsigned short uwPort, struct sockaddr_in *p_stAddress);
    static bool FUN_005566D0(const struct sockaddr_in *p_stAddress, char *szAddress, unsigned int uiSize, unsigned short *p_uwPort);
    static bool FUN_00555370(void);
    SOCKET m_hSocket;
    int    m_iError;
};

struct tdSocketClosed
{
    SOCKET m_hSocket;
    int    m_iTime;
};

class CUnknown005545F0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005545F0(void);
    ~CUnknown005545F0();
    bool  FUN_005546B0(unsigned short uwPort);
    bool  FUN_00554970(unsigned short uwPort, const char *szAddress);
    bool  FUN_00554A60(const char *szAddress, unsigned short uwPort);
    bool  FUN_00554D00(const char *szAddress, unsigned short uwPort);
    bool  FUN_00554F10(void);
    bool  FUN_00554F20(const char *p_cData, int iSize, unsigned long ulAddress, unsigned short uwPort);
    int   fn_iGetErrorInlined(void) { return m_oSocket.FUN_00555300(); }
    void  fn_vSetStateInlined(int iState) { m_iState = iState; }
    int   fn_iGetStateInlined(void) { return m_iState; }
    char *FUN_00555050(unsigned long *p_ulAddress, unsigned short *p_uwPort, int *p_iSize);
    clInternetSocket   m_oSocket;
    int                m_iState;
    struct sockaddr_in m_stRemote;
    struct sockaddr_in m_stLocal;
    int                m_iError;
};

class clMemoryElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    enum { C_iSize = 0x400 };
    clMemoryElement(void);
    ~clMemoryElement();
    bool FUN_00576590(const char *p_cData, int *p_iSize);
    bool FUN_005765F0(int *p_iSize, char *p_cData);
    bool FUN_00576640(int *p_iSize, char *p_cData);
    bool FUN_005766A0(void);
    char *m_p_cBuffer;
    int   m_iRead;
    int   m_iWrite;
    bool  m_bError;
};

class clFifo : public clPointerList<clMemoryElement *>
{
public:
    clFifo(void);
    bool FUN_00576720(const char *p_cData, int iSize);
    bool FUN_005767D0(int iSize, char *p_cData);
    bool FUN_00576860(int iSize, char *p_cData);
    bool FUN_005768C0(void);
    int m_iSize;
};

class clTCPProtocol : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clTCPProtocol(void);
    virtual ~clTCPProtocol();
    bool FUN_005759A0(int iTimeout);
    bool FUN_005759B0(void);
    bool FUN_00575A60(void);
    bool FUN_00575AE0(const char *p_cData, int iSize);
    bool FUN_00575BA0(void);
    int  fn_iGetErrorInlined(void) { return m_oSocket.FUN_00555300(); }
    int  fn_iGetIdleTimeInlined(void) { return time(NULL) - m_iSendTime; }
    clFifo           m_oReceived;
    clFifo           m_oToSend;
    clInternetSocket m_oSocket;
    int              m_iError;
    bool             m_bConnected;
    int              m_iSendTime;
    int              m_iReceiveTime;
    int              m_iTimeout;
};

class clTCPClient : public clTCPProtocol
{
public:
    clTCPClient(void) {}
    clTCPClient(const clInternetSocket &r_oSocket, const tString &r_oAddress, unsigned short uwPort);
    virtual ~clTCPClient() {}
    bool FUN_00575D60(const tString &r_oAddress, unsigned short uwPort);
    tString        m_oRemoteAddress;
    unsigned short m_uwRemotePort;
    tString        m_oLocalAddress;
    unsigned short m_uwLocalPort;
};

class clTCPServer : public clTCPProtocol
{
public:
    clTCPServer(void) {}
    virtual ~clTCPServer() {}
    bool FUN_00575E50(unsigned short uwPort);
    clTCPClient *FUN_00576130(void);
    tString        m_oAddress;
    unsigned short m_uwPort;
};

class clRcvElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clRcvElement(unsigned char ucUnknown4, unsigned char ucUnknown5, short wUnknown6, clMessage *po_Message);
    ~clRcvElement() { delete m_poMessage; }
    unsigned char m_ucUnknown4;
    unsigned char m_ucUnknown5;
    short         m_wUnknown6;
    clMessage    *m_poMessage;
};

class clSendElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clSendElement(unsigned char ucUnknown4, unsigned char ucUnknown5, short wUnknown6, char *p_cData, int iSize);
    ~clSendElement() { FUN_0049CB70(m_p_cData); }
    unsigned char m_ucUnknown4;
    unsigned char m_ucUnknown5;
    short         m_wUnknown6;
    char         *m_p_cData;
    int           m_iSize;
};

class clRcvMsgQueue : public clPointerList<clRcvElement *>
{
public:
    clRcvMsgQueue(void);
    bool FUN_00572880(short wSender, const char *p_cData);
    clMessage *FUN_00572AA0(void);
    short m_wNb;
};

class clSendMsgQueue : public clPointerList<clSendElement *>
{
public:
    clSendMsgQueue(void);
    bool  FUN_00572BB0(short wSender, clMessage *po_Message);
    char *FUN_00572DB0(int iMaxSize, int *p_iSize);
    bool  FUN_00572EA0(int iSize);
    short m_wNb;
};

class CUnknown0056DC80 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown0056DC80(int iFlags, int iUnknown34, unsigned char ucUnknown38, unsigned char ucUnknown39, int iTimeout);
    void fn_vSetTimeInlined(void) { m_iTime = time(NULL); }
    int  fn_iGetErrorInlined(void) { return m_poProtocol->m_iError; }
    CUnknown0056DC80(int iFlags, clTCPClient *po_Client, int iUnknown34, unsigned char ucUnknown38, unsigned char ucUnknown39, int iTimeout);
    ~CUnknown0056DC80();
    bool FUN_0056E1B0(const char *szAddress, unsigned short uwPort);
    int  FUN_0056E2A0(unsigned short uwPort, int iMode);
    clTCPClient *FUN_0056E3D0(void);
    bool FUN_0056E3F0(void);
    bool FUN_0056E410(clMessage *po_Message);
    bool FUN_0056E450(clMessage *po_Message, int iUnknown1, int iUnknown2, unsigned long ulAddress, unsigned short uwPort);
    clMessage *FUN_0056E5A0(unsigned char *p_ucUnknown);
    clMessage *FUN_0056E5C0(int *p_iUnknown0, int *p_iUnknown1, unsigned long *p_ulAddress, unsigned short *p_uwPort);
    bool FUN_0056E690(void);
    bool FUN_0056E890(void);
    bool FUN_0056E930(void);
    bool FUN_0056E9A0(void);
    static bool FUN_0056E9C0(const char *szAddress);
    void FUN_0056E9F0(char *szAddress);
    clTCPProtocol    *m_poProtocol;
    clSendMsgQueue    m_oToSend;
    clRcvMsgQueue     m_oReceived;
    CUnknown005545F0 *m_poUDP;
    int               m_iFlags;
    int               m_iTime;
    int               m_iUnknown34;
    unsigned char     m_ucUnknown38;
    unsigned char     m_ucUnknown39;
    int               m_iUnknown3C;
    bool              m_bUnknown40;
};

class clConnectList : public clPointerMap<int, clConnectElem *>
{
public:
    clConnectList(int iFlags, int iUnknown18, unsigned char ucUnknown1C, unsigned char ucUnknown1D, int iUnknown20);
    virtual ~clConnectList();
    int  FUN_0056D410(unsigned short uwPort, int iMode);
    int  FUN_0056D420(int iIdOffset);
    int  FUN_0056D5F0(void);
    bool FUN_0056D660(int iId);
    bool FUN_0056D6C0(int iId, char *szAddress);
    clMessage *FUN_0056D740(int *p_iId);
    clMessage *FUN_0056D7A0(int *p_iId);
    clMessage *FUN_0056D880(int *p_iId, unsigned char *p_ucUnknown);
    bool FUN_0056D8B0(int iId, clGameMessage *po_Message);
    clConnectElem *FUN_0056D8F0(unsigned long ulAddress, unsigned short uwPort);
    CUnknown0056DC80 *m_poSocket;
    int               m_iUnknown18;
    unsigned char     m_ucUnknown1C;
    unsigned char     m_ucUnknown1D;
    int               m_iUnknown20;
    int               m_iFlags;
};

bool FUN_0056C820(void);
int  FUN_0056C850(void);
void FUN_0056FD60(struct timeval *p_stTime);
int  FUN_0056FD90(void);

unsigned char FUN_0056FDB0(const char *p_cHead);
unsigned char FUN_0056FDC0(const char *p_cHead);
unsigned char FUN_0056FDD0(const char *p_cHead);
unsigned char FUN_0056FDE0(const char *p_cHead);
unsigned char FUN_0056FDF0(const char *p_cHead);
short         FUN_0056FE00(const char *p_cHead);
void FUN_0056FE10(char *p_cData, int iSize);
void FUN_0056FE40(char *p_cData, int iSize);
void FUN_0056FF30(char *p_cData, int iSize);
void FUN_00570030(char *p_cHead, int iSize);
void FUN_00570060(char *p_cHead, unsigned char ucKind);
void FUN_00570080(char *p_cHead, unsigned char ucUnknown);
void FUN_005700A0(char *p_cHead, unsigned char ucType);
void FUN_005700B0(char *p_cHead, unsigned char ucUnknown);
void FUN_005700D0(char *p_cHead, unsigned char ucUnknown);
void FUN_005700F0(char *p_cHead, short wSender);
bool FUN_00570100(const char *p_cHead, int iSize);
int  FUN_004B0A70(const char *p_cHead);
clGSMessage   *FUN_00570440(char *p_cData);
clGameMessage *FUN_00572360(char *p_cData);

#endif
