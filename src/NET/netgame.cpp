#include "NET/netgame.hpp"
#include <winsock2.h>

char             *DAT_006276C8 = NULL;
CUnknown00595908 *DAT_006276CC = NULL;

bool __stdcall FUN_004A3E60(char *szText)
{
    WSADATA stData;

    if (szText)
    {
        DAT_006276C8 = (char *)FUN_0049CB30(129);
        strncpy(DAT_006276C8, szText, 129);
    }
    if (WSAStartup(2, &stData))
        return false;
    return true;
}

bool __stdcall FUN_004A3EB0(void)
{
    FUN_0049CB70(DAT_006276C8);
    DAT_006276C8 = NULL;
    if (WSACleanup())
        return false;
    return true;
}

bool __stdcall FUN_004A3EE0(void)
{
    return DAT_006276CC->FUN_004A4950();
}

bool __stdcall FUN_004A3EF0(const char *szAddress, unsigned short uwPort)
{
    return DAT_006276CC->FUN_004A4AC0(szAddress, uwPort);
}

bool __stdcall FUN_004A3F10(void)
{
    return DAT_006276CC->FUN_004A4B50();
}

bool __stdcall FUN_004A3F20(char *szUnknown0, char *szUnknown1, char *szUnknown2)
{
    return DAT_006276CC->FUN_004A4B60(szUnknown0, szUnknown1, szUnknown2);
}

bool __stdcall FUN_004A3F30(char *szName)
{
    return DAT_006276CC->FUN_004A4B70(szName);
}

bool __stdcall FUN_004A3F40(void)
{
    return DAT_006276CC->FUN_004A4BA0();
}

bool __stdcall FUN_004A3F50(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    return DAT_006276CC->FUN_004A4BB0(pf_vUnknown);
}

bool __stdcall FUN_004A3F60(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned short, int))
{
    return DAT_006276CC->FUN_004A4BD0(pf_vUnknown);
}

bool __stdcall FUN_004A3F70(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    return DAT_006276CC->FUN_004A4BF0(pf_vUnknown);
}

bool __stdcall FUN_004A3F80(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    return DAT_006276CC->FUN_004A4C10(pf_vUnknown);
}

bool __stdcall FUN_004A3F90(void (__stdcall *pf_vUnknown)(int, char *))
{
    return DAT_006276CC->FUN_004A4C30(pf_vUnknown);
}

bool __stdcall FUN_004A3FA0(void (__stdcall *pf_vUnknown)(void))
{
    return DAT_006276CC->FUN_004A4C50(pf_vUnknown);
}

bool __stdcall FUN_004A3FB0(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    return DAT_006276CC->FUN_004A4C70(pf_vUnknown);
}

bool __stdcall FUN_004A3FC0(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    return DAT_006276CC->FUN_004A4C90(pf_vUnknown);
}

bool __stdcall FUN_004A3FD0(void)
{
    return DAT_006276CC->FUN_004A4CB0();
}

bool __stdcall FUN_004A3FE0(void)
{
    return DAT_006276CC->FUN_004A4F60();
}

bool __stdcall FUN_004A3FF0(void)
{
    return DAT_006276CC->FUN_004A4F90();
}

bool __stdcall FUN_004A4000(char *szUnknown)
{
    return DAT_006276CC->FUN_004A4FA0(szUnknown);
}

bool __stdcall FUN_004A4010(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    return DAT_006276CC->FUN_004A4FB0(pf_vUnknown);
}

bool __stdcall FUN_004A4020(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int))
{
    return DAT_006276CC->FUN_004A4FC0(pf_vUnknown);
}

bool __stdcall FUN_004A4030(void (__stdcall *pf_vUnknown)(int))
{
    return DAT_006276CC->FUN_004A4FD0(pf_vUnknown);
}

bool __stdcall FUN_004A4040(void (__stdcall *pf_vUnknown)(int, char *, int))
{
    return DAT_006276CC->FUN_004A4FE0(pf_vUnknown);
}

