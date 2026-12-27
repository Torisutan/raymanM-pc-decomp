#include <stdio.h>
#include <string.h>
#include "MMG/Specif/PC_SNAReloc.h"
#include "MMG/Specif/PC_Init.h"
#include "AI.h"
#include "GAM/GamOpt.h"
#include "GAM/ZeMem.h"
#include "GAM/ObjType.h"
#include "GAM/GameEng.h"
#include "GAM/Specif/PC_Session.h"
#include "MGT/Specif/PC_MGT.h"
#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "GAM/TextFrmt.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "ERM/CpaError.h"
#include "GAM/Specif/PC_WinMain.h"
#include "SPO.h"
#include "POS.h"
#include "GAM/PlayAnim.h"
#include "SAI/SAI.h"
#include "GLI/Init_Gli.h"
#include "GLI/watrplan.h"
#include "GLI/light.h"
#include "GLI/Camera.h"
#include "FON/fonfont.h"
#include "AGO/AGO_pub.h"
#include "FIL/FIL_Pub.h"
#include "GAM/Always.h"
#include "SND/sndtype.h"
#include "SND/sndfile.h"
#include "GAM/Clock.h"
#include "SND/SND.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "IPT/IPT_Str.h"
#include "GLI.h"
#include "MTH/MTH_fopt.h"
#include "GLI/Specif/PC_Globals.h"
#include "SND/sound3D.h"
#include "SND/sndldbin.h"
#include "GLI/GLI_Defn.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "IPT/IPT_Main.h"
#include "GAM/Micros.h"
#include "GLI/GLD.h"
#include "MOR/MOR.h"
#include "MGT/MGTProto.h"
#include "GEO/GeoMem.h"
#include "IPT/IPT_Str.h"
#include "INO/INO.h"
#include "GAM/Family.h"
#include "FON/FonPub.h"
#include "GAM/GamSave.h"
#include "GAM/Input.h"
#include "GAM/ToolCam.h"
#include "FIL/Specif/PC_File.h"
#include "GAM/DspFix.h"
#include "GLI/Texture.h"

int g_bMinimalLoading = 0;

/* 0x0042CCC0 */
unsigned char fn_bEndOfGame(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if (g_stEngineStructure.eEngineMode == 2)
        ucReturn = 1;
    return ucReturn;
}

/* 0x0042CCD0 */
unsigned char fn_bEndOfOneStep(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if ((g_stEngineStructure.eEngineMode == 2) ||
        (g_stEngineStructure.eEngineMode == 6) ||
        (g_stEngineStructure.eEngineMode == 8))
    {
        ucReturn = 1;
    }
    return ucReturn;
}

extern GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
extern void *fn_hGetDrawSemaphore(void);
extern void FUN_00402EA0();
extern void FUN_0042BFD0(void);
extern void VIG_fn_vCloseBigFileVignette(void);
extern void VIG_fn_vOpenBigFileVignette(char *);
extern void GLI_fn_vCloseBigFileTextures(void);
extern void GLI_fn_vOpenBigFileTextures(char *);
extern char *FUN_0042DBE0(void);
extern char *FUN_0042DB40(void);
extern void *FUN_004013E0(void);
extern void FUN_00403A50(void *, void *, long);
extern HINSTANCE GAM_PC_fn_hGetAppInstance(void);
extern void VIG_fn_vFreeVignette(void);
extern void VIG_fn_vLoadVignetteInStructure(char *);
extern void VIG_fn_vDisplayVignette(long);
extern void PLD_fn_vLoadFix(void);
extern void fn_vInitDeadLoop(void);
extern void GAM_fn_vActualizeAllGameViewportSize(void);
extern long FUN_0049B370(void);
extern long FUN_0049CE10(void);
extern void fn_vFirstInitEngine(void);
extern void fn_vInitGameLoop(void);
void (*p_fn_vEngine)(int) = (void (*)(int))FUN_00402EA0;
void (*p_fn_vDisplayAll)(unsigned char) = (void (*)(unsigned char))FUN_00402EA0;
void (*p_fn_vReadInput)(void) = fn_vEngineReadInput;
extern void fn_vValidateAllOption(void);
extern void fn_vStartEngineClock(void);
extern void fn_vSaveEngineClock(void);
extern void GLI_fn_vInitInstantFadeIn(unsigned int);
extern unsigned char g_bFrozenWhenStart;
int bChangedGamedataDirectory = 0;
extern char szLastFixLoaded[];
extern void IPT_fn_vDesinitInput(void);
extern void PLD_fn_vUnLoadFix(void);
extern unsigned char fn_bEndOfGame(void);
extern void FUN_0049B6A0(void);
extern void AI_vBatchProccessOrder(void);
extern void FUN_0040FAA0(void);
extern void fn_vActualizeEngineClock(void);
extern void SHW_fn_vInitShadowCounter(void);
extern void fn_vClearPlayanimTempGeometricObjects(void);
extern void FUN_00439D50(void);
extern void HIE_fn_vInitMatrixStack(void);
extern unsigned char HIE_fn_bInitCameraMatrixStack(GLD_tdstViewportAttributes *);
extern void fn_vDisplayFix(unsigned char);
unsigned char g_bSectorDisplayPriorityFixed = 0;
unsigned char g_a4_ucSectorDisplayPriority[4];
unsigned char g_ucCurrentViewport = 0;
extern void fn_vDisplayAll(unsigned char _ucViewPortIndex);


