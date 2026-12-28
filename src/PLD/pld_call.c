#include "CPA_std.h"
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "HMU.h"
#include "GAM/GameEng.h"
#include "GAM/Family.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "FON/fonfont.h"
#include "GAM/ObjType.h"
#include "GAM/Always.h"
#include "GAM/Initeng.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Specif/PC_Init.h"
#include "GAM/Actions/3dData.h"
#include "SAI/SAI.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLI_BigGlobals.h"
#define D_RND_Input_StructureDefine
#include "RND/RND.h"
#include "cdapfn.h"
#include "IPT/IPT_Str.h"
#include "TXT/DisplayText.h"
#include "GAM/PlayAnim/Interpol/a3x_int.h"
#include "GAM/STRUCTUR/Input_s.h"

extern tdstStackInfos g_tdstStackInfos[100][13];
extern long g_ax_pA3dGENERAL[100];
extern long g_ax_pVectors[100];
extern long g_ax_pQuaternions[100];
extern long g_ax_pHierarchies[100];
extern long g_ax_pNTTO[100];
extern long g_ax_pOnlyFrames[100];
extern long g_ax_pChannels[100];
extern long g_ax_pFramesNumOfNTTO[100];
extern long g_ax_pFramesKFIndex[100];
extern long g_ax_pKeyFrames[100];
extern long g_ax_pEvents[100];
extern long g_ax_pMorphData[100];
extern long g_ax_pDeformations[100];

unsigned short DAT_005AF158[241] =
{
    0x1, 0x1, 0x80, 0xC, 0x30, 0x9C, 0x10, 0x18, 0x158, 0x190, 0xC, 0xC,
    0x14, 0x64, 0xC, 0x120, 0x8, 0x28, 0xC, 0xC, 0x38, 0x34, 0xC, 0x10,
    0xC, 0xC, 0xC, 0x8, 0x26, 0x10, 0x8, 0xC, 0xC, 0x3C, 0x10, 0x10,
    0xC, 0x14, 0x18, 0x4, 0x2, 0x54, 0x4C, 0x4C, 0xC, 0x8, 0x38, 0x4,
    0x4, 0x8, 0x8, 0xC, 0x8, 0x10, 0x70, 0x2C, 0x24, 0x8, 0xC, 0x10,
    0x8, 0x8, 0x8, 0x188, 0xCC, 0xC, 0x48, 0x18, 0x10, 0x8, 0x18, 0x6,
    0x6, 0x4, 0x24, 0x20, 0x2, 0x2, 0x10, 0x44, 0xC, 0x24, 0x4, 0x24,
    0x6, 0x8, 0x8, 0x8, 0x8, 0x64, 0xC, 0x14C, 0x1D4, 0x328, 0x14C, 0x88,
    0x154, 0x16C, 0x28, 0x1C, 0x10, 0x7C, 0x1C, 0x1C, 0x10, 0x6, 0xDC, 0x1ADC,
    0xC, 0x124, 0x20, 0x1, 0x1, 0x14, 0x18, 0x110, 0x1C, 0xC, 0xC, 0xC,
    0xC, 0x20, 0x8, 0x8, 0x8, 0x4, 0x10, 0x10, 0x10, 0x18, 0xC, 0x68,
    0x8, 0x60, 0x14, 0xC, 0x7C, 0x258, 0x14, 0xE0, 0x24, 0x10, 0x8, 0xC,
    0xC, 0xC, 0xC, 0xC, 0xC, 0x4C, 0x8, 0x18, 0x2C, 0x10, 0xC, 0x8,
    0x8, 0x8, 0x1C, 0x18, 0x18, 0x10, 0xC, 0x40, 0x18, 0xC, 0x10, 0x8,
    0xC, 0x8, 0x8, 0xC, 0xC, 0xC, 0x8, 0xC, 0x8, 0xC, 0xC, 0xC,
    0xC, 0xC, 0xC, 0xC, 0x14, 0x14, 0x3C, 0x4, 0xE, 0x10, 0x24, 0xC,
    0x1C, 0xC, 0x14, 0x24, 0x14, 0xC, 0x8, 0xC, 0x14, 0x8, 0x28, 0xC,
    0x8, 0xC, 0xDC, 0x10, 0xC, 0x10, 0xC, 0x14, 0xC, 0x14, 0x6, 0xDC,
    0x4, 0x4, 0x8, 0x18, 0x4, 0xC, 0x48, 0x2A, 0x40, 0x10, 0x54, 0xE,
    0x6, 0x12B2, 0x18, 0x8, 0x4, 0x4, 0x70, 0xF0, 0x8, 0x10, 0x34, 0xC,
    0x10,
};
char DAT_006152F8[8] = {0};
char DAT_005AF33C[8] = "I";
char szLastFixLoaded[256];

