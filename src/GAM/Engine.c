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
#include "GAM/DspFix.h"
#include "GLI/Texture.h"


unsigned char fn_bEndOfGame(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if (g_stEngineStructure.eEngineMode == 2)
        ucReturn = 1;
    return ucReturn;
}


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

extern int p_fn_vEngine;
extern int p_fn_vDisplayAll;
extern unsigned char g_bFrozenWhenStart;
extern void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);
extern void SAV2_fn_vUpdateVibrations(void);
extern int bChangedGamedataDirectory;
extern struct tdstDataPath_ g_stDataPath;
extern int strcasecmp(const char* s1, const char* s2);
extern char szLastFixLoaded[256];
extern void PLD_fn_vUnLoadFix(void);
extern void PLD_fn_vLoadFix(void);
extern void GAM_fn_vLoadTextures(void);
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern void ENG_vClearCop0Register24(void);
extern short fn_hGetGLDDevice(int lValue);
extern unsigned char ENG_bIsModeDeadLoop(void);
extern void AI_vBatchProccessOrder(void);
extern void GLI_vEndOfAI(void);
extern void SHW_fn_vGlobalInitShadowCounter(void);
extern unsigned char g_bSectorDisplayPriorityFixed;
extern unsigned char g_a4_ucSectorDisplayPriority[4];
extern unsigned char g_ucCurrentViewport;
extern char GLI_g_AfterEffect;
extern char GLI_g_StereoVisionMode;
extern void TakeCareOfCinemascopePS2(void);
extern void GLI_fn_vEndOfDisplay(void);
extern void fn_vClearPlayanimTempGeometricObjects(void);
extern int p_fn_vReadInput;
extern void DEMO_fn_vCloseFirstInit(void);
extern void fn_vBbFrameManagement(void);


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
