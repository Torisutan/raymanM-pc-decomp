#include "NET/netgame.hpp"

bool CUnknown005958F0::FUN_004A6EF0(void)
{
    if (!m_poConnection)
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A9020(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    m_poCallbacks->FUN_004A6360(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9040(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int))
{
    m_poCallbacks->FUN_004A6380(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9060(void (__stdcall *pf_vUnknown)(int))
{
    m_poCallbacks->FUN_004A6390(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9080(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A5EA0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A90A0(void (__stdcall *pf_vUnknown)(int, char *))
{
    m_poCallbacks->FUN_004A5EB0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A90C0(void (__stdcall *pf_vUnknown)(int, char *, char *))
{
    m_poCallbacks->FUN_004A5EC0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A90E0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    m_poCallbacks->FUN_004A5ED0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9100(void (__stdcall *pf_vUnknown)(int, int))
{
    m_poCallbacks->FUN_004A5EE0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9120(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    m_poCallbacks->FUN_004A5EF0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9140(void (__stdcall *pf_vUnknown)(char *, int))
{
    m_poCallbacks->FUN_004A5F00(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9160(void (__stdcall *pf_vUnknown)(int, char *))
{
    m_poCallbacks->FUN_004A5F10(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9180(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    m_poCallbacks->FUN_004A5F20(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A91A0(void (__stdcall *pf_vUnknown)(int, int))
{
    m_poCallbacks->FUN_004A5F30(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A91C0(void (__stdcall *pf_vUnknown)(int))
{
    m_poCallbacks->FUN_004A5F40(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A91E0(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    m_poCallbacks->FUN_004A5F50(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9200(void (__stdcall *pf_vUnknown)(int, char *, int, char *))
{
    m_poCallbacks->FUN_004A5F60(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9220(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    m_poCallbacks->FUN_004A5F70(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9240(void (__stdcall *pf_vUnknown)(int, unsigned char))
{
    m_poCallbacks->FUN_004A5F80(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9260(void (__stdcall *pf_vUnknown)(int, int))
{
    m_poCallbacks->FUN_004A5F90(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A9280(void (__stdcall *pf_vUnknown)(void))
{
    m_poCallbacks->FUN_004A5FA0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004A92A0(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;
    int iUnknown2;

    if (FUN_004A7140(&ucUnknown0, &iUnknown1, &iUnknown2))
    {
        m_poCallbacks->fv_vUnknown0(ucUnknown0, iUnknown1, iUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A92F0(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;
    int iUnknown2;
    char szUnknown3[33];
    char szUnknown4[33];
    char szUnknown5[129];
    int iUnknown6;

    if (FUN_004A72D0(&ucUnknown0, &iUnknown1, &iUnknown2, szUnknown3, szUnknown4, szUnknown5, &iUnknown6))
    {
        m_poCallbacks->fv_vUnknown1(ucUnknown0, iUnknown1, iUnknown2, szUnknown3, szUnknown4, szUnknown5, iUnknown6);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9370(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;
    char szUnknown2[33];
    int iUnknown3;

    if (FUN_004A75B0(&ucUnknown0, &iUnknown1, szUnknown2, &iUnknown3))
    {
        m_poCallbacks->fv_vUnknown2(ucUnknown0, iUnknown1, szUnknown2, iUnknown3);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A93C0(void)
{
    int iUnknown0;

    if (FUN_004A7840(&iUnknown0))
    {
        m_poCallbacks->fv_vUnknown3(iUnknown0);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9460(void)
{
    char szUnknown0[33];
    int iUnknown1;
    int iUnknown2;
    int iUnknown3;
    int iUnknown4;
    int iUnknown5;
    int iUnknown6;
    char szUnknown7[16];
    int iUnknown8;
    char szUnknown9[1024];
    char szUnknown10[33];

    if (FUN_004A7940(szUnknown0, &iUnknown1, &iUnknown2, &iUnknown3, &iUnknown4, &iUnknown5, &iUnknown6, szUnknown7, &iUnknown8, szUnknown9, szUnknown10))
    {
        m_poCallbacks->fv_vUnknown5(szUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, iUnknown6, szUnknown7, iUnknown8, szUnknown9, szUnknown10);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9500(void)
{
    int iUnknown0;
    int iUnknown1;

    if (FUN_004A79B0(&iUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown6(iUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9540(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;
    int iUnknown2;

    if (FUN_004A7C80(&ucUnknown0, &iUnknown1, &iUnknown2))
    {
        m_poCallbacks->fv_vUnknown7(ucUnknown0, iUnknown1, iUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9590(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;

    if (FUN_004A8060(&ucUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown8(ucUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A95D0(void)
{
    int iUnknown0;
    char szUnknown1[16];

    if (FUN_004A8090(&iUnknown0, szUnknown1))
    {
        m_poCallbacks->fv_vUnknown9(iUnknown0, szUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9610(void)
{
    int iUnknown0;
    char szUnknown1[129];
    char szUnknown2[33];

    if (FUN_004A8110(&iUnknown0, szUnknown1, szUnknown2))
    {
        m_poCallbacks->fv_vUnknown10(iUnknown0, szUnknown1, szUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9660(void)
{
    char szUnknown0[33];
    int iUnknown1;
    int iUnknown2;
    int iUnknown3;
    int iUnknown4;
    int iUnknown5;
    int iUnknown6;
    char szUnknown7[16];
    int iUnknown8;
    char szUnknown9[1024];
    char szUnknown10[33];
    char szUnknown11[1024];

    if (FUN_004A81C0(szUnknown0, &iUnknown1, &iUnknown2, &iUnknown3, &iUnknown4, &iUnknown5, &iUnknown6, szUnknown7, &iUnknown8, szUnknown9, szUnknown10, szUnknown11))
    {
        m_poCallbacks->fv_vUnknown11(szUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, iUnknown6, szUnknown7, iUnknown8, szUnknown9, szUnknown10, szUnknown11);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9710(void)
{
    int iUnknown0;
    int iUnknown1;

    if (FUN_004A8280(&iUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown12(iUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9750(void)
{
    char szUnknown0[16];
    int iUnknown1;
    unsigned char ucUnknown2;

    if (FUN_004A8430(szUnknown0, &iUnknown1, &ucUnknown2))
    {
        m_poCallbacks->fv_vUnknown13(szUnknown0, iUnknown1, ucUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A97A0(void)
{
    char szUnknown0[16];
    int iUnknown1;

    if (FUN_004A84E0(szUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown14(szUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A97E0(void)
{
    int iUnknown0;
    char szUnknown1[33];

    if (FUN_004A8550(&iUnknown0, szUnknown1))
    {
        m_poCallbacks->fv_vUnknown15(iUnknown0, szUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9820(void)
{
    char szUnknown0[33];
    int iUnknown1;
    int iUnknown2;
    int iUnknown3;
    int iUnknown4;
    int iUnknown5;
    char szUnknown6[16];
    int iUnknown7;
    char szUnknown8[1024];
    char szUnknown9[33];
    int iUnknown10;

    if (FUN_004A87E0(szUnknown0, &iUnknown1, &iUnknown2, &iUnknown3, &iUnknown4, &iUnknown5, szUnknown6, &iUnknown7, szUnknown8, szUnknown9, &iUnknown10))
    {
        m_poCallbacks->fv_vUnknown16(szUnknown0, iUnknown1, iUnknown2, iUnknown3, iUnknown4, iUnknown5, szUnknown6, iUnknown7, szUnknown8, szUnknown9, iUnknown10);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A98D0(void)
{
    int iUnknown0;
    int iUnknown1;

    if (FUN_004A89A0(&iUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown17(iUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9910(void)
{
    int iUnknown0;

    if (FUN_004A8A00(&iUnknown0))
    {
        m_poCallbacks->fv_vUnknown18(iUnknown0);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9940(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;
    int iUnknown2;

    if (FUN_004A8A40(&ucUnknown0, &iUnknown1, &iUnknown2))
    {
        m_poCallbacks->fv_vUnknown19(ucUnknown0, iUnknown1, iUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9990(void)
{
    int iUnknown0;
    char szUnknown1[129];
    int iUnknown2;
    char szUnknown3[129];

    if (FUN_004A8BE0(&iUnknown0, szUnknown1, &iUnknown2, szUnknown3))
    {
        m_poCallbacks->fv_vUnknown20(iUnknown0, szUnknown1, iUnknown2, szUnknown3);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A99F0(void)
{
    char szUnknown0[16];
    int iUnknown1;
    unsigned char ucUnknown2;

    if (FUN_004A8CD0(szUnknown0, &iUnknown1, &ucUnknown2))
    {
        m_poCallbacks->fv_vUnknown21(szUnknown0, iUnknown1, ucUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9A40(void)
{
    int iUnknown0;
    unsigned char ucUnknown1;

    if (FUN_004A8D60(&iUnknown0, &ucUnknown1))
    {
        m_poCallbacks->fv_vUnknown22(iUnknown0, ucUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9A80(void)
{
    int iUnknown0;
    int iUnknown1;

    if (FUN_004A8DC0(&iUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown23(iUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9AD0(void)
{
    unsigned char ucUnknown0;
    int iUnknown1;
    int iUnknown2;

    if (FUN_004A8E20(&ucUnknown0, &iUnknown1, &iUnknown2))
    {
        m_poCallbacks->fv_vUnknown25(ucUnknown0, iUnknown1, iUnknown2);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9B20(void)
{
    int iUnknown0;
    char szUnknown1[1025];

    if (FUN_004A8FC0(&iUnknown0, szUnknown1))
    {
        m_poCallbacks->fv_vUnknown26(iUnknown0, szUnknown1);
        return true;
    }
    return false;
}

bool CUnknown005958F0::FUN_004A93F0(void)
{
    int iUnknown0;
    int iSize;
    char *szText;

    if (FUN_004A78A0(&iUnknown0, NULL, &iSize))
    {
        szText = (char *)FUN_0049CB30(iSize);
        if (FUN_004A78A0(&iUnknown0, szText, &iSize))
        {
            m_poCallbacks->fv_vUnknown4(iUnknown0, szText, iSize);
            FUN_0049CB70(szText);
            return true;
        }
        FUN_0049CB70(szText);
    }
    return false;
}

bool CUnknown005958F0::FUN_004A9AC0(void)
{
    m_poCallbacks->fv_vUnknown24();
    return true;
}
