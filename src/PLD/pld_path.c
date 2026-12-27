#include "CPA_std.h"
#include <stdio.h>
#include <string.h>
#include "FIL/Specif/PC_File.h"

char PLD_g_szAreaFileName[256];
unsigned char bUseMultiPath = 1;
extern char *PLD_szFixName(char *szName);
extern char *PLD_szLevelName(char *szName);
extern char *PLD_szTransitionName(char *szName);
extern char *PLD_szVertexBufferName(char *szName);
extern char *PLD_szAnimationName(char *szName);

char *(*a_p_fn_szNameFunction[105])(char *szName) =
{
    PLD_szFixName,
    PLD_szLevelName,
    PLD_szTransitionName,
    PLD_szTransitionName,
    PLD_szVertexBufferName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName
};
extern unsigned char GAM_fn_vGetLoadingLevel(unsigned int _uiLevelTag);

char *PLD_szFixName(char *szName)
{
    strcpy(PLD_g_szAreaFileName, "fix");
    return PLD_g_szAreaFileName;
}

char *PLD_szLevelName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\%s", szName, szName);
    return PLD_g_szAreaFileName;
}

char *PLD_szTransitionName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\transit", szName);
    return PLD_g_szAreaFileName;
}

char *PLD_szVertexBufferName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\%s_vb", szName, szName);
    return PLD_g_szAreaFileName;
}

char *PLD_szAnimationName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s", szName);
    return PLD_g_szAreaFileName;
}

char *FUN_0042B740(long lType, char *szName)
{
    return a_p_fn_szNameFunction[lType](szName);
}

char *MNC_fn_pcGetCurrentDirectory(void)
{
    static char str[256];

    sprintf(str, "%s%s", bUseMultiPath ? FIL_PATH_BUFFER(0) : "GAMEDATA", "BIN");
    return str;
}

char *PLD_szPrependGamedataName(char *szName)
{
    char szFile[256];

    strcpy(szFile, szName);
    sprintf(PLD_g_szAreaFileName, "%s\\%s", MNC_fn_pcGetCurrentDirectory(), szFile);
    return PLD_g_szAreaFileName;
}

char *FUN_0042B7F0(char *szName)
{
    if (GAM_fn_vGetLoadingLevel(2))
        strcat(szName, "MP");
    return szName;
}

char *PLD_szLocationFromAreaId(long lType, char *szName)
{
    return PLD_szPrependGamedataName(FUN_0042B7F0(FUN_0042B740(lType, szName)));
}
