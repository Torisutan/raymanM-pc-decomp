#include "CPA_std.h"
#include <windows.h>
#include <direct.h>
#include <stdio.h>
#include <string.h>
#include "GAM/Specif/PC_DrawLock.h"
#include "GAM.h"
#include "HMU.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Material.h"
#include "GAM/GameEng.h"
#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
#include "GAM/Macros.h"
#include "GAM/ToolCam.h"
#include "GAM/Family.h"
#include "FIL/Specif/PC_File.h"

extern GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
extern void *fn_hGetDrawSemaphore(void);
extern void fn_vInitSoundStruct(void *p_vSndInit);
extern void FUN_00402EA0();
extern void __stdcall FUN_0056FD50(void *);
extern void SND_fn_iInitSound(void *);
extern void __stdcall SND_fn_bInitDataLoadSnd(char *);
extern void FUN_0042BFD0(void);
extern void VIG_fn_vCloseBigFileVignette(void);
extern void VIG_fn_vOpenBigFileVignette(char *);
extern void GLI_fn_vCloseBigFileTextures(void);
extern void GLI_fn_vOpenBigFileTextures(char *);
extern char *FUN_0042DBE0(void);
extern char *FUN_0042DB40(void);
extern void FUN_0050CB60(char *);
extern long FUN_005411D0(char *, long, long, long, long);
extern void FUN_00437F60(int, unsigned short, long);
SYSTEMTIME DAT_00879BC0;
long DAT_00879BE0;
extern char g_szTrueExePath[];
extern char DAT_0080F320[];
extern void __stdcall SND_fn_bAddDataDirectory(const char *);
extern unsigned char g_ucIsEdInGhostMode;
extern struct GLI_tdstMaterial_ *g_hMaterialForText;
extern void *FUN_004013E0(void);
extern void FUN_00403A50(void *, void *, long);
extern HINSTANCE GAM_PC_fn_hGetAppInstance(void);
extern void fn_vInitDefaultValuesForSoundVolumes(void);
extern void FUN_00417650(void);
extern void FUN_00440210(void);
extern void MTH_fn_vInit(void);
extern void fn_vFirstInitEngineClock(void);
extern void fn_vVerifySomeProgramVariables(void);
extern void fn_vInitFrameLenght(void);
extern void GAM_fn_vCreateGameDeviceAndViewPorts(void);
extern void GLI_PC_fn_vSetOverlayDevice(GLD_tdhDevice, GLD_tdhViewport, void *);
extern void VIG_fn_vInitVignette(void);
extern void FON_fn_vInitFonts(void);
extern void DEMO_fn_vAllocateMemory(void);
extern void FUN_00437E60(void);
extern void VIG_fn_vFreeVignette(void);
extern void VIG_fn_vLoadVignetteInStructure(char *);
extern void VIG_fn_vDisplayVignette(long);
extern void FUN_004013F0(void);
extern void FUN_00401400(void);
extern void fn_v_InitInterpol(void);
extern long GAM_fn_bInitSoundTypes(void);
extern void fn_vInitMicrosFunction(void);
extern void GAM_fn_vCreateListOfLevel(void);
extern void fn_vFirstInitObjectTypeStructure(void);
extern void PLD_fn_vLoadFix(void);
extern void PLA_fn_vCreateAndInitHeaps(void);
extern void fn_vFirstTimeInitCollisionGeometricObject(void);
extern void HIE_fn_vCreateMatrixStack(void);
extern void FUN_0050ED10(void);
extern void TFMT_vSetDefaultValuesCharacter(float, float, float);
extern void GLI_fn_vDoCompleteFadeOut(long);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation *);
extern unsigned char Erm_fn_ucInitErrMsg(void);
extern void HMU_fn_vFirstInit(void);
extern void GAM_fn_vReadUbiIniFileForGame(void);
extern void FUN_00441BA0(void);
extern void GAM_fn_vTreatExeParameters(void);
extern long FUN_0049CE00(void);
extern void GEO_xInitGEOError(void);
extern void IPT_fn_vFirstInitInput(void);
extern void RND_fn_vFirstInitRandom(void);
extern void FUN_005072A0(void);
extern void SAI_fn_vFirstInit(void);
extern void FIL_fn_vFirstInit(void);
extern void FON_fn_vFirstInit(void);
extern void AI_fn_vFirstInit(void);
extern void FUN_00524360(void);
extern void FUN_0053CB70(void);
extern void FUN_005410D0(void);
extern void VIG_fn_vFirstInit(void);
extern void FUN_00440610(void);
extern void FUN_0042D360(void);
extern void GLI_vSignalCurrentMemoryChannel(unsigned char);
extern void GAM_fn_vSetEngineInFixMode(void);
extern void PLD_fn_vLoadLevel(char *);
extern void FUN_0053DE90(void);
extern void SECT_fnvInitGlobalsForActivity(void);
extern void GAM_fn_vInitFamiliesToLoad(void);
extern void GAM_fn_vInitActorsToLoad(void);
extern long g_AlphabetCharacterPointer;
extern unsigned char GLI_g_bSaveFog;
extern unsigned char g_bInGameMenu;
extern unsigned char g_bBeginMapSoundEventFlag;
extern void GLI_vEndofGeometricLoad(void);
extern void fn_vInitAllObjectsWhenMapJustLoaded(void);
extern void CAM_fn_vInitCameras(void);
extern long g_hLoadedSuperObjectRoot;
long DAT_005AF790 = 1;
extern long AGO_g_iIndexOfClippedSprite;
extern unsigned long GLI_g_ulNbUnknown6152A0;
extern long *GLI_g_d_vUnknown61529C;
extern void FUN_00417600(long);
extern void SAI_fn_bInitAllWhen(long);
extern void fn_vInitDeadLoop(void);
extern void GAM_fn_vActualizeAllGameViewportSize(void);
extern void TXT_vInit(void);
extern long g_lSoundObjectTypeMusic;
extern void GAM_fn_vSaveBlockEventSlotMemory(long, long);
extern long __stdcall SND_fn_s32SendRequestSound(long indice, long channel, long type, SND_tduRefEvt evt, long prio, SND_td_pfn_vSoundCallback proc);
extern void IPT_fn_vResetInputEntry(void);
extern void PLA_fn_vInitHeaps(void);
extern char GLI_cGlobalFogIsOn;
extern void GLI_vInitWaterplaneModule(void);
extern void IPT_fn_vActivateAllEntryElements(void);
extern void IPT_fn_vReadInput(unsigned long);
extern void AGO_vInit(void);
extern void FUN_0042DA30(char *, char *, long, char *);
extern void GAM_MultiVP_fn_vInitMultiPlayerMode(void);
extern void GLD_PC_fn_vRestartFrameTimer(void);
extern void FUN_0040E460(void);
extern void FUN_0042B910(long);
extern void FUN_0042BAC0(long);
extern void FUN_00441a90(void);
extern void FUN_0040E4A0(void);
extern void __stdcall SND_fn_vKillAllObjectSound(void);
extern void fn_vDesInitDeadLoop(void);
extern void fn_vStopEngineClock(void);
extern void SPO_ReinitSuperimposedArray(void);
extern void fn_vKillAllAlwaysModel(void);
extern void fn_vLastDesinitAlwaysStructure(void);
extern void CINE_fn_pResetCineList(void);
extern void PLD_fn_vUnLoadLevelFamilies(void);
extern void fn_vDestroyAllHierarchy(HIE_tdstSuperObject *);
extern void fn_vLastDeinitMorphTaskList(void);
extern void FUN_00437F90(void);
extern void fn_vRemoveAllMicros(void);
extern void fn_vReputGameViewportCamera(void);
extern void FUN_004248B0(void);
extern void fn_vFreeLevelAllowedMemory(void);
extern void VID_fn_vPlayVideoIfAskedAfterLevel(void);
extern float *GLI_g_d_xNoise;
extern struct GLI_tdstMaterial_ *GLI_g_hQuadMaterial;