typedef struct PLD_tdstLinksOfSuperObject_
{
    HIE_tdstSuperObject *a6_hLinks[6];
} PLD_tdstLinksOfSuperObject;
PLD_tdstLinksOfSuperObject *g_a_LinksOfSuperObjectInFix;

extern char *PLD_szLocationFromAreaId(long eAreaId, char *szName);
extern void MNC_fn_pcUnLoadArea(long _lAreaId);
extern long *MNC_fn_pcLoadArea(char *_szAreaName, long _lAreaId);
extern void __stdcall SND_fn_bUnloadBank(char *szBank);
extern unsigned char fn_bGetFamilyProperty(tdxHandleToFamilyList h_Family, unsigned char ucPropertyMask);
extern unsigned char fn_ucFindFamilyIdOfFamilyType(int otType);
extern unsigned char fn_ucFindPersonalIdOfPersonalType(int otType);
extern unsigned char GAM_fn_bIsActorToLoad(unsigned char ucActorId);
extern void VIG_fn_vFreeVignette(void);
extern void FUN_004083F0(GLD_tdhDevice hDevice);

void FUN_0042A380(unsigned long *p_ulValue, unsigned long ulAlign)
{
    if (*p_ulValue % ulAlign)
        *p_ulValue = *p_ulValue - *p_ulValue % ulAlign + ulAlign;
}

void FUN_0042A3A0(long lType, long lNumber, char **p_pSource, void *p_vDest)
{
    memcpy(p_vDest, *p_pSource, DAT_005AF158[lType] * lNumber);
    *p_pSource += DAT_005AF158[lType] * lNumber;
}

long *PLD_fn_pcLoadArea(long lType, char *szName)
{
    char *szFile;

    szFile = PLD_szLocationFromAreaId(lType, szName);
    if (lType == 0)
        strcpy(szLastFixLoaded, szFile);
    return MNC_fn_pcLoadArea(szFile, lType);
}

char *FUN_0042A430(unsigned char ucId)
{
    sprintf(DAT_006152F8, "%d", ucId);
    return DAT_006152F8;
}

char *FUN_0042A460(unsigned char ucId)
{
    sprintf(&DAT_005AF33C[1], "%d", ucId);
    return DAT_005AF33C;
}

typedef struct FIL_tdstFoundFile_
{
    struct FIL_tdstFoundFile_ *p_stNext;
    long lUnknown4;
    long lUnknown8;
    char *szName;
} FIL_tdstFoundFile;

typedef struct _tdstFixInfo_
{
    unsigned long ulNbObject;
    struct tdstEngineObject_ *a20_stObjects[20];
} _tdstFixInfo;

extern _tdstFixInfo g_stFixInfo;
extern void PLD_fn_vLoadFix(void);
CDAPFN_DECLARE_GLOBAL(PLD_fn_vLoadFix);
CDAPFN_DEFINE_RECORDS(PLD_fn_vLoadFix);
extern unsigned long DAT_007C8FE0;
long DAT_0084E280;
unsigned long *g_a_u32SoundEventTable;
unsigned long g_ulSoundEventTableIndexInFix;
extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
extern long VID_g_stGeneralVideos[];
extern char g_szCdRomExePath[];
extern void FUN_00402EA0();
extern FIL_tdstFoundFile *FUN_0044D1F0(char *szMask, long lAttributes);
extern void FUN_0044D230(char *szMask, long lAttributes, FIL_tdstFoundFile *p_stList);
extern void PLD_fn_vReadAnimationsBanks(char **_ppcCMBAddress, int iStartBank, int iNumberOfBanks);
extern int __stdcall SND_fn_bLoadBank(char *szBank);
extern void __stdcall SND_fn_vFinishLoad(char *szBank);
extern unsigned long __stdcall SND_fn_pstGetBlockEventFromId(unsigned long ulId);
extern void SHW_fn_vInitShadow(GLD_tdhDevice hDevice, short xParam);
__declspec(dllimport) int __stdcall MessageBoxA(void *hWnd, char *szText, char *szCaption, unsigned int uiType);

