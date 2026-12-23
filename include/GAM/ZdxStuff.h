#ifndef GAM_ZDXSTUFF_MIRROR_H
#define GAM_ZDXSTUFF_MIRROR_H

#include "LST/LstDef2.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "cpa_expt.h"

#include "GAM/GAMHandl.h"

typedef struct tdstGeometricZdxList_ *       ZDX_tdxHandleToGeoZdxList;
typedef struct tdstZdxIndexList_ *           ZDX_tdxHandleToZdxIndexList;
typedef struct tdstZoneSetEncapsulation_ *   ZDX_tdxHandleToZoneSetEncapsulation;

LST2_M_StaticUseListOf(ZDX_tdxHandleToGeoZdxList);
LST2_M_StaticUseListOf(ZDX_tdxHandleToZoneSetList);
LST2_M_StaticUseListOf(ZDX_tdxHandleToZdxIndexList);
LST2_M_StaticUseListOf(ZDX_tdxHandleToZoneSetEncapsulation);

#ifdef D_ZdxStuff_StructureDefine
typedef struct tdstCsaList_
{
   LST2_M_StaticAnchorDeclaration(ZDX_tdxHandleToZoneSetEncapsulation) hZoneSetEncapsulationList;

} tdstCsaList;

typedef struct tdstZdxList_
{
   LST2_M_StaticAnchorDeclaration(ZDX_tdxHandleToGeoZdxList) hGeoZdxList;
   unsigned short uwNumberOfZdx;

} tdstZdxList;

typedef struct tdstGeometricZdxList_
{
   LST2_M_StaticElementDeclaration(ZDX_tdxHandleToGeoZdxList)
   struct COL_tdstCollideObject_ *hGeoObj;

} tdstGeometricZdxList;

typedef struct tdstZoneSetList_
{
   LST2_M_StaticAnchorDeclaration(ZDX_tdxHandleToZdxIndexList) hZdxIndexList;

} tdstZoneSetList;

typedef struct tdstZdxIndexList_
{
   LST2_M_StaticElementDeclaration(ZDX_tdxHandleToZdxIndexList)
   unsigned short uwZdxIndex;

} tdstZdxIndexList;

typedef struct tdstZoneSetEncapsulation_
{
   LST2_M_StaticElementDeclaration(ZDX_tdxHandleToZoneSetEncapsulation)
   tdstZoneSetList * p_stZoneSetList;
   unsigned short uwIndex;
} tdstZoneSetEncapsulation;
#endif

#define C_ucTypeZdd                          (unsigned char)0
#define C_ucTypeZdm                          (unsigned char)1
#define C_ucTypeZde                          (unsigned char)2
#define C_ucTypeZdr                          (unsigned char)3

long fn_lGetZdxListNumberOfElements(unsigned char ucZoneType,struct HIE_tdstSuperObject_ * hSuperObj);

unsigned short fn_uwGetIndexFromZdxIndexList(struct tdstZdxIndexList_ * p_stZdxIndexList);

extern CPA_EXPORT ZDX_tdxHandleToZoneSetList fn_p_stGetCurrentZoneSetOfType2(unsigned char ucZoneType,struct HIE_tdstSuperObject_ * hSuperObj);

extern CPA_EXPORT struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

struct HIE_tdstSuperObject_;
void fn_vGetAllCharactersInContactWithThisZde(struct HIE_tdstSuperObject_ * _hSuperObj,unsigned char _ucModuleOrCharacter,unsigned char _ucChannelNumber,struct HIE_tdstSuperObject_ * * _hSuperObjTable,unsigned short * _p_wNumber,GMT_tdxMask _wMaterialMask);

struct GMT_tdstGameMaterial_ * fn_hIsTypeExistsInGeoObj(struct COL_tdstCollideObject_ *_hGeoObj,GMT_tdxMask _wMaterialMask);

ACP_tdxBool fn_bThisZdeFromOneVsAllZdeFromTwo(
            struct HIE_tdstSuperObject_ * _hCharacterONE,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            struct HIE_tdstSuperObject_ * _hCharacterTWO,
            GMT_tdxMask _wMaterialMask);

ACP_tdxBool fn_bThisZdeFromOneVsThisZdeFromTwo(
            struct HIE_tdstSuperObject_ * _hCharacterONE,
            unsigned char _ucModuleOrCharacterForONE,
            unsigned char _ucChannelNumberForONE,
            struct HIE_tdstSuperObject_ * _hCharacterTWO,
            unsigned char _ucModuleOrCharacterForTWO,
            unsigned char _ucChannelNumberForTWO);

ACP_tdxBool fn_bThisTypeFromOneVsThisTypeFromTwo(
            struct HIE_tdstSuperObject_ * _hCharacterONE,
            GMT_tdxMask _wMaterialMaskOfONE,
            struct HIE_tdstSuperObject_ * _hCharacterTWO,
            GMT_tdxMask _wMaterialMaskOfTWO);

void fn_vThisTypeVsThisType(
            struct HIE_tdstSuperObject_ * _hCharacter,
            GMT_tdxMask _wCharacterMask,
            GMT_tdxMask _wOthersMask,
            struct HIE_tdstSuperObject_ * * _p_hObjectTable,
            unsigned short * _p_uwNumber);

ACP_tdxBool fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(
            struct HIE_tdstSuperObject_ * _hCharacterONE,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            struct HIE_tdstSuperObject_ * _hCharacterTWO);
ACP_tdxBool fn_bIsCharacterTWODetectedByCharacterOne(
            struct HIE_tdstSuperObject_ * _hCharacterONE,
            struct HIE_tdstSuperObject_ * _hCharacterTWO);

void                fn_vFirstTimeInitCollisionGeometricObject(void);

struct COL_tdstCollideObject_ *fn_hStaticMakeOneObjectFromManyZdx(
            unsigned char _ucZoneType,
            struct HIE_tdstSuperObject_ * _hCharacter);

struct COL_tdstCollideObject_ *fn_hMakeOneObjectFromManyZdx(
            unsigned char _ucZoneType,
            struct HIE_tdstSuperObject_ * _hCharacter);

struct COL_tdstCollideObject_ *fn_hMakeOneObjectFromManyOthers(
            unsigned char _ucZoneType,
            struct HIE_tdstSuperObject_ * _hCharacter,
			struct COL_tdstCollideObject_ *_hTargetObject);

unsigned char fn_eGetPrivilegedActivationZoneOfCharacter(
	unsigned char _ucZoneType,
    struct HIE_tdstSuperObject_ * _hCharacter,
    ACP_tdxIndex _xIndex);

ACP_tdxBool fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(
	unsigned char _ucZoneType,
    struct HIE_tdstSuperObject_ * _hCharacter);

void fn_vUpdateCurrentActivationForCharacter(struct HIE_tdstSuperObject_ * _hCharacter);

struct COL_tdstCollideObject_ *fn_hIsThisZoneActive(
   struct HIE_tdstSuperObject_ * _hCharacter,
   unsigned char _ucZoneType,
   unsigned char _ucZoneNumber);

extern struct COL_tdstCollideObject_ *g_hCollisionGeoObj;
extern struct COL_tdstCollideObject_ *g_hStaticCollisionGeoObj;

extern CPA_EXPORT void fn_vCorrectActivationList(
   struct tdstCsaList_ * _p_stCsaList,long _lNumberOfState);

#define ZDX_M_ForEachZdxIndexListOfTypeInZoneSet(_ZoneType,_hZoneSet,_hZdxIndexList,_i) \
	LST2_M_StaticForEachElementOf(&_hZoneSet->hZdxIndexList, _hZdxIndexList, _i)

#endif
