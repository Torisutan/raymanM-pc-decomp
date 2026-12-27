#include "NET/netgame.hpp"

clSessionCB::clSessionCB(void)
{
    m_pf_vUnknown0 = NULL;
    m_pf_vUnknown1 = NULL;
    m_pf_vUnknown2 = NULL;
    m_pf_vUnknown3 = NULL;
    m_pf_vUnknown4 = NULL;
    m_pf_vUnknown5 = NULL;
    m_pf_vUnknown6 = NULL;
    m_pf_vUnknown7 = NULL;
    m_pf_vUnknown8 = NULL;
    m_pf_vUnknown9 = NULL;
    m_pf_vUnknown10 = NULL;
    m_pf_vUnknown11 = NULL;
    m_pf_vUnknown12 = NULL;
    m_pf_vUnknown13 = NULL;
    m_pf_vUnknown14 = NULL;
    m_pf_vUnknown15 = NULL;
    m_pf_vUnknown16 = NULL;
    m_pf_vUnknown17 = NULL;
    m_pf_vUnknown18 = NULL;
    m_pf_vUnknown19 = NULL;
    m_pf_vUnknown20 = NULL;
    m_pf_vUnknown21 = NULL;
    m_pf_vUnknown22 = NULL;
    m_pf_vUnknown23 = NULL;
    m_pf_vUnknown24 = NULL;
    m_pf_vUnknown25 = NULL;
    m_pf_vUnknown26 = NULL;
}

clSessionCB::~clSessionCB()
{
}

void clSessionCB::fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown0)
        m_pf_vUnknown0(ucUnknown0, iUnknown1, iUnknown2);
}

void clSessionCB::fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, int iUnknown6)
{
    if (m_pf_vUnknown1)
        m_pf_vUnknown1(ucUnknown0, iUnknown1, iUnknown2, szUnknown3, szUnknown4, szUnknown5, iUnknown6);
}

void clSessionCB::fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, char *szUnknown2, int iUnknown3)
{
    if (m_pf_vUnknown2)
        m_pf_vUnknown2(ucUnknown0, iUnknown1, szUnknown2, iUnknown3);
}

void clSessionCB::fv_vUnknown3(int iUnknown0)
{
    if (m_pf_vUnknown3)
        m_pf_vUnknown3(iUnknown0);
}

void clSessionCB::fv_vUnknown4(int iUnknown0, char *szUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown4)
        m_pf_vUnknown4(iUnknown0, szUnknown1, iUnknown2);
}

void clSessionCB::fv_vUnknown5(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, char *szUnknown7, int iUnknown8, char *szUnknown9, char *szUnknown10)
{
    if (m_pf_vUnknown5)
        m_pf_vUnknown5(szUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, iUnknown6, szUnknown7, iUnknown8, szUnknown9, szUnknown10);
}

void clSessionCB::fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown7)
        m_pf_vUnknown7(ucUnknown0, iUnknown1, iUnknown2);
}

void clSessionCB::fv_vUnknown8(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown8)
        m_pf_vUnknown8(ucUnknown0, iUnknown1);
}

void clSessionCB::fv_vUnknown9(int iUnknown0, char *szUnknown1)
{
    if (m_pf_vUnknown9)
        m_pf_vUnknown9(iUnknown0, szUnknown1);
}

void clSessionCB::fv_vUnknown11(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, char *szUnknown7, int iUnknown8, char *szUnknown9, char *szUnknown10, char *szUnknown11)
{
    if (m_pf_vUnknown11)
        m_pf_vUnknown11(szUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, iUnknown6, szUnknown7, iUnknown8, szUnknown9, szUnknown10, szUnknown11);
}

void clSessionCB::fv_vUnknown12(int iUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown12)
        m_pf_vUnknown12(iUnknown0, iUnknown1);
}

void clSessionCB::fv_vUnknown13(char *szUnknown0, int iUnknown1, unsigned char ucUnknown2)
{
    if (m_pf_vUnknown13)
        m_pf_vUnknown13(szUnknown0, iUnknown1, ucUnknown2);
}

void clSessionCB::fv_vUnknown14(char *szUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown14)
        m_pf_vUnknown14(szUnknown0, iUnknown1);
}

void clSessionCB::fv_vUnknown15(int iUnknown0, char *szUnknown1)
{
    if (m_pf_vUnknown15)
        m_pf_vUnknown15(iUnknown0, szUnknown1);
}

