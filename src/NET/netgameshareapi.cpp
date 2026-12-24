#include "NET/netgameshare.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

CUnknown004AE770 *g_poUnknown006276E0;

int FUN_004AE520(const char *szName, int iUnknown98)
{
    char              a1024_cText[1024];
    CUnknown004AE770 *po_New;

    if (g_poUnknown006276E0 == NULL)
    {
        po_New = new CUnknown004AE770(szName, iUnknown98);
        g_poUnknown006276E0 = po_New;
    }
    if (g_poUnknown006276E0->FUN_004AE9B0(1, szName, a1024_cText, 1024, FALSE))
        return -3;
    g_poUnknown006276E0->FUN_004AE8A0(1, "", "");
    return 1;
}

int FUN_004AE5B0(char *p_cAddress, char *p_cUnknown1, int *p_iUnknown2, char *p_cUnknown3, int *p_iUnknown4, char *p_cUnknown5)
{
    char  a1024_cText[1024];
    char *p_cPart;

    if (!g_poUnknown006276E0->FUN_004AE9B0(1, "GSClient", a1024_cText, 1024, FALSE))
        return -2;
    if (!g_poUnknown006276E0->FUN_004AE9B0(2, "GSClient", a1024_cText, 1024, TRUE))
        return 0;
    p_cPart = strtok(a1024_cText, "@");
    strncpy(p_cAddress, p_cPart, 16);
    p_cPart = strtok(NULL, "@");
    if (strcmp(p_cPart, "0") == 0)
        strncpy(p_cUnknown1, p_cPart, 129);
    else
        strncpy(p_cUnknown1, p_cPart, 129);
    *p_iUnknown2 = atoi(strtok(NULL, "@"));
    p_cPart = strtok(NULL, "@");
    strncpy(p_cUnknown3, p_cPart, 129);
    *p_iUnknown4 = atoi(strtok(NULL, "@"));
    p_cPart = strtok(NULL, "@");
    if (p_cPart != NULL)
        strncpy(p_cUnknown5, p_cPart, 1025);
    else
        strcpy(p_cUnknown5, "");
    return 1;
}

int FUN_004AE720(void)
{
    char a1024_cText[1024];

    sprintf(a1024_cText, "%s@%d@%s", "0.0.0.0", 0, "none");
    g_poUnknown006276E0->FUN_004AE8A0(3, "GSClient", a1024_cText);
    return 1;
}