void FUN_0042BFD0(void)
{
    char szDirectory[260];
    char szSound[260];
    char szPath[260];

    _getcwd(szDirectory, 260);
    sprintf(szSound, "%s%s\\World\\Sound", FIL_PATH_BUFFER(0), "BIN");
    if (g_szTrueExePath[0])
        SND_fn_bAddDataDirectory(g_szTrueExePath);
    else
        SND_fn_bAddDataDirectory(szDirectory);
    strcat(szSound, "\\");
    SND_fn_bAddDataDirectory(szSound);
    sprintf(szPath, "%s%s\\", szSound, "ambiances");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "ambiance");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "bruitages");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "bruitage");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "musiques");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "musique");
    SND_fn_bAddDataDirectory(szPath);
    if (strcmp(DAT_0080F320, ""))
    {
        sprintf(szPath, "%s%s\\", szSound, DAT_0080F320);
        SND_fn_bAddDataDirectory(szPath);
    }
}

void FUN_0042C180(void)
{
    long a3_lSndInit[3];

    FUN_0056FD50(fn_szGetEngineDLLPath());
    fn_vInitSoundStruct(a3_lSndInit);
    SND_fn_iInitSound(a3_lSndInit);
    FUN_00402EA0(0);
    SND_fn_bInitDataLoadSnd("RaymanM");
}

