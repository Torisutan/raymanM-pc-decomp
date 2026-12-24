#ifndef NET_NETGAME_HPP
#define NET_NETGAME_HPP

#include <winsock2.h>
#include <stdio.h>
#include "NET/netgamestl.hpp"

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
    virtual void fv_vUnknown0(unsigned char ucUnknown0, char *szUnknown1, char *szUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, char *szUnknown6, char *szUnknown7, int iUnknown8) = 0;
    virtual void fv_vUnknown1(unsigned char ucUnknown0, char *szUnknown1, unsigned char ucUnknown2, int iUnknown3) = 0;
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown4(int iUnknown0, char *szUnknown1) = 0;
    virtual void fv_vUnknown5(void) = 0;
    virtual void fv_vUnknown6(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1) = 0;
};

class clLoginCB : public virtual ExtAlloc::OverrideAllocOperators, public clLoginCallbacks
{
public:
    clLoginCB(void);
    virtual void fv_vUnknown0(unsigned char ucUnknown0, char *szUnknown1, char *szUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, char *szUnknown6, char *szUnknown7, int iUnknown8);
    virtual void fv_vUnknown1(unsigned char ucUnknown0, char *szUnknown1, unsigned char ucUnknown2, int iUnknown3);
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown4(int iUnknown0, char *szUnknown1);
    virtual void fv_vUnknown5(void);
    virtual void fv_vUnknown6(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1);
    virtual ~clLoginCB();
    void FUN_004A6360(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
    void FUN_004A6370(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned char, int));
    void FUN_004A6380(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A6390(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A63A0(void (__stdcall *pf_vUnknown)(int, char *));
    void FUN_004A63B0(void (__stdcall *pf_vUnknown)(void));
    void FUN_004A63C0(void (__stdcall *pf_vUnknown)(unsigned char, int));
    void FUN_004A63D0(void (__stdcall *pf_vUnknown)(unsigned char, int));

    void (__stdcall *m_pf_vUnknown0)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int);
    void (__stdcall *m_pf_vUnknown1)(unsigned char, char *, unsigned char, int);
    void (__stdcall *m_pf_vUnknown2)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown3)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown4)(int, char *);
    void (__stdcall *m_pf_vUnknown5)(void);
    void (__stdcall *m_pf_vUnknown6)(unsigned char, int);
    void (__stdcall *m_pf_vUnknown7)(unsigned char, int);
};

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > tString;
typedef _STL::vector<char, ExtAlloc::Allocator<char> > tBytes;

class clData : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    enum
    {
        C_iText = 1,
        C_iBytes,
        C_iList,
        C_iLong
    };
    clData(int iType) : m_iType(iType) {}
    virtual ~clData() {}
    virtual void fv_vPrintLong(_STL::ostream &r_oStream, int iIndent) = 0;
    virtual void fv_vPrintAll(_STL::ostream &r_oStream, int iIndent) { fv_vPrintLong(r_oStream, iIndent); }
    virtual void fv_vPrintShort(_STL::ostream &r_oStream) = 0;
    virtual void fv_vPrint(void) = 0;
    virtual int  fv_iGetSize(void) = 0;
    int m_iType;
};

class clDataStr;
_STL::ostream &operator<<(_STL::ostream &r_oStream, const clDataStr &r_oText);

class clDataStr : public clData, public tString
{
public:
    clDataStr(const char *szText = "") : clData(C_iText), tString(szText) {}
    clDataStr(const clDataStr *po_Text) : clData(C_iText) { append(*(const tString *)po_Text); }
    virtual ~clDataStr() {}
    clDataStr &operator=(const char *szText)
    {
        *(tString *)this = szText;
        return *this;
    }
    void fn_vSet(const tString &r_oText)
    {
        if (this != &r_oText)
            *(tString *)this = r_oText;
    }
    virtual void fv_vPrintLong(_STL::ostream &r_oStream, int iIndent);
    virtual void fv_vPrintShort(_STL::ostream &r_oStream) { r_oStream << '"' << *this << "\" "; }
    virtual void fv_vPrint(void) { printf("\"%s\" ", c_str()); }
    virtual int  fv_iGetSize(void) { return size(); }
};

