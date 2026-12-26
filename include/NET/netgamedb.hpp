#ifndef NET_NETGAMEDB_HPP
#define NET_NETGAMEDB_HPP

#include "NET/netgamesocket.hpp"

class clDBMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDBMessage(int iId, unsigned char ucType, const clDataList *po_Data);
    ~clDBMessage();
    int           m_iId;
    unsigned char m_ucType;
    int           m_iTime;
    clDataList   *m_poData;
};

class clDBInfo : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDBInfo(const char *szName, const char *szAddress, int iPort, int iType, const char *szUnknown24);
    char m_a32_cName[32];
    char m_a33_cUnknown24[33];
    char m_a129_cAddress[129];
    int  m_iType;
    int  m_iPort;
};

class CUnknown005619D0 : public clConnectElem
{
public:
    CUnknown005619D0(const char *szName, const char *szAddress, int iPort, int iType, const char *szUnknown144);
    bool FUN_00561B10(void);
    int  FUN_00561CD0(unsigned char ucMode, unsigned char ucType, clDataList *po_Data);
    int  FUN_00561E40(unsigned char ucMode);
    bool FUN_00561E80(void);
    bool FUN_00562070(int iId, unsigned char *p_ucType, clDataList *po_Data);
    void FUN_005620E0(void);
    char m_a32_cName[32];
    char m_a33_cUnknown144[33];
    char m_a129_cAddress[129];
    int  m_iDBPort;
    bool m_bConnected;
    clPointerList<clDBMessage *> m_oAnswers;
};

class clBaseList : public clPointerList<clDBInfo *>
{
public:
    clBaseList(void);
    virtual ~clBaseList();
    bool FUN_005622C0(void);
    unsigned char FUN_00562420(void);
    void FUN_00562430(unsigned char ucMode);
    bool FUN_00562440(void);
    bool FUN_00562450(const char *szName, const char *szAddress, int iPort, int iType);
    int  FUN_005624C0(unsigned char ucMode, unsigned char ucType, clDataList *po_Data);
    bool FUN_005624F0(int iId, unsigned char *p_ucType, clDataList *po_Data);
    clDBInfo *FUN_00562510(int iFirst, int iType);
    clDBInfo *FUN_00562590(int iType);
    bool FUN_005625B0(CUnknown005619D0 *po_Base);
    CUnknown005619D0 *FUN_00562620(int iType);
    bool FUN_00562730(CUnknown005619D0 **p_po_Base);
    void FUN_00562820(void);
    char              m_a33_cName[33];
    unsigned char     m_ucMode;
    int               m_iPos;
    int               m_iDelay;
    CUnknown005619D0 *m_poMain;
    CUnknown005619D0 *m_poBackup;
};

class CUnknown00562C40 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00562C40(void);
    CUnknown00562C40(const CUnknown00562C40 *po_Result);
    ~CUnknown00562C40();
    clData *FUN_00562D60(unsigned int uiIndex);
    int     FUN_00562D70(clDataList *po_Data);
    int         m_iUnknown4;
    unsigned int m_uiUnknown8;
    int         m_iUnknownC;
    int         m_iUnknown10;
    int         m_iUnknown14;
    clDataList *m_poUnknown18;
    clDataList *m_poUnknown1C;
};

class CUnknown00562F80 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00562F80(void);
    ~CUnknown00562F80();
    int         FUN_00562FD0(const char *szText, ...);
    clDataList *FUN_005631B0(void);
    void        FUN_00563270(int iId);
    char       *m_szText;
    int         m_iUnknown8;
    clDataList *m_poValues;
};

class clAsyncDBQuery : public CUnknown00562F80
{
public:
    clAsyncDBQuery(void);
    int FUN_00563F80(clBaseList *po_Bases, CUnknown00562C40 *po_Result);
    void fn_vSetTimeInlined(void) { m_iTime = time(NULL); }
    int  fn_iUnknownInlinedId(void) { return m_iUnknown10; }
    int  fn_iGetIdleTimeInlined(void) { return time(NULL) - m_iTime; }
    int           m_iUnknown10;
    int           m_iId;
    int           m_iState;
    int           m_iTime;
    unsigned char m_ucMode;
    int           m_iUnknown24;
};

class clField : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clField(const char *szName, int iType, const void *p_vData, int iSize);
    ~clField();
    void FUN_00564380(const void *p_vData);
    void FUN_005643D0(const void *p_vData, int iSize);
    char  m_a32_cName[32];
    int   m_iType;
    char *m_p_cData;
    int   m_iSize;
};

class clFieldList : public clPointerList<clField *>
{
public:
    clFieldList(const char *szSetProc, const char *szGetProc);
    void  FUN_00564560(const char *szName, int iType, const char *szValue, int iSize);
    void  FUN_005646D0(clDataList *po_Data, char *szName);
    char *FUN_005648D0(int *p_iSize);
    bool  FUN_00564950(const char *p_cData);
    char *FUN_00564990(char *szBytes);
    char m_a30_cSetProc[30];
    char m_a30_cGetProc[30];
};

class CUnknown00563BA0 : public clAsyncDBQuery
{
public:
    CUnknown00563BA0(const char *szPlayer, clFieldList *po_Fields);
};

class CUnknown00563D40 : public clAsyncDBQuery
{
public:
    CUnknown00563D40(int iPlayer, const char *szPlayer, clFieldList *po_Fields);
    int fn_iUnknownInlinedPlayer(void) { return m_iPlayer; }
    int m_iPlayer;
};

class clSimpleResultSet : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clSimpleResultSet(int iId, const CUnknown00562C40 *po_Result);
    ~clSimpleResultSet();
    int               m_iId;
    CUnknown00562C40 *m_poResult;
};

class CUnknown00560D60 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00560D60(const char *szSetProc, const char *szGetProc);
    ~CUnknown00560D60();
    void FUN_00560E30(const char *szName, int iType, const char *szValue, int iSize);
    clAsyncDBQuery *FUN_00560E70(clBaseList *po_Bases, int iPlayer, const char *szPlayer, const char *p_cData);
    clAsyncDBQuery *FUN_00560EF0(clBaseList *po_Bases, int iPlayer, const char *szPlayer);
    clFieldList *m_poSet;
    clFieldList *m_poGet;
};

#endif
