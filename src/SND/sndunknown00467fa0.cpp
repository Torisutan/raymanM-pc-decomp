#define _CRTIMP
#include <stdio.h>
#include "SND/sndcunknown00478390.hpp"

using namespace usnd;

extern "C" char *FUN_00460B20(void);

extern "C" void FUN_00467FA0(char *szMessage, const char *szFile, int iLine)
{
    char szText[512];

    sprintf(szText, "Error detected in file %s at line %d\r\n", szFile, iLine);

    char                    szName[] = "sound.log";
    static CUnknown00478390 gs_oFiles;
    CUnknown00477EA0       *poFile = gs_oFiles.FUN_004786F0(FUN_00460B20(), szName, "");

    if (!poFile)
        poFile = gs_oFiles.FUN_00478530(FUN_00460B20(), szName, "");
    CUnknown00477EA0::FUN_00477EA0(poFile, szText);
}