class clDataBin : public clData, public ExtAlloc::vector<char>
{
public:
    clDataBin(void) : clData(C_iBytes) {}
    clDataBin(const clDataBin *po_Data) : clData(C_iBytes) { insert(begin(), po_Data->begin(), po_Data->end()); }
    virtual ~clDataBin() {}
    virtual void fv_vPrintLong(_STL::ostream &r_oStream, int iIndent);
    virtual void fv_vPrintShort(_STL::ostream &r_oStream);
    virtual void fv_vPrint(void);
    virtual int  fv_iGetSize(void) { return size(); }
    virtual void fv_vSet(const char *p_cData, int iSize);
    virtual void clear(void) { erase(begin(), end()); }
    void FUN_00556B00(const tBytes &r_oData);
};

class clDataLong : public clData
{
public:
    clDataLong(void) : clData(C_iLong) {}
    clDataLong(const clDataLong *po_Long) : clData(C_iLong)
    {
        m_lValue = po_Long->m_lValue;
        m_ulNetValue = po_Long->m_ulNetValue;
    }
    virtual ~clDataLong() {}
    void fn_vSetNet(unsigned long ulNetValue)
    {
        m_lValue = ntohl(ulNetValue);
        m_ulNetValue = ulNetValue;
    }
    virtual void fv_vPrintLong(_STL::ostream &r_oStream, int iIndent);
    virtual void fv_vPrintShort(_STL::ostream &r_oStream) { r_oStream << " L" << m_lValue << " "; }
    virtual void fv_vPrint(void) { printf(" L%d ", m_lValue); }
    virtual int  fv_iGetSize(void) { return sizeof(m_lValue); }
    unsigned long m_ulNetValue;
    long          m_lValue;
};

class clDataList : public clData, public clPointerList<clData *>
{
public:
    clDataList(void) : clData(C_iList) {}
    clDataList(const clDataList *po_List);
    virtual ~clDataList() {}
    virtual void fv_vPrintLong(_STL::ostream &r_oStream, int iIndent);
    virtual void fv_vPrintAll(_STL::ostream &r_oStream, int iIndent);
    virtual void fv_vPrintShort(_STL::ostream &r_oStream);
    virtual void fv_vPrint(void);
    virtual int  fv_iGetSize(void);
    virtual int  fv_iGetNbElements(void);
    void fn_vRemoveFirstInlined(void) { pop_front(); }
    void FUN_00557410(const clDataList *po_List);
    void FUN_00557C50(const char *szText);
    void FUN_00557DB0(const void *p_vData, int iSize);
    void FUN_00557E90(clDataList *po_List);
    void FUN_00557F70(const int &r_iValue);
    bool FUN_00557FB0(clDataStr *po_Text, unsigned int uiIndex);
    bool FUN_005580B0(clDataBin *po_Data, unsigned int uiIndex);
    bool FUN_00558140(clDataList *po_List, unsigned int uiIndex);
    bool FUN_005581C0(char *szText, int iIndex);
    bool FUN_005582D0(char *szText, int iIndex, int iSize);
    bool FUN_00558410(int *p_iValue, int iIndex);
    bool FUN_00558520(short *p_wValue, int iIndex);
    bool FUN_00558630(char *p_cValue, int iIndex);
    bool FUN_00558740(void *p_vValue, int iSize, int iIndex);
    bool FUN_00558830(void *p_vValue, int iIndex, unsigned int uiSize);
    clData *FUN_00558950(unsigned int uiIndex);
    bool FUN_00558990(clDataStr **p_po_Text, int iIndex);
    bool FUN_005589D0(clDataBin **p_po_Data, int iIndex);
};

