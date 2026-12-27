#include "NET/netgame.hpp"

bool __stdcall FUN_005542A0(unsigned long *p_ulAddress, unsigned long *p_ulMask);

void CUnknown005958F0::FUN_004A6770(unsigned char ucType)
{
    if (m_poMessage)
    {
        delete m_poMessage;
        m_poMessage = NULL;
    }
    m_poMessage = m_poQueue->FUN_00564D90(ucType);
}

bool CUnknown005958F0::FUN_004A67B0(unsigned char ucType, unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    unsigned char ucAnswered;

    if (!m_poMessage)
        return false;
    *p_ucUnknown0 = m_poMessage->m_ucType;
    if (*p_ucUnknown0 != 0x26 && *p_ucUnknown0 != 0x27)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(&ucAnswered, 1, 0))
        return false;
    if (ucAnswered != ucType)
        return false;
    if (*p_ucUnknown0 == 0x27)
    {
        clDataList oList;

        if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
            return false;
        if (!oList.FUN_00558740(p_iUnknown1, 4, 0))
            return false;
    }
    return true;
}

bool CUnknown005958F0::FUN_004A6970(clDataList *po_Data, char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, int *p_iUnknown6, char *szUnknown7, int *p_iUnknown8, char *szUnknown9, char *szUnknown10)
{
    clDataStr *po_Text;

    if (!po_Data->FUN_00558990(&po_Text, 0))
        return false;
    FUN_004A9EF0(szUnknown0, po_Text->c_str());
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
    FUN_004A9EF0(szUnknown7, po_Text->c_str());
    if (!po_Data->FUN_00558740(p_iUnknown8, 4, 8))
        return false;
    if (!po_Data->FUN_00558990(&po_Text, 9))
        return false;
    FUN_004A9EF0(szUnknown9, po_Text->c_str());
    if (!po_Data->FUN_00558990(&po_Text, 10))
        return false;
    FUN_004A9EF0(szUnknown10, po_Text->c_str());
    return true;
}

bool CUnknown005958F0::FUN_004A6AE0(CConnection *po_Connection, CMsgQueue *po_Queue, char *szName)
{
    if (!po_Connection || !szName)
        return false;
    if (!m_poArena)
        m_poArena = new CArenaConnectionList(po_Connection);
    m_poArena->fn_vSetNameInlined(szName);
    m_poConnection = po_Connection;
    m_poQueue = po_Queue;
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
    FUN_004A9EF0(szUnknown2, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 3))
        return false;
    FUN_004A9EF0(szUnknown3, po_Text->c_str());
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

CCurMessage *CUnknown005958F0::FUN_004A6D30(void)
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

bool CUnknown005958F0::FUN_004A6D90(int iUnknown)
{
    unsigned long ulMask = 0;
    unsigned long ulAddress = 0;

    FUN_005542A0(&ulAddress, &ulMask);
    clDataList oList;

    oList.FUN_00557DB0(&ulMask, 4);
    oList.FUN_00557DB0(&ulAddress, 4);
    if (m_poArena->FUN_004ACB70(iUnknown, 0xCE, 2, &oList))
        return true;
    else
        return false;
}

