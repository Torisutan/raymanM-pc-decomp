#ifndef NET_NETGAMELAN_HPP
#define NET_NETGAMELAN_HPP

#include "NET/netgamesocket.hpp"

bool FUN_005542A0(unsigned long *p_ulAddress, unsigned long *p_ulMask);
bool FUN_00554380(char *p_cAddress, char *p_cMask);
bool FUN_00554410(unsigned long ulAddress, unsigned long ulMask, char *p_cBroadcast);
bool FUN_00554580(const char *szAddress, const char *szMask, char *p_cBroadcast);

class CUnknown004B0B90 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown004B0B90(void);
    ~CUnknown004B0B90();
    int   FUN_004B0D00(const char *szBroadcast, const char *szAddress, unsigned short uwPort);
    int   FUN_004B0D50(unsigned short uwPort);
    char *FUN_004B0DC0(void);
    int   FUN_004B0E40(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort);
    int   FUN_004B0EA0(const char *p_cData, int iSize);

    char              m_a129_cBroadcast[129];
    char              m_a129_cAddress[129];
    unsigned short    m_uwPort;
    int               m_iUnknown108;
    CUnknown005545F0 *m_poReceive;
    CUnknown005545F0 *m_poBroadcast;
    CUnknown005545F0 *m_poSend;
};

class CUnknown004AF1A0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown004AF1A0(void);
    ~CUnknown004AF1A0();
    int            FUN_004AF570(void);
    bool           FUN_004AF5A0(const char *szAddress, const char *szMask);
    int            FUN_004AF700(void);
    int            FUN_004AF900(const char *szAddress, unsigned short uwPort);
    int            FUN_004AFD50(void);
    int            FUN_004AFF40(void);
    int            FUN_004B0160(clDataList *po_Message);
    int            FUN_004B0350(clDataList *po_Message);
    int            FUN_004B04E0(unsigned short uwPort, int iInterval);
    int            FUN_004B0550(void);
    int            FUN_004B05F0(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514);
    int            FUN_004B0680(tdfnUnknown004B0680 pf_vUnknown);
    int            FUN_004B06A0(void);
    int            FUN_004B06E0(void);
    void           FUN_004B0750(unsigned short uwPort);
    void           FUN_004B0760(unsigned short uwPort);
    char          *FUN_004B0770(void);
    char          *FUN_004B0780(void);
    char          *FUN_004B0790(void);
    unsigned short FUN_004B07A0(void);
    unsigned short FUN_004B07B0(void);
    __int64        FUN_004B07C0(char *p_cId);
    char          *FUN_004B0850(clDataList *po_List, int *p_iSize);
    bool           FUN_004B0970(const char *p_cData, clDataList *po_List);
    void           FUN_00570030(char *p_cHead, int iSize);
    unsigned short FUN_004B0A70(const char *p_cHead);
    void           fn_vSetOnlineInlined(unsigned short uwOnline) { m_uwOnline = uwOnline; }

    clDataSerialize            *m_poSerialize;
    CUnknown004B0B90           *m_poSockets;
    clDataList                  m_oUnknown10;
    clPointerList<clDataList *> m_oToSend;
    clPointerList<clDataList *> m_oToBroadcast;
    char                        m_a33_cUnknown40[33];
    char                        m_a33_cUnknown61[33];
    char                        m_a129_cUnknown82[129];
    unsigned short              m_uwUnknown104;
    char                        m_a1025_cUnknown106[1025];
    int                         m_iUnknown508;
    int                         m_iUnknown50C;
    int                         m_iUnknown510;
    int                         m_iUnknown514;
    __int64                     m_llNbIds;
    tdfnUnknown004B0680         m_pf_vUnknown520;
    char                        m_a129_cUnknown524[129];
    char                        m_a129_cAddress[129];
    char                        m_a129_cBroadcast[129];
    unsigned short              m_uwPort;
    unsigned short              m_uwBroadcastPort;
    char                        m_a129_cMask[129];
    unsigned short              m_uwOnline;
    __int64                     m_llInterval;
    __int64                     m_llElapsed;
    __int64                     m_llTime;
    int                         m_bInterval;
};

#endif
