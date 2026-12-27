#include "NET/netgame.hpp"

extern "C" void __cdecl FUN_00576520(const char *szFormat, ...);

CUnknown00595908::CUnknown00595908(void)
{
    m_poConnection = NULL;
    m_bUnknown18 = false;
    m_poMessage = NULL;
    m_poUnknown20 = NULL;
    strcpy(m_a16_cName, "");
    m_poLoginQueue = new CMsgQueue;
    m_poLogin = new CUnknown00595900;
    m_poFriends = new CUnknown005958F8;
    m_poSession = new CUnknown005958F0;
}

CUnknown00595908::~CUnknown00595908()
{
    delete m_poConnection;
    delete m_poMessage;
    delete m_poUnknown20;
    delete m_poLoginQueue;
    delete m_poLogin;
    delete m_poFriends;
    delete m_poSession;
}

int CUnknown00595908::FUN_004A4540(void)
{
    int           iType;
    bool          bSession = m_bUnknown18;
    CConnection  *po_Connection = m_poConnection;

    if (po_Connection)
    {
        if (!po_Connection->FUN_005654C0())
            return -1;
        if (m_poMessage)
        {
            delete m_poMessage;
            m_poMessage = NULL;
        }
        m_poMessage = po_Connection->FUN_00565580();
        if (m_poMessage)
        {
            if (m_poMessage->m_ucType >= 0x26 && m_poMessage->m_ucType <= 0x27)
            {
                unsigned char ucType;

                m_poMessage->m_poData->FUN_00558740(&ucType, 1, 0);
                iType = ucType;
            }
            else
                iType = m_poMessage->m_ucType;
            switch (iType)
            {
            case 0x3B:
                FUN_00576520("PING!!\n");
                break;
            case 0x52:
                if (bSession)
                {
                    m_oSessionQueue.FUN_005651B0(m_poMessage);
                    m_poMessage = NULL;
                    int           iUnknown;
                    unsigned char ucUnknown;

                    m_poSession->FUN_004A7A10(&ucUnknown, &iUnknown);
                }
                iType = 0;
                break;
            case 0x8D:
                if (bSession)
                {
                    m_oSessionQueue.FUN_005651B0(m_poMessage);
                    m_poMessage = NULL;
                    m_poSession->FUN_004A6C30();
                }
                iType = 0;
                break;
            case 0x90:
                if (bSession)
                {
                    m_oSessionQueue.FUN_005651B0(m_poMessage);
                    m_poMessage = NULL;
                    m_poSession->FUN_004A6D40();
                }
                iType = 0;
                break;
            case 0x5E:
            case 0x8F:
            case 0x91:
                if (!bSession)
                    iType = 0;
                break;
            }
            return iType;
        }
    }
    if (bSession)
    {
        if (!m_poSession->FUN_004A6D20())
        {
            m_bUnknown18 = false;
            return -2;
        }
        if (m_poMessage)
        {
            delete m_poMessage;
            m_poMessage = NULL;
        }
        m_poMessage = m_poSession->FUN_004A6D30();
        if (m_poMessage)
        {
            unsigned char ucType;

            switch (m_poMessage->m_ucType)
            {
            case 0x3B:
                m_oSessionQueue.FUN_005651B0(m_poMessage);
                m_poMessage = NULL;
                m_poSession->FUN_004A82E0();
                return 0;
            case 0x26:
            case 0x27:
                m_poMessage->m_poData->FUN_00558740(&ucType, 1, 0);
                if (ucType == 0x68)
                {
                    m_oSessionQueue.FUN_005651B0(m_poMessage);
                    m_poMessage = NULL;
                    m_poSession->FUN_004A7E50();
                    return 0;
                }
                iType = ucType;
                break;
            default:
                iType = m_poMessage->m_ucType;
                break;
            }
            return iType;
        }
    }
    return 0;
}