class clDataSerialize : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDataSerialize(void) : m_cOpen('['), m_cClose(']'), m_cText('s'), m_cLong('L'), m_cBytes('b') {}
    virtual ~clDataSerialize() {}
    bool FUN_00558A10(const clDataBin *po_Source, clDataList *po_List);
    bool FUN_00558AD0(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool FUN_00558C70(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool FUN_00558E20(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool FUN_00558ED0(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool FUN_00559020(clDataList *po_List, clDataBin *po_Dest);
    bool FUN_00559050(clDataList *po_List, clDataBin *po_Dest);
    bool FUN_00559150(const clDataStr *po_Text, clDataBin *po_Dest);
    bool FUN_00559230(const clDataLong *po_Long, clDataBin *po_Dest);
    bool FUN_00559370(const clDataBin *po_Data, clDataBin *po_Dest);
    char m_cOpen;
    char m_cClose;
    char m_cText;
    char m_cLong;
    char m_cBytes;
};

class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CCurMessage(unsigned char ucType, const clDataList *po_Data);
    CCurMessage(const CCurMessage &r_oMessage);
    ~CCurMessage();
    unsigned char m_ucType;
    clDataList   *m_poData;
    int           m_iUnknownC;
    int           m_iUnknown10;
    int           m_iUnknown14;
};

class CMsgQueue : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CMsgQueue(void);
    virtual ~CMsgQueue();
    void FUN_005651B0(CCurMessage *po_Message);
    CCurMessage *FUN_00564D90(unsigned char ucType);
    unsigned char FUN_00564FD0(void);
    ExtAlloc::list<CCurMessage *> m_oMessages;
    HANDLE                        m_hMutex;
};

class clMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~clMessage() {}
    virtual char *fv_p_cUnknown1(int *p_iSize) { return NULL; }
    virtual void  fv_vUnknown2(_STL::ostream &r_oStream) {}
    virtual void  fv_vUnknown3(void) {}
    unsigned char m_ucUnknown8;
    unsigned char m_ucType;
    unsigned char m_ucUnknownA;
};

class clGSMessage : public clMessage
{
public:
    clGSMessage(unsigned char ucType, unsigned char ucUnknownA, unsigned char ucUnknownC, unsigned char ucUnknownD, const clDataList *po_Data);
    virtual ~clGSMessage();
    virtual char *fv_p_cUnknown1(int *p_iSize);
    virtual void  fv_vUnknown2(_STL::ostream &r_oStream);
    virtual void  fv_vUnknown3(void);
    void FUN_00570680(unsigned short uwType, char *szName);
    void FUN_00570A70(unsigned char ucType, char *szName);
    unsigned char m_ucUnknownC;
    unsigned char m_ucUnknownD;
    clDataList   *m_poData;
};

class clGameMessage : public clMessage
{
public:
    clGameMessage(short wSender, unsigned char ucType, unsigned char ucUnknownA, const char *p_cData, int iSize);
    clGameMessage(const clGameMessage &r_oMessage);
    virtual ~clGameMessage();
    virtual char *fv_p_cUnknown1(int *p_iSize);
    virtual void  fv_vUnknown2(_STL::ostream &r_oStream);
    virtual void  fv_vUnknown3(void);
    void FUN_005723D0(unsigned char ucType, char *szName);
    void FUN_00572490(char *szName);
    unsigned char *m_p_ucData;
    int            m_iSize;
    short          m_wSender;
};

class CUnknown0056DC80;
class clTCPClient;

class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clConnectElem(int iFlags, int iUnknown4, unsigned char ucUnknown8, unsigned char ucUnknown9, int iUnknownC);
    clConnectElem(int iFlags, clTCPClient *po_Client, CUnknown0056DC80 *po_Parent, int iUnknown4, unsigned char ucUnknown8, unsigned char ucUnknown9, int iUnknownC, int iIdOffset);
    ~clConnectElem();
    bool FUN_0056CCA0(const char *szAddress, unsigned short uwPort);
    bool FUN_0056CCF0(void);
    bool FUN_0056CD00(void);
    bool FUN_0056CDA0(void);
    bool FUN_0056CDC0(unsigned char ucType, unsigned char ucUnknownC, unsigned char ucUnknownD, const clDataList *po_Data);
    bool FUN_0056CE50(clMessage *po_Message);
    bool FUN_0056CE70(unsigned char ucType, short wSender, unsigned char ucUnknownA, const char *p_cData, int iSize);
    bool FUN_0056CF50(clGameMessage *po_Message);
    clMessage *FUN_0056D0B0(void);
    clMessage *FUN_0056D0C0(void);
    clMessage *FUN_0056D110(unsigned char *p_ucUnknown);
    void FUN_0056D140(int iUnknown30, int iUnknown2C);
    int                            m_iUnknown4;
    unsigned char                  m_ucUnknown8;
    unsigned char                  m_ucUnknown9;
    int                            m_iUnknownC;
    CUnknown0056DC80              *m_poSocket;
    CUnknown0056DC80              *m_poParent;
    int                            m_iFlags;
    int                            m_iUnknown1C;
    clPointerList<clGameMessage *> m_oMessages;
    int                            m_iUnknown2C;
    int                            m_iUnknown30;
    int                            m_iUnknown34;
    int                            m_iUnknown38;
    int                            m_iUnknown3C;
    int                            m_a20_iUnknown40[20];
    int                            m_iUnknown90;
    char                           m_a132_cAddress[132];
    unsigned long                  m_ulAddress;
    int                            m_iPort;
    int                            m_iId;
};

