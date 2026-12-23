






#include <string.h>
#include "AI.h"
#include "AI/AI_Struc.h"
#include "AI/AI_Erm.h"
#include "AI/List.h"
#include "ERM/CpaError.h"
#include "MTH/MTH_flt.h"
#include "GAM.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/3dData.h"
#include "GAM/PhysiCol.h"
#include "GAM/ZdxStuff.h"
#include "AI/ActTable.h"
#include "GAM/Family.h"

extern tdstNodeInterpret* g_p_stTreeMacro;
extern unsigned char g_ucIsInMacro;
extern HIE_tdstSuperObject* fn_p_stGetPersoInListInline(tdstList* p_List, unsigned char ucPosition);


tdstNodeInterpret* fn_p_stEvalSubRoutine(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue, tdstMacro* p_stMacro)
{
    tdstNodeInterpret* p_stTreeTmp;
    unsigned char ucIndTabAction;
    tdstNodeInterpret* p_stTreeSave;
    unsigned char ucActionReturn;


    p_stTreeSave = g_p_stTreeMacro;
    g_p_stTreeMacro = p_stTree;
    g_ucIsInMacro++;

    ucIndTabAction = fn_ucIsRuleInActionTable(g_p_stIntelligence, g_ucNRule);
    if (ucIndTabAction >= g_p_stIntelligence->p_stActionTable->ucNbEntries)
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;
    else if (fn_p_stGetTableAction(g_p_stIntelligence, ucIndTabAction) != g_p_stTreeMacro)
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;

    fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stMacro->p_stCurrentTree->p_stNodeInterpret, p_stValue);
    ucActionReturn = p_stValue->uParam.ucValue;
    g_ucIsInMacro--;

    if ((ucActionReturn & 0x10) == 0x10)
    {
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;
        p_stValue->uParam.lValue = 0;
        p_stValue->eType = 20;
        g_p_stTreeMacro = p_stTreeSave;
        return ++p_stTree;
    }

    if ((ucActionReturn & 8) == 8)
    {
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;
        g_p_stTreeMacro = p_stTreeSave;
        return ++p_stTree;
    }

    ucIndTabAction = fn_ucIsRuleInActionTable(g_p_stIntelligence, g_ucNRule);
    if (ucIndTabAction < g_p_stIntelligence->p_stActionTable->ucNbEntries)
    {
        p_stTreeTmp = fn_p_stGetTableAction(g_p_stIntelligence, ucIndTabAction);
        if (p_stTreeTmp->eType != 41)
        {
            p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stTreeTmp;
            fn_vUnuseCurrentActionTableEntry(g_p_stIntelligence);
            fn_vUseCurrentActionTableEntry(g_p_stIntelligence, g_ucNRule, g_p_stTreeMacro);
        }
        g_p_stTreeMacro = p_stTreeSave;
    }
    return p_stTree;
}



void fn_vPutInList (tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso)


{
    if (p_List->ucNbElt < p_List->ucMaxSize){
        p_List->p_hTabElt[p_List->ucNbElt++]=p_Perso;
    }
    else {
        M_AIFatalError(E_uwAIFatalPersoListFull);
    }
}


void fn_vInsertPersoAtPositionInList(tdstList* p_List, HIE_tdstSuperObject* p_Perso, unsigned char ucPosition)
{
    unsigned char ucI;

    ucPosition = (p_List->ucNbElt + 1 > ucPosition) ? ucPosition : p_List->ucNbElt + 1;

    if (p_List->ucNbElt < p_List->ucMaxSize)
    {
        for (ucI = p_List->ucNbElt; ucI > ucPosition; ucI--)
            p_List->p_hTabElt[ucI] = p_List->p_hTabElt[ucI - 1];
        p_List->p_hTabElt[ucPosition] = p_Perso;
        p_List->ucNbElt++;
    }
    else
        fn_vOnAIErm_M_UpdateLastError(14, NULL);
}


Bool fn_bFindPersoInList(tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso)


