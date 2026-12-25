#if !defined(__ANIM_S_H__)
#define __ANIM_S_H__

#include "MTH/MTH3D.h"
#include "GAM/Macros.h"

#define C_ucSOUND_EVENT			0
#define C_ucMECHANIC_EVENT		1
#define C_ucGENERATE_EVENT		2
#define C_ucGENERIC_EVENT		3

#define C_ucNeverPlay     		255

#define C_ucTAKE_OBJECT_EVENT		1
#define C_ucTAKE_IN_OBJECT_EVENT	2
#define C_ucTAKE_OUT_OBJECT_EVENT	3
#define C_ucDROP_OBJECT_EVENT		4
#define C_ucTHROW_OBJECT_EVENT		5

#define C_ucEvent_User0		6
#define C_ucEvent_User1		7
#define C_ucEvent_User2		8
#define C_ucEvent_User3		9
#define C_ucEvent_User4		10
#define C_ucEvent_User5		11
#define C_ucEvent_User6		12
#define C_ucEvent_User7		13

typedef struct tdstEventInTable_
{
	void* p_xEvent;
	unsigned char ucTypeOfEvent;
	unsigned char ucPriority;
	unsigned char ucFirstCall;
	unsigned char ucPeriod;
#if !defined(U64) && !defined(NITRO)
	unsigned long ulBinaryEventId;
#endif
} tdstEventInTable;

typedef struct tdstEvent_
{
	tdstEventInTable* p_stfEventInTBL;
	unsigned short usEventNumberInTBL;
	unsigned short uwFrameNumber;
	unsigned short uwChannelNumber;

	unsigned short uwIsLocalized;
} tdstEvent;

M_BeginDeclareEnumerate( tdeTypeOfElement )
 TE_GraphicObject = 0,
 TE_SubAnimation,
 TE_EmptyObject,
 TE_Event,
 TE_Light,
 TE_Fake,
 TE_Undefined
M_EndDeclareEnumerate( tdeTypeOfElement, unsigned char )

typedef struct tdstCouple_
{
	unsigned short wChild,wFather;
} tdstCouple;

typedef struct tdstPLA_Hierarchy_
{
	unsigned long ulNbOfCouples;
	tdstCouple * d_stCouples;
} tdstPLA_Hierarchy;

typedef struct tdstPLA_DeformationLink_
{
	unsigned short wChannel1,wBorder1;
	unsigned short wChannel2,wBorder2;
} tdstPLA_DeformationLink;

typedef struct tdstPLA_Deformation_
{
	unsigned long ulNbOfDeformationLinks;
	tdstPLA_DeformationLink * d_stDeformationLinks;
} tdstPLA_Deformation;

#include "GAM/STRUCTUR/Specif/Elem_3d.h"

struct tdstAnim3d_;

typedef struct tdstFrame3d_
{

	struct tdstElement3d_ *p_stArrayOfElts3d;
#if !defined(U64) && !defined(NITRO)
	struct MTH3D_tdstMatrix_ *p_stAngularSpeedMatrix;
	struct MTH3D_tdstVector_ *p_stLinearSpeedVector;
#endif

	tdstPLA_Hierarchy stHierarchy;
	tdstPLA_Deformation stDeformation;

	struct tdstAnim3d_ * p_stAnim;
	unsigned short uwFrameNumber;
	unsigned char ucMatrixUpdated;
	unsigned char ucCacheEntry;
} tdstFrame3d;

typedef struct stMorphData
{
	unsigned short	uwChannelNumber;
	unsigned short	uwFrameNumber;
	unsigned char	ucNbTarget;
	unsigned char	ucAlign[3];
	short		a_xIndexTargetMT[10];
	unsigned char	a_ucMorphingAmountMT[10];
} tdstMorphData;

typedef struct tdstAnim3d_
{
  #ifdef _DEBUG_STRING_FOR_PLA_
    char szAnimName[LEN_DEBUG_STRING];
  #endif

	unsigned short		uwNumberOfFrames;
	unsigned char		ucFrameRate;
	unsigned char		ucMaxNumberOfElements;

	struct tdstEvent_   *d_stAnimEvent;

	tdstMorphData		*d_stMorphDataArray;
	unsigned short		uwNumOfA3dGENERAL;
	unsigned char		ucNumberOfEvents;
	unsigned char		ucFlagMergeAnim;
} tdstAnim3d;

#endif
