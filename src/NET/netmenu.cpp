#include "NET/netsession.hpp"
#include "NET/netgameapi.hpp"

extern "C"
{
#include "GAM/Specif/PC_GameITF.h"
}

int __stdcall FUN_004AE520(const char *szName, int iUnknown98);
int __stdcall FUN_004AE5B0(char *p_cAddress, char *p_cUnknown1, int *p_iUnknown2, char *p_cUnknown3, int *p_iUnknown4, char *p_cUnknown5);
extern "C" void FUN_0049B380(long lMode);

static tdstUnknown0049B360 DAT_006275B4(255);
static long                gs_lUnknown;

extern "C" void FUN_0049CDA0(void)
{
    FUN_004AE520("RAYMANMP", (int)GAM_fn_hGetWindowHandle());
}

extern "C" void FUN_0049CDC0(void)
{
    gs_lUnknown = 1;
    FUN_0049B380(1);
}

extern "C" void FUN_0049CDE0(void)
{
    gs_lUnknown = 0;
    FUN_0049B380(0);
}

extern "C" long FUN_0049CE00(void)
{
    return gs_lUnknown;
}

extern "C" void FUN_0049CE10(void)
{
    char szText[1025] = "";
    char szAddress[129] = "";
    char szUnknown[129] = "";
    char szName[16] = "";
    int  iPort = 0;
    int  iUnknown1 = 0;

    while (FUN_004AE5B0(szName, szAddress, &iUnknown1, szUnknown, &iPort, szText) != 1)
        Sleep(100);
    FUN_0049CFD0()->FUN_0049D0E0(1);
    FUN_0049CFD0()->FUN_0049D030(szUnknown);
    FUN_0049CFD0()->FUN_004A5EA0(iPort);
    FUN_0049CFD0()->FUN_0049D0A0(szName);
    if (!FUN_0049CFD0()->FUN_0049D210(0))
    {
        FUN_0049CFD0()->FUN_0049D030(szAddress);
        FUN_0049CFD0()->FUN_004A5EA0(iUnknown1);
        FUN_0049CFD0()->FUN_0049D210(1);
    }
}
