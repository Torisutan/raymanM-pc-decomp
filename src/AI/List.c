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

void fn_vPutInList (tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso)

{
    if (p_List->ucNbElt < p_List->ucMaxSize){
        p_List->d_TabElt[p_List->ucNbElt++]=p_Perso;
    }
    else {
        M_AIFatalError(E_uwAIFatalPersoListFull);
    }
}

void fn_vInsertPersoAtPositionInList (tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso, unsigned char ucPosition)

{
    unsigned char ucI;

    ucPosition = (unsigned char) M_Min (p_List->ucNbElt+1, ucPosition);

    if (p_List->ucNbElt < p_List->ucMaxSize){

        for (ucI=p_List->ucNbElt; ucI>ucPosition; ucI--){
            p_List->d_TabElt [ucI]= p_List->d_TabElt[ucI-1];
        }
        p_List->d_TabElt[ucPosition]=p_Perso;
        p_List->ucNbElt++;
    }
    else {
        M_AIFatalError(E_uwAIFatalPersoListFull);
    }
}

Bool fn_bFindPersoInList(tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso)

{
    unsigned char ucPosition;

    if (p_List->ucNbElt==0)
        return 0;

    for (ucPosition=0; (ucPosition < p_List->ucNbElt) && ( p_List->d_TabElt[ucPosition] != p_Perso); ucPosition++) {};
    return ((Bool) (ucPosition < p_List->ucNbElt) );
}

Bool fn_bFindPersoAndDeleteInList (tdstList *p_List, HIE_tdxHandleToSuperObject p_Perso)

{
    unsigned char ucI;
    unsigned char ucPosition;

    for (ucPosition=0; (ucPosition < p_List->ucNbElt) && (p_List->d_TabElt[ucPosition] != p_Perso); ucPosition++) {};

    if (p_List->d_TabElt[ucPosition] == p_Perso){

        for (ucI=ucPosition; ucI<=p_List->ucNbElt-2; ucI++){
            p_List->d_TabElt[ucI]= p_List->d_TabElt[ucI+1];
        }
        p_List->ucNbElt--;
        return 1;
    }
    else return 0;
}

void fn_vDeletePersoAtPositionInList (tdstList *p_List, unsigned char ucPosition)

{
    unsigned char ucI;

    if (ucPosition == C_ucEndOfList) ucPosition = (unsigned char) (p_List->ucNbElt-1);

    if (ucPosition <= p_List->ucNbElt-1){

        for (ucI=ucPosition; ucI<=p_List->ucNbElt-2; ucI++){
            p_List->d_TabElt[ucI]= p_List->d_TabElt[ucI+1];
        }
        p_List->ucNbElt--;
    }
    else{

        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIFatalPbDeleteInPersoList, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }
}

void fn_vUnionList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC)

{
    unsigned char ucI, ucJ;
    HIE_tdxHandleToSuperObject p_Perso;

    for (ucI = 0; ucI < p_ListB->ucNbElt; ucI++)
    {
        fn_vPutInList(p_ListA, p_ListB->d_TabElt[ucI]);
    }

    for (ucI = 0; ucI < p_ListC->ucNbElt; ucI++){
        p_Perso = p_ListC->d_TabElt[ucI];

        for (	ucJ=0;
        (ucJ< p_ListB->ucNbElt) && (p_ListB->d_TabElt[ucJ] != p_Perso);
        ucJ++) {};
        if (p_ListB->d_TabElt[ucJ] != p_Perso)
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
        p_Perso = p_ListB->d_TabElt[ucB];

        for (ucC=0; ucC<p_ListC->ucNbElt; ucC++)
        {
            if (p_ListC->d_TabElt[ucC] == p_Perso)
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
        p_Perso = p_ListB->d_TabElt[ucB];
        for (	ucC=0;
        (ucC< p_ListC->ucNbElt) && (p_ListC->d_TabElt[ucC] != p_Perso);
        ucC++) {};
        if (p_ListC->d_TabElt[ucC] != p_Perso)
        {
            fn_vPutInList(p_ListA,p_Perso);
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

HIE_tdxHandleToSuperObject fn_p_stGetPersoInList(tdstList *p_List, unsigned char ucPosition)

{

    if (p_List->ucNbElt==0)
        return NULL;

    if ((ucPosition>=p_List->ucNbElt) && (ucPosition!=C_ucEndOfList))
        return NULL;

    if (ucPosition==C_ucEndOfList)
        return p_List->d_TabElt[p_List->ucNbElt-1];
    else
        return p_List->d_TabElt[ucPosition];
}