void fn_vChooseTheGoodInit(void)
{
    char szFixName[256];
    char szPath[256];
    unsigned char bGSClient = 0;

    g_stEngineStructure.ucCurrentImportance = 10;
    switch (g_stEngineStructure.eEngineMode)
    {
    case 10:
        FUN_0049B370();
        FUN_00402EA0();
        FUN_00402EA0("Game communicating with GS Client !");
        p_fn_vEngine = (void (*)(int))FUN_00402EA0;
        p_fn_vDisplayAll = (void (*)(unsigned char))FUN_00402EA0;
        FUN_0049CE10();
        bGSClient = 1;
        g_stEngineStructure.eEngineMode = 1;
    case 1:
        fn_vFirstInitEngine();
        if (!bGSClient)
        {
            FUN_00402EA0();
            FUN_0049B370();
        }
        fn_vFreeNextLevelName();
        fn_vChangeEngineMode(3);
    case 3:
        GAM_fn_vActualizeAllGameViewportSize();
        fn_vInitGameLoop();
        p_fn_vEngine = fn_vEngine;
        p_fn_vDisplayAll = fn_vDisplayAll;
        fn_vChangeEngineMode(9);
        fn_vValidateAllOption();
        fn_vFreeNextLevelName();
        fn_vStartEngineClock();
        if (g_bFrozenWhenStart)
        {
            fn_vSaveEngineClock();
            g_stEngineStructure.bEngineFrozen = 1;
        }
        GLI_fn_vInitInstantFadeIn(4);
        break;
    case 5:
        if (bChangedGamedataDirectory)
        {
            bChangedGamedataDirectory = 0;
            sprintf(szPath, "%sBIN/fix.lvl", FIL_PATH_BUFFER(0));
            if (_stricmp(szLastFixLoaded, szPath))
            {
                SND_fn_vPurgeDataDirectory();
                FUN_0042BFD0();
                IPT_fn_vDesinitInput();
                PLD_fn_vUnLoadFix();
                PLD_fn_vLoadFix();
                FUN_00403A50(GAM_PC_fn_hGetAppInstance(), FUN_004013E0(), 0);
                GLI_fn_vCloseBigFileTextures();
                VIG_fn_vCloseBigFileVignette();
                sprintf(szFixName, "%sBIN\\%s", FIL_PATH_BUFFER(0), FUN_0042DB40());
                GLI_fn_vOpenBigFileTextures(szFixName);
                sprintf(szFixName, "%sBIN\\%s", FIL_PATH_BUFFER(0), FUN_0042DBE0());
                VIG_fn_vOpenBigFileVignette(szFixName);
                VIG_fn_vFreeVignette();
                VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
                VIG_fn_vDisplayVignette(1);
            }
        }
        p_fn_vEngine = fn_vEngine;
        p_fn_vDisplayAll = fn_vDisplayAll;
        fn_vInitLevelLoop();
        fn_vChangeEngineMode(9);
        fn_vValidateAllOption();
        GLI_fn_vInitInstantFadeIn(4);
        break;
    case 7:
        fn_vInitDeadLoop();
        fn_vValidateAllOption();
        fn_vChangeEngineMode(9);
        GLI_fn_vInitInstantFadeIn(4);
        break;
    default:
        M_GameFatalError(E_uwGameChooseTheGoodInitInvalidMode);
        break;
    }
}


void fn_vChooseTheGoodDesInit(void)
{
    switch (g_stEngineStructure.eEngineMode)
    {
    case 2:
        fn_vDesInitLevelLoop();
        PLD_fn_vUnLoadFix();
        fn_vLastDesinitEngine();
        break;

    case 6:

        fn_vDesInitLevelLoop();
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vChangeEngineMode(5);
        break;

    case 8:
        fn_vDesInitDeadLoop();
        fn_vChangeEngineMode(7);
        break;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodDesinitInvalidMode);
        break;
    }
}


void fn_vOneTrame(void)
{
    int i;
    unsigned char uc_ViewPortIndex;

    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    FUN_0049B6A0();
    if (!fn_bEndOfGame())
    {
        p_fn_vEngine(0);
        AI_vBatchProccessOrder();
        if (g_stEngineStructure.eEngineMode != 2)
        {
            if (g_stEngineStructure.eEngineMode != 8)
            {
                FUN_0040FAA0();
                if (!GLD_bFlipDeviceWithSynchro(g_stEngineStructure.hGLDDevice, 254))
                    M_GameFatalError(E_uwGameCantFlipDevice);
            }
            fn_vActualizeEngineClock();
            SHW_fn_vInitShadowCounter();
            GLD_bClearViewportWithChoice(g_stEngineStructure.hGLDDevice, 0, 3);
            if (g_bSectorDisplayPriorityFixed)
            {
                for (i = 0; i < 4; i++)
                {
                    uc_ViewPortIndex = g_a4_ucSectorDisplayPriority[i];
                    if (uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode)
                    {
                        g_ucCurrentViewport = uc_ViewPortIndex;
                        p_fn_vDisplayAll(uc_ViewPortIndex);
                    }
                }
            }
            else
            {
                for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
                {
                    g_ucCurrentViewport = uc_ViewPortIndex;
                    p_fn_vDisplayAll(uc_ViewPortIndex);
                }
            }
            g_ucCurrentViewport = 255;
            CAM_fn_vActualizeAViewport(4);
            HIE_fn_vInitMatrixStack();
            HIE_fn_bInitCameraMatrixStack(&g_stEngineStructure.a_stViewportAttr[4]);
            fn_vDisplayFix(4);
            fn_vClearPlayanimTempGeometricObjects();
            p_fn_vReadInput();
            FUN_00439D50();
        }
    }
}
