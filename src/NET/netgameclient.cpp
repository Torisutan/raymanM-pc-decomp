#include "NET/netgame.hpp"

bool CUnknown00595908::FUN_004A4B50(void)
{
    return m_poLogin->FUN_004AA120();
}

bool CUnknown00595908::FUN_004A4B60(char *szUnknown0, char *szUnknown1, char *szUnknown2)
{
    return m_poLogin->FUN_004AA140(szUnknown0, szUnknown1, szUnknown2);
}

bool CUnknown00595908::FUN_004A4B70(char *szName)
{
    strncpy(m_a16_cName, szName, sizeof(m_a16_cName));
    return m_poLogin->FUN_004AA260(szName);
}

bool CUnknown00595908::FUN_004A4BA0(void)
{
    return m_poLogin->FUN_004AA360();
}

bool CUnknown00595908::FUN_004A4BB0(void (__stdcall *pf_vUnknown)(unsigned char, int, int, int, int, int, int, int, int))
{
    m_poLogin->FUN_004A9020(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4BD0(void (__stdcall *pf_vUnknown)(unsigned char, int, unsigned char, int))
{
    m_poLogin->FUN_004AA450(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4BF0(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poLogin->FUN_004A9040(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4C10(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poLogin->FUN_004A9060(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4C30(void (__stdcall *pf_vUnknown)(int, int))
{
    m_poLogin->FUN_004AA4B0(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4C50(void (__stdcall *pf_vUnknown)(void))
{
    m_poLogin->FUN_004AA4D0(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4C70(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poLogin->FUN_004AA470(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4C90(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poLogin->FUN_004AA490(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4F60(void)
{
    m_poSession->FUN_004A6AE0(m_poConnection, &m_oSessionQueue, m_a16_cName);
    m_bUnknown18 = true;
    return m_poSession->FUN_004A6EF0();
}

bool CUnknown00595908::FUN_004A4F90(void)
{
    m_bUnknown18 = false;
    return m_poSession->FUN_004A6F00();
}

bool CUnknown00595908::FUN_004A4FA0(char *szUnknown)
{
    return m_poSession->FUN_004A7010(szUnknown);
}

bool CUnknown00595908::FUN_004A4FB0(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    return m_poSession->FUN_004A9020(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A4FC0(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int))
{
    return m_poSession->FUN_004A9040(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A4FD0(void (__stdcall *pf_vUnknown)(int))
{
    return m_poSession->FUN_004A9060(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A4FE0(void (__stdcall *pf_vUnknown)(int, char *, int))
{
    return m_poSession->FUN_004AA4B0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A4FF0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    return m_poSession->FUN_004AA4D0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5000(void (__stdcall *pf_vUnknown)(int, int))
{
    return m_poSession->FUN_004AA470(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5010(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    return m_poSession->FUN_004AA490(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5020(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    return m_poSession->FUN_004A9080(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5030(void (__stdcall *pf_vUnknown)(int, char *))
{
    return m_poSession->FUN_004A90A0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5040(void (__stdcall *pf_vUnknown)(int, char *, char *))
{
    return m_poSession->FUN_004A90C0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5050(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    return m_poSession->FUN_004A90E0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5060(void (__stdcall *pf_vUnknown)(int, int))
{
    return m_poSession->FUN_004A9100(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5070(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    return m_poSession->FUN_004A9120(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5080(void (__stdcall *pf_vUnknown)(char *, int))
{
    return m_poSession->FUN_004A9140(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5090(void (__stdcall *pf_vUnknown)(int, char *))
{
    return m_poSession->FUN_004A9160(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A50A0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    return m_poSession->FUN_004A9180(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A50B0(void (__stdcall *pf_vUnknown)(int, int))
{
    return m_poSession->FUN_004A91A0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A50C0(void (__stdcall *pf_vUnknown)(int))
{
    return m_poSession->FUN_004A91C0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A50D0(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    return m_poSession->FUN_004A91E0(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A50E0(void (__stdcall *pf_vUnknown)(int, char *, int, char *))
{
    return m_poSession->FUN_004A9200(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A50F0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    return m_poSession->FUN_004A9220(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5100(void (__stdcall *pf_vUnknown)(int, unsigned char))
{
    return m_poSession->FUN_004A9240(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5110(void (__stdcall *pf_vUnknown)(int, int))
{
    return m_poSession->FUN_004A9260(pf_vUnknown);
}

bool CUnknown00595908::FUN_004A5120(void (__stdcall *pf_vUnknown)(void))
{
    return m_poSession->FUN_004A9280(pf_vUnknown);
}
