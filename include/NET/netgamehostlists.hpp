#ifndef NET_NETGAMEHOSTLISTS_HPP
#define NET_NETGAMEHOSTLISTS_HPP

#include "NET/netgamesocket.hpp"

class clGroup : public clPointerList<unsigned short *>
{
public:
    clGroup(unsigned char ucId);
    bool FUN_0055FC60(unsigned short uwId);
    bool FUN_0055FCC0(unsigned short uwId);
    unsigned short FUN_0055FD00(unsigned short uwIndex);
    bool FUN_0055FD40(unsigned short uwId);
    void FUN_0055FD70(void);
    bool FUN_005615E0(void);
    unsigned char m_ucId;
};

class clPlayer : public clPointerList<clGroup *>
{
public:
    clPlayer(const char *szName, unsigned short uwId, bool bInvisible);
    bool FUN_0055FF00(unsigned char ucGroup);
    bool FUN_0055FF70(unsigned char ucGroup, unsigned short uwId);
    bool FUN_0055FFA0(unsigned char ucGroup, unsigned short uwId);
    bool FUN_0055FFD0(unsigned char ucGroup);
    unsigned short FUN_0055FFF0(unsigned char ucGroup, unsigned short uwIndex);
    clGroup *FUN_00560020(unsigned char ucGroup);
    void FUN_00560050(void);
    char           m_a16_cName[16];
    unsigned short m_uwId;
    int            m_iUnknown20;
    int            m_iUnknown24;
    int            m_iUnknown28;
    int            m_iUnknown2C;
    bool           m_bInvisible;
};

class clPlayerList : public clConnectList
{
public:
    clPlayerList(int iFlags, int iUnknown18, unsigned char ucUnknown1C, unsigned char ucUnknown1D, int iUnknown20) : clConnectList(iFlags, iUnknown18, ucUnknown1C, ucUnknown1D, iUnknown20) { m_uwNb = 0; }
    virtual ~clPlayerList() {}
    typedef clPointerList<clPlayer *> tPlayers;
    unsigned short FUN_00560080(unsigned short uwPort);
    bool FUN_005600A0(unsigned short uwPlayer, unsigned char ucType, unsigned short uwSender, unsigned char ucUnknownA, const char *p_cData, int iSize);
    bool FUN_00560130(unsigned short uwPlayer, clGameMessage *po_Message);
    bool FUN_005601A0(unsigned short uwSender, unsigned char ucType, unsigned char ucUnknownA, const char *p_cData, int iSize);
    bool FUN_005601F0(unsigned short uwSender, clGameMessage *po_Message);
    bool FUN_00560240(unsigned short uwSender, unsigned char ucGroup, unsigned char ucType, unsigned char ucUnknownA, const char *p_cData, int iSize);
    bool FUN_005602B0(const char *szName, unsigned short uwId, bool bInvisible);
    bool FUN_00560320(unsigned short uwId);
    bool FUN_00560370(int iPlayer, char *szName, unsigned short *p_uwId);
    bool FUN_005603E0(unsigned short uwId, char *szName);
    bool FUN_00560430(const char *szName, unsigned short *p_uwId);
    bool FUN_00560460(unsigned short uwId);
    bool FUN_00560480(unsigned short uwId);
    unsigned short FUN_005604A0(void);
    bool FUN_005604D0(unsigned short uwId, unsigned char ucGroup);
    bool FUN_00560500(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther);
    bool FUN_00560530(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther);
    bool FUN_00560560(unsigned short uwId, unsigned char ucGroup);
    clPlayer *FUN_00560590(unsigned short uwId);
    clPlayer *FUN_005605C0(const char *szName);
    void FUN_00560620(unsigned short uwId);
    tPlayers       m_oPlayers;
    unsigned short m_uwPort;
    unsigned short m_uwNb;
};

class clProcArg : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clProcArg(int iType, int iSize) { m_iType = iType; m_iSize = iSize; }
    void FUN_00560910(void);
    int m_iType;
    int m_iSize;
};

class clProcArgList : public clPointerList<clProcArg *>
{
public:
    clProcArgList(void) {}
    void FUN_00560930(int iType, int iSize);
    void FUN_005609A0(void);
};

class clStoredProc : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clStoredProc(const char *szName);
    ~clStoredProc() { delete m_poArgs; }
    void FUN_00560A50(int iType, int iSize);
    void FUN_00560A70(void);
    char           m_a32_cName[32];
    int            m_iNbArgs;
    clProcArgList *m_poArgs;
};

class clStoredProcList : public clPointerList<clStoredProc *>
{
public:
    clStoredProcList(void) {}
    clStoredProc *FUN_00560A80(const char *szName);
    void FUN_00560AE0(void);
};

class clScore : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clScore(unsigned short uwId, const char *p_cData, int iSize);
    ~clScore() { if (m_p_cData) FUN_0049CB70(m_p_cData); }
    void FUN_00560FD0(const char *p_cData, int iSize);
    unsigned short m_uwId;
    char          *m_p_cData;
    int            m_iSize;
};

class clPlayerInfo : public clPointerList<clScore *>
{
public:
    clPlayerInfo(unsigned short uwId, const char *szName);
    bool  FUN_005611A0(unsigned short uwId, const char *p_cData, int iSize);
    bool  FUN_00561240(unsigned short uwId);
    char *FUN_00561280(int *p_iSize);
    unsigned short m_uwId;
    char           m_a16_cName[16];
    int            m_iTime;
};

class CUnknown00561340
{
public:
    CUnknown00561340(void) {}
    ~CUnknown00561340() {}
};

class clScoreList : public clPointerList<clPlayerInfo *>
{
public:
    clScoreList(void);
    bool  FUN_005614A0(unsigned short uwId, const char *szName);
    bool  FUN_00561530(unsigned short uwId);
    bool  FUN_005615B0(unsigned short uwPlayer, unsigned short uwId, const char *p_cData, int iSize);
    bool  FUN_005615E0(void);
    char *FUN_00561610(char *szName, int *p_iSize);
    char *FUN_00561690(unsigned short uwId, int *p_iSize);
    clPlayerInfo *FUN_005616C0(unsigned short uwId);
    void  FUN_00402EA0(void);
    CUnknown00561340 m_oUnknownC;
    int m_iNb;
};

class clExpectedPlayer : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clExpectedPlayer(const char *szName);
    char m_a16_cName[16];
    int  m_iUnknown14;
};

class clExpectedPlayers : public clPointerList<clExpectedPlayer *>
{
public:
    clExpectedPlayers(void) {}
    bool FUN_00562BE0(const char *szName);
};

#endif