extern long DAT_00879BE0;
extern unsigned char g_bFrozenWhenStart;
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
extern HIE_tdstSuperObject *gp_stActualWorld;
extern HIE_tdstSuperObject *gp_stInactiveDynamicWorld;
extern HIE_tdstSuperObject *SECT_hFatherSector;
extern HIE_tdstSuperObject *g_hCharacterLauchingSoundEvents;
extern unsigned char IPO_g_ucNumberOfRLITables;
extern long COL_g_lMaxNumberOfTaggedFaces;
extern unsigned long GLI_g_ulNbUnknown6152A0;
extern void **GLI_g_d_vUnknown61529C;
extern void **GLI_g_d_vUnknown6152A4;
extern struct GLI_tdstMaterial_ **GLI_g_pArrayOfVisualMaterial;
extern unsigned long GLI_g_ulNumberOfVisualMaterials;
extern void *g_hDemoSOList;
extern unsigned char g_bBeginMapSoundEventFlag;
extern void FUN_0040DB90(void *);
extern void FUN_00415570(void *);
extern void GLI_vSignalCurrentMemoryChannel(unsigned char);
extern void VIG_fn_vLoadVignetteInStructure(char *);
extern void VIG_fn_vDisplayVignette(long);
extern void VIG_fn_vAddBarToVignette(void);
extern void VIG_fn_vAddToProgressBar(long);
extern void VIG_fn_vRefreshActualVignette(void);
extern void __stdcall SND_fn_bInitDataLoadSnd(char *);
extern char *fn_p_szGetLevelName(void);
extern unsigned char GAM_fn_bIsFamilyToLoad(unsigned char);
extern void GAM_fn_vInitFamiliesToLoad(void);
extern void GAM_fn_vSetFamilyToLoad(struct tdstFamilyList_ *);
extern void FUN_0042ACF0(char *, unsigned char);
extern char *FUN_0042A460(unsigned char);

#define PLD_M_vRead(_xType, _xDest) \
    _xDest = *(_xType *)p_cAddress; \
    p_cAddress += 4

void CDAPFN0506_X_PLD_fn_vLoadFix(void)
{
    CDAPFN_ENDMARK_X(PLD_fn_vLoadFix);
}

