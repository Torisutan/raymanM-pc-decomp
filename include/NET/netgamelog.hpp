#ifndef NET_NETGAMELOG_HPP
#define NET_NETGAMELOG_HPP

#include "NET/netgamesocket.hpp"
#include <stdio.h>
#include <sstream>

class CUnknown0056EDA0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    enum { C_iMaxTypes = 0x400 };
    CUnknown0056EDA0(const char *szName, int iLevel, unsigned char ucMode);
    ~CUnknown0056EDA0();
    bool FUN_0056EEA0(int iLevel, const char *szUnknown1, const char *szUnknown2, const char *szUnknown3, clMessage *po_Message);
    bool FUN_0056F230(int iLevel, const char *szUnknown1, const char *szUnknown2, const char *szUnknown3, unsigned char ucType, unsigned char ucUnknownC, unsigned char ucUnknownD, clDataList *po_Data);
    bool FUN_0056F8F0(int iLevel, const char *szUnknown1, const char *szUnknown2, const char *szUnknown3, const char *szText);
    void FUN_0056FB60(char *szDate);
    bool FUN_0056FBB0(int iType);
    void FUN_0056FBF0(void);
    void FUN_0056FC90(void);
    void FUN_0056FD50(const char *szText);
    char          m_a256_cName[256];
    int           m_iTime;
    int          *m_p_iTypes;
    int           m_iLevel;
    unsigned char m_ucMode;
    FILE         *m_p_stFile;
    bool          m_bPrint;
};

#endif