{
    unsigned char ucPosition;


    if (p_List->ucNbElt==0)
        return 0;

    ucPosition = 0;
    while ((ucPosition < p_List->ucNbElt) && ( p_List->p_hTabElt[ucPosition] != p_Perso))
        ucPosition++;
    return ((Bool) (ucPosition < p_List->ucNbElt) );
}


Bool fn_bFindFamilyInList(tdstList *p_List, tdxHandleToFamilyList hFamily)
{
    unsigned char ucPosition;


    if (p_List->ucNbElt==0)
        return 0;

    for (
      ucPosition=0;
      (ucPosition < p_List->ucNbElt)
        && ( fn_h3dDataGetFamily( M_GetMSHandle( p_List->p_hTabElt[ucPosition], 3dData) ) != hFamily );
      ucPosition++)
      {};
    return ((Bool) (ucPosition < p_List->ucNbElt) );
}


Bool fn_bFindModelInList(tdstList *p_List, AI_tdstAIModel *_p_stModel)
{
    unsigned char ucPosition;


    if (p_List->ucNbElt==0)
        return 0;

    for (
      ucPosition=0;
      (ucPosition < p_List->ucNbElt)
        && ( AI_M_p_stGetAIModel(M_pstGetMindOfBrain(M_GetMSHandle(p_List->p_hTabElt[ucPosition],Brain))) != _p_stModel );
      ucPosition++)
      {};
    return ((Bool) (ucPosition < p_List->ucNbElt) );
}

/* 0x004ECFF0 */
char fn_bFindPersoAndDeleteInList(tdstList* p_List, HIE_tdstSuperObject* p_Perso)
{
    unsigned char ucPosition;
    unsigned char ucI;

    for (ucPosition = 0; (ucPosition < p_List->ucNbElt) && (p_List->p_hTabElt[ucPosition] != p_Perso); ucPosition++)
        ;

    if (p_List->p_hTabElt[ucPosition] == p_Perso)
    {
        for (ucI = ucPosition; ucI <= p_List->ucNbElt - 2; ucI++)
            p_List->p_hTabElt[ucI] = p_List->p_hTabElt[ucI + 1];
        p_List->ucNbElt--;
        return 1;
    }
    return 0;
}

/* 0x004ED080 */
void fn_vDeletePersoAtPositionInList(tdstList* p_List, unsigned char ucPosition)
{
    unsigned char ucI;

    if (ucPosition == 0xff)
        ucPosition = p_List->ucNbElt - 1;

    if (ucPosition <= p_List->ucNbElt - 1)
    {
        for (ucI = ucPosition; ucI <= p_List->ucNbElt - 2; ucI++)
            p_List->p_hTabElt[ucI] = p_List->p_hTabElt[ucI + 1];
        p_List->ucNbElt--;
    }
    else
        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIFatalPbDeleteInPersoList, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
}


void fn_vSortListByFamily(tdstList *p_List, tdxHandleToFamilyList hFamily)
{
	unsigned char ucI, ucJ = 0;
	HIE_tdxHandleToSuperObject *p_hSupObjElt, hSupObjElt;
	tdxHandleToFamilyList hFamilyElt;

	p_hSupObjElt = (HIE_tdxHandleToSuperObject *)HMU_fn_p_vMalloc(p_List->ucNbElt, 1);

    for (ucI = 0; ucI < p_List->ucNbElt; ucI++)
	{
		hSupObjElt = p_List->p_hTabElt[ucI];
		hFamilyElt = fn_h3dDataGetFamily(M_GetMSHandle(hSupObjElt,3dData));
		if (hFamilyElt == hFamily)
			p_hSupObjElt[ucJ++] = hSupObjElt;
    }

	p_List->ucNbElt = 0;
    for (ucI = 0; ucI < ucJ; ucI++)
	{
		fn_vPutInList(p_List, p_hSupObjElt[ucI]);
	}
	HMU_fn_vFree((void **)&p_hSupObjElt, 1);
}


