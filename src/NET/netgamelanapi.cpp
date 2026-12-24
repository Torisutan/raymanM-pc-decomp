#include "NET/netgamelan.hpp"
#include <string.h>

CUnknown004AF1A0 *g_poUnknown006276EC;

int FUN_004AEF20(char *p_cAddress, unsigned short uwPort, const char *szAddress, const char *szMask)
{
    CUnknown004AF1A0 *po_New;

    FUN_004A3E60(NULL);
    if (uwPort > 0x401)
    {
        if (g_poUnknown006276EC == NULL)
        {
            po_New = new CUnknown004AF1A0;
            g_poUnknown006276EC = po_New;
        }
        g_poUnknown006276EC->FUN_004B0760(uwPort);
        if (g_poUnknown006276EC->FUN_004AF5A0(szAddress, szMask) && g_poUnknown006276EC->FUN_004AF570())
        {
            FUN_00576520("\nLobbyLan library initialised successfully.\nLocal ip: %s\nBroadcast ip: %s:%hd\nNetmask: %s\n", g_poUnknown006276EC->FUN_004B0770(),
                g_poUnknown006276EC->FUN_004B0790(), g_poUnknown006276EC->FUN_004B07B0(), g_poUnknown006276EC->FUN_004B0780());
            strncpy(p_cAddress, g_poUnknown006276EC->FUN_004B0770(), 128);
            return 1;
        }
        FUN_00576520("\nLobbyLan library initialisation failure.\n");
        if (g_poUnknown006276EC != NULL)
        {
            delete g_poUnknown006276EC;
            g_poUnknown006276EC = NULL;
        }
    }
    return 0;
}

int FUN_004AF030(void)
{
    FUN_00576520("\nLobbyLan library uninitialized.\n");
    if (g_poUnknown006276EC != NULL)
    {
        delete g_poUnknown006276EC;
        g_poUnknown006276EC = NULL;
    }
    return 1;
}

int FUN_004AF070(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    g_poUnknown006276EC->FUN_004AFD50();
    g_poUnknown006276EC->FUN_004AFF40();
    g_poUnknown006276EC->FUN_004B06A0();
    return 1;
}

int FUN_004AF0A0(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514, unsigned short uwPort, int iInterval)
{
    if (g_poUnknown006276EC != NULL && uwPort > 0x400 && g_poUnknown006276EC->FUN_004B04E0(uwPort, iInterval)
        && g_poUnknown006276EC->FUN_004B05F0(szUnknown61, szUnknown40, szUnknown106, iUnknown510, iUnknown514))
        return 1;
    return 0;
}

int FUN_004AF100(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004B0550();
}

int FUN_004AF120(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004B05F0(szUnknown61, szUnknown40, szUnknown106, iUnknown510, iUnknown514);
}

int FUN_004AF140(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004AF700();
}

int FUN_004AF160(tdfnUnknown004B0680 pf_vUnknown)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004B0680(pf_vUnknown);
}

int FUN_004AF180(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004AF900(NULL, 0);
}
