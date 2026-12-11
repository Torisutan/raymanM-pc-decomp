#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "LST/LstDef2.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/SectInfo.h"
#include "SCT/SectExt.h"
#include "ERM/CpaError.h"
#include "INT/IntersGO.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PhysiCol.h"
#include "GAM/ZdxStuff.h"
#include "PO/POProto.h"
#include "PCS/PCS_Prt.h"

/* 0x0042FD60 */
void *fn_p_stGetCurrentZoneSetOfType2(unsigned char ucZoneType, void *hSuperObj)
{
   if( M_GetMSHandle(hSuperObj,CollSet) )
      return( fn_hGetCurrentZoneSetOfType(ucZoneType,M_GetMSHandle(hSuperObj,CollSet)) );
   return NULL;
}

/* 0x004300A0 */
void fn_vGetAllCharactersInContactWithThisZde(HIE_tdstSuperObject *_hSuperObj,unsigned char _ucModuleOrCharacter,unsigned char _ucChannelNumber,HIE_tdstSuperObject **_hSuperObjTable,unsigned short *_p_uwNumber,GMT_tdxMask _wMaterialMask)
{
   ACP_tdxHandleOfObject hGeoObj;
   long lMaxNumberOfObjects;
   long lCurrentNumberOfObjects;

   lMaxNumberOfObjects = (long)(*_p_uwNumber);
   lCurrentNumberOfObjects = 0;
   if( _ucModuleOrCharacter )
   {
      fn_vGetAllCharactersInContactWithThisModuleZde(_hSuperObj,_ucChannelNumber,_hSuperObjTable,_wMaterialMask,lMaxNumberOfObjects,&lCurrentNumberOfObjects);
   }
   else
   {
      hGeoObj = fn_hIsThisZoneActive(_hSuperObj,C_ucTypeZde,(unsigned char)(_ucChannelNumber-1));
      if( hGeoObj )
         fn_vGetAllCharacterInContactWithThisGeoObj(_hSuperObj,hGeoObj,HIE_fn_hGetSuperObjectGlobalMatrix(_hSuperObj),_hSuperObjTable,_wMaterialMask,lMaxNumberOfObjects,&lCurrentNumberOfObjects);
   }
   *_p_uwNumber = (unsigned short)lCurrentNumberOfObjects;
}

/* 0x00430690 */
ACP_tdxHandleOfObject ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(
            HIE_tdstSuperObject *_hCharacter,
            unsigned char _ucZoneType,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            POS_tdstCompletePosition **_p_hMatrix)
{
    ACP_tdxHandleOfObject hGeoObj;
    HIE_tdstSuperObject  *hModule, *hModuleIfZoom;
    long                  lType;
    void                 *hPhysical;
    void                 *hPhyCollSet;

    if (_ucModuleOrCharacter)
    {
        hModuleIfZoom = hModule = ZDX_M_hGetSuperObjectInChannel(
            fn_h3dDataGetChannelSOList(M_GetMSHandle(_hCharacter, 3dData)), _ucChannelNumber);
        if (!hModule)
            return NULL;
        lType = (long)hModule->ulTypeOfLinkedObject;
        if ((lType & (HIE_C_ulPO | HIE_C_ulPO_Mirror)) == 0)
        {
            hModuleIfZoom = ZDX_M_hGetSuperObjectInChannel(
                fn_h3dDataGetChannelSOList(M_GetMSHandle(_hCharacter, 3dData)),
                (unsigned short)(_ucChannelNumber + C_wMaskForZoom));
            if (!hModuleIfZoom)
                return NULL;
        }
        hPhysical   = HIE_fn_hGetSuperObjectObject(hModuleIfZoom);
        hPhyCollSet = PO_fn_hGetCollideSet(hPhysical);
        if (!hPhyCollSet)
            return NULL;
        hGeoObj = PCS_fn_hGetGeoObjOfPhysicalCollSet(_ucZoneType, hPhyCollSet);
        if (!hGeoObj)
            return NULL;

        *_p_hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hModule);
        return hGeoObj;
    }
    else
    {

        hGeoObj = fn_hIsThisZoneActive(_hCharacter, _ucZoneType, (unsigned char)(_ucChannelNumber - 1));
        if (hGeoObj)
        {
            *_p_hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter);
            return hGeoObj;
        }
    }
    return NULL;
}

/* 0x00430750 */
ACP_tdxBool fn_bThisZdeFromOneVsAllZdeFromTwo(
            HIE_tdstSuperObject *_hCharacterONE,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            HIE_tdstSuperObject *_hCharacterTWO,
            GMT_tdxMask _wMaterialMask)
{
   POS_tdstCompletePosition *p_stMatrix;
   ACP_tdxHandleOfObject hGeoObj;

   hGeoObj = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterONE,C_ucTypeZde,_ucModuleOrCharacter,_ucChannelNumber,&p_stMatrix);
   if( !hGeoObj )
      return FALSE;
   return( fn_bIsThisZdeInClashWithCharacterZdeOfTypes(hGeoObj,p_stMatrix,_hCharacterTWO,_wMaterialMask) );
}

