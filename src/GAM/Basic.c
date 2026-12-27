#define D_SectInfo_StructureDefine
#include "GAM.h"
#include "GAM/Specif/PC_Init.h"
#include "GAM/Specif/PC_Basic.h"
#include "SPO/HieExt.h"
#include "GAM/Basic.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/Specif/PC_SectInfo.h"
#include "GAM/Specif/PC_SaveSlot.h"
#include "ERM/CpaError.h"
#include "TMR/TMR.h"
#include "GLI/Camera.h"
#include <stdlib.h>
#include <string.h>
#include "GAM/Specif/PC_DrawLock.h"
#include "AI/CAM_Tool.h"
#include "GAM/ErrGame.h"
#include "GAM/GamSave.h"
#include "GAM/Macros.h"
#include "TMR/TimerPrv.h"
#include "GAM/ToolCam.h"
#include "RND/RND_Main.h"
#include "FIL/Specif/PC_File.h"

char g_szCdRomExePath[260] = {0};

char g_szTrueExePath[260] = {0};

long g_iSoundOnHD = 0;

long g_iComplete = 0;


void GAM_fn_vCreateListOfLevel(void)
{
    char  szPath[260];
    FIL_tdxHandleToFileNameList hFileNameList;
    FIL_tdxHandleToFileNameListElement hFileNameListElement, hNextFileNameListElement;
    long i;


    sprintf(szPath, "%s/*", fn_szGetLevelsDataPath());
    hFileNameList = FIL_fn_hSearchFile(szPath, FILE_ATTRIBUTE_DIRECTORY);
    g_stEngineStructure.hLevelNameList = hFileNameList;

    if (LST2_M_DynamicGetNumberOfElements(&hFileNameList->hFileNameListAnchor) != 0)
    {
        LST2_M_DynamicForEachMovingElementOf(&hFileNameList->hFileNameListAnchor, hFileNameListElement, hNextFileNameListElement, i)
        {
            sprintf(szPath, "%s/%s/%s.%s",
                    fn_szGetLevelsDataPath(), hFileNameListElement->szFileName, hFileNameListElement->szFileName, "dsc");
            if (FIL_fn_bIsFileExist(szPath) == 0)
                FIL_fn_vDestroyOnElementInFileNameList(hFileNameListElement);
        }
    }
    else
    {

        sprintf(szPath, "%s\\%s/*",
                g_szCdRomExePath, fn_szGetLevelsDataPath());
        hFileNameList = FIL_fn_hSearchFile(szPath, FILE_ATTRIBUTE_DIRECTORY);
        g_stEngineStructure.hLevelNameList = hFileNameList;
        LST2_M_DynamicForEachMovingElementOf(&hFileNameList->hFileNameListAnchor, hFileNameListElement, hNextFileNameListElement, i)
        {
            sprintf(szPath, "%s\\%s/%s/%s.%s",
                    g_szCdRomExePath, fn_szGetLevelsDataPath(), hFileNameListElement->szFileName, hFileNameListElement->szFileName,
                    "dsc");
            if (FIL_fn_bIsFileExist(szPath) == 0)
                FIL_fn_vDestroyOnElementInFileNameList(hFileNameListElement);
        }
    }

    g_stEngineStructure.lSubMapNumber = GAM_M_MakeSubMapNumber(0xFF,0xFF);
}


void fn_vChangeEngineMode(tdeEngineMode eNewMode)
{

	if (g_stEngineStructure.eEngineMode == EM_ModeInvalid)
	{
		M_GameWarningError(E_uwGameChangeEngineModeOldMode);
	}
	if (eNewMode == EM_ModeInvalid || eNewMode >= NbTotalEngineMode)
	{
		M_GameFatalError(E_uwGameChangeEngineModeNewMode);
	}
	g_stEngineStructure.eEngineMode = eNewMode;
}

/* 0x0042D310 */
long __cdecl fn_lAToI(char *szString)
{

    if ((szString[0]<'0'&&szString[0]>'9')&&szString[0]!='+'&&szString[0]!='-')
    {
        M_GameFatalError(E_uwGameAToIBadEntry);
    }
    return atoi(szString);
}

