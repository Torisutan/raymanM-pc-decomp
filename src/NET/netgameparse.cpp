#include "NET/netgame.hpp"

void CUnknown005958F0::FUN_004A6770(unsigned char ucType)
{
    if (m_poMessage)
    {
        delete m_poMessage;
        m_poMessage = NULL;
    }
    m_poMessage = m_poQueue->FUN_00564D90(ucType);
}

bool CUnknown005958F0::FUN_004A6970(clDataList *po_Data, char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10)
{
    clDataStr *po_Text;

    if (!po_Data->FUN_00558990(&po_Text, 0))
        return false;
    FUN_004A9EF0(szUnknown0, po_Text->m_szText);
    if (!po_Data->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    if (!po_Data->FUN_00558740(p_iUnknown2, 4, 2))
        return false;
    if (!po_Data->FUN_00558740(p_iUnknown3, 4, 3))
        return false;
    if (!po_Data->FUN_00558740(p_iUnknown4, 4, 4))
        return false;
    if (!po_Data->FUN_00558740(p_iUnknown5, 4, 5))
        return false;
    if (!po_Data->FUN_00558740(p_iUnknown6, 4, 6))
        return false;
    if (!po_Data->FUN_00558990(&po_Text, 7))
        return false;
    FUN_004A9EF0(szUnknown7, po_Text->m_szText);
    if (!po_Data->FUN_00558740(p_iUnknown8, 4, 8))
        return false;
    if (!po_Data->FUN_00558990(&po_Text, 9))
        return false;
    FUN_004A9EF0(szUnknown9, po_Text->m_szText);
    if (!po_Data->FUN_00558990(&po_Text, 10))
        return false;
    FUN_004A9EF0(szUnknown10, po_Text->m_szText);
    return true;
}

bool CUnknown005958F0::FUN_004A6C30(void)
{
    clDataStr *po_Text;
    int        iUnknown0;
    int        iUnknown1;
    char       szUnknown2[33];
    char       szUnknown3[129];

    FUN_004A6770(0x8D);
    if (!m_poMessage)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(&iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(&iUnknown1, 4, 1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 2))
        return false;
    FUN_004A9EF0(szUnknown2, po_Text->m_szText);
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 3))
        return false;
    FUN_004A9EF0(szUnknown3, po_Text->m_szText);
    if (!m_poArena->FUN_004AB580(iUnknown0, iUnknown1, szUnknown2, szUnknown3))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A6D20(void)
{
    if (!m_poArena->FUN_004ABA90())
        return false;
    return true;
}

CUnknown00565210 *CUnknown005958F0::FUN_004A6D30(void)
{
    return m_poArena->FUN_004AC350();
}

bool CUnknown005958F0::FUN_004A6D40(void)
{
    int iUnknown0;

    FUN_004A6770(0x90);
    if (!m_poMessage)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(&iUnknown0, 4, 0))
        return false;
    if (!m_poArena->FUN_004AC5E0(iUnknown0))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A7840(int *p_iUnknown0)
{
    FUN_004A6770(0x91);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x91)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    m_poArena->FUN_004AC850(*p_iUnknown0);
    return true;
}

bool CUnknown005958F0::FUN_004A7940(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10)
{
    FUN_004A6770(0x11);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x11)
        return false;
    if (!FUN_004A6970(m_poMessage->m_poData, szUnknown0, p_iUnknown1, p_iUnknown2, p_iUnknown3, p_iUnknown4, p_iUnknown5, p_iUnknown6, szUnknown7, p_iUnknown8, szUnknown9, szUnknown10))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A79B0(int *p_iUnknown0, int *p_iUnknown1)
{
    FUN_004A6770(0x8E);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x8E)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8060(unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    FUN_004A6770(0x5E);
    if (!FUN_004A67B0(0x5E, p_ucUnknown0, p_iUnknown1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8090(int *p_iUnknown0, char *szUnknown1)
{
    clDataStr *po_Text;

    FUN_004A6770(0x30);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x30)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 1))
        return false;
    FUN_004A9EF0(szUnknown1, po_Text->m_szText);
    return true;
}

