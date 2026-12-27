#include "NET/netgame.hpp"

void CUnknown00595900::FUN_004A9EB0(unsigned char ucType)
{
    if (m_poMessage)
    {
        delete m_poMessage;
        m_poMessage = NULL;
    }
    m_poMessage = m_poQueue->FUN_00564D90(ucType);
}

void CUnknown00595900::FUN_004A9EF0(char *szDest, const char *szSource)
{
    strcpy(szDest, szSource);
}

bool CUnknown00595900::FUN_004A9F10(unsigned char ucType, unsigned char *p_ucUnknown0, int *p_iUnknown1)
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

bool CUnknown00595900::FUN_004AA0D0(CConnection *po_Connection, CMsgQueue *po_Queue)
{
    if (m_poConnection)
        return false;
    m_poConnection = po_Connection;
    m_poQueue = po_Queue;
    return true;
}

bool CUnknown00595900::FUN_004AA0F0(const char *szAddress, int iPort)
{
    if (!m_poConnection)
        return false;
    if (!m_poConnection->FUN_005653C0(szAddress, iPort, 1, 30, 0, 0))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AA120(void)
{
    if (!m_poConnection)
        return false;
    if (!m_poConnection->FUN_00565490())
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AA140(char *szUnknown0, char *szUnknown1, char *szUnknown2)
{
    clDataList oList;

    oList.FUN_00557C50(szUnknown0);
    oList.FUN_00557C50(szUnknown1);
    oList.FUN_00557C50(szUnknown2);
    m_poConnection->FUN_005654E0(0x66, 1, &oList);
    return true;
}

bool CUnknown00595900::FUN_004AA260(char *szName)
{
    clDataList oList;

    oList.FUN_00557C50(szName);
    m_poConnection->FUN_005654E0(0x4D, 1, &oList);
    return true;
}

bool CUnknown00595900::FUN_004AA360(void)
{
    clDataList oList;

    m_poConnection->FUN_005654E0(0x5D, 1, &oList);
    return true;
}

bool CUnknown00595900::FUN_004AA450(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned short, int))
{
    m_poCallbacks->FUN_004A6370(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA470(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A63C0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA490(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A63D0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA4B0(void (__stdcall *pf_vUnknown)(int, char *))
{
    m_poCallbacks->FUN_004A63A0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA4D0(void (__stdcall *pf_vUnknown)(void))
{
    m_poCallbacks->FUN_004A63B0(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004AA4F0(void)
{
    unsigned char ucUnknown0;
    char          szUnknown1[16];
    char          szUnknown2[33];
    char          szUnknown3[33];
    char          szUnknown4[65];
    char          szUnknown5[129];
    char          szUnknown6[11];
    char          szUnknown7[129];
    int           iUnknown8;

    if (FUN_004AA750(&ucUnknown0, szUnknown1, szUnknown2, szUnknown3, szUnknown4, szUnknown5, szUnknown6, szUnknown7, &iUnknown8))
    {
        m_poCallbacks->fv_vUnknown0(ucUnknown0, szUnknown1, szUnknown2, szUnknown3, szUnknown4, szUnknown5, szUnknown6, szUnknown7, iUnknown8);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA590(void)
{
    unsigned char ucUnknown0;
    char          szUnknown1[129];
    int           iUnknown2;
    int           iUnknown3;

    if (FUN_004AA990(&ucUnknown0, szUnknown1, &iUnknown2, &iUnknown3))
    {
        m_poCallbacks->fv_vUnknown1(ucUnknown0, szUnknown1, iUnknown2, iUnknown3);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA5F0(void)
{
    unsigned char ucUnknown0;
    int           iUnknown1;

    if (FUN_004AABB0(&ucUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown2(ucUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA630(void)
{
    unsigned char ucUnknown0;
    int           iUnknown1;

    if (FUN_004AABE0(&ucUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown3(ucUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA670(void)
{
    int  iUnknown0;
    char szUnknown1[1025];

    if (FUN_004AAC10(&iUnknown0, szUnknown1))
    {
        m_poCallbacks->fv_vUnknown4(iUnknown0, szUnknown1);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA6C0(void)
{
    unsigned char ucUnknown0;
    int           iUnknown1;

    if (FUN_004AAC90(&ucUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown6(ucUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA700(void)
{
    unsigned char ucUnknown0;
    int           iUnknown1;

    if (FUN_004AACC0(&ucUnknown0, &iUnknown1))
    {
        m_poCallbacks->fv_vUnknown7(ucUnknown0, iUnknown1);
        return true;
    }
    return false;
}

bool CUnknown00595900::FUN_004AA740(void)
{
    m_poCallbacks->fv_vUnknown5();
    return true;
}

bool CUnknown00595900::FUN_004AA750(unsigned char *p_ucUnknown0, char *szUnknown1, char *szUnknown2, char *szUnknown3, char *szUnknown4, char *szUnknown5, char *szUnknown6, char *szUnknown7, int *p_iUnknown8)
{
    clDataList oList;
    clDataBin  oData;

    FUN_004A9EB0(0x13);
    if (!FUN_004A9F10(0x13, p_ucUnknown0, p_iUnknown8))
        return false;
    if (*p_ucUnknown0 == 0x27)
        return true;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    if (!oList.FUN_005581C0(szUnknown6, 0))
        return false;
    if (!oList.FUN_005581C0(szUnknown1, 1))
        return false;
    if (!oList.FUN_005581C0(szUnknown2, 2))
        return false;
    if (!oList.FUN_005581C0(szUnknown3, 3))
        return false;
    if (!oList.FUN_005581C0(szUnknown4, 4))
        return false;
    if (!oList.FUN_005581C0(szUnknown5, 5))
        return false;
    if (!oList.FUN_005581C0(szUnknown7, 6))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AA990(unsigned char *p_ucUnknown0, char *szUnknown1, int *p_iUnknown2, int *p_iUnknown3)
{
    clDataList oList;
    clDataStr *po_Text;
    char      *szText;

    FUN_004A9EB0(0x5D);
    if (!FUN_004A9F10(0x5D, p_ucUnknown0, p_iUnknown3))
        return false;
    if (*p_ucUnknown0 == 0x27)
        return true;
    if (!m_poMessage->m_poData->FUN_00558140(&oList, 1))
        return false;
    if (!oList.FUN_00558990(&po_Text, 0))
        return false;
    szText = (char *)po_Text->c_str();
    FUN_004A9EF0(szUnknown1, szText);
    if (!oList.FUN_00558740(p_iUnknown2, 4, 1))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AABB0(unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    FUN_004A9EB0(0x66);
    if (!FUN_004A9F10(0x66, p_ucUnknown0, p_iUnknown1))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AABE0(unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    FUN_004A9EB0(0x4D);
    if (!FUN_004A9F10(0x4D, p_ucUnknown0, p_iUnknown1))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AAC10(int *p_iUnknown0, char *szUnknown1)
{
    clDataStr *po_Text;

    FUN_004A9EB0(0xB5);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != 0xB5)
        return false;
    if (!m_poMessage->m_poData->FUN_00558740(p_iUnknown0, 4, 0))
        return false;
    if (!m_poMessage->m_poData->FUN_00558990(&po_Text, 1))
        return false;
    FUN_004A9EF0(szUnknown1, po_Text->c_str());
    return true;
}

bool CUnknown00595900::FUN_004AAC90(unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    FUN_004A9EB0(0x01);
    if (!FUN_004A9F10(0x01, p_ucUnknown0, p_iUnknown1))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004AACC0(unsigned char *p_ucUnknown0, int *p_iUnknown1)
{
    FUN_004A9EB0(0x62);
    if (!FUN_004A9F10(0x62, p_ucUnknown0, p_iUnknown1))
        return false;
    return true;
}

bool CUnknown00595900::FUN_004A9020(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    m_poCallbacks->FUN_004A6360(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004A9040(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A6380(pf_vUnknown);
    return true;
}

bool CUnknown00595900::FUN_004A9060(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    m_poCallbacks->FUN_004A6390(pf_vUnknown);
    return true;
}
