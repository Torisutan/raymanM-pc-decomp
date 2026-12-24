#ifndef NET_NETGAMELOBBY_HPP
#define NET_NETGAMELOBBY_HPP

#include "NET/netgamelog.hpp"

class CUnknown005684D0 : public clConnectElem
{
public:
    CUnknown005684D0(void) : clConnectElem(2, 45, 2, 9, 90) {}
    bool FUN_005684D0(const char *szAddress, int iPort);
    bool FUN_00568510(unsigned char ucType, clDataList *po_Data);
    char m_a132_cServer[132];
    int  m_iServerPort;
};

typedef void (*tdfnUnknown30)(unsigned char ucReason, const char *szReason);
typedef void (*tdfnUnknown34)(void);
typedef void (*tdfnUnknown38)(const char *szName);

class CUnknown00567BE0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00567BE0(CUnknown0056EDA0 *po_Log);
    ~CUnknown00567BE0()
    {
        if (m_poConnect)
            delete m_poConnect;
    }
    void FUN_00567C90(const char *szName, int iId);
    bool FUN_00567CE0(const char *szAddress, int iPort, int iUnknown);
    bool FUN_00567D20(void);
    bool FUN_00567D30(void);
    bool FUN_00567D40(char *szName);
    bool FUN_00567D60(char *szName);
    bool FUN_00567D80(void);
    bool FUN_00568070(unsigned char ucReason, const char *szReason);
    bool FUN_00568090(clDataList *po_Data);
    bool FUN_005680E0(clDataList *po_Data);
    bool FUN_00568110(int iUnknown);
    bool FUN_00568230(char *szName);
    bool FUN_00568340(char *szName);
    int               m_iId;
    char              m_a33_cName[33];
    CUnknown005684D0 *m_poConnect;
    tdfnUnknown30     m_pfnUnknown30;
    tdfnUnknown34     m_pfnUnknown34;
    tdfnUnknown38     m_pfnUnknown38;
    tdfnUnknown38     m_pfnUnknown3C;
    CUnknown0056EDA0 *m_poLog;
};

#endif