#include "SND/sound3D.h"
#include "AI/AI_Proto.h"
#include "GAM/MainChar.h"
#include "GAM/PlayAnim.h"
#include "AI/Specif/PC_Function.h"
#include "GAM/Objinit.h"
#include "MEC/MecBase.h"
#include "GAM/Actions/cineinfo.h"
#include "SAI/SAI.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "MMG/Specif/PC_SNAReloc.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLD/Specif/DevVpt.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLI.h"
#include "GLI/Specif/PC_Texture.h"
#include "GEO/GeoMem.h"
#include "GAM/ZeMem.h"
#include "SAI/Sai_main.h"
#include "MMG/CpaMmg.h"
#include "GLI/Init_Gli.h"
#include "GAM/Specif/PC_GameITF.h"
#include "FIL/Specif/PC_Ini.h"
#include "FIL/Specif/PC_Ini.h"
#include "GAM/Actions/Specif/PC_MSPrtSrc.h"



extern void FUN_005410C0(void);


void FUN_0042D360(void)
{
    FUN_005410C0();
}


void fn_vSetFirstLevelName(char *_szName)
{
    strcpy(g_stEngineStructure.szFirstLevelName, _szName);
}

/* 0x0042D390 */
char* fn_p_szGetFirstLevelName(void)
{
    return g_stEngineStructure.szFirstLevelName;
}

extern char* Strchr(char* p_cString, int cChar);
extern char SAV2_g_LevelNameToSave[20];
extern void AskForLevelStart(void);
extern void PS2MC_fn_vStopPrompts(void);
extern void fn_vSetDoTransition(int bDoTransition);
extern int g_BlackScreenUntilNextMap;
extern MAT_tdstTransformation* POS_fn_hCopyMatrix(MAT_tdstTransformation* p_stDst, MAT_tdstTransformation* p_stSrc);
extern void GAM_fn_vPlaceCameraAfterTeleport(HIE_tdstSuperObject* _hCamera, MAT_tdstTransformation* hGlobalMatrix);


long fn_lAToI(char* _szNumber);
void fn_vSetLevelName(char* _szName)
{
    char* p_cDelimiter;
    long lSubMap;
    long lEntry;

    strcpy(g_stEngineStructure.szLevelName, _szName);
    p_cDelimiter = strchr(g_stEngineStructure.szLevelName, '$');
    if (p_cDelimiter == NULL)
        g_stEngineStructure.lSubMapNumber = 0;
    else
    {
        *p_cDelimiter++ = 0;
        if (g_stEngineStructure.lSubMapNumber == 0)
            lSubMap = 0;
        else
            lSubMap = fn_lAToI(p_cDelimiter);
        p_cDelimiter = strchr(p_cDelimiter, '$');
        if (p_cDelimiter == NULL)
            lEntry = 0;
        else
            lEntry = fn_lAToI(++p_cDelimiter);
        g_stEngineStructure.lSubMapNumber = ((lSubMap & 0xFFFF) << 16) + (lEntry & 0xFFFF);
    }
}


char* fn_p_szGetLevelName(void)
{
    return g_stEngineStructure.szLevelName;
}

/* 0x0042D440 */
int fn_lGetSubMapNumber(void)
{
    return g_stEngineStructure.lSubMapNumber;
}


void fn_vSetNextLevelName(char *_szName)
{
    strcpy(g_stEngineStructure.szNextLevelName, _szName);
}

/* 0x0042D470 */
char* fn_p_szGetNextLevelName(void)
{
    return g_stEngineStructure.szNextLevelName;
}

/* 0x0042D480 */
void fn_vFreeNextLevelName(void)
{
    g_stEngineStructure.szNextLevelName[0] = 0;
}


unsigned char fn_bIsNextLevelNameValid(void)
{
    return (unsigned char)(g_stEngineStructure.szNextLevelName[0] != 0);
}

/* 0x0042D4A0 */
void fn_vSetDisplayFlag(unsigned int ulFlag, unsigned char ucValue)
{
    fn_vSetGLIDisplayFlag(&g_stEngineStructure.ulDisplayMode, ulFlag, ucValue);
}