void PLD_fn_vLoadFix(void)
{
    char *p_cAddress;
    char *p_cStart;
    char *p_cAnimAddress;
    char szPath[100];
    char szUnused[32];
    unsigned char ucLength;
    unsigned long i;
    unsigned long ulNbTextures;
    unsigned long ulClass;
    unsigned long *p_ulEvent;
    unsigned long ulRandomIndex;
    FIL_tdstFoundFile *p_stFile;
    HIE_tdstSuperObject *hSuperObject;
    char *p_cName;

    p_cAddress = p_cStart = (char *)PLD_fn_pcLoadArea(0, NULL);
    HMU_fn_vSetMemoriesInFixMode();
    p_cAddress += 12;
    PLD_M_vRead(unsigned long, ulClass);
    if (ulClass == 0)
        MessageBoxA(NULL, "Error : data are debug but engine is release !", "Error", 0);
    p_cAddress += 8;
    PLD_M_vRead(unsigned long, DAT_007C8FE0);
    FUN_0042A3A0(0xC8, 1, &p_cAddress, &FON_g_stGeneral);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNumberOfLevels);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNumberOfDemos);
    for (i = 0; i < g_stEngineStructure.ucNumberOfDemos; i++)
        FUN_0042A3A0(0x6F, 12, &p_cAddress, g_stEngineStructure.a_szDemoName[i]);
    for (i = 0; i < g_stEngineStructure.ucNumberOfDemos; i++)
        FUN_0042A3A0(0x6F, 12, &p_cAddress, g_stEngineStructure.a_szDemoLevelName[i]);
    sprintf(szPath, "Demos\\*.sav");
    p_stFile = FUN_0044D1F0(szPath, 0x21);
    if (g_szCdRomExePath[0])
    {
        sprintf(szPath, "%s\\Demos\\*.sav", g_szCdRomExePath);
        FUN_0044D230(szPath, 0x21, p_stFile);
    }
    g_stEngineStructure.ucNumberOfDemos = 0;
    for (p_stFile = p_stFile->p_stNext; p_stFile; p_stFile = p_stFile->p_stNext)
    {
        ucLength = (unsigned char)strlen(p_stFile->szName);
        if (stricmp(&p_stFile->szName[ucLength - 4], ".sav") == 0)
        {
            p_cName = strrchr(p_stFile->szName, '\\');
            *p_cName = 0;
            p_cName++;
            strcpy(g_stEngineStructure.a_szDemoName[g_stEngineStructure.ucNumberOfDemos], p_cName);
            strcpy(g_stEngineStructure.a_szDemoLevelName[g_stEngineStructure.ucNumberOfDemos], p_stFile->szName);
            g_stEngineStructure.ucNumberOfDemos++;
        }
    }
    for (i = 0; i < g_stEngineStructure.ucNumberOfLevels; i++)
        FUN_0042A3A0(0x6F, 30, &p_cAddress, g_stEngineStructure.a_szLevelName[i]);
    FUN_0042A3A0(0x6F, 30, &p_cAddress, szUnused);
    FUN_0042A3A0(0x6F, 30, &p_cAddress, g_stEngineStructure.szNextLevelName);
    FUN_0042A3A0(0x6F, 30, &p_cAddress, g_stEngineStructure.szFirstLevelName);
    FUN_00402EA0();
    p_cAddress += 4 - ((unsigned long)p_cAddress & 3);
    PLD_M_vRead(unsigned char, g_stEngineStructure.ucNbLanguages);
    PLD_M_vRead(tdstLanguageStructure *, g_stEngineStructure.p_stLanguageTable);
    PLD_M_vRead(unsigned long, ulNbTextures);
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_gs_aDEFTableOfTextureAlreadyRead[i]);
    }
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vRead(unsigned long, GLI_gs_aDEFTableOfTextureMemoryChannels[i]);
    }
    FUN_0042A3A0(0x6B, 1, &p_cAddress, &IPT_g_hInputStructure);
    PLD_M_vRead(struct IPT_tdstKeyAndPadDefine_ *, IPT_gd_hKeyAndPadDefine);
    FUN_0042A3A0(0x6A, 1, &p_cAddress, &g_st_3DOS_EntryActions);
    PLD_M_vRead(unsigned long, g_stFixInfo.ulNbObject);
    if (g_stFixInfo.ulNbObject)
    {
        g_a_LinksOfSuperObjectInFix = (PLD_tdstLinksOfSuperObject *)HMU_fn_p_vMalloc(g_stFixInfo.ulNbObject * sizeof(PLD_tdstLinksOfSuperObject), 1);
        memset(g_a_LinksOfSuperObjectInFix, 0, g_stFixInfo.ulNbObject * sizeof(PLD_tdstLinksOfSuperObject));
    }
    else
        g_a_LinksOfSuperObjectInFix = NULL;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        PLD_M_vRead(struct tdstEngineObject_ *, g_stFixInfo.a20_stObjects[i]);
        hSuperObject = g_stFixInfo.a20_stObjects[i]->h_StandardGame->h_SuperObject;
        if (hSuperObject)
            memcpy(&g_a_LinksOfSuperObjectInFix[i], &hSuperObject->hFirstElementDyn, sizeof(PLD_tdstLinksOfSuperObject));
    }
    ulRandomIndex = RND_g_stRandomStructure.a_ulIndex[0];
    FUN_0042A3A0(0xD7, 1, &p_cAddress, &RND_g_stRandomStructure);
    RND_g_stRandomStructure.a_ulIndex[0] = ulRandomIndex;
    SND_fn_bLoadBank("fixe");
    SND_fn_vFinishLoad("fixe");
    PLD_M_vRead(unsigned long, g_ulSoundEventTableIndexInFix);
    PLD_M_vRead(unsigned long *, g_a_u32SoundEventTable);
    for (i = 0; i < g_ulSoundEventTableIndexInFix; i++)
    {
        p_ulEvent = (unsigned long *)(p_cStart + g_a_u32SoundEventTable[i]);
        if (DAT_0084E280 != -1)
            *p_ulEvent = SND_fn_pstGetBlockEventFromId(*p_ulEvent);
        else
            *p_ulEvent = 0;
    }
    g_ucNbFontBitmap = *(unsigned char *)p_cAddress;
    p_cAddress++;
    g_NbFont = *(unsigned char *)p_cAddress;
    p_cAddress++;
    FUN_0042A3A0(0xE5, g_NbFont, &p_cAddress, g_ListOfFonts);
    FUN_0042A380((unsigned long *)&p_cAddress, 4);
    for (i = 0; i < g_ucNbFontBitmap; i++)
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, g_TabBitmapFont[i].p_TextureData);
    }
    FUN_0042A3A0(0xE6, 1, &p_cAddress, VID_g_stGeneralVideos);
    p_cAnimAddress = *(char **)p_cAddress;
    PLD_fn_vReadAnimationsBanks(&p_cAnimAddress, 0, 1);
    SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 1);
    CDAPFN_ENDMARK(PLD_fn_vLoadFix);
}

