#ifndef __GAMSAVE2_H__
#define __GAMSAVE2_H__

#include "MTH/MTH3D.h"

typedef union SAV2_tduData_
{
	unsigned char u8Data;
	unsigned short u16Data;
	unsigned long u32Data;
	float fFloat;
	struct MTH3D_tdstVector_ * p_stVector;
	long p_szString;
	long p_vArray;
} SAV2_tduData;

typedef enum SAV2_tdeDataType_
{
	SAV2_eU8 = 1,
	SAV2_eU16,
	SAV2_eU32,
	SAV2_eFloat,
	SAV2_eVector,
	SAV2_eString,
	SAV2_eNbType
} SAV2_tdeDataType;

typedef struct SAV2_tdstElement_
{
	struct SAV2_tdstElement_ * hNextBrotherDyn;
	struct SAV2_tdstElement_ * hPrevBrotherDyn;
	struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn * hFatherDyn;
	long p_szElementName;
	unsigned char ucDataInformation;
	unsigned char ucNumberOfData;
	union SAV2_tduData_ uData;
} SAV2_tdstElement;

typedef struct SAV2_MenuOptionHeader_
{
	float fCenteringX;
	float fCenteringY;
	char bWideScreen;
	char bVibration;
	char bInversionHor;
	char bInversionVert;
} SAV2_MenuOptionHeader;

typedef struct SAV2_tdstHeader_
{
	char szSaveName[12];
	unsigned long ulDate;
	unsigned long ulTime;
} SAV2_tdstHeader;

typedef struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn
{
	struct SAV2_tdstElement_ * hFirstElementDyn;
	struct SAV2_tdstElement_ * hLastElementDyn;
	long lNumberOfElementsDyn;
} LST2_tdstAnchorToSAV2_tdxHandleToElementDyn;

typedef struct SAV2_tdstList_
{
	struct SAV2_tdstHeader_ stListHeader;
	struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn SAV2_ListAnchor;
} SAV2_tdstList;

#endif