void fn_vSortListByModel(tdstList* p_stList, AI_tdstAIModel* _p_stModel)
{
    HIE_tdstSuperObject* hPerso;
    unsigned char ucPos;
    HIE_tdstSuperObject** p_hSupObjElt;
    unsigned char ucI;
    unsigned char ucJ;

    ucPos = 0;
    ucJ = 0;
    p_hSupObjElt = (HIE_tdstSuperObject**)HMU_fn_p_vMalloc(p_stList->ucNbElt, 1);
    hPerso = fn_p_stGetPersoInList(p_stList, 0);
    while (hPerso != NULL)
    {
        if ((hPerso->hLinkedObject.p_stCharacter->h_Brain != NULL) && (hPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stAIModel == _p_stModel))
            p_hSupObjElt[ucJ++] = hPerso;
        ucPos++;
        hPerso = fn_p_stGetPersoInList(p_stList, ucPos);
    }

    p_stList->ucNbElt = 0;
    for (ucI = 0; ucI < ucJ; ucI++)
        fn_vPutInList(p_stList, p_hSupObjElt[ucI]);

    HMU_fn_vFree((void**)&p_hSupObjElt, 1);
}


void fn_vUnionList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC)

{
    unsigned char ucI, ucJ;
    HIE_tdxHandleToSuperObject p_Perso;


    for (ucI = 0; ucI < p_ListB->ucNbElt; ucI++)
    {
        fn_vPutInList(p_ListA, p_ListB->p_hTabElt[ucI]);
    }

    for (ucI = 0; ucI < p_ListC->ucNbElt; ucI++){
        p_Perso = p_ListC->p_hTabElt[ucI];

        for (	ucJ=0;
        (ucJ< p_ListB->ucNbElt) && (p_ListB->p_hTabElt[ucJ] != p_Perso);
        ucJ++) {};
        if (p_ListB->p_hTabElt[ucJ] != p_Perso)
        {
            fn_vPutInList(p_ListA,p_Perso);
        }
    }
}


void fn_vInterList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC)

{
    unsigned char ucB, ucC;
    HIE_tdxHandleToSuperObject p_Perso;

    for (ucB=0; ucB<p_ListB->ucNbElt; ucB++)
    {
        p_Perso = p_ListB->p_hTabElt[ucB];

        for (ucC=0; ucC<p_ListC->ucNbElt; ucC++)
        {
            if (p_ListC->p_hTabElt[ucC] == p_Perso)
            {
                fn_vPutInList(p_ListA,p_Perso);
                break;
            }
        }
    }
}


void fn_vDiffList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC)

{
    unsigned char ucB, ucC;
    HIE_tdxHandleToSuperObject p_Perso;

    for (ucB=0; ucB<p_ListB->ucNbElt; ucB++)
    {
        p_Perso = p_ListB->p_hTabElt[ucB];
        for (	ucC=0;
        (ucC< p_ListC->ucNbElt) && (p_ListC->p_hTabElt[ucC] != p_Perso);
        ucC++) {};
        if (p_ListC->p_hTabElt[ucC] != p_Perso)
        {
            fn_vPutInList(p_ListA,p_Perso);
        }
    }
}


void fn_vAddList (tdstList *p_ListA, tdstList *p_ListB)
{
    unsigned char ucA, ucB, ucSizeA;
    HIE_tdxHandleToSuperObject hPerso;

    ucSizeA = p_ListA->ucNbElt;
    for (ucB = 0; ucB < p_ListB->ucNbElt; ucB++)
    {
        hPerso = p_ListB->p_hTabElt[ucB];


        for (ucA = 0; (ucA<ucSizeA) && p_ListA->p_hTabElt[ucA] != hPerso; ucA++) {};


        if (p_ListA->p_hTabElt[ucA] != hPerso)
        {
            fn_vPutInList(p_ListA,hPerso);
        }
    }
}