#define PLD_M_vReadBank(_a_lTable, _iStack) \
    if (g_tdstStackInfos[i][_iStack].ulMaxPos > 0) \
    { \
        _a_lTable[i] = *(long *)*_ppcCMBAddress; \
        *_ppcCMBAddress += 4; \
    }

void PLD_fn_vReadAnimationsBanks(char **_ppcCMBAddress, int iStartBank, int iNumberOfBanks)
{
    int i;

    FUN_0042A3A0(0xB9, iNumberOfBanks * 13, _ppcCMBAddress, g_tdstStackInfos[iStartBank]);
    for (i = iStartBank; i < iStartBank + iNumberOfBanks; i++)
    {
        PLD_M_vReadBank(g_ax_pA3dGENERAL, 0)
        PLD_M_vReadBank(g_ax_pVectors, 1)
        PLD_M_vReadBank(g_ax_pQuaternions, 2)
        PLD_M_vReadBank(g_ax_pHierarchies, 3)
        PLD_M_vReadBank(g_ax_pNTTO, 4)
        PLD_M_vReadBank(g_ax_pOnlyFrames, 5)
        PLD_M_vReadBank(g_ax_pChannels, 6)
        PLD_M_vReadBank(g_ax_pFramesNumOfNTTO, 7)
        PLD_M_vReadBank(g_ax_pFramesKFIndex, 8)
        PLD_M_vReadBank(g_ax_pKeyFrames, 9)
        PLD_M_vReadBank(g_ax_pEvents, 10)
        PLD_M_vReadBank(g_ax_pMorphData, 11)
        PLD_M_vReadBank(g_ax_pDeformations, 12)
    }
}

void PLD_fn_vClearAnimationsBanks(int iStartBank, int iNumberOfBanks)
{
    int iEndBank;
    int i;

    iEndBank = iStartBank + iNumberOfBanks;
    for (i = iStartBank; i < iEndBank; i++)
    {
        g_tdstStackInfos[i][0].ulMaxPos = 0;
        g_ax_pA3dGENERAL[i] = 0;
        g_tdstStackInfos[i][1].ulMaxPos = 0;
        g_ax_pVectors[i] = 0;
        g_tdstStackInfos[i][2].ulMaxPos = 0;
        g_ax_pQuaternions[i] = 0;
        g_tdstStackInfos[i][3].ulMaxPos = 0;
        g_ax_pHierarchies[i] = 0;
        g_tdstStackInfos[i][4].ulMaxPos = 0;
        g_ax_pNTTO[i] = 0;
        g_tdstStackInfos[i][5].ulMaxPos = 0;
        g_ax_pOnlyFrames[i] = 0;
        g_tdstStackInfos[i][6].ulMaxPos = 0;
        g_ax_pChannels[i] = 0;
        g_tdstStackInfos[i][7].ulMaxPos = 0;
        g_ax_pFramesNumOfNTTO[i] = 0;
        g_tdstStackInfos[i][8].ulMaxPos = 0;
        g_ax_pFramesKFIndex[i] = 0;
        g_tdstStackInfos[i][9].ulMaxPos = 0;
        g_ax_pKeyFrames[i] = 0;
        g_tdstStackInfos[i][10].ulMaxPos = 0;
        g_ax_pEvents[i] = 0;
        g_tdstStackInfos[i][11].ulMaxPos = 0;
        g_ax_pMorphData[i] = 0;
        g_tdstStackInfos[i][12].ulMaxPos = 0;
        g_ax_pDeformations[i] = 0;
    }
}

void FUN_0042ACF0(char *szName, unsigned char ucId)
{
    long *p_lData;
    char *p_cSource;

    p_lData = PLD_fn_pcLoadArea(ucId, szName);
    if (p_lData)
    {
        p_cSource = (char *)(p_lData + 1);
        PLD_fn_vReadAnimationsBanks(&p_cSource, ucId, 1);
    }
}