/* 0x0042D4C0 */
void fn_vSetGLIDisplayFlag(unsigned int* p_DisplayMode, unsigned int ulFlag, unsigned char ucValue)
{
    if (ulFlag == 0)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 0xFFFFFFFF;
        else
            *p_DisplayMode &= 0;
    }
    else if (ulFlag == 2)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 1;
        else
            *p_DisplayMode &= ~1;
    }
    else if (ulFlag == 1)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 2;
        else
            *p_DisplayMode &= ~2;
    }
    else if (ulFlag == 3)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 0x8000;
        else
            *p_DisplayMode &= ~0x8000;
    }
    else if (ulFlag == 4)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 0x1000;
        else
            *p_DisplayMode &= ~0x1000;
    }
    else if (ulFlag == 5)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 4;
        else
            *p_DisplayMode &= ~4;
    }
    else if (ulFlag == 6)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 0x400000;
        else
            *p_DisplayMode &= ~0x400000;
    }
}

static long GAM_gs_tdeLoadingMode = 0;
extern void HMU_fn_vSetMemoriesInFixMode(void);
extern void HMU_fn_vSetMemoriesInLevelMode(void);
extern unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void);
extern unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void);
extern void GLI_vSignalCurrentMemoryChannel(unsigned char ucChannel);


long fn_lAToI(char* _szNumber);
void GAM_fn_vAskToChangeLevel(char* szNewLevelName, ACP_tdxBool _bAskForAutosave)
{
    long lSubMapNumber;
    char szLevelName[80];
    char* p_cDelimiter;
    HIE_tdstSuperObject* hMaincharacter;
    MAT_tdstTransformation* hNewPosition;
    MAT_tdstTransformation* hGlobalMatrix;
    long lEntryNumber;
    HIE_tdstSuperObject* hSectorBeforeTeleport;
    HIE_tdstSuperObject* hSectorAfterTeleport;
    HIE_tdstSuperObject* hCamera;
    MTH3D_tdstVector stVertex;
    MTH3D_tdstVector stTemp;
    unsigned char uc_ViewPortIndex;

    if (g_bReInitAllDynamicActors)
    {
        fn_vReInitAllDynamicActors();
        g_bReInitAllDynamicActors = 0;
    }
    strcpy(szLevelName, szNewLevelName);
    p_cDelimiter = strchr(szLevelName, '$');
    if (p_cDelimiter == NULL)
    {
        fn_vSetNextLevelName(szNewLevelName);
        fn_vChangeEngineMode(6);
    }
    else
    {
        *p_cDelimiter++ = 0;
        if (_stricmp(szLevelName, fn_p_szGetLevelName()))
        {
            fn_vSetNextLevelName(szNewLevelName);
            fn_vChangeEngineMode(6);
        }
        else
        {
            lSubMapNumber = fn_lAToI(p_cDelimiter);
            if (lSubMapNumber != (long)((fn_lGetSubMapNumber() & 0xFFFF0000) >> 16))
            {
                hMaincharacter = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
                p_cDelimiter = strchr(++p_cDelimiter, '$');
                if (p_cDelimiter == NULL)
                    lEntryNumber = 0;
                else
                    lEntryNumber = fn_lAToI(++p_cDelimiter);
                hNewPosition = GAM_fn_hGetSubMapPosition(lSubMapNumber, lEntryNumber);
                if (hNewPosition)
                {
                    hSectorBeforeTeleport = M_GetMSHandle(hMaincharacter, SectInfo)->hCurrentSector;
                    hGlobalMatrix = hMaincharacter->hGlobalMatrix;
                    *hGlobalMatrix = *hNewPosition;
                    if (hMaincharacter->hFatherDyn != gp_stDynamicWorld)
                    {
                        if (M_GetMSHandle(hMaincharacter, StandardGame)->ucPlatFormType)
                        {
                            HIE_tdstSuperObject* hWorld = gp_stDynamicWorld;
                            HIE_M_vIsolate(hMaincharacter);
                            HIE_M_vAddHead(hWorld, hMaincharacter);
                        }
                        else
                        {
                            HIE_tdstSuperObject* hWorld = gp_stDynamicWorld;
                            HIE_M_vIsolate(hMaincharacter);
                            HIE_M_vAddTail(hWorld, hMaincharacter);
                        }
                    }
                    *(MAT_tdstTransformation*)SAI_fn_p_vGetTableValuePointerOf(&M_GetMSHandle(hMaincharacter, 3dData)->stGLIObjectMatrix, 0x32) = *hGlobalMatrix;
                    fn_vInitOneObject(hMaincharacter->hLinkedObject.p_stCharacter, 3);
                    HIE_fn_vComputeNewRelativeMatrix(hMaincharacter);
                    MEC_fn_vImposeActorMatrix(hMaincharacter);
                    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
                    {
                        hCamera = CAM_fn_hGetActiveCamera(uc_ViewPortIndex);
                        CAM_fn_vUpdateTargetPosition(M_GetMSHandle(hCamera, Cineinfo));
                        fn_vInitAveragePositionDatasIfNecessary(M_GetMSHandle(hCamera, Cineinfo));
                        MTH3D_M_vSetVectorElements(&stVertex, 0.0f, 2.0f, 2.0f);
                        MAT_fn_vApplyOnVertex(&stVertex, hGlobalMatrix, &stVertex);
                        CAM_fn_vForceCameraPos(hCamera, &stVertex);
                        MTH3D_M_vSetVectorElements(&stTemp, 0.0f, 0.0f, 1.0f);
                        CAM_fn_vForceCameraTgt(hCamera, (MTH3D_tdstVector *)&hGlobalMatrix->stTransformMatrix.stCol_3, &stTemp);
                        CAM_fn_vForceBestPosition(hCamera);
                    }
                    hSectorAfterTeleport = M_GetMSHandle(hMaincharacter, SectInfo)->hCurrentSector;
                    if (hSectorAfterTeleport != hSectorBeforeTeleport)
                    {
                        fn_vInitObjectsWhenPlayerChangeSector(hMaincharacter, hSectorAfterTeleport, hSectorBeforeTeleport);
                        fn_vSetLevelName(szNewLevelName);
                    }
                }
            }
        }
    }
}


