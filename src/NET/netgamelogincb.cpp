#include "NET/netgame.hpp"

clLoginCB::clLoginCB(void)
{
    m_pf_vUnknown0 = NULL;
    m_pf_vUnknown1 = NULL;
    m_pf_vUnknown2 = NULL;
    m_pf_vUnknown3 = NULL;
    m_pf_vUnknown4 = NULL;
    m_pf_vUnknown5 = NULL;
    m_pf_vUnknown6 = NULL;
    m_pf_vUnknown7 = NULL;
}

clLoginCB::~clLoginCB()
{
}

void clLoginCB::fv_vUnknown0(unsigned char ucUnknown0, char *szUnknown1, char *szUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, char *szUnknown6, char *szUnknown7, int iUnknown8)
{
    if (m_pf_vUnknown0)
        m_pf_vUnknown0(ucUnknown0, szUnknown1, szUnknown2, szUnknown3, szUnknown4, szUnknown5, szUnknown6, szUnknown7, iUnknown8);
}

void clLoginCB::fv_vUnknown1(unsigned char ucUnknown0, char *szUnknown1, unsigned short ucUnknown2, int iUnknown3)
{
    if (m_pf_vUnknown1)
        m_pf_vUnknown1(ucUnknown0, szUnknown1, ucUnknown2, iUnknown3);
}

void clLoginCB::fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown2)
        m_pf_vUnknown2(ucUnknown0, iUnknown1);
}

void clLoginCB::fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown3)
        m_pf_vUnknown3(ucUnknown0, iUnknown1);
}

void clLoginCB::fv_vUnknown4(int iUnknown0, char *szUnknown1)
{
    if (m_pf_vUnknown4)
        m_pf_vUnknown4(iUnknown0, szUnknown1);
}

void clLoginCB::fv_vUnknown5(void)
{
    if (m_pf_vUnknown5)
        m_pf_vUnknown5();
}

void clLoginCB::fv_vUnknown6(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown6)
        m_pf_vUnknown6(ucUnknown0, iUnknown1);
}

void clLoginCB::fv_vUnknown7(unsigned char ucUnknown0, int iUnknown1)
{
    if (m_pf_vUnknown7)
        m_pf_vUnknown7(ucUnknown0, iUnknown1);
}

void clLoginCB::FUN_004A6370(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned short, int))
{
    m_pf_vUnknown1 = pf_vUnknown;
}

void clLoginCB::FUN_004A6380(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_pf_vUnknown2 = pf_vUnknown;
}

void clLoginCB::FUN_004A6390(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_pf_vUnknown3 = pf_vUnknown;
}

void clLoginCB::FUN_004A63A0(void (__stdcall *pf_vUnknown)(int, char *))
{
    m_pf_vUnknown4 = pf_vUnknown;
}

void clLoginCB::FUN_004A63B0(void (__stdcall *pf_vUnknown)(void))
{
    m_pf_vUnknown5 = pf_vUnknown;
}

void clLoginCB::FUN_004A63C0(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_pf_vUnknown6 = pf_vUnknown;
}

void clLoginCB::FUN_004A63D0(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_pf_vUnknown7 = pf_vUnknown;
}

void clLoginCB::FUN_004A6360(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    m_pf_vUnknown0 = pf_vUnknown;
}