bool CUnknown005958F0::FUN_004A8110(int *p_iUnknown0, char *szUnknown1, char *szUnknown2)
{
    clDataStr *po_Text;

    FUN_004A6770(0x3C);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x3C)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 1))
        return false;
    FUN_004A9EF0(szUnknown1, po_Text->m_szText);
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 2))
        return false;
    FUN_004A9EF0(szUnknown2, po_Text->m_szText);
    return true;
}

bool CUnknown005958F0::FUN_004A81C0(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10, char *szUnknown11)
{
    clDataStr *po_Text;

    FUN_004A6770(0x8F);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x8F)
        return false;
    if (!FUN_004A6970(m_poMessage->m_poData, szUnknown0, p_iUnknown1, p_iUnknown2, p_iUnknown3, p_iUnknown4, p_iUnknown5, p_iUnknown6, szUnknown7, p_iUnknown8, szUnknown9, szUnknown10))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 11))
        return false;
    FUN_004A9EF0(szUnknown11, po_Text->m_szText);
    m_poArena->FUN_004AB9B0(*p_iUnknown1);
    return true;
}

bool CUnknown005958F0::FUN_004A8280(int *p_iUnknown0, int *p_iUnknown1)
{
    FUN_004A6770(0xB7);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xB7)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8430(char *szUnknown0, int *p_iUnknown1, unsigned char *p_ucUnknown2)
{
    clDataStr *po_Text;
    unsigned char ucValue;

    FUN_004A6770(0x1F);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x1F)
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 0))
        return false;
    FUN_004A9EF0(szUnknown0, po_Text->m_szText);
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(&ucValue, 1, 2))
        return false;
    *p_ucUnknown2 = ucValue != 0;
    return true;
}

bool CUnknown005958F0::FUN_004A84E0(char *szUnknown0, int *p_iUnknown1)
{
    clDataStr *po_Text;

    FUN_004A6770(0x21);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x21)
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 0))
        return false;
    FUN_004A9EF0(szUnknown0, po_Text->m_szText);
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A89A0(int *p_iUnknown0, int *p_iUnknown1)
{
    FUN_004A6770(0x33);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x33)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8A00(int *p_iUnknown0)
{
    FUN_004A6770(0x22);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x22)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8BE0(int *p_iUnknown0, char *szUnknown1, int *p_iUnknown2, char *szUnknown3)
{
    clDataStr *po_Text;
    clDataStr *po_Text2;

    FUN_004A6770(0x63);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x63)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 1))
        return false;
    FUN_004A9EF0(szUnknown1, po_Text->m_szText);
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown2, 4, 2))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text2, 3))
        FUN_004A9EF0(szUnknown3, "");
    else
        FUN_004A9EF0(szUnknown3, po_Text2->m_szText);
    return true;
}

bool CUnknown005958F0::FUN_004A8CD0(char *szUnknown0, int *p_iUnknown1, unsigned char *p_ucUnknown2)
{
    clDataStr *po_Text;

    FUN_004A6770(0xA6);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xA6)
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 0))
        return false;
    FUN_004A9EF0(szUnknown0, po_Text->m_szText);
    if (!m_poMessage->m_poData->FUN_00558740(p_ucUnknown2, 1, 1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 2))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8D60(int *p_iUnknown0, unsigned char *p_ucUnknown1)
{
    FUN_004A6770(0xCA);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xCA)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_ucUnknown1, 1, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8DC0(int *p_iUnknown0, int *p_iUnknown1)
{
    FUN_004A6770(0xA9);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xA9)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8FC0(int *p_iUnknown0, char *szUnknown1)
{
    FUN_004A6770(0xD4);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xD4)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_005582D0(szUnknown1, 1, 1025))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A78A0(int *p_iUnknown0, char *szUnknown1, int *p_iSize)
{
    clDataBin *po_Data;

    if (!szUnknown1)
        FUN_004A6770(0x94);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x94)
        return false;
    if (!szUnknown1)
    {
        if (!m_poMessage->m_poData->FUN_005589D0(&po_Data, 1))
            return false;
        *p_iSize = po_Data->fv_iGetSize();
        return true;
    }
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(szUnknown1, *p_iSize, 1))
        return false;
    return true;
}
