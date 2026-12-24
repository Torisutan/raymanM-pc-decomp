#ifndef NET_NETGAMEPLAYERS_HPP
#define NET_NETGAMEPLAYERS_HPP

#include "NET/netgamesocket.hpp"
#include "NET/netgameplayersapi.hpp"

class CData : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CData(unsigned short uwUnknown4, unsigned char ucUnknown6, const char *p_cData, int iSize);
    ~CData() { if (m_p_cData) FUN_0049CB70(m_p_cData); }
    unsigned short m_uwUnknown4;
    unsigned char  m_ucUnknown6;
    char          *m_p_cData;
    int            m_iSize;
};

class CPlayer : public clPointerList<CData *>
{
public:
    CPlayer(const char *szName, unsigned short uwId);
    virtual ~CPlayer();
    char          *m_szName;
    unsigned short m_uwId;
    int            m_iUnknown14;
    int            m_iUnknown18;
    int            m_iUnknown1C;
};

class CPlayerList : public clPointerList<CPlayer *>
{
public:
    CPlayerList(void) {}
    bool     FUN_0055B6A0(const char *szName, unsigned short uwId);
    bool     FUN_0055B720(unsigned short uwId);
    CPlayer *FUN_0055B760(const char *szName);
};

class CGroup : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~CGroup() {}
};

class CGroupList : public clPointerList<CGroup *>
{
public:
    CGroupList(void) {}
};

class CCallback : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CCallback(unsigned char ucType, tdfnData pfnData);
    tdfnData      m_pfnData;
    unsigned char m_ucType;
};

class CCallbackList : public clPointerList<CCallback *>
{
public:
    CCallbackList(void) {}
    bool     FUN_0055B880(unsigned char ucType, tdfnData pfnData);
    bool     FUN_0055B8F0(unsigned char ucType);
    tdfnData FUN_0055B930(unsigned char ucType);
};

struct tdstServerTime
{
    int m_iSeconds;
    int m_iMilliseconds;
};

class CUnknown0055A290 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown0055A290(void);
    ~CUnknown0055A290();
    int FUN_0055A860(const char *szAddress, unsigned int uiPort);
    int FUN_0055A8F0(void);
    int FUN_0055A930(unsigned char ucType, unsigned char ucFlags, bool bUnknown, const void *p_vData, int iSize);
    int FUN_0055A9C0(void);
    int FUN_0055AB60(void);
    int FUN_0055AC00(const unsigned char *p_ucData, int iSize);
    int FUN_0055AC60(const unsigned char *p_ucData, int iSize);
    int FUN_0055ACC0(const unsigned char *p_ucData, int iSize);
    int FUN_0055AD10(const unsigned char *p_ucData, int iSize);
    int FUN_0055AD50(const unsigned char *p_ucData, int iSize);
    int FUN_0055ADF0(const unsigned char *p_ucData, int iSize);
    int FUN_0055AE50(unsigned short uwPlayer, unsigned char ucType, unsigned char *p_ucData, int iSize);
    int FUN_0055AE90(void);
    int FUN_0055AEC0(const char *szName, unsigned char ucUnknown);
    int FUN_0055AFA0(void);
    int FUN_0055AFC0(void);
    int FUN_0055B020(tdfnConnected pfnConnected);
    int FUN_0055B040(tdfnPlayer pfnPlayer);
    int FUN_0055B060(tdfnPlayerId pfnPlayer);
    int FUN_0055B080(tdfnData pfnData, unsigned char ucType);
    int FUN_0055B0C0(tdfnVoid pfnDisconnected);
    int FUN_0055B0E0(unsigned char ucType);
    clConnectElem          *m_poConnection;
    CPlayerList             m_oPlayers;
    CGroupList              m_oGroups;
    CCallbackList           m_oCallbacks;
    unsigned short          m_uwId;
    bool                    m_bConnected;
    char                    m_a17_cName[17];
    tdstServerTime          m_stTime;
    int                     m_iUnknown48;
    int                     m_iUnknown4C;
    bool                    m_bUnknown50;
    bool                    m_bUnknown51;
    bool                    m_bUnknown52;
    int                     m_iUnknown54;
    int                     m_iUnknown58;
    int                     m_iUnknown5C;
    tdstServerTime          m_stUnknown60;
    int                     m_iUnknown68;
    clPointerList<tdfnData *> m_oUnknown6C;
    tdfnConnected           m_pfnUnknown78;
    tdfnPlayer              m_pfnUnknown7C;
    tdfnPlayerId            m_pfnUnknown80;
    tdfnVoid                m_pfnUnknown84;
    tdfnPlayerId            m_pfnUnknown88;
    tdfnData                m_pfnUnknown8C;
};

#endif
