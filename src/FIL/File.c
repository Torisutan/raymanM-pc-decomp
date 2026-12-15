#include "FIL/File.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include <direct.h>
#include <io.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "FIL/FIL_Pub.h"
#include "FIL/FIL_pc.h"

unsigned char FIL_PC_g_ucInitMarker;

/* 0x0044D1A0 */
void FIL_fn_vFirstInit(void)
{
    if (FIL_g_ucFILModuleId == C_ucModuleNotInitialized)
        FIL_g_ucFILModuleId = Erm_fn_ucInitErrMsg();
    FIL_PC_g_ucInitMarker = 0xff;
}

/* 0x0050CC30 */
void FIL_PC_fn_vInitTempPath(void)
{
    char  *szTemp = FIL_PATH_BUFFER(10);
    size_t ulLen;

    FIL_PC_M_ulGetTempPath(FIL_PATH_BUFFER_SIZE, szTemp);

    if (szTemp[strlen(szTemp) - 1] == '\\' || szTemp[strlen(szTemp) - 1] == '/')
        szTemp[strlen(szTemp) - 1] = '\0';
}

/* 0x0050CA20 */
void __cdecl FIL_PC_fn_vSetSoundDir(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(1), szDirectory);
}