void clSessionCB::fv_vUnknown16(char *szUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, char *szUnknown6, int iUnknown7, char *szUnknown8, char *szUnknown9, int iUnknown10)
{
    if (m_pf_vUnknown16)
        m_pf_vUnknown16(szUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, szUnknown6, iUnknown7, szUnknown8, szUnknown9, iUnknown10);
}

void clSessionCB::fv_vUnknown17(int iUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown17)
        m_pf_vUnknown17(iUnknown0, iUnknown1);
}

void clSessionCB::fv_vUnknown18(int iUnknown0)
{
    if (m_pf_vUnknown18)
        m_pf_vUnknown18(iUnknown0);
}

void clSessionCB::fv_vUnknown19(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown19)
        m_pf_vUnknown19(ucUnknown0, iUnknown1, iUnknown2);
}

void clSessionCB::fv_vUnknown20(int iUnknown0, char *szUnknown1, int iUnknown2, char *szUnknown3)
{
    if (m_pf_vUnknown20)
        m_pf_vUnknown20(iUnknown0, szUnknown1, iUnknown2, szUnknown3);
}

void clSessionCB::fv_vUnknown21(char *szUnknown0, int iUnknown1, unsigned char ucUnknown2)
{
    if (m_pf_vUnknown21)
        m_pf_vUnknown21(szUnknown0, iUnknown1, ucUnknown2);
}

void clSessionCB::fv_vUnknown22(int iUnknown0, unsigned char ucUnknown1)
{
    if (m_pf_vUnknown22)
        m_pf_vUnknown22(iUnknown0, ucUnknown1);
}

void clSessionCB::fv_vUnknown23(int iUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown23)
        m_pf_vUnknown23(iUnknown0, iUnknown1);
}

void clSessionCB::fv_vUnknown24(void)
{
    if (m_pf_vUnknown24)
        m_pf_vUnknown24();
}

void clSessionCB::fv_vUnknown25(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown25)
        m_pf_vUnknown25(ucUnknown0, iUnknown1, iUnknown2);
}

void clSessionCB::fv_vUnknown26(int iUnknown0, char *szUnknown1)
{
    if (m_pf_vUnknown26)
        m_pf_vUnknown26(iUnknown0, szUnknown1);
}

void clSessionCB::FUN_004A5EA0(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_pf_vUnknown8 = pf_vUnknown;
}

void clSessionCB::FUN_004A5EB0(void (__stdcall *pf_vUnknown)(int, char *))
{
    m_pf_vUnknown9 = pf_vUnknown;
}

void clSessionCB::FUN_004A5EC0(void (__stdcall *pf_vUnknown)(int, char *, char *))
{
    m_pf_vUnknown10 = pf_vUnknown;
}

void clSessionCB::FUN_004A5ED0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    m_pf_vUnknown11 = pf_vUnknown;
}

void clSessionCB::FUN_004A5EE0(void (__stdcall *pf_vUnknown)(int, int))
{
    m_pf_vUnknown12 = pf_vUnknown;
}