void FUN_0042C1C0(void)
{
    char szPath[256];

    fn_vSetEngineDLLPath("DLL");
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World");
    fn_vSetWorldDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World\\Levels");
    fn_vSetLevelsDataPath(szPath);
    FUN_0042BFD0();
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\SaveGame");
    fn_vSetSaveGameDataPath(szPath);
    VIG_fn_vCloseBigFileVignette();
    sprintf(szPath, "%sBIN\\%s", FIL_PATH_BUFFER(0), FUN_0042DBE0());
    VIG_fn_vOpenBigFileVignette(szPath);
    GLI_fn_vCloseBigFileTextures();
    sprintf(szPath, "%sBIN\\%s", FIL_PATH_BUFFER(0), FUN_0042DB40());
    GLI_fn_vOpenBigFileTextures(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Vignette");
    fn_vSetVignettesDataPath(szPath);
    strcpy(szPath, "Videos");
    FUN_0050CB60(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Options");
    fn_vSetOptionsDataPath(szPath);
}

void FUN_0042C3D0(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.hDrawSem = fn_hGetDrawSemaphore();
    g_stEngineStructure.eInputMode = IM_Normal;
    g_stEngineStructure.eDisplayFixMode = DFM_DisplayAll;
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    g_stEngineStructure.ucPreviousLevel = 0;
    g_stEngineStructure.ucExitIdToQuitPrevLevel = 0;
    g_stEngineStructure.ucLevelGlobalCounter = 0;
    g_stEngineStructure.ucNumberOfPlayersInMultiMode = 1;
    g_stEngineStructure.ucNumberOfColumnsInMultiMode = 1;
    g_stEngineStructure.ucMiniScreenRatioInMultiMode = 0;
    memset(g_stEngineStructure.a_hSO_CurrentMainPlayers, 0, sizeof(g_stEngineStructure.a_hSO_CurrentMainPlayers));
}

void FUN_0042C470(void)
{
    char szIniPath[260];
    char szLanguage[256];
    int iVideo;

    GetWindowsDirectoryA(szIniPath, sizeof(szIniPath));
    strcat(szIniPath, "/UbiSoft/Ubi.ini");
    iVideo = GetPrivateProfileIntA("RaymanM", "YamakasiVideo", 1, szIniPath);
    GetPrivateProfileStringA("RaymanM", "Language", "English", szLanguage, 255, szIniPath);
    if (iVideo && !_stricmp(szLanguage, "French"))
    {
        FUN_005411D0("Videos\\Yamakasi.bik", 0, 0, 0, 0x4000);
        WritePrivateProfileStringA("RaymanM", "YamakasiVideo", "0", szIniPath);
    }
    FUN_005411D0("Videos\\Ubi.bik", 0, 0, 0, 0x4000);
    FUN_005411D0("Videos\\Intro.bik", 1, 0, 0, 0x4000);
}

void FUN_0042C580(void)
{
    FUN_00437F60(0, 0, 1500);
    FUN_00437F60(0, 1, 65534);
    FUN_00437F60(0, 2, 60000);
    FUN_00437F60(0, 3, 5000);
    FUN_00437F60(0, 4, 40000);
    FUN_00437F60(0, 5, 30000);
    FUN_00437F60(0, 6, 30000);
    FUN_00437F60(0, 7, 52000);
    FUN_00437F60(0, 8, 230000);
    FUN_00437F60(0, 9, 70000);
    FUN_00437F60(0, 10, 10000);
    FUN_00437F60(0, 11, 30000);
    FUN_00437F60(0, 12, 3000);
}

void fn_vFirstInitEngine(void)
{
    GetLocalTime(&DAT_00879BC0);
    DAT_00879BE0 = 0;
    FUN_00402EA0();
    fn_vInitDefaultValuesForSoundVolumes();
    FUN_00417650();
    FUN_00440210();
    FUN_0042C3D0();
    MTH_fn_vInit();
    g_ucIsEdInGhostMode = 0;
    fn_vFirstInitEngineClock();
    fn_vVerifySomeProgramVariables();
    fn_vInitFrameLenght();
    GAM_fn_vCreateGameDeviceAndViewPorts();
    GLI_PC_fn_vSetOverlayDevice(g_stEngineStructure.hGLDDevice, (GLD_tdhViewport)(g_stEngineStructure.a_hGLDFixViewport[0] - 1), g_stEngineStructure.hDrawSem);
    VIG_fn_vInitVignette();
    FON_fn_vInitFonts();
    DEMO_fn_vAllocateMemory();
    FUN_0042C470();
    FUN_00437E60();
    FUN_0042C1C0();
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
    VIG_fn_vDisplayVignette(1);
    FUN_0042C580();
    FUN_004013F0();
    FUN_00401400();
    fn_v_InitInterpol();
    FUN_0042C180();
    GAM_fn_bInitSoundTypes();
    fn_vInitMicrosFunction();
    GAM_fn_vCreateListOfLevel();
    fn_vFirstInitObjectTypeStructure();
    PLD_fn_vLoadFix();
    FUN_00403A50(GAM_PC_fn_hGetAppInstance(), FUN_004013E0(), 0);
    PLA_fn_vCreateAndInitHeaps();
    fn_vFirstTimeInitCollisionGeometricObject();
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    FUN_00402EA0();
    HIE_fn_vCreateMatrixStack();
    FUN_0050ED10();
    TFMT_vSetDefaultValuesCharacter(1.0f, 2.0f, 0.0f);
    GLI_xCreateMaterial(&g_hMaterialForText);
    GLI_xSetMaterialType(g_hMaterialForText, 0x4DDC47F6);
    GLI_fn_vDoCompleteFadeOut(4);
    g_stEngineStructure.stCineManager = 0;
}

void fn_vInitEngineWhenInitApplication(void)
{
    HMU_fn_vFirstInit();
    if (g_ucGameModuleId == 0xFF)
        g_ucGameModuleId = Erm_fn_ucInitErrMsg();
    fn_vComputeTempDataPath();
    GAM_fn_vReadUbiIniFileForGame();
    FUN_00441BA0();
    GAM_fn_vTreatExeParameters();
    g_stEngineStructure.eEngineMode = FUN_0049CE00() ? 10 : 1;
    GEO_xInitGEOError();
    IPT_fn_vFirstInitInput();
    RND_fn_vFirstInitRandom();
    FUN_005072A0();
    SAI_fn_vFirstInit();
    FIL_fn_vFirstInit();
    FON_fn_vFirstInit();
    AI_fn_vFirstInit();
    FUN_00524360();
    FUN_0053CB70();
    FUN_005410D0();
    VIG_fn_vFirstInit();
    FUN_00440610();
    FUN_0042D360();
    HMU_fn_vInitNormalFixMemory(600000);
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
    HMU_fn_vInitTempFixMemory(15000000);
    HMU_fn_vInitBinaryMemory(30000000);
    GAM_fn_vSetEngineInFixMode();
}

void FUN_0042C860(void)
{
    float a_xNear[C_ucMaxNbViewports];
    tdstEngineTimerStructure stEngineTimer;
    char szFirstLevelName[260];
    char szNextLevelName[260];
    FIL_tdxHandleToFileNameList hLevelNameList;
    tdeEngineMode eEngineMode;
    unsigned char ucPreviousLevel, ucExitIdToQuitPrevLevel;
    unsigned char ucIndex;
    void *hDrawSem;

    hLevelNameList = g_stEngineStructure.hLevelNameList;
    eEngineMode = g_stEngineStructure.eEngineMode;
    strcpy(szFirstLevelName, g_stEngineStructure.szFirstLevelName);
    strcpy(szNextLevelName, g_stEngineStructure.szNextLevelName);
    ucPreviousLevel = g_stEngineStructure.ucPreviousLevel;
    ucExitIdToQuitPrevLevel = g_stEngineStructure.ucExitIdToQuitPrevLevel;
    hDrawSem = g_stEngineStructure.hDrawSem;
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
        a_xNear[ucIndex] = ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear;
    stEngineTimer = g_stEngineStructure.stEngineTimer;
    PLD_fn_vLoadLevel(g_stEngineStructure.szLevelName);
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
    {
        ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[ucIndex];
        ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear = a_xNear[ucIndex];
    }
    ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[4];
    ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->xNear = a_xNear[4];
    strcpy(g_stEngineStructure.szFirstLevelName, szFirstLevelName);
    strcpy(g_stEngineStructure.szNextLevelName, szNextLevelName);
    g_stEngineStructure.ucExitIdToQuitPrevLevel = ucExitIdToQuitPrevLevel;
    g_stEngineStructure.ucPreviousLevel = ucPreviousLevel;
    g_stEngineStructure.hDrawSem = hDrawSem;
    g_stEngineStructure.stEngineTimer = stEngineTimer;
    g_stEngineStructure.hLevelNameList = hLevelNameList;
    g_stEngineStructure.eEngineMode = eEngineMode;
}

void fn_vInitLevelLoop(void)
{
    unsigned long i;
    char szLanguage[260];
    char *sz;
    int j;

    FUN_0053DE90();
    SECT_fnvInitGlobalsForActivity();
    FUN_0042C860();
    GAM_fn_vInitFamiliesToLoad();
    GAM_fn_vInitActorsToLoad();
    GLI_g_bSaveFog = 0;
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    g_AlphabetCharacterPointer = 0;
    g_bInGameMenu = 0;
    fn_vSetDisplayFlag(0, 1);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    GLI_vEndofGeometricLoad();
    fn_vInitAllObjectsWhenMapJustLoaded();
    CAM_fn_vInitCameras();
    g_hLoadedSuperObjectRoot = SECT_hFatherSector;
    for (i = 0; i < GLI_g_ulNbUnknown6152A0; i++)
        FUN_00417600(GLI_g_d_vUnknown61529C[i]);
    SAI_fn_bInitAllWhen(2);
    fn_vInitDeadLoop();
    GAM_fn_vActualizeAllGameViewportSize();
    TXT_vInit();
    if (g_stEngineStructure.eEngineMode == 5 || g_stEngineStructure.eEngineMode == 3)
    {
        if (g_bBeginMapSoundEventFlag)
        {
            GAM_fn_vSaveBlockEventSlotMemory(g_stBeginMapSoundEvent.Id, 0);
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, g_stBeginMapSoundEvent, 0, NULL);
        }
    }
    InitArrayOfDynamicFunction(g_a_pfnDynamicFunction);
    IPT_fn_vResetInputEntry();
    PLA_fn_vInitHeaps();
    DAT_005AF790 = 0;
    GLI_cGlobalFogIsOn = 0;
    GLI_vInitWaterplaneModule();
    IPT_fn_vActivateAllEntryElements();
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    AGO_vInit();
    szLanguage[0] = 0;
    FUN_0042DA30("RaymanM", "Language", 260, szLanguage);
    j = 0;
    g_stEngineStructure.ucCurrentLanguage = (unsigned char)j;
    for (; j < g_stEngineStructure.ucNbLanguages; j++)
    {
        if (!_stricmp(szLanguage, g_stEngineStructure.p_stLanguageTable[j].szLanguageCode))
        {
            g_stEngineStructure.ucCurrentLanguage = j;
            break;
        }
    }
    GAM_MultiVP_fn_vInitMultiPlayerMode();
    GLD_PC_fn_vRestartFrameTimer();
    AGO_g_iIndexOfClippedSprite = -1;
    FUN_0042B910(0);
    FUN_0042BAC0(0);
    FUN_0042B910(1);
    FUN_0042BAC0(1);
    FUN_0040E460();
    GLI_fn_vDoCompleteFadeOut(4);
}

void fn_vDesInitLevelLoop(void)
{
    FUN_00441a90();
    FUN_0040E4A0();
    GLI_g_d_xNoise = NULL;
    GLI_g_hQuadMaterial = NULL;
    SND_fn_vKillAllObjectSound();
    FUN_00402EA0(0);
    fn_vDesInitDeadLoop();
    fn_vStopEngineClock();
    SPO_ReinitSuperimposedArray();
    fn_vKillAllAlwaysModel();
    fn_vLastDesinitAlwaysStructure();
    CINE_fn_pResetCineList();
    PLD_fn_vUnLoadLevelFamilies();
    fn_vDesinitFamilyStructureForPriority(HMU_fn_ucGetLevelNormalMemoryBlock());
    fn_vDestroyAllHierarchy(gp_stActualWorld);
    fn_vLastDeinitMorphTaskList();
    FUN_00437F90();
    g_hLoadedSuperObjectRoot = 0;
    fn_vRemoveAllMicros();
    fn_vReputGameViewportCamera();
    FUN_004248B0();
    fn_vFreeLevelAllowedMemory();
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    if (g_stEngineStructure.eEngineMode == 6)
        VID_fn_vPlayVideoIfAskedAfterLevel();
}

void __stdcall FUN_0056FD50(void *p_vUnknown)
{
}