bool __stdcall FUN_004A4050(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    return DAT_006276CC->FUN_004A4FF0(pf_vUnknown);
}

bool __stdcall FUN_004A4060(void (__stdcall *pf_vUnknown)(int, int))
{
    return DAT_006276CC->FUN_004A5000(pf_vUnknown);
}

bool __stdcall FUN_004A4070(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    return DAT_006276CC->FUN_004A5010(pf_vUnknown);
}

bool __stdcall FUN_004A4080(void (__stdcall *pf_vUnknown)(unsigned char, int))
{
    return DAT_006276CC->FUN_004A5020(pf_vUnknown);
}

bool __stdcall FUN_004A4090(void (__stdcall *pf_vUnknown)(int, char *))
{
    return DAT_006276CC->FUN_004A5030(pf_vUnknown);
}

bool __stdcall FUN_004A40A0(void (__stdcall *pf_vUnknown)(int, char *, char *))
{
    return DAT_006276CC->FUN_004A5040(pf_vUnknown);
}

bool __stdcall FUN_004A40B0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    return DAT_006276CC->FUN_004A5050(pf_vUnknown);
}

bool __stdcall FUN_004A40C0(void (__stdcall *pf_vUnknown)(int, int))
{
    return DAT_006276CC->FUN_004A5060(pf_vUnknown);
}

bool __stdcall FUN_004A40D0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    return DAT_006276CC->FUN_004A5070(pf_vUnknown);
}

bool __stdcall FUN_004A40E0(void (__stdcall *pf_vUnknown)(char *, int))
{
    return DAT_006276CC->FUN_004A5080(pf_vUnknown);
}

bool __stdcall FUN_004A40F0(void (__stdcall *pf_vUnknown)(int, char *))
{
    return DAT_006276CC->FUN_004A5090(pf_vUnknown);
}

bool __stdcall FUN_004A4100(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    return DAT_006276CC->FUN_004A50A0(pf_vUnknown);
}

bool __stdcall FUN_004A4110(void (__stdcall *pf_vUnknown)(int, int))
{
    return DAT_006276CC->FUN_004A50B0(pf_vUnknown);
}

bool __stdcall FUN_004A4120(void (__stdcall *pf_vUnknown)(int))
{
    return DAT_006276CC->FUN_004A50C0(pf_vUnknown);
}

bool __stdcall FUN_004A4130(void (__stdcall *pf_vUnknown)(unsigned char, int, int))
{
    return DAT_006276CC->FUN_004A50D0(pf_vUnknown);
}

bool __stdcall FUN_004A4140(void (__stdcall *pf_vUnknown)(int, char *, int, char *))
{
    return DAT_006276CC->FUN_004A50E0(pf_vUnknown);
}

bool __stdcall FUN_004A4150(void (__stdcall *pf_vUnknown)(char *, int, unsigned char))
{
    return DAT_006276CC->FUN_004A50F0(pf_vUnknown);
}

bool __stdcall FUN_004A4160(void (__stdcall *pf_vUnknown)(int, unsigned char))
{
    return DAT_006276CC->FUN_004A5100(pf_vUnknown);
}

bool __stdcall FUN_004A4170(void (__stdcall *pf_vUnknown)(int, int))
{
    return DAT_006276CC->FUN_004A5110(pf_vUnknown);
}

bool __stdcall FUN_004A4180(void (__stdcall *pf_vUnknown)(void))
{
    return DAT_006276CC->FUN_004A5120(pf_vUnknown);
}

void __stdcall FUN_004A4190(void)
{
    CUnknown00595908 *po_Client = new CUnknown00595908;

    DAT_006276CC = po_Client;
    FUN_004A3E60(NULL);
}

bool __stdcall FUN_004A41C0(void)
{
    if (DAT_006276CC)
    {
        delete DAT_006276CC;
        DAT_006276CC = NULL;
    }
    return true;
}
