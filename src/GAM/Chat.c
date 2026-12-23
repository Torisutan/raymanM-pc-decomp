#include "CPA_std.h"
#include <string.h>

#define CHAT_C_NbLines 5
#define CHAT_C_xLineDuration 15000.0f

typedef struct tdstChatLine_
{
    char szText[0x20];
    char szName[0x10];
    float xTime;
} tdstChatLine;

tdstChatLine g_a_stChatLine[CHAT_C_NbLines];
char g_szChatInput[0x24];
unsigned char g_bChatInputActive = 0;
unsigned char g_bChatInputJustChanged = 0;

extern void IPT_fn_vEnableInput(unsigned char bEnable);
extern unsigned char IPT_fn_ucGetLastKeyPressedForChat(void);
extern void FUN_0049c920(char *_szText);
unsigned char FUN_00440280(void);
char *FUN_00440290(void);
void FUN_004402a0(void);
void FUN_00440370(void);

void FUN_00440210(void)
{
    char i;

    FUN_004402a0();
    g_bChatInputActive = 0;
    for (i = 0; i < CHAT_C_NbLines; i++)
    {
        strcpy(g_a_stChatLine[i].szText, "");
        strcpy(g_a_stChatLine[i].szName, "");
        g_a_stChatLine[i].xTime = 0.0f;
    }
    g_bChatInputJustChanged = 0;
}

void FUN_00440250(unsigned char _bActive)
{
    if (_bActive != g_bChatInputActive)
    {
        IPT_fn_vEnableInput((unsigned char)(_bActive == 0));
        g_bChatInputJustChanged = 1;
        g_bChatInputActive = _bActive;
    }
}

unsigned char FUN_00440280(void)
{
    return g_bChatInputActive;
}

char *FUN_00440290(void)
{
    return g_szChatInput;
}

void FUN_004402a0(void)
{
    strcpy(g_szChatInput, "");
}

unsigned char FUN_004402b0(char _cKey)
{
    if (g_bChatInputJustChanged)
    {
        g_bChatInputJustChanged = 0;
        return 0;
    }
    if (!FUN_00440280())
        return 0;
    if (_cKey == 0)
        return 0;
    if (_cKey == '\r')
    {
        FUN_0049c920(FUN_00440290());
        FUN_004402a0();
        FUN_00440250(0);
        return 1;
    }
    if (_cKey == 0x1B)
    {
        FUN_004402a0();
        FUN_00440250(0);
        return 1;
    }
    if (_cKey == '\b')
    {
        FUN_00440370();
        return 1;
    }
    if (strlen(g_szChatInput) >= 0x20)
        return 0;
    strcat(g_szChatInput, &_cKey);
    return 1;
}

void FUN_00440370(void)
{
    if (FUN_00440280() && strlen(g_szChatInput) != 0)
        g_szChatInput[strlen(g_szChatInput) - 1] = 0;
}

void FUN_004403a0(void)
{
    unsigned char ucKey;

    if (FUN_00440280())
    {
        ucKey = IPT_fn_ucGetLastKeyPressedForChat();
        if (ucKey != 0xFF)
            FUN_004402b0(ucKey);
    }
}

void FUN_004403d0(char *_szName, char *_szText)
{
    char bFound = 0;
    char cLine = CHAT_C_NbLines - 1;
    char i;

    for (i = 0; i < CHAT_C_NbLines && !bFound; i++)
    {
        if (g_a_stChatLine[i].xTime == 0.0)
        {
            cLine = i;
            bFound = 1;
        }
    }
    if (!bFound)
    {
        memcpy(&g_a_stChatLine[0], &g_a_stChatLine[1], sizeof(tdstChatLine) * (CHAT_C_NbLines - 1));
        cLine = CHAT_C_NbLines - 1;
    }
    strcpy(g_a_stChatLine[cLine].szText, _szText);
    strcpy(g_a_stChatLine[cLine].szName, _szName);
    g_a_stChatLine[cLine].xTime = CHAT_C_xLineDuration;
}
