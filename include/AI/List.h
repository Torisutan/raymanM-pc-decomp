#ifndef RAYMAN2_AI_LIST_H
#define RAYMAN2_AI_LIST_H

#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"

struct HIE_tdstSuperObject_;
struct AI_tdstAIModel_;
struct tdstFamilyList_;
struct tdstNodeInterpret_;

#define C_ucSizeOfMinimalList 2
#define C_ucSizeOfMaximalList 30
#define C_ucEndOfList 255

#define C_TypeOfPersoInList		struct HIE_tdstSuperObject_ *
#define C_SizeOfPersoInList		(sizeof (C_TypeOfPersoInList))

#define C_TypeOfList1			struct tdstList1_
#define C_SizeOfList1			(sizeof (C_TypeOfList1))

#define M_Min(a,b) (((a)>(b)) ? (b) : (a))

#define M_bListEmptyTest(p_List) (((p_List)->ucNbElt) == 0)
#define M_ucNbEltInList(p_List) ((p_List)->ucNbElt)
#define M_ucGetMaxSizeOfList(p_List) ((p_List)->ucMaxSize)
#define M_ClearList(p_List) (p_List)->ucNbElt = 0;
#define M_InitList(p_List, ucNbEltMax) \
{\
	M_ClearList(p_List);\
	(p_List)->ucMaxSize = ucNbEltMax;\
}

#define M_Init3List(p_List) (p_List)->ucNbElt = 3;

#define M_InitScanList(p_List, p_p_Perso) p_p_Perso=p_List->d_TabElt
#define M_EndingCondScanList(p_List, p_p_Perso) (p_p_Perso < (p_List->d_TabElt + p_List->ucNbElt))
#define M_GoNextScanList(p_List, p_p_Perso) p_p_Perso++

typedef enum tdePosInList_{
	E_pil_First,
	E_pil_Last,
	E_pil_StartedPos,
	E_pil_StartedPos3,
	E_pil_StartedPosMAx = (255+2 -E_pil_StartedPos)
}tdePosInList;

typedef char Bool;

typedef struct tdstList1_ {
	unsigned char ucNbElt;
	unsigned char ucMaxSize;
	struct HIE_tdstSuperObject_ *d_TabElt[1];
} tdstList1;

typedef struct tdstList_ {
	unsigned char ucNbElt;
	unsigned char ucMaxSize;
	struct HIE_tdstSuperObject_ *d_TabElt[C_ucSizeOfMaximalList];
} tdstList;

void fn_vPutInList (tdstList *p_List, struct HIE_tdstSuperObject_ *p_Perso);
void fn_vInsertPersoAtPositionInList (tdstList *p_List, struct HIE_tdstSuperObject_ *p_Perso, unsigned char ucPosition);
Bool fn_bFindPersoInList(tdstList *p_List, struct HIE_tdstSuperObject_ *p_Perso);
Bool fn_bFindModelInList(tdstList *p_List, struct AI_tdstAIModel_ *_p_stModel);
Bool fn_bFindFamilyInList(tdstList *p_List, struct tdstFamilyList_ *hFamily);
Bool fn_bFindPersoAndDeleteInList (tdstList *p_List, struct HIE_tdstSuperObject_ *p_Perso);
struct HIE_tdstSuperObject_ *fn_p_stGetPersoInList(tdstList *p_List, unsigned char ucPosition);
void fn_vDeletePersoAtPositionInList (tdstList *p_List, unsigned char ucPosition);
void fn_vSortListByFamily(tdstList *p_List, struct tdstFamilyList_ *hFamily);
void fn_vSortListByModel(tdstList *p_List, struct AI_tdstAIModel_ *_p_stModel);
void fn_vUnionList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC);
void fn_vInterList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC);
void fn_vDiffList (tdstList *p_ListA, tdstList *p_ListB, tdstList *p_ListC);
void fn_vAddList (tdstList *p_ListA, tdstList *p_ListB);

void fn_vAffectZddInList(tdstList *, struct HIE_tdstSuperObject_ *, unsigned char, ACP_tdxIndex);
void fn_vAffectZdeInList(tdstList *, struct HIE_tdstSuperObject_ *, unsigned char, ACP_tdxIndex, GMT_tdxMask uwMask);
void fn_vAffectTypeZdeWithTypeZdeInList(tdstList *, struct HIE_tdstSuperObject_ *, GMT_tdxMask xPersoMask, GMT_tdxMask xOthersMask);

unsigned char fn_ucAtLeastOnePersoInZdd(struct HIE_tdstSuperObject_ *p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId);
unsigned char fn_ucAtLeastOnePersoInZde(struct HIE_tdstSuperObject_ *p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId, GMT_tdxMask xMask);

struct tdstNodeInterpret_ * fn_p_stListSelect(tdstList * p_List, char b_cInverse, struct tdstNodeInterpret_ *p_stTree );
struct tdstNodeInterpret_ * fn_p_stListSort (tdstList * p_List, unsigned char ucWantedNbElt, char b_cIncrease, struct tdstNodeInterpret_ *p_stTree );

#endif