void GAM_fn_vSetEngineInFixMode(void)
{
    GAM_gs_tdeLoadingMode = 0;
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
}


void GAM_fn_vSetEngineInLevelMode(void)
{
    GAM_gs_tdeLoadingMode = 1;
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
}


stLoadingLevelProperty GAM_g_a_stLoadingLevel_Properties[2];
unsigned short GAM_g_uwLoadingLevel = 0;
void GAM_fn_vSetLoadingLevel(char* _szLevelTag)
{
    char cI;

    GAM_g_uwLoadingLevel = 0;
    if (_szLevelTag == NULL)
        return;
    for (cI = 0; cI < 2; cI++)
    {
        if (_stricmp(GAM_g_a_stLoadingLevel_Properties[cI].szScriptTag, _szLevelTag) == 0)
        {
            GAM_g_uwLoadingLevel = GAM_g_a_stLoadingLevel_Properties[cI].uwMaskValue;
            break;
        }
    }
}


unsigned char fn_bIsEngineInPause(void)
{
    return g_stEngineStructure.bEngineIsInPaused;
}


tdeEngineMode fn_eGetEngineMode(void)
{
    return g_stEngineStructure.eEngineMode;
}


extern long HIE_gs_lCurrentFrame;
long g_lCurrentFrameSave = 0;
void fn_vSetEngineInPaused(void)
{
    g_stEngineStructure.bEngineIsInPaused = 1;
    g_lCurrentFrameSave = HIE_gs_lCurrentFrame;
    fn_vSaveEngineClock();
}


void fn_vResetEngineFromPaused(void)
{
    g_stEngineStructure.bEngineIsInPaused = 0;
    HIE_gs_lCurrentFrame = g_lCurrentFrameSave;
    fn_vLoadEngineClock();
}


unsigned char GAM_fn_vGetLoadingLevel(unsigned int _uiLevelTag)
{
    unsigned char bRet = (GAM_g_uwLoadingLevel & _uiLevelTag) != 0;
    return bRet;
}

