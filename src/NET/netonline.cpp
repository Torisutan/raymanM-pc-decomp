#include "NET/netonline.hpp"
#include <stdio.h>

void __stdcall FUN_0049E310(char *szName, int iId, int, int iUnknown20, int iUnknown24, int iUnknown28, int iUnknown2C, char *szUnknown30, int iUnknown3C, char *szUnknown40, char *szUnknown4C, char *);

CUnknown005956FC *DAT_006276AC = NULL;

#define M_poOnline CUnknown0049E590::fn_poGetInlined()

tdstUnknown0049DC80 *FUN_0049DC80(int iError)
{
    char                 szError[16];
    tdstUnknown0049DC80 *p_stEvent = new tdstUnknown0049DC80(-1, 0);

    sprintf(szError, "NETERR_%02ld", iError);
    p_stEvent->m_oText = szError;
    return p_stEvent;
}

void __stdcall FUN_0049DD90(unsigned char, char *, char *, char *, char *, char *, char *, char *, int)
{
}

void __stdcall FUN_0049DDA0(unsigned char ucResult, int iError)
{
    tdstUnknown0049DC80 *p_stEvent;

    if (ucResult == 0x26)
    {
        FUN_004A3F40();
        p_stEvent = new tdstUnknown0049DC80(2, 20);
    }
    else
        p_stEvent = FUN_0049DC80(iError);
    M_poOnline->FUN_0049ED10(p_stEvent);
}

void __stdcall FUN_0049DE70(unsigned char ucResult, char *szAddress, unsigned short uwPort, int iError)
{
    tdstUnknown0049DC80 *p_stEvent;

    if (ucResult == 0x26)
    {
        FUN_004A3EF0(szAddress, uwPort);
        FUN_004A3F30((char *)M_poOnline->m_oName.c_str());
        p_stEvent = new tdstUnknown0049DC80(2, 40);
    }
    else
    {
        p_stEvent = FUN_0049DC80(iError);
        FUN_004A3F10();
    }
    M_poOnline->FUN_0049ED10(p_stEvent);
}

void __stdcall FUN_0049DF60(unsigned char ucResult, int iError)
{
    tdstUnknown0049DC80 *p_stEvent;

    if (ucResult == 0x26)
    {
        FUN_004A3FE0();
        FUN_004A4000("");
        p_stEvent = new tdstUnknown0049DC80(2, 60);
    }
    else
        p_stEvent = FUN_0049DC80(iError);
    M_poOnline->FUN_0049ED10(p_stEvent);
}

void __stdcall FUN_0049E040(void)
{
    CUnknown0049E590 *po_Online = M_poOnline;

    po_Online->FUN_0049ED10(new tdstUnknown0049DC80(1, 0));
    po_Online->fn_vSetConnectedInlined(false);
}

void __stdcall FUN_0049E0E0(int iId)
{
    CUnknown0049E590                                 *po_Online = M_poOnline;
    CUnknownMap<long, tdstUnknown0049E310 *>::iterator oIt = po_Online->m_oById.find(iId);

    if (oIt != po_Online->m_oById.end())
        po_Online->fn_vDeleteInlined(oIt);
}

void __stdcall FUN_0049E230(unsigned char ucResult, int iError)
{
    tdstUnknown0049DC80 *p_stEvent;

    if (ucResult == 0x26)
    {
        p_stEvent = new tdstUnknown0049DC80(2, 100);
        M_poOnline->fn_vSetConnectedInlined(true);
    }
    else
    {
        p_stEvent = FUN_0049DC80(iError);
        FUN_004A3F10();
    }
    M_poOnline->FUN_0049ED10(p_stEvent);
}

void __stdcall FUN_0049E310(char *szName, int iId, int, int iUnknown20, int iUnknown24, int iUnknown28, int iUnknown2C, char *szUnknown30, int iUnknown3C, char *szUnknown40, char *szUnknown4C, char *)
{
    tdstUnknown0049E310 *p_stSession = new tdstUnknown0049E310;

    p_stSession->m_iId = iId;
    p_stSession->m_iUnknown4 = 0;
    p_stSession->m_oName = szName;
    p_stSession->m_iUnknown20 = iUnknown20;
    p_stSession->m_iUnknown24 = iUnknown24;
    p_stSession->m_iUnknown28 = iUnknown28;
    p_stSession->m_iUnknown2C = iUnknown2C;
    p_stSession->m_oUnknown30 = szUnknown30;
    p_stSession->m_iUnknown3C = iUnknown3C;
    p_stSession->m_oUnknown40 = szUnknown40;
    p_stSession->m_oUnknown4C = szUnknown4C;

    CUnknown0049E590 *po_Online = M_poOnline;
    po_Online->m_oById[iId] = p_stSession;
    po_Online->m_oSessions.push_back(p_stSession);
    po_Online->fn_vSetChangedInlined();
}

void __stdcall FUN_0049E570(char *, int, int, int, int, int, int, char *, int, char *, char *)
{
}
void __stdcall FUN_0049E570(char *, int, int, int, int, int, char *, int, char *, char *, int)
{
}

void __stdcall FUN_0049E580(unsigned char, int, int)
{
}
void __stdcall FUN_0049E580(int, char *, int)
{
}
void __stdcall FUN_0049E580(int, char *, char *)
{
}
void __stdcall FUN_0049E580(char *, int, unsigned char)
{
}

