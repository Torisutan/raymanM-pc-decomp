#include "CPA_std.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "GLI/Memory.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Picture.h"

unsigned long g_ulUnknown006264F4 = 0;

extern BOOL FUN_00424B50(GLD_tdhDevice, GLD_tdhViewport, unsigned long, unsigned long, unsigned char *);
extern void FUN_0044B760(char *, FIL_tdstGF *);
extern void FUN_0044BF20(char *, FIL_tdstGF *);
extern void FUN_0044BAB0(char *, FIL_tdstGF *);
extern void FUN_0044C8D0(char *, FIL_tdstGF *);
extern void FUN_0042DA30(char *, char *, long, char *);

void FUN_00449F40(void)
{
    char szFormat[4];
    FIL_tdstGF stGF;
    char szFileName[260];
    unsigned char bFree;

    stGF.lWidth = (long)g_stEngineStructure.a_stViewportAttr[4].dwWidth;
    stGF.lHeight = (long)g_stEngineStructure.a_stViewportAttr[4].dwHeight;
    stGF.ucUnknown4 = 0;
    stGF.ucBytesPerPixel = 3;
    stGF.lUnknown10 = 0x378;
    stGF.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(stGF.lWidth * stGF.lHeight * 3, 1);
    FUN_00424B50(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[4], stGF.lWidth, stGF.lHeight, stGF.p_ucBitMap);
    bFree = FALSE;
    while (!bFree && g_ulUnknown006264F4 < 10000)
    {
        bFree = TRUE;
        sprintf(szFileName, "SnapShot\\Snap%04d.bmp", g_ulUnknown006264F4);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        sprintf(szFileName, "SnapShot\\Snap%04d.jpg", g_ulUnknown006264F4);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        sprintf(szFileName, "SnapShot\\Snap%04d.png", g_ulUnknown006264F4);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        sprintf(szFileName, "SnapShot\\Snap%04d.gf", g_ulUnknown006264F4);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        g_ulUnknown006264F4++;
    }
    g_ulUnknown006264F4--;
    strcpy(szFormat, "Bmp");
    FUN_0042DA30("RaymanM", "SnapShotFormat", 4, szFormat);
    sprintf(szFileName, "SnapShot\\Snap%04d.%s", g_ulUnknown006264F4, szFormat);
    if (!stricmp(szFormat, "Bmp"))
        FUN_0044B760(szFileName, &stGF);
    else if (!stricmp(szFormat, "Jpg"))
        FUN_0044BF20(szFileName, &stGF);
    else if (!stricmp(szFormat, "Png"))
        FUN_0044BAB0(szFileName, &stGF);
    else if (!stricmp(szFormat, "Gf"))
        FUN_0044C8D0(szFileName, &stGF);
    HMU_fn_vFree((void **)&stGF.p_ucBitMap, 1);
}
