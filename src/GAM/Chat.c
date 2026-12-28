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

tdstChatLine DAT_00852780[CHAT_C_NbLines];
char DAT_008528A0[0x20];
unsigned char DAT_00626480 = 0;
unsigned char DAT_00626481 = 0;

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
    DAT_00626480 = 0;
    for (i = 0; i < CHAT_C_NbLines; i++)
    {
        strcpy(DAT_00852780[i].szText, "");
        strcpy(DAT_00852780[i].szName, "");
        DAT_00852780[i].xTime = 0.0f;
    }
    DAT_00626481 = 0;
}

void FUN_00440250(unsigned char _bActive)
{
    if (_bActive != DAT_00626480)
    {
        IPT_fn_vEnableInput((unsigned char)(_bActive == 0));
        DAT_00626481 = 1;
        DAT_00626480 = _bActive;
    }
}

unsigned char FUN_00440280(void)
{
    return DAT_00626480;
}

char *FUN_00440290(void)
{
    return DAT_008528A0;
}

void FUN_004402a0(void)
{
    strcpy(DAT_008528A0, "");
}

unsigned char FUN_004402b0(char _cKey)
{
    if (DAT_00626481)
    {
        DAT_00626481 = 0;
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
    if (strlen(DAT_008528A0) >= 0x20)
        return 0;
    strcat(DAT_008528A0, &_cKey);
    return 1;
}

void FUN_00440370(void)
{
    if (FUN_00440280() && strlen(DAT_008528A0) != 0)
        DAT_008528A0[strlen(DAT_008528A0) - 1] = 0;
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
        if (DAT_00852780[i].xTime == 0.0)
        {
            cLine = i;
            bFound = 1;
        }
    }
    if (!bFound)
    {
        memcpy(&DAT_00852780[0], &DAT_00852780[1], sizeof(tdstChatLine) * (CHAT_C_NbLines - 1));
        cLine = CHAT_C_NbLines - 1;
    }
    strcpy(DAT_00852780[cLine].szText, _szText);
    strcpy(DAT_00852780[cLine].szName, _szName);
    DAT_00852780[cLine].xTime = CHAT_C_xLineDuration;
}