bool CUnknown005958F0::FUN_004A6EF0(void)
{
    if (!m_poConnection)
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A6F00(void)
{
    clDataList oList;

    m_poConnection->FUN_005654E0(0x5F, 1, &oList);
    if (m_poArena)
    {
        m_poArena->FUN_004ACA50();
        delete m_poArena;
        m_poArena = NULL;
    }
    return true;
}

bool CUnknown005958F0::FUN_004A7010(char *szUnknown)
{
    clDataList oList;

    oList.FUN_00557C50(szUnknown);
    if (m_poConnection->FUN_005654E0(0x5E, 1, &oList))
        return true;
    else
        return false;
}

bool CUnknown005958F0::FUN_004A7140(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2)
{
    clDataList oList;
    int        iIndex;

    FUN_004A6770(0x28);
    if (!FUN_004A67B0(0x28, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    iIndex = (*p_ucUnknown0 == 0x26) ? 0 : 1;
    if (!oList.FUN_00558740(p_iUnknown2, 4, iIndex))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A72D0(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, int *p_iUnknown6)
{
    clDataList oList;

    FUN_004A6770(0xCD);
    if (!FUN_004A67B0(0xCD, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    if (*p_ucUnknown0 == 0x27)
    {
        if (!oList.FUN_00558740(p_iUnknown2, 4, 1))
            return false;
    }
    else
    {
        clDataStr *po_Text;

        if (!oList.FUN_00558740(p_iUnknown2, 4, 0))
            return false;
        if (!oList.FUN_00558990(&po_Text, 1))
            return false;
        FUN_004A9EF0(szUnknown3, po_Text->c_str());
        if (!oList.FUN_00558990(&po_Text, 2))
            return false;
        FUN_004A9EF0(szUnknown4, po_Text->c_str());
        if (!oList.FUN_00558990(&po_Text, 3))
            return false;
        FUN_004A9EF0(szUnknown5, po_Text->c_str());
        if (!oList.FUN_00558740(p_iUnknown6, 4, 4))
            return false;
    }
    return true;
}

bool CUnknown005958F0::FUN_004A75B0(unsigned char *p_ucUnknown0, int *p_iUnknown1, char *szUnknown2, int *p_iUnknown3)
{
    clDataList oList;
    clDataStr *po_Text;

    FUN_004A6770(0x1A);
    if (!FUN_004A67B0(0x1A, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    if (*p_ucUnknown0 == 0x26)
    {
        if (!oList.FUN_00558990(&po_Text, 0))
            return false;
        FUN_004A9EF0(szUnknown2, po_Text->c_str());
        if (!oList.FUN_00558740(p_iUnknown3, 4, 1))
            return false;
    }
    else
    {
        if (!oList.FUN_00558740(p_iUnknown1, 4, 0))
            return false;
        if (!oList.FUN_00558990(&po_Text, 1))
            return false;
        FUN_004A9EF0(szUnknown2, po_Text->c_str());
    }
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

bool CUnknown005958F0::FUN_004A7A10(unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    clDataList oList;
    int        iUnknown0;
    int        iUnknown1;

    FUN_004A6770(0x52);
    if (!FUN_004A67B0(0x52, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    if (*p_ucUnknown0 == 0x27)
    {
        if (!oList.FUN_00558740(&iUnknown0, 4, 1))
            return false;
        m_poArena->FUN_004ABC10(iUnknown0, *p_iUnknown1);
    }
    else
    {
        if (!oList.FUN_00558740(&iUnknown0, 4, 0))
            return false;
        if (!oList.FUN_00558740(&iUnknown1, 4, 1))
            return false;
        m_poArena->FUN_004ABE50(iUnknown0, iUnknown1);
    }
    return true;
}

bool CUnknown005958F0::FUN_004A7C80(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2)
{
    clDataList oList;
    int        iIndex;

    FUN_004A6770(0x1C);
    if (!FUN_004A67B0(0x1C, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    iIndex = (*p_ucUnknown0 == 0x26) ? 0 : 1;
    if (!oList.FUN_00558740(p_iUnknown2, 4, iIndex))
        return false;
    if (*p_ucUnknown0 == 0x26)
        m_poArena->FUN_004AC2C0(*p_iUnknown2);
    return true;
}

bool CUnknown005958F0::FUN_004A7E50(void)
{
    int iUnknown0;
    int iUnknown1;

    FUN_004A6770(0x68);
    if (!m_poMessage)
        return false;
    clDataList oList;

    m_poMessage->m_poData->FUN_00558140(&oList, 1);
    switch (m_poMessage->m_ucType)
    {
    case 0x26:
        if (!oList.FUN_00558740(&iUnknown0, 4, 0))
            return false;
        FUN_004A6D90(iUnknown0);
        m_poArena->FUN_004ABD80(iUnknown0);
        break;
    case 0x27:
        if (!oList.FUN_00558740(&iUnknown1, 4, 0))
            return false;
        if (!oList.FUN_00558740(&iUnknown0, 4, 1))
            return false;
        m_poArena->FUN_004ABC10(iUnknown0, iUnknown1);
        break;
    }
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
    FUN_004A9EF0(szUnknown1, po_Text->c_str());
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
    FUN_004A9EF0(szUnknown1, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 2))
        return false;
    FUN_004A9EF0(szUnknown2, po_Text->c_str());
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
    FUN_004A9EF0(szUnknown11, po_Text->c_str());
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

bool CUnknown005958F0::FUN_004A82E0(void)
{
    int iUnknown;

    FUN_004A6770(0x3B);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x3B)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(&iUnknown, 4, 0))
        return false;
    clDataList oList;

    if (m_poArena->FUN_004ACB70(iUnknown, 0x3B, 2, &oList))
        return true;
    else
        return false;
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
    FUN_004A9EF0(szUnknown0, po_Text->c_str());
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
    FUN_004A9EF0(szUnknown0, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    return true;
}

bool CUnknown005958F0::FUN_004A8550(int *p_iUnknown0, char *szUnknown1)
{
    clDataStr *po_Text;
    char      *szText;

    FUN_004A6770(0xB6);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xB6)
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 0))
        return false;
    szText = (char *)po_Text->c_str();
    FUN_004A9EF0(szUnknown1, szText);
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 1))
        return false;
    if (*p_iUnknown0 == 0)
    {
        clDataList oList;

        if (!m_poMessage->m_poData->FUN_00558140(&oList, 2))
            return false;
        if (oList.size() - 1 > 0 && strlen(szUnknown1) > 0)
        {
            int iUnknown;

            oList.fn_vRemoveFirstInlined();
            if (!oList.FUN_00558740(&iUnknown, 4, 0))
                return false;

            clDataList oAnswer;

            oAnswer.FUN_00557C50(szUnknown1);
            oAnswer.FUN_00557E90(&oList);
            if (m_poArena->FUN_004ACB70(iUnknown, 0xB6, 2, &oAnswer))
            {
                *p_iUnknown0 = -1;
                return true;
            }
        }
    }
    return true;
}

bool CUnknown005958F0::FUN_004A87E0(char *szUnknown0, int *p_iUnknown1, int *p_iUnknown2, int *p_iUnknown3, int *p_iUnknown4, int *p_iUnknown5, char *szUnknown6, int *p_iUnknown7, char *szUnknown8, char *szUnknown9, int *p_iUnknown10)
{
    clDataStr *po_Text;

    FUN_004A6770(0x1B);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0x1B)
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 0))
        return false;
    FUN_004A9EF0(szUnknown0, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown1, 4, 1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown10, 4, 2))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown2, 4, 3))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown3, 4, 4))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown4, 4, 5))
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown5, 4, 6))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 7))
        return false;
    FUN_004A9EF0(szUnknown6, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown7, 4, 8))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 9))
        return false;
    FUN_004A9EF0(szUnknown8, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 10))
        return false;
    FUN_004A9EF0(szUnknown9, po_Text->c_str());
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