/* 0x0042DF90 */
void GAM_fn_vGetRandomMapAndDemoName(char** pp_cMapName, char** pp_cDemoName)
{
    long lRandomValue;
    *pp_cMapName = 0;
    *pp_cDemoName = 0;
    if (g_stEngineStructure.ucNumberOfDemos > 0)
    {
        lRandomValue = RND_fn_lGetLongRandomValue(0, 0, g_stEngineStructure.ucNumberOfDemos - 1);
        *pp_cMapName = g_stEngineStructure.a_szDemoLevelName[lRandomValue];
        *pp_cDemoName = g_stEngineStructure.a_szDemoName[lRandomValue];
    }
}


void FUN_0042DFE0(void)
{
    char szRoot[5];
    unsigned long ulDrives;
    char szVolumeName[129];
    char szTitle[256];
    char szText[256];
    int i;

    ulDrives = GetLogicalDrives();
    strcpy(szRoot, "A:\\");
    g_szCdRomExePath[0] = 0;
    for (;;)
    {
        for (i = 0; i < 32; i++)
        {
            if (ulDrives & (1 << i))
            {
                szRoot[0] = (char)('A' + i);
                if (GetDriveTypeA(szRoot) == DRIVE_CDROM)
                {
                    GetVolumeInformationA(szRoot, szVolumeName, 0x80, NULL, NULL, NULL, NULL, 0);
                    if (_stricmp(szVolumeName, "RaymanM2") == 0)
                    {
                        sprintf(g_szCdRomExePath, "%c:%s", 'A' + i, "");
                        return;
                    }
                }
            }
        }
        sprintf(szText, "Please, insert %s CD in CDROM Drive", "Rayman M disk 2");
        sprintf(szTitle, "%s CD not found", "Rayman M");
        if (Erm_fn_iMessageBox(szText, szTitle, MB_RETRYCANCEL) == IDCANCEL)
            exit(-1);
    }
}