/* 0x004ED4F0 */
HIE_tdxHandleToSuperObject g_a_hPersoInZone[C_ucSizeOfMaximalList];
void fn_vAffectZddInList(tdstList *p_List, HIE_tdxHandleToSuperObject p_stPerso,
						 unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId)
{
    unsigned short uwI, uwNbDetectedPerso;
    M_ClearList(p_List);

    uwNbDetectedPerso = M_ucGetMaxSizeOfList(p_List);
    fn_vGetAllObjectsInZdd(p_stPerso, ucModulOrCharact, (unsigned char)xZoneId, g_a_hPersoInZone, &uwNbDetectedPerso);

    for (uwI=0; uwI < uwNbDetectedPerso; uwI++)
        fn_vPutInList(p_List, g_a_hPersoInZone[uwI]);
}


/* 0x004ED550 */
void fn_vAffectZdeInList(tdstList *p_List, HIE_tdxHandleToSuperObject p_stPerso,
						 unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId, GMT_tdxMask xMask)
{
    unsigned short uwI, uwNbDetectedPerso;
    M_ClearList(p_List);

    uwNbDetectedPerso = M_ucGetMaxSizeOfList(p_List);
    fn_vGetAllCharactersInContactWithThisZde(p_stPerso, ucModulOrCharact, (unsigned char)xZoneId, g_a_hPersoInZone, &uwNbDetectedPerso, (unsigned short) xMask);

    for (uwI=0; uwI < uwNbDetectedPerso; uwI++)
        fn_vPutInList(p_List, g_a_hPersoInZone[uwI]);
}


/* 0x004ED5C0 */
void fn_vAffectTypeZdeWithTypeZdeInList(tdstList *p_List, HIE_tdxHandleToSuperObject p_stPerso, GMT_tdxMask xPersoMask, GMT_tdxMask xOthersMask)
{
    unsigned short uwI, uwNbDetectedPerso;
    M_ClearList(p_List);

    uwNbDetectedPerso = M_ucGetMaxSizeOfList(p_List);
    fn_vThisTypeVsThisType(p_stPerso,xPersoMask,xOthersMask,g_a_hPersoInZone,&uwNbDetectedPerso);

    for (uwI=0; uwI < uwNbDetectedPerso; uwI++)
        fn_vPutInList(p_List, g_a_hPersoInZone[uwI]);
}


/* 0x004ED620 */
unsigned char fn_ucAtLeastOnePersoInZdd(HIE_tdxHandleToSuperObject p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId)
{
	unsigned short uwNbDetectedPerso = 1;
    fn_vGetAllObjectsInZdd(p_stPerso, ucModulOrCharact, (unsigned char)xZoneId, g_a_hPersoInZone, &uwNbDetectedPerso);
	return((unsigned char) (uwNbDetectedPerso!=0));
}


/* 0x004ED660 */
unsigned char fn_ucAtLeastOnePersoInZde(HIE_tdxHandleToSuperObject p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId, GMT_tdxMask xMask)
{
	unsigned short uwNbDetectedPerso = 1;
    fn_vGetAllCharactersInContactWithThisZde(p_stPerso, ucModulOrCharact, (unsigned char)xZoneId, g_a_hPersoInZone, &uwNbDetectedPerso, (unsigned short) xMask);
	return((unsigned char) (uwNbDetectedPerso!=0));
}


/* 0x004ED6A0 */
HIE_tdstSuperObject* fn_p_stGetPersoInList(tdstList* p_List, unsigned char ucPosition)
{
    HIE_tdstSuperObject* pNull;
    int lOffset;

    if (p_List->ucNbElt == 0)
    {
        pNull = NULL;
        return pNull;
    }

    if ((ucPosition >= p_List->ucNbElt) && (ucPosition != 0xff))
        return NULL;



    if (ucPosition == 0xff)
        return *(HIE_tdstSuperObject**)((int)p_List->p_hTabElt - 4 + (lOffset = p_List->ucNbElt * 4));
    else
        return p_List->p_hTabElt[ucPosition];
}


