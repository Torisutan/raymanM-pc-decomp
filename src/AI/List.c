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

void fn_vPutInList (tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso)

{
    if (p_List->ucNbElt < p_List->ucMaxSize){
        p_List->p_hTabElt[p_List->ucNbElt++]=p_Perso;
    }
    else {
        M_AIFatalError(E_uwAIFatalPersoListFull);
    }
}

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
