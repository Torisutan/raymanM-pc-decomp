#ifndef NET_NETGAME_HPP
#define NET_NETGAME_HPP

#include <stddef.h>
#include <string.h>

void *__stdcall FUN_0049CB30(size_t uiSize);
void __stdcall FUN_0049CB70(void *p_vMem);

namespace ExtAlloc
{

class OverrideAllocOperators
{
public:
    ~OverrideAllocOperators() {}
    void *operator new(size_t uiSize) { return FUN_0049CB30(uiSize); }
    void operator delete(void *p_vMem) { FUN_0049CB70(p_vMem); }
};
}

class clSessionCallbacks
{
public:
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, int iUnknown6) = 0;
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, char *szUnknown2, int iUnknown3) = 0;
    virtual void fv_vUnknown3(int iUnknown0) = 0;
    virtual void fv_vUnknown4(int iUnknown0, char *szUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown5(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, char *szUnknown7, int iUnknown8, char *szUnknown9, char *szUnknown10) = 0;
    virtual void fv_vUnknown6(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown8(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown9(int iUnknown0, char *szUnknown1) = 0;
    virtual void fv_vUnknown10(int iUnknown0, char *szUnknown1, char *szUnknown2) = 0;
    virtual void fv_vUnknown11(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, char *szUnknown7, int iUnknown8, char *szUnknown9, char *szUnknown10, char *szUnknown11) = 0;
    virtual void fv_vUnknown12(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown13(char *szUnknown0, int iUnknown1, unsigned char ucUnknown2) = 0;
    virtual void fv_vUnknown14(char *szUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown15(int iUnknown0, char *szUnknown1) = 0;
    virtual void fv_vUnknown16(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, char *szUnknown6, int iUnknown7, char *szUnknown8, char *szUnknown9, int iUnknown10) = 0;
    virtual void fv_vUnknown17(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown18(int iUnknown0) = 0;
    virtual void fv_vUnknown19(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown20(int iUnknown0, char *szUnknown1, int iUnknown2, char *szUnknown3) = 0;
    virtual void fv_vUnknown21(char *szUnknown0, int iUnknown1, unsigned char ucUnknown2) = 0;
    virtual void fv_vUnknown22(int iUnknown0, unsigned char ucUnknown1) = 0;
    virtual void fv_vUnknown23(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown24(void) = 0;
    virtual void fv_vUnknown25(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown26(int iUnknown0, char *szUnknown1) = 0;
};

class clSessionCB : public virtual ExtAlloc::OverrideAllocOperators, public clSessionCallbacks
{
public:
    clSessionCB(void);
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, int iUnknown6);
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, char *szUnknown2, int iUnknown3);
    virtual void fv_vUnknown3(int iUnknown0);
    virtual void fv_vUnknown4(int iUnknown0, char *szUnknown1, int iUnknown2);
    virtual void fv_vUnknown5(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, char *szUnknown7, int iUnknown8, char *szUnknown9, char *szUnknown10);
    virtual void fv_vUnknown6(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown8(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown9(int iUnknown0, char *szUnknown1);
    virtual void fv_vUnknown10(int iUnknown0, char *szUnknown1, char *szUnknown2);
    virtual void fv_vUnknown11(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, char *szUnknown7, int iUnknown8, char *szUnknown9, char *szUnknown10, char *szUnknown11);
    virtual void fv_vUnknown12(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown13(char *szUnknown0, int iUnknown1, unsigned char ucUnknown2);
    virtual void fv_vUnknown14(char *szUnknown0, int iUnknown1);
    virtual void fv_vUnknown15(int iUnknown0, char *szUnknown1);
    virtual void fv_vUnknown16(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, char *szUnknown6, int iUnknown7, char *szUnknown8, char *szUnknown9, int iUnknown10);
    virtual void fv_vUnknown17(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown18(int iUnknown0);
    virtual void fv_vUnknown19(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown20(int iUnknown0, char *szUnknown1, int iUnknown2, char *szUnknown3);
    virtual void fv_vUnknown21(char *szUnknown0, int iUnknown1, unsigned char ucUnknown2);
    virtual void fv_vUnknown22(int iUnknown0, unsigned char ucUnknown1);
    virtual void fv_vUnknown23(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown24(void);
    virtual void fv_vUnknown25(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown26(int iUnknown0, char *szUnknown1);
    virtual ~clSessionCB();
    void FUN_004A6360(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    void FUN_004A6370(void (__stdcall *pf_vUnknown)(unsigned char, int, int, char *, char *, char *, int));
    void FUN_004A6380(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int));
    void FUN_004A6390(void (__stdcall *pf_vUnknown)(int));
    void FUN_004A63A0(void (__stdcall *pf_vUnknown)(int, char *, int));
    void FUN_004A63B0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *));
    void FUN_004A63C0(void (__stdcall *pf_vUnknown)(int, int));
    void FUN_004A63D0(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    void FUN_004A5EA0(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A5EB0(void (__stdcall *pf_vUnknown)(int, char *));
    void FUN_004A5EC0(void (__stdcall *pf_vUnknown)(int, char *, char *));
    void FUN_004A5ED0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
    void FUN_004A5EE0(void (__stdcall *pf_vUnknown)(int, int));
    void FUN_004A5EF0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
    void FUN_004A5F00(void (__stdcall *pf_vUnknown)(char *, int));
    void FUN_004A5F10(void (__stdcall *pf_vUnknown)(int, char *));
    void FUN_004A5F20(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int));
    void FUN_004A5F30(void (__stdcall *pf_vUnknown)(int, int));
    void FUN_004A5F40(void (__stdcall *pf_vUnknown)(int));
    void FUN_004A5F50(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    void FUN_004A5F60(void (__stdcall *pf_vUnknown)(int, char *, int, char *));
    void FUN_004A5F70(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
    void FUN_004A5F80(void (__stdcall *pf_vUnknown)(int, unsigned char));
    void FUN_004A5F90(void (__stdcall *pf_vUnknown)(int, int));
    void FUN_004A5FA0(void (__stdcall *pf_vUnknown)(void));

    void (__stdcall *m_pf_vUnknown0)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown1)(unsigned char, int, int, char *, char *, char *, int);
    void (__stdcall *m_pf_vUnknown2)(unsigned char, int, char *, int);
    void (__stdcall *m_pf_vUnknown3)(int);
    void (__stdcall *m_pf_vUnknown4)(int, char *, int);
    void (__stdcall *m_pf_vUnknown5)(char *, int, int, int, int, int, int, char *, int, char *, char *);
    void (__stdcall *m_pf_vUnknown6)(int, int);
    void (__stdcall *m_pf_vUnknown7)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown8)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown9)(int, char *);
    void (__stdcall *m_pf_vUnknown10)(int, char *, char *);
    void (__stdcall *m_pf_vUnknown11)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *);
    void (__stdcall *m_pf_vUnknown12)(int, int);
    void (__stdcall *m_pf_vUnknown13)(char *, int, unsigned char);
    void (__stdcall *m_pf_vUnknown14)(char *, int);
    void (__stdcall *m_pf_vUnknown15)(int, char *);
    void (__stdcall *m_pf_vUnknown16)(char *, int, int, int, int, int, char *, int, char *, char *, int);
    void (__stdcall *m_pf_vUnknown17)(int, int);
    void (__stdcall *m_pf_vUnknown18)(int);
    void (__stdcall *m_pf_vUnknown19)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown20)(int, char *, int, char *);
    void (__stdcall *m_pf_vUnknown21)(char *, int, unsigned char);
    void (__stdcall *m_pf_vUnknown22)(int, unsigned char);
    void (__stdcall *m_pf_vUnknown23)(int, int);
    void (__stdcall *m_pf_vUnknown24)(void);
    void (__stdcall *m_pf_vUnknown25)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown26)(int, char *);
};

class clFriendsCallbacks
{
public:
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown4(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown5(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8, int iUnknown9, int iUnknown10, int iUnknown11, int iUnknown12, int iUnknown13) = 0;
    virtual void fv_vUnknown6(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown7(int iUnknown0) = 0;
    virtual void fv_vUnknown8(int iUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown9(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown10(int iUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown11(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown12(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown13(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown14(int iUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4) = 0;
    virtual void fv_vUnknown15(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3) = 0;
    virtual void fv_vUnknown16(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4) = 0;
};

class clFriendsCB : public virtual ExtAlloc::OverrideAllocOperators, public clFriendsCallbacks
{
public:
    clFriendsCB(void);
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown4(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown5(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8, int iUnknown9, int iUnknown10, int iUnknown11, int iUnknown12, int iUnknown13);
    virtual void fv_vUnknown6(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown7(int iUnknown0);
    virtual void fv_vUnknown8(int iUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown9(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown10(int iUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown11(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown12(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown13(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown14(int iUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4);
    virtual void fv_vUnknown15(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3);
    virtual void fv_vUnknown16(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4);
    virtual ~clFriendsCB();

    void (__stdcall *m_pf_vUnknown0)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown1)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown2)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown3)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown4)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown5)(unsigned char, int, int, int, int, int, int, int, int, int, int, int, int, int);
    void (__stdcall *m_pf_vUnknown6)(int, int);
    void (__stdcall *m_pf_vUnknown7)(int);
    void (__stdcall *m_pf_vUnknown8)(int, int, int);
    void (__stdcall *m_pf_vUnknown9)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown10)(int, int, int);
    void (__stdcall *m_pf_vUnknown11)(unsigned char, int, int);
    void (__stdcall *m_pf_vUnknown12)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown13)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown14)(int, int, int, int, int);
    void (__stdcall *m_pf_vUnknown15)(unsigned char, int, int, int);
    void (__stdcall *m_pf_vUnknown16)(unsigned char, int, int, int, int);
};

class clLoginCallbacks
{
public:
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8) = 0;
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, unsigned char ucUnknown2, int iUnknown3) = 0;
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown4(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown5(void) = 0;
    virtual void fv_vUnknown6(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1) = 0;
};

class clLoginCB : public virtual ExtAlloc::OverrideAllocOperators, public clLoginCallbacks
{
public:
    clLoginCB(void);
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8);
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, unsigned char ucUnknown2, int iUnknown3);
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown4(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown5(void);
    virtual void fv_vUnknown6(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1);
    virtual ~clLoginCB();
    void FUN_004A6360(void (__stdcall *pf_vUnknown)(unsigned char, int, int, int, int, int, int, int, int));
    void FUN_004A6370(void (__stdcall *pf_vUnknown)(unsigned char, int, unsigned char, int));
    void FUN_004A6380(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A6390(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A63A0(void (__stdcall *pf_vUnknown)(int, int));
    void FUN_004A63B0(void (__stdcall *pf_vUnknown)(void));
    void FUN_004A63C0(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A63D0(void (__stdcall *pf_vUnknown)(unsigned char, int));

    void (__stdcall *m_pf_vUnknown0)(unsigned char, int, int, int, int, int, int, int, int);
    void (__stdcall *m_pf_vUnknown1)(unsigned char, int, unsigned char, int);
    void (__stdcall *m_pf_vUnknown2)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown3)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown4)(int, int);
    void (__stdcall *m_pf_vUnknown5)(void);
    void (__stdcall *m_pf_vUnknown6)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown7)(unsigned char, int);
};

class clData : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clData(int iType) { m_iType = iType; }
    virtual ~clData() {}
    int m_iType;
};

class clDataStr : public clData
{
public:
    clDataStr(const char *szText);
    virtual ~clDataStr();
    char *m_szText;
};

class clDataBin : public clData
{
public:
    clDataBin(const char *p_cData, int iSize);
    virtual ~clDataBin();
    virtual void fv_vUnknown1(int iUnknown);
    virtual void fv_vUnknown2(void);
    virtual void fv_vUnknown3(char *szText);
    virtual void fv_vUnknown4(void);
    virtual int  fv_iGetSize(void);
};

class clDataList : public clData
{
public:
    clDataList(void);
    virtual ~clDataList();
    bool FUN_00558140(clDataList *po_List, int iIndex);
    bool FUN_005582D0(char *szText, int iIndex, int iSize);
    bool FUN_00558740(void *p_vValue, int iSize, int iIndex);
    bool FUN_00558990(clDataStr **p_po_Text, int iIndex);
    bool FUN_005589D0(clDataBin **p_po_Data, int iIndex);
};

class CUnknown00565210 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    ~CUnknown00565210();
    unsigned char m_ucType;
    clDataList   *m_poData;
};

class CMsgQueue : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CMsgQueue(void);
    virtual ~CMsgQueue();
    void FUN_005651B0(CUnknown00565210 *po_Message);
    CUnknown00565210 *FUN_00564D90(unsigned char ucType);
    unsigned char FUN_00564FD0(void);
    void *m_p_vUnknown8;
    void *m_p_vUnknownC;
    void *m_p_vUnknown10;
};

class CUnknown00598E04 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00598E04(void);
    ~CUnknown00598E04();
    bool FUN_005653C0(const char *szAddress, unsigned short uwPort, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5);
    bool FUN_00565490(void);
    bool FUN_005654C0(void);
    bool FUN_005654E0(unsigned char ucType, int iUnknown1, clDataList *po_Data);
    CUnknown00565210 *FUN_00565580(void);
    void *m_poUnknown4;
    int   m_iUnknown8;
    int   m_iUnknownC;
    char  m_a132_cAddress[132];
    int   m_iPort;
};

class CUnknown00595900 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00595900(void);
    ~CUnknown00595900();
    void FUN_004A9EB0(unsigned char ucType);
    void FUN_004A9EF0(char *szDest, const char *szSource);
    bool FUN_004AA0D0(CUnknown00598E04 *po_Connection, CMsgQueue *po_Queue);
    bool FUN_004AA0F0(const char *szAddress, int iPort);
    bool FUN_004AA120(void);
    bool FUN_004AA140(char *szUnknown0, char *szUnknown1, char *szUnknown2);
    bool FUN_004AA260(char *szName);
    bool FUN_004AA360(void);
    bool FUN_004A9020(void (__stdcall *pf_vUnknown)(unsigned char, int, int, int, int, int, int, int, int));
    bool FUN_004AA450(void (__stdcall *pf_vUnknown)(unsigned char, int, unsigned char, int));
    bool FUN_004A9040(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A9060(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004AA4B0(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004AA4D0(void (__stdcall *pf_vUnknown)(void));
    bool FUN_004AA470(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004AA490(void (__stdcall *pf_vUnknown)(unsigned char, int));
    CUnknown00565210 *m_poMessage;
    CUnknown00598E04 *m_poConnection;
    CMsgQueue        *m_poQueue;
    clLoginCB        *m_poCallbacks;
    bool              m_bUnknown14;
};

class CUnknown005958F8 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005958F8(void);
    ~CUnknown005958F8();
    CUnknown00565210 *m_poMessage;
    CUnknown00598E04 *m_poConnection;
    CMsgQueue        *m_poQueue;
    clFriendsCB      *m_poCallbacks;
    bool              m_bUnknown14;
};

class CArenaConnectionList : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~CArenaConnectionList();
    bool FUN_004AB580(int iUnknown0, int iUnknown1, char *szUnknown2, char *szUnknown3);
    bool FUN_004AB9B0(int iUnknown);
    bool FUN_004ABA90(void);
    CUnknown00565210 *FUN_004AC350(void);
    bool FUN_004AC5E0(int iUnknown);
    bool FUN_004AC850(int iUnknown);
};

class CUnknown005958F0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005958F0(void);
    ~CUnknown005958F0();
    void FUN_004A6770(unsigned char ucType);
    bool FUN_004A67B0(unsigned char ucType, unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004A6970(clDataList *po_Data, char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10);
    void FUN_004A9EF0(char *szDest, const char *szSource);
    bool FUN_004A6AE0(CUnknown00598E04 *po_Connection, CMsgQueue *po_Queue, char *szName);
    bool FUN_004A6C30(void);
    bool FUN_004A6D20(void);
    CUnknown00565210 *FUN_004A6D30(void);
    bool FUN_004A6D40(void);
    bool FUN_004A6EF0(void);
    bool FUN_004A6F00(void);
    bool FUN_004A7010(char *szUnknown);
    bool FUN_004A78A0(int *p_iUnknown0, char *szUnknown1, int *p_iUnknown2);
    bool FUN_004A9020(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    bool FUN_004A9040(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int));
    bool FUN_004A9060(void (__stdcall *pf_vUnknown)(int));
    bool FUN_004A9080(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A90A0(void (__stdcall *pf_vUnknown)(int, char *));
    bool FUN_004A90C0(void (__stdcall *pf_vUnknown)(int, char *, char *));
    bool FUN_004A90E0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
    bool FUN_004A9100(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A9120(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
    bool FUN_004A9140(void (__stdcall *pf_vUnknown)(char *, int));
    bool FUN_004A9160(void (__stdcall *pf_vUnknown)(int, char *));
    bool FUN_004A9180(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int));
    bool FUN_004A91A0(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A91C0(void (__stdcall *pf_vUnknown)(int));
    bool FUN_004A91E0(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    bool FUN_004A9200(void (__stdcall *pf_vUnknown)(int, char *, int, char *));
    bool FUN_004A9220(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
    bool FUN_004A9240(void (__stdcall *pf_vUnknown)(int, unsigned char));
    bool FUN_004A9260(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A9280(void (__stdcall *pf_vUnknown)(void));
    bool FUN_004AA4B0(void (__stdcall *pf_vUnknown)(int, char *, int));
    bool FUN_004AA4D0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *));
    bool FUN_004AA470(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004AA490(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    bool FUN_004A7140(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2);
    bool FUN_004A72D0(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, int *p_iUnknown6);
    bool FUN_004A75B0(unsigned char *p_ucUnknown0, int *p_iUnknown1, char *szUnknown2, int *p_iUnknown3);
    bool FUN_004A7840(int *p_iUnknown0);
    bool FUN_004A7940(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10);
    bool FUN_004A79B0(int *p_iUnknown0, int *p_iUnknown1);
    bool FUN_004A7C80(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2);
    bool FUN_004A8060(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004A8090(int *p_iUnknown0, char *szUnknown1);
    bool FUN_004A8110(int *p_iUnknown0, char *szUnknown1, char *szUnknown2);
    bool FUN_004A81C0(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10, char *szUnknown11);
    bool FUN_004A8280(int *p_iUnknown0, int *p_iUnknown1);
    bool FUN_004A8430(char *szUnknown0, int *p_iUnknown1, unsigned char *p_ucUnknown2);
    bool FUN_004A84E0(char *szUnknown0, int *p_iUnknown1);
    bool FUN_004A8550(int *p_iUnknown0, char *szUnknown1);
    bool FUN_004A87E0(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, char *szUnknown6, int *p_iUnknown7, char *szUnknown8, char *szUnknown9, int *p_iUnknown10);
    bool FUN_004A89A0(int *p_iUnknown0, int *p_iUnknown1);
    bool FUN_004A8A00(int *p_iUnknown0);
    bool FUN_004A8A40(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2);
    bool FUN_004A8BE0(int *p_iUnknown0, char *szUnknown1, int *p_iUnknown2, char *szUnknown3);
    bool FUN_004A8CD0(char *szUnknown0, int *p_iUnknown1, unsigned char *p_ucUnknown2);
    bool FUN_004A8D60(int *p_iUnknown0, unsigned char *p_ucUnknown1);
    bool FUN_004A8DC0(int *p_iUnknown0, int *p_iUnknown1);
    bool FUN_004A8E20(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2);
    bool FUN_004A8FC0(int *p_iUnknown0, char *szUnknown1);
    bool FUN_004A92A0(void);
    bool FUN_004A92F0(void);
    bool FUN_004A9370(void);
    bool FUN_004A93C0(void);
    bool FUN_004A9460(void);
    bool FUN_004A9500(void);
    bool FUN_004A9540(void);
    bool FUN_004A9590(void);
    bool FUN_004A95D0(void);
    bool FUN_004A9610(void);
    bool FUN_004A9660(void);
    bool FUN_004A9710(void);
    bool FUN_004A9750(void);
    bool FUN_004A97A0(void);
    bool FUN_004A97E0(void);
    bool FUN_004A9820(void);
    bool FUN_004A98D0(void);
    bool FUN_004A9910(void);
    bool FUN_004A9940(void);
    bool FUN_004A9990(void);
    bool FUN_004A99F0(void);
    bool FUN_004A9A40(void);
    bool FUN_004A9A80(void);
    bool FUN_004A9AD0(void);
    bool FUN_004A9B20(void);
    bool FUN_004A93F0(void);
    bool FUN_004A9AC0(void);
    CUnknown00565210     *m_poMessage;
    CUnknown00598E04     *m_poConnection;
    CArenaConnectionList *m_poArena;
    clSessionCB          *m_poCallbacks;
    bool                  m_bUnknown14;
    CMsgQueue            *m_poQueue;
    int                   m_a5_iUnknown1C[5];
};

class CUnknown00595908 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00595908(void) throw();
    ~CUnknown00595908();
    int FUN_004A4540(void);
    int FUN_004A47D0(void);
    bool FUN_004A4950(void);
    bool FUN_004A4AC0(const char *szAddress, int iPort);
    bool FUN_004A4B50(void);
    bool FUN_004A4B60(char *szUnknown0, char *szUnknown1, char *szUnknown2);
    bool FUN_004A4B70(char *szName);
    bool FUN_004A4BA0(void);
    bool FUN_004A4BB0(void (__stdcall *pf_vUnknown)(unsigned char, int, int, int, int, int, int, int, int));
    bool FUN_004A4BD0(void (__stdcall *pf_vUnknown)(unsigned char, int, unsigned char, int));
    bool FUN_004A4BF0(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A4C10(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A4C30(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A4C50(void (__stdcall *pf_vUnknown)(void));
    bool FUN_004A4C70(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A4C90(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A4CB0(void);
    bool FUN_004A4F60(void);
    bool FUN_004A4F90(void);
    bool FUN_004A4FA0(char *szUnknown);
    bool FUN_004A4FB0(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    bool FUN_004A4FC0(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int));
    bool FUN_004A4FD0(void (__stdcall *pf_vUnknown)(int));
    bool FUN_004A4FE0(void (__stdcall *pf_vUnknown)(int, char *, int));
    bool FUN_004A4FF0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *));
    bool FUN_004A5000(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A5010(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    bool FUN_004A5020(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A5030(void (__stdcall *pf_vUnknown)(int, char *));
    bool FUN_004A5040(void (__stdcall *pf_vUnknown)(int, char *, char *));
    bool FUN_004A5050(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
    bool FUN_004A5060(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A5070(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
    bool FUN_004A5080(void (__stdcall *pf_vUnknown)(char *, int));
    bool FUN_004A5090(void (__stdcall *pf_vUnknown)(int, char *));
    bool FUN_004A50A0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int));
    bool FUN_004A50B0(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A50C0(void (__stdcall *pf_vUnknown)(int));
    bool FUN_004A50D0(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
    bool FUN_004A50E0(void (__stdcall *pf_vUnknown)(int, char *, int, char *));
    bool FUN_004A50F0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
    bool FUN_004A5100(void (__stdcall *pf_vUnknown)(int, unsigned char));
    bool FUN_004A5110(void (__stdcall *pf_vUnknown)(int, int));
    bool FUN_004A5120(void (__stdcall *pf_vUnknown)(void));
    CUnknown00598E04 *m_poConnection;
    char              m_a16_cName[16];
    bool              m_bUnknown18;
    CUnknown00565210 *m_poMessage;
    CMsgQueue        *m_poUnknown20;
    CMsgQueue        *m_poLoginQueue;
    CUnknown00595900 *m_poLogin;
    CMsgQueue         m_oFriendsQueue;
    CUnknown005958F8 *m_poFriends;
    CMsgQueue         m_oSessionQueue;
    CUnknown005958F0 *m_poSession;
};

bool __stdcall FUN_004A3E60(char *szText);
bool __stdcall FUN_004A3EB0(void);
bool __stdcall FUN_004A3EE0(void);
bool __stdcall FUN_004A3EF0(const char *szAddress, unsigned short uwPort);
bool __stdcall FUN_004A3F10(void);
bool __stdcall FUN_004A3F20(char *szUnknown0, char *szUnknown1, char *szUnknown2);
bool __stdcall FUN_004A3F30(char *szName);
bool __stdcall FUN_004A3F40(void);
bool __stdcall FUN_004A3F50(void (__stdcall *pf_vUnknown)(unsigned char, int, int, int, int, int, int, int, int));
bool __stdcall FUN_004A3F60(void (__stdcall *pf_vUnknown)(unsigned char, int, unsigned char, int));
bool __stdcall FUN_004A3F70(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3F80(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3F90(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A3FA0(void (__stdcall *pf_vUnknown)(void));
bool __stdcall FUN_004A3FB0(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3FC0(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3FD0(void);
bool __stdcall FUN_004A3FE0(void);
bool __stdcall FUN_004A3FF0(void);
bool __stdcall FUN_004A4000(char *szUnknown);
bool __stdcall FUN_004A4010(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
bool __stdcall FUN_004A4020(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int));
bool __stdcall FUN_004A4030(void (__stdcall *pf_vUnknown)(int));
bool __stdcall FUN_004A4040(void (__stdcall *pf_vUnknown)(int, char *, int));
bool __stdcall FUN_004A4050(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *));
bool __stdcall FUN_004A4060(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A4070(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
bool __stdcall FUN_004A4080(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A4090(void (__stdcall *pf_vUnknown)(int, char *));
bool __stdcall FUN_004A40A0(void (__stdcall *pf_vUnknown)(int, char *, char *));
bool __stdcall FUN_004A40B0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
bool __stdcall FUN_004A40C0(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A40D0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
bool __stdcall FUN_004A40E0(void (__stdcall *pf_vUnknown)(char *, int));
bool __stdcall FUN_004A40F0(void (__stdcall *pf_vUnknown)(int, char *));
bool __stdcall FUN_004A4100(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int));
bool __stdcall FUN_004A4110(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A4120(void (__stdcall *pf_vUnknown)(int));
bool __stdcall FUN_004A4130(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
bool __stdcall FUN_004A4140(void (__stdcall *pf_vUnknown)(int, char *, int, char *));
bool __stdcall FUN_004A4150(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
bool __stdcall FUN_004A4160(void (__stdcall *pf_vUnknown)(int, unsigned char));
bool __stdcall FUN_004A4170(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A4180(void (__stdcall *pf_vUnknown)(void));
void __stdcall FUN_004A4190(void);
bool __stdcall FUN_004A41C0(void);

#endif