struct tdstNodeInterpret_ * fn_p_stListSelect(tdstList * p_List, char b_cInverse, struct tdstNodeInterpret_ *p_stTree)
{
    HIE_tdxHandleToSuperObject *p_p_stPerso;
    tdstList stWorkList;
    char b_cCondResult;
    struct tdstNodeInterpret_ * p_stTreeSv = p_stTree;
    tdstGetSetParam stParam;

    p_p_stPerso = p_List->p_hTabElt;
    stWorkList.ucNbElt = 0;
    while (p_p_stPerso < p_List->p_hTabElt + p_List->ucNbElt){

        p_stTree = fn_p_stEvalTree(*p_p_stPerso, p_stTreeSv, &stParam);
        b_cCondResult = (char) stParam.uParam.lValue;

        if (b_cCondResult ^ b_cInverse)
            fn_vPutInList (&stWorkList, *p_p_stPerso);

        p_p_stPerso++;
    }

    memcpy (p_List, &stWorkList, sizeof (tdstList) + stWorkList.ucNbElt * sizeof(HIE_tdxHandleToSuperObject));
    return (p_stTree);
}

/* 0x004ED780 */
tdstNodeInterpret* fn_p_stListSort(tdstList* p_List, unsigned char ucWantedNbElt, char b_cIncrease, tdstNodeInterpret* p_stTree)
{
    HIE_tdstSuperObject** p_p_stPerso;
    HIE_tdstSuperObject* p_stPerso;
    unsigned char ucI;
    unsigned char ucJ;
    float* a_xCriteraResult;
    float* p_xCriteraResult;
    float xValue;
    unsigned char ucId;
    tdstNodeInterpret* p_stTreeSv;
    tdstGetSetParam stParam;

    ucId = 0;
    p_stTreeSv = p_stTree;
    p_p_stPerso = p_List->p_hTabElt;
    a_xCriteraResult = (float*)HMU_fn_p_vMalloc(p_List->ucNbElt, 1);
    for (p_xCriteraResult = a_xCriteraResult; p_p_stPerso < p_List->p_hTabElt + p_List->ucNbElt; p_p_stPerso++, p_xCriteraResult++)
    {
        p_stTree = fn_p_stEvalTree(*p_p_stPerso, p_stTreeSv, &stParam);
        *p_xCriteraResult = (stParam.eType == 8) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
    }

    if (b_cIncrease == 0)
    {
        xValue = -3.402822e38f;
        for (ucI = 0; (ucI < p_List->ucNbElt - 1) && (ucI < ucWantedNbElt); ucI++)
        {
            for (ucJ = ucI; ucJ < p_List->ucNbElt; ucJ++)
            {
                if (a_xCriteraResult[ucJ] > xValue)
                {
                    xValue = a_xCriteraResult[ucJ];
                    ucId = ucJ;
                }
            }
            a_xCriteraResult[ucId] = a_xCriteraResult[ucI];
            p_stPerso = p_List->p_hTabElt[ucId];
            p_List->p_hTabElt[ucId] = p_List->p_hTabElt[ucI];
            p_List->p_hTabElt[ucI] = p_stPerso;
        }
    }
    else
    {
        xValue = 3.402822e38f;
        for (ucI = 0; (ucI < p_List->ucNbElt - 1) && (ucI < ucWantedNbElt); ucI++)
        {
            for (ucJ = ucI; ucJ < p_List->ucNbElt; ucJ++)
            {
                if (a_xCriteraResult[ucJ] < xValue)
                {
                    xValue = a_xCriteraResult[ucJ];
                    ucId = ucJ;
                }
            }
            a_xCriteraResult[ucId] = a_xCriteraResult[ucI];
            p_stPerso = p_List->p_hTabElt[ucId];
            p_List->p_hTabElt[ucId] = p_List->p_hTabElt[ucI];
            p_List->p_hTabElt[ucI] = p_stPerso;
        }
    }

    p_List->ucNbElt = (p_List->ucNbElt > ucWantedNbElt) ? ucWantedNbElt : p_List->ucNbElt;
    HMU_fn_vFree((void**)&a_xCriteraResult, 1);
    return p_stTree;
}