#include "GLI/PixFmt.h"
struct IDirect3DSurface8;
extern void FUN_0044C090(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
extern void FUN_0044BC10(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
extern void FUN_0044B880(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
extern void FUN_0044C300(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
extern void FUN_0044CD10(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
extern void FUN_0044AD70(FIL_tdstGF *p_stGF);
extern void FUN_00424AA0(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
extern unsigned char __cdecl FUN_00423F90(struct IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixel);
extern void __cdecl GLI_fn_vFreeSurfaceForBlit(struct IDirect3DSurface8 **pp_stSurface);
extern unsigned char *__cdecl FUN_00424080(struct IDirect3DSurface8 *p_stSurface);
extern void __cdecl FUN_004240B0(struct IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer);
extern void __cdecl FUN_004240D0(struct IDirect3DSurface8 *p_stSurface, GLD_tdstPixelFormat *p_stPixelFormat);
extern void FUN_00510a20(int NumeroVp, int Num, MTH_tdxReal *V1, MTH_tdxReal *V2, long p_vSurface, unsigned long ulWidth, unsigned long ulHeight);


unsigned char GAM_fn_bLoadBitmapForAGO(long NumeroBitmap, char *p_ucFilenameOrMemoryAddress, unsigned char ucType, long NumeroVp, MTH3D_tdstVector *p_stVect1, MTH3D_tdstVector *p_stVect2)
{
    char szFile[260];
    GLD_tdstPixelFormat stSrcFormat;
    GLD_tdstPixelFormat stDstFormat;
    FIL_tdstGF stGF;
    struct IDirect3DSurface8 *p_stSurface;
    unsigned char *p_ucBuffer;
    unsigned char *p_ucBitMap = NULL;
    unsigned char ucBitsPerPixel;
    unsigned char ucSurfaceBits;
    unsigned long ulWidth;
    unsigned long i;
    char *p_szPath;
    char *p_szName;

    if (ucType == 2)
    {
        FUN_00510a20(0, NumeroBitmap, (MTH_tdxReal *)p_stVect1, (MTH_tdxReal *)p_stVect2, 0, 0, 0);
        return 1;
    }
    if (ucType == 1)
    {
        p_szPath = p_ucFilenameOrMemoryAddress;
        p_szName = NULL;
    }
    else
    {
        strcpy(szFile, p_ucFilenameOrMemoryAddress);
        p_szPath = NULL;
        p_szName = szFile;
    }

    FUN_0044C090(p_szPath, p_szName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0044BC10(p_szPath, p_szName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0044B880(p_szPath, p_szName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0044C300(p_szPath, p_szName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0044CD10(p_szPath, p_szName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        return 0;

    ucBitsPerPixel = (unsigned char)(stGF.ucBytesPerPixel << 3);
    ulWidth = stGF.lWidth + (stGF.lWidth & 1);
    if (ulWidth != stGF.lWidth)
    {
        p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(ulWidth * stGF.lHeight * stGF.ucBytesPerPixel, 1);
        for (i = 0; i < stGF.lHeight; i++)
        {
            memcpy(p_ucBitMap + i * stGF.ucBytesPerPixel * ulWidth, stGF.p_ucBitMap + i * stGF.ucBytesPerPixel * stGF.lWidth, (unsigned long)(ucBitsPerPixel * stGF.lWidth) >> 3);
            memset(p_ucBitMap + (i * ulWidth + stGF.lWidth) * stGF.ucBytesPerPixel, 0, (ulWidth - stGF.lWidth) * stGF.ucBytesPerPixel);
        }
    }
    else
        p_ucBitMap = stGF.p_ucBitMap;

    ucSurfaceBits = FUN_00423F90(&p_stSurface, ulWidth, stGF.lHeight, ucBitsPerPixel);
    p_ucBuffer = FUN_00424080(p_stSurface);
    if (ucSurfaceBits == ucBitsPerPixel)
        memcpy(p_ucBuffer, p_ucBitMap, (unsigned long)(ucSurfaceBits * stGF.lHeight * ulWidth) >> 3);
    else if (ucSurfaceBits == 32 && ucBitsPerPixel == 24)
        FUN_00424AA0(p_ucBuffer, p_ucBitMap, ulWidth, stGF.lHeight);
    else if (ucSurfaceBits == 16 && ucBitsPerPixel == 24)
    {
        GLD_vBitmapConvert24bTo16bPixelFormat((unsigned short *)p_ucBuffer, p_ucBitMap, ulWidth, stGF.lHeight);
        GLD_vSetDefinedPixelFormat(&stSrcFormat, 12);
        FUN_004240D0(p_stSurface, &stDstFormat);
        GLD_vBitmapConvert16bPixelFormat(&stDstFormat, &stSrcFormat, (unsigned short *)p_ucBuffer, stGF.lHeight * ulWidth * 2);
    }
    else
    {
        if (p_ucBitMap != stGF.p_ucBitMap && p_ucBitMap != NULL)
            HMU_fn_vFree((void **)&p_ucBitMap, 1);
        FUN_0044AD70(&stGF);
        GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
        return 0;
    }
    FUN_004240B0(p_stSurface, &p_ucBuffer);
    FUN_00510a20(NumeroVp, NumeroBitmap, (MTH_tdxReal *)p_stVect1, (MTH_tdxReal *)p_stVect2, (long)p_stSurface, ulWidth, stGF.lHeight);
    FUN_0044AD70(&stGF);
    return 1;
}



void GAM_fn_vAskToChangeLevelWithTransition(char* szNewLevelName, ACP_tdxBool _bAskForAutosave)
{
    long lSubMapNumber;
    char szLevelName[80];
    char* p_cDelimiter;
    HIE_tdstSuperObject* hMaincharacter;
    MAT_tdstTransformation* hNewPosition;
    MAT_tdstTransformation* hGlobalMatrix;
    long lEntryNumber;
    HIE_tdstSuperObject* hSectorBeforeTeleport;
    HIE_tdstSuperObject* hSectorAfterTeleport;
    HIE_tdstSuperObject* hCamera;
    MTH3D_tdstVector stVertex;
    MTH3D_tdstVector stTemp;
    unsigned char uc_ViewPortIndex;

    if (g_bReInitAllDynamicActors)
    {
        fn_vReInitAllDynamicActors();
        g_bReInitAllDynamicActors = 0;
    }
    strcpy(szLevelName, szNewLevelName);
    p_cDelimiter = strchr(szLevelName, '$');
    if (p_cDelimiter == NULL)
    {
        fn_vSetNextLevelName(szNewLevelName);
        fn_vChangeEngineMode(6);
    }
    else
    {
        *p_cDelimiter++ = 0;
        if (_stricmp(szLevelName, fn_p_szGetLevelName()))
        {
            fn_vSetNextLevelName(szNewLevelName);
            fn_vChangeEngineMode(6);
        }
        else
        {
            lSubMapNumber = fn_lAToI(p_cDelimiter);
            if (lSubMapNumber != (long)((fn_lGetSubMapNumber() & 0xFFFF0000) >> 16))
            {
                hMaincharacter = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
                p_cDelimiter = strchr(++p_cDelimiter, '$');
                if (p_cDelimiter == NULL)
                    lEntryNumber = 0;
                else
                    lEntryNumber = fn_lAToI(++p_cDelimiter);
                hNewPosition = GAM_fn_hGetSubMapPosition(lSubMapNumber, lEntryNumber);
                if (hNewPosition)
                {
                    hSectorBeforeTeleport = M_GetMSHandle(hMaincharacter, SectInfo)->hCurrentSector;
                    hGlobalMatrix = hMaincharacter->hGlobalMatrix;
                    *hGlobalMatrix = *hNewPosition;
                    if (hMaincharacter->hFatherDyn != gp_stDynamicWorld)
                    {
                        if (M_GetMSHandle(hMaincharacter, StandardGame)->ucPlatFormType)
                        {
                            HIE_tdstSuperObject* hWorld = gp_stDynamicWorld;
                            HIE_M_vIsolate(hMaincharacter);
                            HIE_M_vAddHead(hWorld, hMaincharacter);
                        }
                        else
                        {
                            HIE_tdstSuperObject* hWorld = gp_stDynamicWorld;
                            HIE_M_vIsolate(hMaincharacter);
                            HIE_M_vAddTail(hWorld, hMaincharacter);
                        }
                    }
                    *(MAT_tdstTransformation*)SAI_fn_p_vGetTableValuePointerOf(&M_GetMSHandle(hMaincharacter, 3dData)->stGLIObjectMatrix, 0x32) = *hGlobalMatrix;
                    fn_vInitOneObject(hMaincharacter->hLinkedObject.p_stCharacter, 3);
                    HIE_fn_vComputeNewRelativeMatrix(hMaincharacter);
                    MEC_fn_vImposeActorMatrix(hMaincharacter);
                    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
                    {
                        hCamera = CAM_fn_hGetActiveCamera(uc_ViewPortIndex);
                        CAM_fn_vUpdateTargetPosition(M_GetMSHandle(hCamera, Cineinfo));
                        fn_vInitAveragePositionDatasIfNecessary(M_GetMSHandle(hCamera, Cineinfo));
                        MTH3D_M_vSetVectorElements(&stVertex, 0.0f, 2.0f, 2.0f);
                        MAT_fn_vApplyOnVertex(&stVertex, hGlobalMatrix, &stVertex);
                        CAM_fn_vForceCameraPos(hCamera, &stVertex);
                        MTH3D_M_vSetVectorElements(&stTemp, 0.0f, 0.0f, 1.0f);
                        CAM_fn_vForceCameraTgt(hCamera, (MTH3D_tdstVector *)&hGlobalMatrix->stTransformMatrix.stCol_3, &stTemp);
                        CAM_fn_vForceBestPosition(hCamera);
                    }
                    hSectorAfterTeleport = M_GetMSHandle(hMaincharacter, SectInfo)->hCurrentSector;
                    if (hSectorAfterTeleport != hSectorBeforeTeleport)
                    {
                        fn_vInitObjectsWhenPlayerChangeSector(hMaincharacter, hSectorAfterTeleport, hSectorBeforeTeleport);
                        fn_vSetLevelName(szNewLevelName);
                    }
                }
            }
        }
    }
}
