#include "CPA_std.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"

typedef struct tdstA3dGENERAL_ForTransitions_
{
    unsigned short uwPrevious;
    unsigned short uwNext;
    unsigned short uwPreviousFrame;
    unsigned short uwNextFrame;
    float xNLParameter;
} tdstA3dGENERAL_ForTransitions;

extern unsigned long ulFreePlaceInMergeStack;
extern tdstA3dGENERAL_ForTransitions a32_stA3dGENERALTransitionArray[32];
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
extern int g_i_CurrentStorageBank;
extern long gp_stA3dGENERAL;
extern long gp_a3_xVectors;
extern long gp_a4_xQuaternions;
extern long gp_stHierarchies;
extern long gp_stNTTO;
extern long gp_stOnlyFrames;
extern long gp_stChannels;
extern long gp_FramesNumOfNTTO;
extern long gp_FramesKFIndex;
extern long gp_stKeyFrames;
extern long gp_stEvents;
extern long gp_stMorphData;
extern long gp_stDeformations;
extern void fn_v_InitSinTab(void);

void FUN_00437E60(void)
{
    long i, j;

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 13; j++)
        {
            g_tdstStackInfos[i][j].ulPosAlloc = 0;
            g_tdstStackInfos[i][j].ulStackPos = 0;
            g_tdstStackInfos[i][j].ulMaxPos = 0;
            g_tdstStackInfos[i][j].ulResetPos = 0;
            g_tdstStackInfos[i][j].ulFamilyPos = 0;
        }
    }
}

void fn_vChangeStorageBank(unsigned char ucBank)
{
    g_i_CurrentStorageBank = ucBank;
    gp_stA3dGENERAL = g_ax_pA3dGENERAL[g_i_CurrentStorageBank];
    gp_a3_xVectors = g_ax_pVectors[g_i_CurrentStorageBank];
    gp_a4_xQuaternions = g_ax_pQuaternions[g_i_CurrentStorageBank];
    gp_stHierarchies = g_ax_pHierarchies[g_i_CurrentStorageBank];
    gp_stNTTO = g_ax_pNTTO[g_i_CurrentStorageBank];
    gp_stOnlyFrames = g_ax_pOnlyFrames[g_i_CurrentStorageBank];
    gp_stChannels = g_ax_pChannels[g_i_CurrentStorageBank];
    gp_FramesNumOfNTTO = g_ax_pFramesNumOfNTTO[g_i_CurrentStorageBank];
    gp_FramesKFIndex = g_ax_pFramesKFIndex[g_i_CurrentStorageBank];
    gp_stKeyFrames = g_ax_pKeyFrames[g_i_CurrentStorageBank];
    gp_stEvents = g_ax_pEvents[g_i_CurrentStorageBank];
    gp_stMorphData = g_ax_pMorphData[g_i_CurrentStorageBank];
    gp_stDeformations = g_ax_pDeformations[g_i_CurrentStorageBank];
}

void fn_v_InitInterpol(void)
{
    fn_v_InitSinTab();
}

void FUN_00437F60(long lBank, unsigned short uwType, unsigned long ulNumber)
{
    if (g_tdstStackInfos[lBank][uwType].ulMaxPos == 0)
        g_tdstStackInfos[lBank][uwType].ulMaxPos = ulNumber;
}

void FUN_00437F90(void)
{
    unsigned long i;
    unsigned short j;

    for (i = 1; i < 100; i++)
        for (j = 0; j < 13; j++)
            FUN_00437F60(i, j, 0);
    fn_vChangeStorageBank(0);
}

tdstA3dGENERAL_ForTransitions *fn_p_stFindFreeMergeA3dGeneral(unsigned short *p_uwIndex)
{
    unsigned long ulTest;
    int i;

    ulTest = 1;
    i = 0;
    while ((ulTest & ulFreePlaceInMergeStack) && (i < 32))
        i++;
    if (i < 32)
    {
        ulFreePlaceInMergeStack |= ulTest;
        *p_uwIndex = 0;
        return a32_stA3dGENERALTransitionArray;
    }
    return NULL;
}

void fn_vReleaseMergeA3dGeneral(unsigned short _uwIndex)
{
    ulFreePlaceInMergeStack = 0;
}

tdstA3dGENERAL_ForTransitions *fn_p_GetA3dGENERALForTransitions(unsigned short uwIndex)
{
    return &a32_stA3dGENERALTransitionArray[uwIndex];
}