bool CUnknown005958F0::FUN_004A8A40(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2)
{
    clDataList oList;
    int        iIndex;

    FUN_004A6770(0x93);
    if (!FUN_004A67B0(0x93, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    iIndex = (*p_ucUnknown0 == 0x26) ? 0 : 1;
    if (!oList.FUN_00558740(p_iUnknown2, 4, iIndex))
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
    FUN_004A9EF0(szUnknown1, po_Text->c_str());
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown2, 4, 2))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text2, 3))
        FUN_004A9EF0(szUnknown3, "");
    else
        FUN_004A9EF0(szUnknown3, po_Text2->c_str());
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
    FUN_004A9EF0(szUnknown0, po_Text->c_str());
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

bool CUnknown005958F0::FUN_004A8E20(unsigned char *p_ucUnknown0, int *p_iUnknown1, int *p_iUnknown2)
{
    clDataList oList;
    int        iIndex;

    FUN_004A6770(0xD3);
    if (!FUN_004A67B0(0xD3, p_ucUnknown0, p_iUnknown1))
        return false;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    iIndex = (*p_ucUnknown0 == 0x26) ? 0 : 1;
    if (!oList.FUN_00558740(p_iUnknown2, 4, iIndex))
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

bool CUnknown005958F0::FUN_004A9AC0(void)
{
    m_poCallbacks->fv_vUnknown24();
    return true;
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

void CUnknown005958F0::FUN_004A9EF0(char *szDest, const char *szSource)
{
    strcpy(szDest, szSource);
}

bool CUnknown005958F0::FUN_004AA470(void (__stdcall *pf_vUnknown)(int, int))
{
    m_poCallbacks->FUN_004A63C0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004AA490(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    m_poCallbacks->FUN_004A63D0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004AA4B0(void (__stdcall *pf_vUnknown)(int, char *, int))
{
    m_poCallbacks->FUN_004A63A0(pf_vUnknown);
    return true;
}

bool CUnknown005958F0::FUN_004AA4D0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    m_poCallbacks->FUN_004A63B0(pf_vUnknown);
    return true;
}
