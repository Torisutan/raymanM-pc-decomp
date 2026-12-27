#include "NET/netgamehost.hpp"

CUnknown0055BC50 *g_poUnknown00766214;

void __stdcall FUN_0055B960(unsigned char ucReason, const char *szReason)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D030(ucReason, szReason);
}

void __stdcall FUN_0055B980(void)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D0A0();
}

void __stdcall FUN_0055B990(const char *szName)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D110(szName);
}

void __stdcall FUN_0055B9B0(const char *szMaster)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055D0C0(szMaster);
}

bool __stdcall FUN_0055B9D0(const char *szUnknown0, const char *szUnknown1, int iUnknown2, const char *szUnknown3, int iUnknown4, bool bMessages, const char *szUnknown6, int iUnknown7)
{
    CUnknown0055BC50 *po_New = new CUnknown0055BC50(szUnknown0, szUnknown1, iUnknown2, szUnknown3, iUnknown4, bMessages, szUnknown6, iUnknown7);

    g_poUnknown00766214 = po_New;
    return true;
}

unsigned short __stdcall FUN_0055BA30(const char *szUnknown0, const char *szUnknown1, const char *szUnknown2, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iUnknown8)
{
    g_poUnknown00766214 = new CUnknown0055BC50(szUnknown0, szUnknown1, szUnknown2, iPort, iTimeout, szLog, iLevel, bMessages, iUnknown8);
    return g_poUnknown00766214->m_uwPort;
}

bool __stdcall FUN_0055BAA0(void)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    return g_poUnknown00766214->FUN_0055CFE0() ? true : false;
}

bool __stdcall FUN_0055BAC0(void)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    delete g_poUnknown00766214;
    g_poUnknown00766214 = NULL;
    return true;
}

bool __stdcall FUN_0055BAF0(int iPlayer, char *szName, unsigned short *p_uwId)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    return g_poUnknown00766214->FUN_0055ED50(iPlayer, szName, p_uwId);
}

bool __stdcall FUN_0055BB10(unsigned long ulPlayer)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    return g_poUnknown00766214->FUN_0055ED60((unsigned short)ulPlayer);
}

bool __stdcall FUN_0055BB40(int iChannel, unsigned long ulPlayer, unsigned char ucMode, const unsigned char *p_ucData, unsigned long ulNbBytes)
{
    if (g_poUnknown00766214 == NULL)
        return false;
    if (ucMode == 1)
        return g_poUnknown00766214->FUN_0055EC50(iChannel, ulPlayer, 1, false, p_ucData, ulNbBytes);
    return g_poUnknown00766214->FUN_0055EC50(iChannel, ulPlayer, ucMode, true, p_ucData, ulNbBytes);
}

unsigned char *__stdcall FUN_0055BBA0(unsigned short *p_uwPlayer, unsigned char *p_ucType, unsigned long *p_ulNbBytes)
{
    if (g_poUnknown00766214 == NULL)
        return NULL;
    return (unsigned char *)g_poUnknown00766214->FUN_0055E9F0(p_uwPlayer, p_ucType, (int *)p_ulNbBytes);
}

void __stdcall FUN_0055BBC0(unsigned char *p_ucData)
{
    if (g_poUnknown00766214)
        g_poUnknown00766214->FUN_0055EA60((char *)p_ucData);
}
