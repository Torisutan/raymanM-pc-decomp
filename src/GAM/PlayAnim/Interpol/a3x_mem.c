#include "CPA_std.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"

#include "GAM/PlayAnim/a3x_intn.h"

unsigned long ulFreePlaceInMergeStack = 0;
tdstA3dGENERAL_ForTransitions a32_stA3dGENERALTransitionArray[32];
tdstStackInfos g_tdstStackInfos[100][13];
long g_ax_pA3dGENERAL[100];
long g_ax_pVectors[100];
long g_ax_pQuaternions[100];
long g_ax_pHierarchies[100];
long g_ax_pNTTO[100];
long g_ax_pOnlyFrames[100];
long g_ax_pChannels[100];
long g_ax_pFramesNumOfNTTO[100];
long g_ax_pFramesKFIndex[100];
long g_ax_pKeyFrames[100];
long g_ax_pEvents[100];
long g_ax_pMorphData[100];
long g_ax_pDeformations[100];
int g_i_CurrentStorageBank = 0;
tdstA3dGENERAL *gp_stA3dGENERAL;
MTH3D_tdstVector *gp_a3_xVectors;
tdxSShortQuater4 *gp_a4_xQuaternions;
tdstCouple *gp_stHierarchies;
tdstNTTO *gp_stNTTO;
tdstOnlyFrame *gp_stOnlyFrames;
tdstChannel *gp_stChannels;
unsigned short *gp_FramesNumOfNTTO;
int *gp_FramesKFIndex;
tdstKeyFrame *gp_stKeyFrames;
tdstEvent *gp_stEvents;
tdstMorphData *gp_stMorphData;
tdstPLA_DeformationLink *gp_stDeformations;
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
    gp_stA3dGENERAL = (tdstA3dGENERAL *)g_ax_pA3dGENERAL[g_i_CurrentStorageBank];
    gp_a3_xVectors = (MTH3D_tdstVector *)g_ax_pVectors[g_i_CurrentStorageBank];
    gp_a4_xQuaternions = (tdxSShortQuater4 *)g_ax_pQuaternions[g_i_CurrentStorageBank];
    gp_stHierarchies = (tdstCouple *)g_ax_pHierarchies[g_i_CurrentStorageBank];
    gp_stNTTO = (tdstNTTO *)g_ax_pNTTO[g_i_CurrentStorageBank];
    gp_stOnlyFrames = (tdstOnlyFrame *)g_ax_pOnlyFrames[g_i_CurrentStorageBank];
    gp_stChannels = (tdstChannel *)g_ax_pChannels[g_i_CurrentStorageBank];
    gp_FramesNumOfNTTO = (unsigned short *)g_ax_pFramesNumOfNTTO[g_i_CurrentStorageBank];
    gp_FramesKFIndex = (int *)g_ax_pFramesKFIndex[g_i_CurrentStorageBank];
    gp_stKeyFrames = (tdstKeyFrame *)g_ax_pKeyFrames[g_i_CurrentStorageBank];
    gp_stEvents = (tdstEvent *)g_ax_pEvents[g_i_CurrentStorageBank];
    gp_stMorphData = (tdstMorphData *)g_ax_pMorphData[g_i_CurrentStorageBank];
    gp_stDeformations = (tdstPLA_DeformationLink *)g_ax_pDeformations[g_i_CurrentStorageBank];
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