class CConnection : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CConnection(void);
    ~CConnection();
    bool FUN_005653C0(const char *szAddress, unsigned short uwPort, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5);
    bool FUN_00565490(void);
    bool FUN_005654C0(void);
    bool FUN_005654E0(unsigned char ucType, unsigned char ucUnknown1, clDataList *po_Data);
    CCurMessage *FUN_00565580(void);
    clConnectElem *m_poUnknown4;
    int               m_iUnknown8;
    int               m_iUnknownC;
    char              m_a132_cAddress[132];
    int               m_iPort;
};

class clResult
{
public:
    virtual ~clResult();
};

class clPlayerResult : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    ~clPlayerResult();
    int                               m_iUnknown4;
    clPointerMap<tString, clResult *> m_oResults;
    clData                           *m_poUnknown1C;
};

class clGameResult : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    ~clGameResult() { delete m_poUnknown1C; }
    int                                     m_iUnknown4;
    clPointerMap<tString, clPlayerResult *> m_oPlayers;
    clData                                 *m_poUnknown1C;
};

class CUnknown00595900 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00595900(void) : m_poMessage(NULL), m_poConnection(NULL), m_poQueue(NULL)
    {
        m_poCallbacks = new clLoginCB;
        m_bUnknown14 = false;
    }
    ~CUnknown00595900();
    void FUN_004A9EB0(unsigned char ucType);
    void FUN_004A9EF0(char *szDest, const char *szSource);
    bool FUN_004AA0D0(CConnection *po_Connection, CMsgQueue *po_Queue);
    bool FUN_004AA0F0(const char *szAddress, int iPort);
    bool FUN_004AA120(void);
    bool FUN_004AA140(char *szUnknown0, char *szUnknown1, char *szUnknown2);
    bool FUN_004AA260(char *szName);
    bool FUN_004AA360(void);
    bool FUN_004A9F10(unsigned char ucType, unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004AA4F0(void);
    bool FUN_004AA590(void);
    bool FUN_004AA5F0(void);
    bool FUN_004AA630(void);
    bool FUN_004AA670(void);
    bool FUN_004AA6C0(void);
    bool FUN_004AA700(void);
    bool FUN_004AA740(void);
    bool FUN_004AA750(unsigned char *p_ucUnknown0, char *szUnknown1, char *szUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, char *szUnknown6, char *szUnknown7, int *p_iUnknown8);
    bool FUN_004AA990(unsigned char *p_ucUnknown0, char *szUnknown1, int *p_iUnknown2, int *p_iUnknown3);
    bool FUN_004AABB0(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004AABE0(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004AAC10(int *p_iUnknown0, char *szUnknown1);
    bool FUN_004AAC90(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004AACC0(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004A9020(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
    bool FUN_004AA450(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned char, int));
    bool FUN_004A9040(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A9060(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004AA4B0(void (__stdcall *pf_vUnknown)(int, char *));
    bool FUN_004AA4D0(void (__stdcall *pf_vUnknown)(void));
    bool FUN_004AA470(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004AA490(void (__stdcall *pf_vUnknown)(unsigned char, int));
    CCurMessage *m_poMessage;
    CConnection *m_poConnection;
    CMsgQueue        *m_poQueue;
    clLoginCB        *m_poCallbacks;
    bool              m_bUnknown14;
};

class CUnknown005958F8 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005958F8(void) : m_poMessage(NULL), m_poConnection(NULL)
    {
        m_poCallbacks = new clFriendsCB;
        m_bUnknown14 = false;
    }
    ~CUnknown005958F8()
    {
        delete m_poMessage;
        if (!m_bUnknown14)
            delete m_poCallbacks;
    }
    CCurMessage *m_poMessage;
    CConnection *m_poConnection;
    CMsgQueue        *m_poQueue;
    clFriendsCB      *m_poCallbacks;
    bool              m_bUnknown14;
};

class CConnectionList : public clPointerList<CConnection *>
{
public:
    CConnectionList(void);
    virtual ~CConnectionList();
    bool FUN_00565840(char *szAddress, unsigned short uwPort, int iUnknown2, int iUnknown3, int iId, int iUnknown5);
    bool FUN_00565910(int iId);
    int  FUN_00565960(void);
    bool FUN_00565990(int iId, unsigned char ucType, unsigned char ucUnknown2, clDataList *po_Data);
    CCurMessage *FUN_005659C0(void);
    CConnection *FUN_00565AC0(int iId);
    clPointerList<CCurMessage *> m_oMessages;
    char                         m_a132_cName[132];
};

struct CUnknown004AC200
{
    int           m_iUnknown0;
    unsigned char m_ucUnknown4;
    unsigned char m_ucUnknown5;
    clDataList   *m_poData;
    bool          m_bUnknownC;
};

class CUnknown00595B80 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00595B80(int iUnknown4, bool bUnknown8) : m_iUnknown4(iUnknown4), m_bUnknown8(bUnknown8) {}
    int  m_iUnknown4;
    bool m_bUnknown8;
};

struct CUnknown004AB8E0
{
    char                     m_a33_cUnknown0[33];
    char                     m_a129_cUnknown21[129];
    short                    m_wUnknownA2;
    int                      m_iUnknownA4;
    unsigned char            m_ucUnknownA8;
    ExtAlloc::list<int>      m_oUnknownAC;
    ExtAlloc::set<int>       m_oUnknownB4;
    long                     m_lUnknownC4;
};

class CServerPingEx : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CServerPingEx(void);
    virtual ~CServerPingEx();
    static void FUN_00565D60(void);
    int FUN_00565D80(unsigned long ulAddress, unsigned long ulTimeout, HANDLE hStop);
};

class CUnknown00565ED0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00565ED0(void);
    ~CUnknown00565ED0();
    bool FUN_00565F50(void);
    bool FUN_00565FB0(void);
    bool FUN_00565FF0(const char *szAddress, int *p_iResult);
    bool FUN_00566050(const char *szAddress);
    bool FUN_00566090(int iResult);
    bool FUN_005660D0(void);
    bool          m_bStarted;
    HANDLE        m_hMutex;
    HANDLE        m_hStop;
    HANDLE        m_hStopped;
    int          *m_p_iResult;
    unsigned long m_ulAddress;
    HANDLE        m_hThread;
};

class CUnknown005663E0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005663E0(int iNb, const char *szAddress, const char *szName, int iId);
    ~CUnknown005663E0();
    bool FUN_005663E0(void);
    tString           m_oName;
    int               m_iId;
    tString           m_oAddress;
    int               m_iUnknown20;
    int               m_iCurrent;
    int               m_iNb;
    int              *m_p_iResults;
    CUnknown00565ED0 *m_p_oThreads;
};

class CUnknown00566430 : public ExtAlloc::map<tString, CUnknown005663E0 *>
{
public:
    CUnknown00566430(void);
    ~CUnknown00566430();
    bool FUN_00566720(char *szUnknown0, char *szUnknown1, int iId);
    void FUN_00566950(void);
    void FUN_00566A30(void);
    void FUN_00566A70(void);
    void FUN_00566A80(int iId);
    void FUN_00566AE0(const char *szName);
    bool FUN_00566BF0(int iId, int iUnknown1);
    bool FUN_00566C30(const char *szName, int iNb);
    ExtAlloc::map<int, tString> m_oUnknown10;
};

class CUnknown004A9D40 : public CUnknown00566430
{
public:
    CUnknown004A9D40(void) {}
};

class CArenaConnectionList : public CConnectionList
{
public:
    CArenaConnectionList(CConnection *po_Connection) { m_poConnection = po_Connection; }
    virtual ~CArenaConnectionList();
    void fn_vSetNameInlined(const char *szName) { strcpy(m_a36_cName, szName); }
    bool FUN_004AB580(int iUnknown0, int iUnknown1, char *szUnknown2, char *szUnknown3);
    bool FUN_004AB9B0(int iUnknown);
    bool FUN_004ABA90(void);
    CCurMessage *FUN_004AC350(void);
    bool FUN_004AC5E0(int iUnknown);
    bool FUN_004AC850(int iUnknown);
    void FUN_004ABC10(int iUnknown0, int iUnknown1);
    bool FUN_004ABD80(int iUnknown);
    bool FUN_004ABE50(int iUnknown0, int iUnknown1);
    bool FUN_004AC020(int iUnknown);
    bool FUN_004AC170(int iUnknown);
    void FUN_004AC1B0(void);
    void FUN_004AC200(void);
    int  FUN_004AC250(int iUnknown);
    void FUN_004AC2C0(int iUnknown);
    void FUN_004AC9C0(int iUnknown);
    void FUN_004ACA50(void);
    bool FUN_004ACB70(int iUnknown0, unsigned char ucType, unsigned char ucUnknown2, clDataList *po_Data);
    ExtAlloc::list<CUnknown004AC200 *>      m_oUnknown9C;
    ExtAlloc::map<int, CUnknown00595B80 *>  m_oUnknownA4;
    ExtAlloc::list<int>                     m_oUnknownB4;
    CUnknown004A9D40                        m_oUnknownBC;
    ExtAlloc::map<int, CUnknown004AB8E0>    m_oUnknownDC;
    char                                    m_a36_cName[36];
    CConnection                       *m_poConnection;
};

class CUnknown005958F0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005958F0(void)
    {
        m_poMessage = NULL;
        m_poConnection = NULL;
        m_poArena = NULL;
        m_poCallbacks = new clSessionCB;
        m_bUnknown14 = false;
    }
    ~CUnknown005958F0()
    {
        delete m_poMessage;
        delete m_poArena;
        if (!m_bUnknown14)
            delete m_poCallbacks;
    }
    void FUN_004A6770(unsigned char ucType);
    bool FUN_004A67B0(unsigned char ucType, unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004A6970(clDataList *po_Data, char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10);
    void FUN_004A9EF0(char *szDest, const char *szSource);
    bool FUN_004A6AE0(CConnection *po_Connection, CMsgQueue *po_Queue, char *szName);
    bool FUN_004A6C30(void);
    bool FUN_004A6D20(void);
    CCurMessage *FUN_004A6D30(void);
    bool FUN_004A6D40(void);
    bool FUN_004A6D90(int iUnknown);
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
    bool FUN_004A7A10(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004A79B0(int *p_iUnknown0, int *p_iUnknown1);
    bool FUN_004A7C80(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2);
    bool FUN_004A7E50(void);
    bool FUN_004A8060(unsigned char *p_ucUnknown0, int *p_iUnknown1);
    bool FUN_004A8090(int *p_iUnknown0, char *szUnknown1);
    bool FUN_004A8110(int *p_iUnknown0, char *szUnknown1, char *szUnknown2);
    bool FUN_004A81C0(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10, char *szUnknown11);
    bool FUN_004A8280(int *p_iUnknown0, int *p_iUnknown1);
    bool FUN_004A82E0(void);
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
    CCurMessage     *m_poMessage;
    CConnection     *m_poConnection;
    CArenaConnectionList *m_poArena;
    clSessionCB          *m_poCallbacks;
    bool                  m_bUnknown14;
    CMsgQueue            *m_poQueue;
    clPointerMap<int, clGameResult *> m_oResults;
};

class CUnknown00595908 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00595908(void);
    ~CUnknown00595908();
    int FUN_004A4540(void);
    int FUN_004A47D0(void);
    bool FUN_004A4950(void);
    bool FUN_004A4AC0(const char *szAddress, int iPort);
    bool FUN_004A4B50(void);
    bool FUN_004A4B60(char *szUnknown0, char *szUnknown1, char *szUnknown2);
    bool FUN_004A4B70(char *szName);
    bool FUN_004A4BA0(void);
    bool FUN_004A4BB0(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
    bool FUN_004A4BD0(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned char, int));
    bool FUN_004A4BF0(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A4C10(void (__stdcall *pf_vUnknown)(unsigned char, int));
    bool FUN_004A4C30(void (__stdcall *pf_vUnknown)(int, char *));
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
    CConnection *m_poConnection;
    char              m_a16_cName[16];
    bool              m_bUnknown18;
    CCurMessage *m_poMessage;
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
bool __stdcall FUN_004A3F50(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
bool __stdcall FUN_004A3F60(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned char, int));
bool __stdcall FUN_004A3F70(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3F80(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3F90(void (__stdcall *pf_vUnknown)(int, char *));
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