int CUnknown00595908::FUN_004A47D0(void)
{
    int iType = FUN_004A4540();

    switch (iType)
    {
    case 0x01:
    case 0x13:
    case 0x4D:
    case 0x5D:
    case 0x62:
    case 0x66:
    case 0xB5:
        m_poLoginQueue->FUN_005651B0(m_poMessage);
        m_poMessage = NULL;
        break;
    case 0x08:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x55:
    case 0x57:
    case 0x58:
    case 0x5A:
    case 0x5B:
    case 0x65:
    case 0x85:
    case 0x98:
    case 0xC8:
        m_oFriendsQueue.FUN_005651B0(m_poMessage);
        m_poMessage = NULL;
        break;
    case 0x11:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1F:
    case 0x21:
    case 0x22:
    case 0x28:
    case 0x30:
    case 0x33:
    case 0x3C:
    case 0x5E:
    case 0x63:
    case 0x8E:
    case 0x8F:
    case 0x91:
    case 0x93:
    case 0x94:
    case 0xA6:
    case 0xA9:
    case 0xB6:
    case 0xB7:
    case 0xCA:
    case 0xCD:
    case 0xD3:
    case 0xD4:
        m_oSessionQueue.FUN_005651B0(m_poMessage);
        m_poMessage = NULL;
        break;
    default:
        delete m_poMessage;
        m_poMessage = NULL;
        break;
    }
    return iType;
}

bool CUnknown00595908::FUN_004A4950(void)
{
    if (FUN_004A47D0() == -1)
    {
        m_poLogin->FUN_004AA740();
        return true;
    }
    switch (m_poLoginQueue->FUN_00564FD0())
    {
    case 0x13:
        m_poLogin->FUN_004AA4F0();
        break;
    case 0x5D:
        m_poLogin->FUN_004AA590();
        break;
    case 0x66:
        m_poLogin->FUN_004AA5F0();
        break;
    case 0x4D:
        m_poLogin->FUN_004AA630();
        break;
    case 0xB5:
        m_poLogin->FUN_004AA670();
        break;
    case 0x01:
        m_poLogin->FUN_004AA6C0();
        break;
    case 0x62:
        m_poLogin->FUN_004AA700();
        break;
    }
    return true;
}

bool CUnknown00595908::FUN_004A4AC0(const char *szAddress, int iPort)
{
    if (m_poConnection)
        return m_poLogin->FUN_004AA0F0(szAddress, iPort);
    m_poConnection = new CConnection;
    m_poLogin->FUN_004AA0D0(m_poConnection, m_poLoginQueue);
    return m_poLogin->FUN_004AA0F0(szAddress, iPort);
}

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

bool CUnknown00595908::FUN_004A4BB0(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    m_poLogin->FUN_004A9020(pf_vUnknown);
    return true;
}

bool CUnknown00595908::FUN_004A4BD0(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned short, int))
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

bool CUnknown00595908::FUN_004A4C30(void (__stdcall *pf_vUnknown)(int, char *))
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

bool CUnknown00595908::FUN_004A4CB0(void)
{
    if (FUN_004A47D0() == -2)
    {
        m_poSession->FUN_004A9AC0();
        return true;
    }
    switch (m_oSessionQueue.FUN_00564FD0())
    {
    case 0x28:
        m_poSession->FUN_004A92A0();
        break;
    case 0xCD:
        m_poSession->FUN_004A92F0();
        break;
    case 0x1A:
        m_poSession->FUN_004A9370();
        break;
    case 0x91:
        m_poSession->FUN_004A93C0();
        break;
    case 0x94:
        m_poSession->FUN_004A93F0();
        break;
    case 0x11:
        m_poSession->FUN_004A9460();
        break;
    case 0x8E:
        m_poSession->FUN_004A9500();
        break;
    case 0x1C:
        m_poSession->FUN_004A9540();
        break;
    case 0x5E:
        m_poSession->FUN_004A9590();
        break;
    case 0x30:
        m_poSession->FUN_004A95D0();
        break;
    case 0x3C:
        m_poSession->FUN_004A9610();
        break;
    case 0x8F:
        m_poSession->FUN_004A9660();
        break;
    case 0xB7:
        m_poSession->FUN_004A9710();
        break;
    case 0x1F:
        m_poSession->FUN_004A9750();
        break;
    case 0x21:
        m_poSession->FUN_004A97A0();
        break;
    case 0xB6:
        m_poSession->FUN_004A97E0();
        break;
    case 0x1B:
        m_poSession->FUN_004A9820();
        break;
    case 0x33:
        m_poSession->FUN_004A98D0();
        break;
    case 0x22:
        m_poSession->FUN_004A9910();
        break;
    case 0x93:
        m_poSession->FUN_004A9940();
        break;
    case 0x63:
        m_poSession->FUN_004A9990();
        break;
    case 0xA6:
        m_poSession->FUN_004A99F0();
        break;
    case 0xCA:
        m_poSession->FUN_004A9A40();
        break;
    case 0xA9:
        m_poSession->FUN_004A9A80();
        break;
    case 0xD3:
        m_poSession->FUN_004A9AD0();
        break;
    case 0xD4:
        m_poSession->FUN_004A9B20();
        break;
    }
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