void FUN_0042AD30(unsigned char ucId)
{
    PLD_fn_vClearAnimationsBanks(ucId, 1);
    MNC_fn_pcUnLoadArea(ucId);
}

void PLD_fn_vLoadLevel(char *_szLevelName)
{
    char *p_cAddress;
    char *p_cStart;
    char *p_cAnimAddress;
    char szAnimName[32];
    char szBankName[1024];
    unsigned long i;
    unsigned long ulClass;
    unsigned long ulTempMemSize;
    unsigned long ulNbTextures;
    unsigned long ulMapSoundEventId;
    unsigned long ulNbSoundEvents;
    unsigned long *d_ulSoundEvents;
    unsigned char ucId;
    struct tdstFamilyList_ *hFamily;
    HIE_tdstSuperObject *hSuperObject;

    DAT_00879BE0++;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        hSuperObject = g_stFixInfo.a20_stObjects[i]->h_StandardGame->h_SuperObject;
        if (hSuperObject)
            memcpy(&hSuperObject->hFirstElementDyn, &g_a_LinksOfSuperObjectInFix[i], sizeof(PLD_tdstLinksOfSuperObject));
    }
    p_cAddress = p_cStart = (char *)PLD_fn_pcLoadArea(1, _szLevelName);
    p_cAddress += 12;
    PLD_M_vRead(unsigned long, ulClass);
    if (ulClass == 0)
        MessageBoxA(NULL, "Error : data are debug but engine is release !", "Error", 0);
    p_cAddress += 4;
    HMU_fn_vInitNormalLevelMemory(0x19000);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    PLD_M_vRead(unsigned long, ulTempMemSize);
    HMU_fn_vInitTempLevelMemory(ulTempMemSize);
    FUN_0042A3A0(0x6F, 0x104, &p_cAddress, &VIG_g_stActualVignette.szName[0x104]);
    VIG_fn_vLoadVignetteInStructure(&VIG_g_stActualVignette.szName[0x104]);
    VIG_fn_vDisplayVignette(1);
    VIG_g_stActualVignette.a_xBorderBlend[0] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[1] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[2] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[3] = 150.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[0] = 20.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[1] = 96.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[2] = 106.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[3] = 1.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][1] = 24.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][2] = 64.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][1] = 55.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][2] = 1.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][1] = 24.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][2] = 64.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][1] = 12.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][2] = 32.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.ulBarXStart = 20 * (unsigned long)VIG_g_stActualVignette.lBufferDimC / 640;
    VIG_g_stActualVignette.ulBarYStart = 20 * (unsigned long)VIG_g_stActualVignette.lBufferDim8 / 480;
    VIG_g_stActualVignette.ulBarXEnd = 620 * (unsigned long)VIG_g_stActualVignette.lBufferDimC / 640;
    VIG_g_stActualVignette.ulProgressBarLastPos = 0;
    VIG_g_stActualVignette.ulProgressBarCurPos = 0;
    VIG_g_stActualVignette.ulBarYEnd = 27 * (unsigned long)VIG_g_stActualVignette.lBufferDim8 / 480;
    VIG_g_stActualVignette.ulProgressBarDivisor = 3;
    VIG_g_stActualVignette.ulProgressBarAccum = 0;
    VIG_fn_vAddBarToVignette();
    VIG_g_stActualVignette.ucProgressBarEnabled = 1;
    VIG_fn_vAddToProgressBar(1);
    VIG_fn_vRefreshActualVignette();
    PLD_M_vRead(unsigned long, ulClass);
    g_bFrozenWhenStart = (unsigned char)ulClass;
    PLD_M_vRead(unsigned long, ulNbTextures);
    for (i = ulNbTextures; i < 1024; i++)
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    for (i = ulNbTextures; i < 1024; i++)
    {
        PLD_M_vRead(struct GLI_tdstTexture_ *, GLI_gs_aDEFTableOfTextureAlreadyRead[i]);
    }
    for (i = ulNbTextures; i < 1024; i++)
    {
        PLD_M_vRead(unsigned long, GLI_gs_aDEFTableOfTextureMemoryChannels[i]);
    }
    PLD_M_vRead(void *, GLI_BIG_GLOBALS->pvUnknown_5A58C);
    FUN_0040DB90(GLI_BIG_GLOBALS->pvUnknown_5A58C);
    PLD_M_vRead(HIE_tdstSuperObject *, gp_stActualWorld);
    PLD_M_vRead(HIE_tdstSuperObject *, gp_stDynamicWorld);
    PLD_M_vRead(HIE_tdstSuperObject *, gp_stInactiveDynamicWorld);
    PLD_M_vRead(HIE_tdstSuperObject *, SECT_hFatherSector);
    PLD_M_vRead(GAM_PC_tdstMapLinkPos *, gs_hFirstSubMapPosition);
    FUN_0042A3A0(0xC0, 1, &p_cAddress, &g_stAlways);
    FUN_0042A3A0(0xC3, 1, &p_cAddress, &g_stObjectTypes);
    PLD_M_vRead(struct GLI_tdstLight_ *, gp_stLight);
    PLD_M_vRead(HIE_tdstSuperObject *, g_hCharacterLauchingSoundEvents);
    PLD_M_vRead(struct COL_tdstCollideObject_ *, g_hCollisionGeoObj);
    PLD_M_vRead(struct COL_tdstCollideObject_ *, g_hStaticCollisionGeoObj);
    PLD_M_vRead(tdxHandleToViewportManagement, g_stEngineStructure.a_hViewportArray);
    FUN_0042A3A0(0xD0, 1, &p_cAddress, &g_stEngineStructure.hCameraList);
    FUN_0042A3A0(0x50, 1, &p_cAddress, &g_stEngineStructure.hFamilyList);
    FUN_0042A3A0(0xD2, 1, &p_cAddress, &g_stEngineStructure.hAlwaysActiveCharactersList);
    FUN_0042A3A0(0xD4, 1, &p_cAddress, &g_stEngineStructure.hMainCharacterList);
    PLD_M_vRead(HIE_tdstSuperObject *, g_stEngineStructure.h_StdCamCaracter);
    PLD_M_vRead(unsigned long, g_stEngineStructure.ulNumberOfSOLAllocated);
    PLD_M_vRead(unsigned long, g_stEngineStructure.ulNumberOfSOLLoaded);
    PLD_M_vRead(struct tdstSuperObjectLinks_ **, g_stEngineStructure.p_hSOL);
    PLD_M_vRead(struct CINE_Manager_ *, g_stEngineStructure.stCineManager);
    g_stEngineStructure.ucCurrentLevel = *(unsigned char *)p_cAddress;
    p_cAddress++;
    IPO_g_ucNumberOfRLITables = *(unsigned char *)p_cAddress;
    p_cAddress += 3;
    PLD_M_vRead(long *, COL_g_d_lTaggedFacesTable);
    PLD_M_vRead(long, COL_g_lMaxNumberOfTaggedFaces);
    PLD_M_vRead(struct COL_tdstCollideObject_ *, g_hCollisionGeoObj);
    PLD_M_vRead(struct COL_tdstCollideObject_ *, g_hStaticCollisionGeoObj);
    PLD_M_vRead(unsigned long, ulMapSoundEventId);
    ulNbSoundEvents = (unsigned long)*(char **)p_cAddress;
    p_cAddress += 4;
    d_ulSoundEvents = (unsigned long *)*(char **)p_cAddress;
    p_cAddress += 4;
    FUN_0042A3A0(0xDA, 1, &p_cAddress, &SAI_g_stInternalStructure);
    PLD_M_vRead(unsigned long, GLI_g_ulNbUnknown6152A0);
    PLD_M_vRead(void **, GLI_g_d_vUnknown61529C);
    PLD_M_vRead(void **, GLI_g_d_vUnknown6152A4);
    PLD_M_vRead(unsigned long, GLI_g_ulNumberOfVisualMaterials);
    PLD_M_vRead(struct GLI_tdstMaterial_ **, GLI_g_pArrayOfVisualMaterial);
    for (i = 0; i < GLI_g_ulNumberOfVisualMaterials; i++)
        FUN_00415570(GLI_g_pArrayOfVisualMaterial[i]);
    PLD_M_vRead(void *, g_hDemoSOList);
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
        FUN_0042A3A0(0xE2, 1, &p_cAddress, &g_stFixInfo.a20_stObjects[i]->h_3dData->stGLIObjectMatrix);
    p_cAnimAddress = *(char **)p_cAddress;
    PLD_fn_vReadAnimationsBanks(&p_cAnimAddress, 1, 4);
    if (stricmp(FIL_g_aaszPathRegistry[0], "tribe") == 0 || stricmp(FIL_g_aaszPathRegistry[0], "gametrib") == 0)
        SND_fn_bInitDataLoadSnd("Tribe");
    else if (stricmp(FIL_g_aaszPathRegistry[0], "menu") == 0 || stricmp(FIL_g_aaszPathRegistry[0], "gamemenu") == 0)
        SND_fn_bInitDataLoadSnd("MenuBank");
    else if (stricmp(FIL_g_aaszPathRegistry[0], "fish") == 0 || stricmp(FIL_g_aaszPathRegistry[0], "gamefish") == 0)
        SND_fn_bInitDataLoadSnd("RaymanSF");
    strcpy(szBankName, fn_p_szGetLevelName());
    strrchr(szBankName, 0);
    SND_fn_bLoadBank(szBankName);
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1))
        {
            ucId = fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType);
            if (!g_ax_pA3dGENERAL[hFamily->ucStorageBank])
                GAM_fn_bIsFamilyToLoad(ucId);
        }
    }
    GAM_fn_vInitFamiliesToLoad();
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1))
            GAM_fn_vSetFamilyToLoad(hFamily);
    }
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1))
        {
            ucId = fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType);
            if (!g_ax_pA3dGENERAL[hFamily->ucStorageBank] && GAM_fn_bIsFamilyToLoad(ucId))
            {
                sprintf(szAnimName, "Anim\\ani%d", ucId);
                FUN_0042ACF0(szAnimName, hFamily->ucStorageBank);
                SND_fn_bLoadBank(FUN_0042A430(ucId));
            }
        }
    }
    for (hSuperObject = gp_stDynamicWorld->hFirstElementDyn; hSuperObject; hSuperObject = hSuperObject->hNextBrotherDyn)
    {
        if (hSuperObject->ulTypeOfLinkedObject == 2 && (hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & 1))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            printf("dyn. inst. %s (%3d) \n", fn_szFindPersonalTypeNameOfPersonalType(hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType), ucId);
            if (GAM_fn_bIsActorToLoad(ucId))
            {
                printf("loading !\n");
                SND_fn_bLoadBank(FUN_0042A460(ucId));
            }
        }
    }
    SND_fn_vFinishLoad("GAME");
    g_stBeginMapSoundEvent.Id = SND_fn_pstGetBlockEventFromId(ulMapSoundEventId);
    g_bBeginMapSoundEventFlag = g_stBeginMapSoundEvent.Id != 0;
    for (i = 0; i < ulNbSoundEvents; i++)
    {
        *(unsigned long *)(p_cStart + d_ulSoundEvents[i]) = SND_fn_pstGetBlockEventFromId(*(unsigned long *)(p_cStart + d_ulSoundEvents[i]));
    }
    VIG_fn_vAddToProgressBar(1);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
}

