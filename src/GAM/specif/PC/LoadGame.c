#include "CPA_std.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "FIL/Specif/PC_File.h"

extern unsigned char g_cIsLevelOk;
extern long g_iSoundOnHD;
extern long g_iComplete;
unsigned char DAT_00879BB0;

extern char *GAM_PC_fn_szGetCmdLine(void);
extern void FUN_0049CDC0(void);
extern void FUN_0049CDE0(void);
extern long FUN_0040E530(void);
extern long Erm_fn_iMessageBox(char *szText, char *szTitle, long lType);
extern void GLI_FatalExitOrSleep(void);
extern void FUN_0040E540(char *);
extern void FUN_0040E5D0(char *);
extern void FUN_0040E690(long);
extern void FUN_0040E6A0(long);
extern void FUN_0040E6B0(long);
extern void FUN_0040E6C0(long);
extern void FUN_00402EA0();
extern void GLI_PC_fn_vParseTexturesMemIni(char *);

void FUN_0042D270(void)
{
    char szDirectory[5];

    szDirectory[0] = 'M';
    szDirectory[1] = 'e';
    szDirectory[2] = 'n';
    szDirectory[3] = 'u';
    szDirectory[4] = 0;
    fn_vSetGameDataPath(szDirectory);
}

void GAM_fn_vTreatExeParameters(void)
{
    g_cIsLevelOk = 0;
    if (strstr(GAM_PC_fn_szGetCmdLine(), "-level:"))
    {
        char szLevelName[40] = " ";

        sscanf(strstr(GAM_PC_fn_szGetCmdLine(), "-level:") + strlen("-level:"), "%s", szLevelName);
        fn_vSetFirstLevelName(szLevelName);
        g_cIsLevelOk = 1;
    }
    if (strstr(GAM_PC_fn_szGetCmdLine(), "-GSLaunch"))
        FUN_0049CDC0();
    else
        FUN_0049CDE0();
    if (!FUN_0040E530())
    {
        Erm_fn_iMessageBox("Graphics Dll not found, run install", "Setup problem", 0x40010);
        GLI_FatalExitOrSleep();
    }
    FUN_0042D270();
}

void FUN_0042DA30(char *szSection, char *szKey, long lSize, char *szValue)
{
    char szIniFile[260];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA(szSection, szKey, szValue, szValue, lSize, szIniFile);
}

void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue)
{
    char szIniFile[260];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    WritePrivateProfileStringA(szSection, szKey, szValue, szIniFile);
}

char g_szUnknown00879AA0[256];

char *FUN_0042DB40(void)
{
    char szIniFile[260];
    char szSection[256];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szSection, "RaymanM");
    GetPrivateProfileStringA(szSection, "TexturesFile", "", g_szUnknown00879AA0, 255, szIniFile);
    return g_szUnknown00879AA0;
}

char g_szUnknown00879980[256];

char *FUN_0042DBE0(void)
{
    char szIniFile[260];
    char szSection[256];

    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    strcpy(szSection, "RaymanM");
    GetPrivateProfileStringA(szSection, "VignettesFile", "", g_szUnknown00879980, 255, szIniFile);
    return g_szUnknown00879980;
}

void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szSection[256];
    char szIniFile[260];
    char szValue[256];
    long lDynamicShadows;

    strcpy(szSection, "RaymanM");
    GetWindowsDirectoryA(szIniFile, sizeof(szIniFile));
    strcat(szIniFile, "/UbiSoft/Ubi.ini");
    GetPrivateProfileStringA(szSection, "GLI_Mode", "1 - 640 x 480 x 16", szValue, 255, szIniFile);
    FUN_0040E540(szValue);
    FUN_0040E6B0(GetPrivateProfileIntA(szSection, "Adapter", 0, szIniFile));
    GetPrivateProfileStringA(szSection, "Identifier", "", szValue, 255, szIniFile);
    FUN_0040E5D0(szValue);
    FUN_0040E6C0(GetPrivateProfileIntA(szSection, "TexturesCompressed", 0, szIniFile));
    FUN_0040E690(GetPrivateProfileIntA(szSection, "TnL", 0, szIniFile));
    FUN_0040E6A0(GetPrivateProfileIntA(szSection, "TriLinear", 0, szIniFile));
    lDynamicShadows = GetPrivateProfileIntA(szSection, "DynamicShadows", 0, szIniFile);
    FUN_00402EA0(lDynamicShadows, GetPrivateProfileIntA(szSection, "StaticShadows", 0, szIniFile));
    FUN_00402EA0(GetPrivateProfileIntA(szSection, "Outline", 0, szIniFile));
    GetPrivateProfileStringA(szSection, "TexturesMem", "Agp", szValue, 255, szIniFile);
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    GetPrivateProfileStringA(szSection, "SoundOnHD", "0", szValue, 260, szIniFile);
    sscanf(szValue, "%d", &g_iSoundOnHD);
    GetPrivateProfileStringA(szSection, "Complete", "1", szValue, 260, szIniFile);
    sscanf(szValue, "%d", &g_iComplete);
    DAT_00879BB0 = 0;
    GetPrivateProfileStringA(szSection, "StartDirectory", "Gamedata", szValue, 260, szIniFile);
    fn_vSetGameDataPath(szValue);
}