void clSessionCB::FUN_004A5EF0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    m_pf_vUnknown13 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F00(void (__stdcall *pf_vUnknown)(char *, int))
{
    m_pf_vUnknown14 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F10(void (__stdcall *pf_vUnknown)(int, char *))
{
    m_pf_vUnknown15 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F20(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    m_pf_vUnknown16 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F30(void (__stdcall *pf_vUnknown)(int, int))
{
    m_pf_vUnknown17 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F40(void (__stdcall *pf_vUnknown)(int))
{
    m_pf_vUnknown18 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F50(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    m_pf_vUnknown19 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F60(void (__stdcall *pf_vUnknown)(int, char *, int, char *))
{
    m_pf_vUnknown20 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F70(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    m_pf_vUnknown21 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F80(void (__stdcall *pf_vUnknown)(int, unsigned char))
{
    m_pf_vUnknown22 = pf_vUnknown;
}

void clSessionCB::FUN_004A5F90(void (__stdcall *pf_vUnknown)(int, int))
{
    m_pf_vUnknown23 = pf_vUnknown;
}

void clSessionCB::FUN_004A5FA0(void (__stdcall *pf_vUnknown)(void))
{
    m_pf_vUnknown24 = pf_vUnknown;
}

clFriendsCB::clFriendsCB(void)
{
    m_pf_vUnknown0 = NULL;
    m_pf_vUnknown1 = NULL;
    m_pf_vUnknown2 = NULL;
    m_pf_vUnknown3 = NULL;
    m_pf_vUnknown4 = NULL;
    m_pf_vUnknown5 = NULL;
    m_pf_vUnknown6 = NULL;
    m_pf_vUnknown7 = NULL;
    m_pf_vUnknown8 = NULL;
    m_pf_vUnknown9 = NULL;
    m_pf_vUnknown10 = NULL;
    m_pf_vUnknown11 = NULL;
    m_pf_vUnknown12 = NULL;
    m_pf_vUnknown13 = NULL;
    m_pf_vUnknown14 = NULL;
    m_pf_vUnknown15 = NULL;
    m_pf_vUnknown16 = NULL;
}

clFriendsCB::~clFriendsCB()
{
}

void clFriendsCB::fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown0)
        m_pf_vUnknown0(ucUnknown0, iUnknown1);
}

void clFriendsCB::fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown1)
        m_pf_vUnknown1(ucUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown2)
        m_pf_vUnknown2(ucUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown3)
        m_pf_vUnknown3(ucUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown4(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown4)
        m_pf_vUnknown4(ucUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown5(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8, int iUnknown9, int iUnknown10, int iUnknown11, int iUnknown12, int iUnknown13)
{
    if (m_pf_vUnknown5)
        m_pf_vUnknown5(ucUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, iUnknown6, iUnknown7, iUnknown8, iUnknown9, iUnknown10, iUnknown11, iUnknown12, iUnknown13);
}

void clSessionCB::fv_vUnknown6(int iUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown6)
        m_pf_vUnknown6(iUnknown0, iUnknown1);
}

void clFriendsCB::fv_vUnknown6(int iUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown6)
        m_pf_vUnknown6(iUnknown0, iUnknown1);
}

void clFriendsCB::fv_vUnknown7(int iUnknown0)
{
    if (m_pf_vUnknown7)
        m_pf_vUnknown7(iUnknown0);
}

void clFriendsCB::fv_vUnknown8(int iUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown8)
        m_pf_vUnknown8(iUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown9(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown9)
        m_pf_vUnknown9(ucUnknown0, iUnknown1, iUnknown2);
}

void clSessionCB::fv_vUnknown10(int iUnknown0, char *szUnknown1, char *szUnknown2)
{
    if (m_pf_vUnknown10)
        m_pf_vUnknown10(iUnknown0, szUnknown1, szUnknown2);
}

void clFriendsCB::fv_vUnknown10(int iUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown10)
        m_pf_vUnknown10(iUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown11(unsigned char ucUnknown0, int iUnknown1, int iUnknown2)
{
    if (m_pf_vUnknown11)
        m_pf_vUnknown11(ucUnknown0, iUnknown1, iUnknown2);
}

void clFriendsCB::fv_vUnknown12(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown12)
        m_pf_vUnknown12(ucUnknown0, iUnknown1);
}

void clFriendsCB::fv_vUnknown13(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown13)
        m_pf_vUnknown13(ucUnknown0, iUnknown1);
}

void clFriendsCB::fv_vUnknown14(int iUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4)
{
    if (m_pf_vUnknown14)
        m_pf_vUnknown14(iUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4);
}

void clFriendsCB::fv_vUnknown15(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3)
{
    if (m_pf_vUnknown15)
        m_pf_vUnknown15(ucUnknown0, iUnknown1, iUnknown2, iUnknown3);
}

void clFriendsCB::fv_vUnknown16(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4)
{
    if (m_pf_vUnknown16)
        m_pf_vUnknown16(ucUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4);
}

void clSessionCB::FUN_004A6360(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    m_pf_vUnknown0 = pf_vUnknown;
}

void clSessionCB::FUN_004A6380(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int))
{
    m_pf_vUnknown2 = pf_vUnknown;
}

void clSessionCB::FUN_004A6390(void (__stdcall *pf_vUnknown)(int))
{
    m_pf_vUnknown3 = pf_vUnknown;
}

void clSessionCB::FUN_004A63A0(void (__stdcall *pf_vUnknown)(int, char *, int))
{
    m_pf_vUnknown4 = pf_vUnknown;
}

void clSessionCB::FUN_004A63B0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    m_pf_vUnknown5 = pf_vUnknown;
}

void clSessionCB::FUN_004A63C0(void (__stdcall *pf_vUnknown)(int, int))
{
    m_pf_vUnknown6 = pf_vUnknown;
}

void clSessionCB::FUN_004A63D0(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    m_pf_vUnknown7 = pf_vUnknown;
}