void FUN_0042B580(void)
{
    HIE_tdstSuperObject *hSprObj;
    unsigned char ucId;

    for (hSprObj = gp_stDynamicWorld->hFirstElementDyn; hSprObj; hSprObj = hSprObj->hNextBrotherDyn)
    {
        if (hSprObj->ulTypeOfLinkedObject == 2 && (hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & 2))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            if (GAM_fn_bIsActorToLoad(ucId))
                SND_fn_bUnloadBank(FUN_0042A460(ucId));
        }
    }
}

void PLD_fn_vUnLoadLevelFamilies(void)
{
    struct tdstFamilyList_ *hFamily;

    FUN_0042B580();
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1) && g_ax_pA3dGENERAL[hFamily->ucStorageBank])
        {
            FUN_0042AD30(hFamily->ucStorageBank);
            SND_fn_bUnloadBank(FUN_0042A430(fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType)));
        }
    }
}

void PLD_fn_vUnLoadLevel(void)
{
    VIG_fn_vFreeVignette();
    SND_fn_bUnloadBank("GAME");
    HMU_fn_vDeleteLevelMemories();
    MNC_fn_pcUnLoadArea(1);
}

void PLD_fn_vUnLoadFix(void)
{
    MNC_fn_pcUnLoadArea(0);
    FUN_004083F0(g_stEngineStructure.hGLDDevice);
    SND_fn_bUnloadBank("fixe");
    strcpy(g_stEngineStructure.szLevelName, g_stEngineStructure.szNextLevelName);
    if (g_a_LinksOfSuperObjectInFix)
        HMU_fn_vFree(&g_a_LinksOfSuperObjectInFix, 1);
}
