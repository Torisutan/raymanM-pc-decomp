#include "CPA_std.h"
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "HMU.h"
#include "GAM/GameEng.h"
#include "GAM/Family.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"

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
extern unsigned short DAT_005AF158[];
extern char DAT_006152F8[];
extern char DAT_005AF33C[];
extern char szLastFixLoaded[256];
extern void *g_a_LinksOfSuperObjectInFix;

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