/* 0x00430790 */
ACP_tdxBool fn_bThisZdeFromOneVsThisZdeFromTwo(
            HIE_tdstSuperObject *_hCharacterONE,
            unsigned char _ucModuleOrCharacterForONE,
            unsigned char _ucChannelNumberForONE,
            HIE_tdstSuperObject *_hCharacterTWO,
            unsigned char _ucModuleOrCharacterForTWO,
            unsigned char _ucChannelNumberForTWO)
{
   POS_tdstCompletePosition *p_stMatrix1,*p_stMatrix2;
   ACP_tdxHandleOfObject hGeoObj1,hGeoObj2;
   GMT_tdxHandleToGameMaterial hMat1,hMat2;

   hGeoObj1 = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterONE,C_ucTypeZde,_ucModuleOrCharacterForONE,_ucChannelNumberForONE,&p_stMatrix1);
   hGeoObj2 = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterTWO,C_ucTypeZde,_ucModuleOrCharacterForTWO,_ucChannelNumberForTWO,&p_stMatrix2);
   if( !hGeoObj1 || !hGeoObj2 )
      return FALSE;
   if( INT_fn_bDetectIntersectGeomObjWithGeomObj(hGeoObj1,p_stMatrix1,hGeoObj2,p_stMatrix2,&hMat1,&hMat2) )
      return TRUE;
   else
      return FALSE;
}

/* 0x00430B80 */
ACP_tdxBool fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(
            HIE_tdstSuperObject *_hCharacterONE,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            HIE_tdstSuperObject *_hCharacterTWO)
{
   POS_tdstCompletePosition * p_stMatrix;
   ACP_tdxHandleOfObject hGeoObj;

   hGeoObj = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterONE,C_ucTypeZdd,_ucModuleOrCharacter,_ucChannelNumber,&p_stMatrix);
   if( !hGeoObj )
      return FALSE;
   return( fn_bIsCharacterInZdd(hGeoObj,p_stMatrix,_hCharacterTWO) );
}

/* 0x00430D30 */
void fn_vGetAllObjectsInModuleZdd(
   HIE_tdstSuperObject *hSuperObj,
   unsigned char _ucChannelNumber,
   HIE_tdstSuperObject * * p_hSuperObjTable,
   long _lNumberMaxOfObjects,
   long * _p_lCurrentNumberOfObjects)
{
	HIE_tdstSuperObject *hModule,*hModuleIfZoom;
	POS_tdstCompletePosition * p_stMatrix;
	ACP_tdxHandleOfObject hGeoObj;
	void *hPhysical;

	hModuleIfZoom = hModule = ZDX_M_hGetSuperObjectInChannel( fn_h3dDataGetChannelSOList(M_GetMSHandle(hSuperObj,3dData)),_ucChannelNumber);
	if( !hModule ) return;
	if( hModule->ulTypeOfLinkedObject != HIE_C_ulPO )
	{
		hModuleIfZoom = ZDX_M_hGetSuperObjectInChannel( fn_h3dDataGetChannelSOList(M_GetMSHandle(hSuperObj,3dData)),(unsigned short)(_ucChannelNumber+C_wMaskForZoom));
		if( !hModuleIfZoom ) return;
	}

	hPhysical = HIE_fn_hGetSuperObjectObject(hModuleIfZoom);

	hGeoObj = PCS_fn_hGetZddGeoObjOfPhysicalCollSet( PO_fn_hGetCollideSet(hPhysical) );
	if( !hGeoObj )
		return;

	p_stMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hModule);
	fn_vDetectAllObjectsInThisModule(hSuperObj,hGeoObj,p_stMatrix,p_hSuperObjTable,_lNumberMaxOfObjects,_p_lCurrentNumberOfObjects);
}

/* 0x00430EF0 */
void fn_vGetAllObjectsInZdd(HIE_tdstSuperObject *_hSuperObj,
							unsigned char _ucModuleOrCharacter,
							unsigned char _ucChannelNumber,
							HIE_tdstSuperObject * * _p_hSuperObjTable,
							unsigned short * _p_uwNumber)
{
   ACP_tdxHandleOfObject hGeoObj;
   long lMaxNumberOfObjects;
   long lCurrentNumberOfObjects;

   lMaxNumberOfObjects = (long)(*_p_uwNumber);
   lCurrentNumberOfObjects = 0;

   if( _ucModuleOrCharacter )
   {
      fn_vGetAllObjectsInModuleZdd(_hSuperObj,_ucChannelNumber,_p_hSuperObjTable,lMaxNumberOfObjects,&lCurrentNumberOfObjects);
   }
   else
   {

      hGeoObj = fn_hIsThisZoneActive(_hSuperObj,C_ucTypeZdd,(unsigned char)(_ucChannelNumber-1));
      if( hGeoObj )
      {
         fn_vDetectAllObjectsInThisModule(_hSuperObj,hGeoObj,HIE_fn_hGetSuperObjectGlobalMatrix(_hSuperObj),_p_hSuperObjTable,lMaxNumberOfObjects,&lCurrentNumberOfObjects);
      }
   }
   *_p_uwNumber = (unsigned short)lCurrentNumberOfObjects;
}

ACP_tdxHandleOfObject g_hCollisionGeoObj;

/* 0x00430F80 */
ACP_tdxHandleOfObject fn_hMakeOneObjectFromManyZdx(unsigned char _ucZoneType,HIE_tdxHandleToSuperObject _hCharacter)
{
    return fn_hMakeOneObjectFromManyOthers(_ucZoneType, _hCharacter, g_hCollisionGeoObj);
}

/* 0x004311D0 */
unsigned char fn_eGetPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType,
                                                         void *hCharacter, short xIndex)
{
   register MS_tdxHandleToCollSet hCollSet = M_GetMSHandle(hCharacter,CollSet);

   if( hCollSet )
      return( CS_fn_eGetPrivilegedActivationZone(ucZoneType,hCollSet,xIndex) );

   return 3;
}

/* 0x00431200 */
ACP_tdxBool fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType,
                                                                void *hCharacter)
{
   register MS_tdxHandleToCollSet hCollSet = M_GetMSHandle(hCharacter,CollSet);

   if( hCollSet )
      return((ACP_tdxBool)( CS_fn_ulGetPrivilegedActivationZoneInCollSet(ucZoneType,hCollSet) == 0 ));

   return TRUE;
}