void __stdcall FUN_0049F740(unsigned char, int, char *, int)
{
}
void __stdcall FUN_0049F740(int, char *, int, char *)
{
}

void __stdcall FUN_0054E490(int, char *)
{
}
void __stdcall FUN_0054E490(unsigned char, int)
{
}
void __stdcall FUN_0054E490(int, int)
{
}
void __stdcall FUN_0054E490(char *, int)
{
}
void __stdcall FUN_0054E490(int, unsigned char)
{
}
void __stdcall FUN_0056FD50(int)
{
}
void __stdcall FUN_00402EA0(void)
{
}

CUnknown0049E590::CUnknown0049E590(void) : m_bChanged(false), m_bConnected(false)
{
    FUN_004A4190();
    FUN_004A3F50(FUN_0049DD90);
    FUN_004A3F60(FUN_0049DE70);
    FUN_004A3F70(FUN_0049DDA0);
    FUN_004A3F80(FUN_0049DF60);
    FUN_004A3F90(FUN_0054E490);
    FUN_004A3FA0(FUN_0049E040);
    FUN_004A3FB0(FUN_0054E490);
    FUN_004A3FC0(FUN_0054E490);
    FUN_004A4010(FUN_0049E580);
    FUN_004A4020(FUN_0049F740);
    FUN_004A4030(FUN_0049E0E0);
    FUN_004A4040(FUN_0049E580);
    FUN_004A4050(FUN_0049E570);
    FUN_004A4060(FUN_0054E490);
    FUN_004A4070(FUN_0049E580);
    FUN_004A4080(FUN_0049E230);
    FUN_004A4090(FUN_0054E490);
    FUN_004A40A0(FUN_0049E580);
    FUN_004A40B0(FUN_0049E310);
    FUN_004A40C0(FUN_0054E490);
    FUN_004A40D0(FUN_0049E580);
    FUN_004A40E0(FUN_0054E490);
    FUN_004A40F0(FUN_0054E490);
    FUN_004A4100(FUN_0049E570);
    FUN_004A4110(FUN_0054E490);
    FUN_004A4120(FUN_0056FD50);
    FUN_004A4130(FUN_0049E580);
    FUN_004A4140(FUN_0049F740);
    FUN_004A4150(FUN_0049E580);
    FUN_004A4160(FUN_0054E490);
    FUN_004A4170(FUN_0054E490);
    FUN_004A4180(FUN_00402EA0);
}

CUnknown0049E590::~CUnknown0049E590()
{
    fv_vUnknownC();
    fn_vUnknownInlined(m_oById);
    FUN_004A41C0();
}

void CUnknown0049E590::fv_vUnknown4(void)
{
    FUN_004A3EE0();
    FUN_004A3FD0();
    if (m_bChanged)
    {
        m_bChanged = false;
        FUN_0049ED10(new tdstUnknown0049DC80(3, 0));
    }
}

void CUnknown0049E590::fv_vUnknown8(char *szAddress, unsigned short uwPort, char *szName, char *szPassword)
{
    m_oName = szName;
    FUN_004A3EF0(szAddress, uwPort);
    FUN_004A3F20(szName, szPassword, "PC3.0");
}

void CUnknown0049E590::FUN_0049ED10(tdstUnknown0049DC80 *p_stEvent)
{
    m_oEvents.push(p_stEvent);
}

bool CUnknown0049E590::fv_bUnknown18(int *p_iType, int *p_iValue, tdNetString *p_oText)
{
    if (m_oEvents.empty())
        return false;

    tdstUnknown0049DC80 *p_stEvent = m_oEvents.front();

    m_oEvents.pop();
    *p_iType = p_stEvent->m_iType;
    *p_iValue = p_stEvent->m_iValue;
    *p_oText = p_stEvent->m_oText;
    delete p_stEvent;
    return true;
}

void CUnknown0049E590::fv_vUnknownC(void)
{
    if (m_bConnected)
    {
        FUN_004A3FF0();
        FUN_004A3F10();
        m_bConnected = false;
    }
}

extern "C" void FUN_0049EE80(char *szAddress, unsigned long ulPort, char *szName, char *szPassword)
{
    CUnknown005956FC *po_Online = new CUnknown0049E590;

    po_Online->fv_vUnknown8(szAddress, ulPort, szName, szPassword);
}

extern "C" void FUN_0049EEC0(void)
{
    if (DAT_006276AC)
    {
        DAT_006276AC->fv_vUnknownC();
        if (DAT_006276AC)
            delete DAT_006276AC;
    }
}

extern "C" long FUN_0049EEE0(long *p_lType, long *p_lValue, const char **p_szText)
{
    static tdNetString s_oText;
    int iType;
    int iValue;

    if (DAT_006276AC && DAT_006276AC->fv_bUnknown18(&iType, &iValue, &s_oText))
    {
        *p_lType = iType;
        *p_lValue = iValue;
        *p_szText = s_oText.c_str();
        return 1;
    }
    *p_lType = 0;
    *p_lValue = 0;
    *p_szText = "";
    return 0;
}

extern "C" long FUN_0049EF90(void)
{
    return M_poOnline->m_oSessions.size();
}

extern "C" void FUN_0049EFB0(long lSession, char *szName, long *p_lId)
{
    tdstUnknown0049E310 *p_stSession = M_poOnline->m_oSessions[lSession];

    memset(szName, 0, 33);
    p_stSession->m_oName.copy(szName, 32);
    *p_lId = p_stSession->m_iId;
}
