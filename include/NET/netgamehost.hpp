#ifndef NET_NETGAMEHOST_HPP
#define NET_NETGAMEHOST_HPP

#include "NET/netgamedb.hpp"
#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include "NET/netgamemoduleapi.hpp"

bool __stdcall FUN_00567AC0(void);
bool __stdcall FUN_00567AF0(void);
bool __stdcall FUN_00567B90(char *szName);
bool __stdcall FUN_00567BB0(char *szName);
bool __stdcall FUN_00567A70(void);

class clServerMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clServerMessage(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize);
    ~clServerMessage() { if (m_p_cData) FUN_0049CB70(m_p_cData); }
    unsigned short m_uwPlayer;
    unsigned char  m_ucType;
    char          *m_p_cData;
    int            m_iSize;
};

class CUnknown0055BC50 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown0055BC50(const char *szGame, const char *szName, int iUnknown2, const char *szUnknown3, int iUnknown4, int iUnknown5, const char *szUnknown6, int iUnknown7);
    CUnknown0055BC50(const char *szGame, const char *szName, const char *szUnknown2, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iUnknown8);
    ~CUnknown0055BC50();
    bool FUN_0055CFE0(void);
    void FUN_0055D030(unsigned char ucReason, const char *szReason);
    void FUN_0055D0A0(void);
    void FUN_0055D0C0(const char *szMaster);
    void FUN_0055D110(const char *szName);
    bool FUN_0055D1B0(const char *szName);
    int  FUN_0055D1C0(void);
    bool FUN_0055D240(clAsyncDBQuery *po_Query);
    bool FUN_0055D280(clSimpleResultSet *po_Result);
    bool FUN_0055E520(void);
    bool FUN_0055E7F0(unsigned short uwPlayer, clGameMessage *po_Message);
    char *FUN_0055E9F0(unsigned short *p_uwPlayer, unsigned char *p_ucType, int *p_iSize);
    void FUN_0055EA60(void *p_vData) { FUN_0049CB70(p_vData); }
    void FUN_0055EA70(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize);
    bool FUN_0055EB20(unsigned short uwPlayer, clGameMessage *po_Message);
    bool FUN_0055EBC0(unsigned short uwPlayer, clGameMessage *po_Message);
    bool FUN_0055EC50(unsigned char ucType, unsigned short uwPlayer, unsigned char ucFlags, bool bUnknown, const void *p_vData, int iSize);
    bool FUN_0055ECD0(unsigned char ucType, unsigned short uwSender, unsigned char ucFlags, bool bUnknown, const void *p_vData, int iSize);
    bool FUN_0055ED50(int iPlayer, char *szName, unsigned short *p_uwId);
    bool FUN_0055ED60(int iPlayer);
    bool FUN_0055EEA0(unsigned short uwPlayer, const char *p_cData, int iSize);
    bool FUN_0055F1D0(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool FUN_0055F200(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool FUN_0055F230(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool FUN_0055F270(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool FUN_0055F2B0(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool FUN_0055F2F0(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool FUN_0055F310(unsigned short uwPlayer);
    bool FUN_0055F340(unsigned short uwPlayer);
    bool FUN_0055F390(unsigned short uwPlayer, unsigned short uwId, const char *szName);
    bool FUN_0055F400(unsigned short uwPlayer);
    bool FUN_0055F470(unsigned short uwPlayer, unsigned short uwMaster);
    bool FUN_0055F4B0(unsigned short uwPlayer, unsigned short uwId);
    bool FUN_0055F540(unsigned short uwId, const char *szName);
    bool FUN_0055F5B0(unsigned short uwId);
    bool FUN_0055F610(unsigned short uwId);
    bool FUN_0055F6D0(void);
    bool FUN_0055F710(void);
    bool FUN_0055F870(void);
    char           m_a33_cName[33];
    char           m_a161_cGame[161];
    unsigned short m_uwPort;
    clPlayerList  *m_poPlayers;
    clBaseList    *m_poBases;
    CUnknown00560D60 *m_poValues;
    clScoreList   *m_poScores;
    clStoredProcList *m_poProcs;
    unsigned short m_uwMaster;
    char           m_a18_cMaster[18];
    clPointerList<clServerMessage *> m_oMessages;
    bool           m_bUnknownFC;
    clExpectedPlayers m_oExpected;
    clPointerList<clAsyncDBQuery *>    m_oQueries;
    clPointerList<clAsyncDBQuery *>    m_oUnknown118;
    clPointerList<clSimpleResultSet *> m_oResults;
    int            m_iUnknown130;
    int            m_iFlags;
    unsigned short m_uwNbMax;
    unsigned short m_uwNb;
    int            m_iArenaEnd;
    int            m_iPlayersEnd;
    int            m_iUnknown144;
    int            m_iUnknown148;
    int            m_iUnknown14C;
};

#endif
