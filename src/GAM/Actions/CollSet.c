






















#include "GAM.h"
#include "MTH/MTH3D.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include "SAI/SAI.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Family.h"
#include "GAM/InitEnum.h"
#include "GAM/Actions/3dData.h"

#define C_ucCollSet_NO_COLLISION_WITH_MAP                  0x01
#define C_ucCollSet_NO_COLLISION_WITH_PROJECTILE           0x02
#define C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER  0x04
#define C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER       0x08
#define C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS        0x20
#define C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE       0x40

















#define C_ucCollSet_FORCE_COLLISION_WHEN_NOT_MOVING 0x10





#define M_GAM_SOGetCollSet(hSO) M_GetMSHandle(hSO, CollSet)










#define CS_M_SAIInitFlags            0x13u










#include "GAM/ZeMem.h"































#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"






















































unsigned long fn_ulCollSetSizeOf()
{
    return sizeof(tdstCollSet);
}

/* 0x004444F0 */
void __cdecl fn_vCollSetAlloc(struct tdstEngineObject_ *p_stObject)
{




    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_CollSet!=NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_CollSet = fn_h_CollSetRealAlloc();
    fn_vCollSetInitValueSAI(p_stObject->h_CollSet);
}

/* 0x00444570 */
struct tdstCollSet_* fn_h_CollSetRealAlloc(void)
{
    struct tdstCollSet_* h_CollSet;

    h_CollSet = (struct tdstCollSet_*)HMU_fn_p_vMalloc(sizeof(struct tdstCollSet_), 0);

    h_CollSet->ucCharacterPriority = 0;
    h_CollSet->hZddList = NULL;
    h_CollSet->hZdeList = NULL;
    h_CollSet->hZdmList = NULL;
    h_CollSet->hZdrList = NULL;
    h_CollSet->hZddActivationList = NULL;
    h_CollSet->hZdeActivationList = NULL;
    h_CollSet->hZdmActivationList = NULL;
    h_CollSet->hZdrActivationList = NULL;

    h_CollSet->stColliderInfo.ucColliderPriority = 0;

    h_CollSet->ulFBZddPriviligedZones = 0;
    h_CollSet->ulFBZdePriviligedZones = 0;
    h_CollSet->ulFBZdmPriviligedZones = 0;
    h_CollSet->ulFBZdrPriviligedZones = 0;
    h_CollSet->ucCollComputeFrequency = 1;

    return h_CollSet;
}



void fn_vCollSetFree(tdstEngineObject* p_stObject)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_CollSet) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    fn_vCollSetFreeInitValueSAI(p_stObject->h_CollSet);
}


void fn_vCollSetInit(tdstEngineObject* p_stObject, tdeObjectTreeInit eObjectInit)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_CollSet) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
    case OTI_MapLoaded:
    case OTI_LoadSavedGame:
        fn_vCollSetInitValueSAI(p_stObject->h_CollSet);
        p_stObject->h_CollSet->stColliderInfo.ucColliderPriority = 0;
        p_stObject->h_CollSet->ulFBZddPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdePriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdmPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdrPriviligedZones = 0;
        break;
    case OTI_ReinitTheMap:
    case OTI_PlayerDead:
        p_stObject->h_CollSet->stColliderInfo.ucColliderPriority = 0;
        p_stObject->h_CollSet->ulFBZddPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdePriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdmPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdrPriviligedZones = 0;
        break;
    case OTI_AlwaysCreated:
        break;
    }
}

/* 0x004446F0 */
void __cdecl fn_vCollSetDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_CollSet == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch(eObjectInit)
    {
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
        break;
    case OTI_AlwaysCreated:
    case OTI_PlayerDead:
        break;
    default:
        break;
    }
}


/* 0x00444760 */
void __cdecl fn_vCollSetCopyClone(struct tdstEngineObject_ * _p_stObjectDest,
                                      struct tdstEngineObject_ * _p_stObjectSrc)
{


    memcpy(_p_stObjectDest->h_CollSet,
           _p_stObjectSrc->h_CollSet,
           fn_ulCollSetSizeOf() - sizeof(struct stColliderInfo_));
}







/* 0x00444790 */
unsigned char fn_ucCollSetGetColliderPriority(tdstCollSet* _hCollSet)
{
    return _hCollSet->stColliderInfo.ucColliderPriority;
}

/* 0x004447A0 */
unsigned char fn_ucCollSetGetColliderType(tdstCollSet* _hCollSet)
{
    return _hCollSet->stColliderInfo.ucColliderType;
}


HIE_tdstSuperObject* fn_stCollSetGetColliderActor(struct tdstCollSet_* _hCollSet, short _wIndex)
{
    if (_wIndex >= 0 && _wIndex < 2)
        return (HIE_tdstSuperObject*)_hCollSet->stColliderInfo.a_stColliderActors[_wIndex];
    return NULL;
}

/* 0x00444860 */
void fn_vCollSetSetColliderPriority(tdstCollSet* _hCollSet, unsigned char _ucPri)
{
    _hCollSet->stColliderInfo.ucColliderPriority = _ucPri;
}

/* 0x00444870 */
void fn_vCollSetSetColliderType(tdstCollSet* _hCollSet, unsigned char _ucType)
{
    _hCollSet->stColliderInfo.ucColliderType = _ucType;
}

/* 0x004448C0 */
void fn_vCollSetSetColliderActor(tdstCollSet* _hCollSet, short _wIndex, HIE_tdstSuperObject* _hActor)
{


    int o; if (_wIndex >= 0 && (o = _wIndex * 4, _wIndex < 2))
        *(int*)((char*)&_hCollSet->stColliderInfo.a_stColliderActors[0] + o) = (int)_hActor;
}


ZDX_tdxHandleToCsaList CS_fn_hGetActivationList(unsigned char ucZoneType,HIE_tdxHandleToSuperObject hSuperObj)
{
    MS_tdxHandleToCollSet h_CollSet = hSuperObj ? M_GetMSHandle(hSuperObj,CollSet) : NULL;

    return( h_CollSet ? CS_fn_hGetActivationListInCollSet(ucZoneType,h_CollSet) : NULL);
}


ZDX_tdxHandleToCsaList CS_fn_hGetActivationListInCollSet(unsigned char ucZoneType,MS_tdxHandleToCollSet hCollSet)
{
   switch(ucZoneType)
   {
   case C_ucTypeZdd:
      return( CS_M_GetActivationList(Zdd,hCollSet) );
      break;
   case C_ucTypeZde:
      return( CS_M_GetActivationList(Zde,hCollSet) );
      break;
   case C_ucTypeZdm:
      return( CS_M_GetActivationList(Zdm,hCollSet) );
      break;
   case C_ucTypeZdr:
      return( CS_M_GetActivationList(Zdr,hCollSet) );
      break;
   default:
      return NULL;
      break;
   }
}

/* 0x004449D0 */
unsigned char CS_fn_ucGetCharacterPriority(tdstCollSet* _hCollSet)
{
    return _hCollSet->ucCharacterPriority;
}

/* 0x004449E0 */
void CS_fn_vSetCharacterPriority(tdstCollSet* hCollSet, unsigned char _ucPriority)
{
    hCollSet->ucCharacterPriority = _ucPriority;
}

/* 0x004449F0 */
unsigned char fn_bCollSetGetCharacterNoCollisionWithMap(tdstCollSet* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 1;
}







































































/* 0x004447D0 */
MTH3D_tdstVector fn_stCollSetGetColliderVector(MS_tdxHandleToCollSet _hCollSet, short _wIndex)
{
	MTH3D_tdstVector stNullVect = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ZERO };

	return ( _wIndex >= 0 && _wIndex < C_wCollsetNbCollisionVectors )
	? _hCollSet->stColliderInfo.a_stColliderVectors[_wIndex]
	: stNullVect;
}

/* 0x00444830 */
MTH_tdxReal fn_xCollSetGetColliderReal(MS_tdxHandleToCollSet _hCollSet, short _wIndex)
{
	return ( _wIndex >= 0 && _wIndex < C_wCollsetNbCollisionReals )
	? _hCollSet->stColliderInfo.a_xColliderReals[_wIndex]
	: MTH_C_ZERO;
}


/* 0x00444880 */
void __cdecl fn_vCollSetSetColliderVector(MS_tdxHandleToCollSet _hCollSet, short _wIndex,
                                              MTH3D_tdstVector *_p_stVector)
{
    if (_wIndex >= 0 && _wIndex < C_wCollsetNbCollisionVectors)
        _hCollSet->stColliderInfo.a_stColliderVectors[_wIndex] = *_p_stVector;
}

/* 0x004448E0 */
void __cdecl fn_vCollSetSetColliderReal(MS_tdxHandleToCollSet _hCollSet, short _wIndex, MTH_tdxReal _xReal)
{
    if (_wIndex >= 0 && _wIndex < C_wCollsetNbCollisionReals)
        _hCollSet->stColliderInfo.a_xColliderReals[_wIndex] = _xReal;
}









/* 0x00444900 */
ZDX_tdxHandleToZdxList __cdecl CS_fn_hGetZdxList(unsigned char ucZoneType, HIE_tdxHandleToSuperObject hSuperObject)
{
   if( !M_GetMSHandle(hSuperObject,CollSet) )
      return NULL;
   switch(ucZoneType)
   {
   case C_ucTypeZdd:
      return( CS_M_GetZdxList(Zdd,M_GetMSHandle(hSuperObject,CollSet)) );
      break;
   case C_ucTypeZde:
      return( CS_M_GetZdxList(Zde,M_GetMSHandle(hSuperObject,CollSet)) );
      break;
   case C_ucTypeZdm:
      return( CS_M_GetZdxList(Zdm,M_GetMSHandle(hSuperObject,CollSet)) );
      break;
   case C_ucTypeZdr:
      return( CS_M_GetZdxList(Zdr,M_GetMSHandle(hSuperObject,CollSet)) );
      break;
   default:
      return NULL;
      break;
   }
}




/* 0x00444A00 */
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithProjectile (MS_tdxHandleToCollSet _hCollSet)
{
    return (ACP_tdxBool) (_hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_PROJECTILE);
}

/* 0x00444A10 */
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter (MS_tdxHandleToCollSet _hCollSet)
{
    return (ACP_tdxBool) (_hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER);
}

/* 0x00444A20 */
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMainCharacter (MS_tdxHandleToCollSet _hCollSet)
{
    return (ACP_tdxBool) (_hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER);
}

/* 0x00444A30 */
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithOtherSectors (MS_tdxHandleToCollSet _hCollSet)
{
    return (ACP_tdxBool) (_hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS);
}

/* 0x00444A40 */
ACP_tdxBool fn_bCollSetGetCharacterNoCollisionZdeWithProjectile (MS_tdxHandleToCollSet _hCollSet)
{
    return (ACP_tdxBool) (_hCollSet->ucCollisionFlag & C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE);
}


/* 0x00444A50 */
void fn_vCollSetSetCharacterNoCollisionWithMap (MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue)  _hCollSet->ucCollisionFlag |=   C_ucCollSet_NO_COLLISION_WITH_MAP;
            else  _hCollSet->ucCollisionFlag &= ~ C_ucCollSet_NO_COLLISION_WITH_MAP;
}


#if !defined(_AI_EXCLUDE_NEVER_USED_) && !defined(_FIRE_DEADCODE_U64_)
/* 0x00444A70 */
void fn_vCollSetSetCharacterNoCollisionWithProjectile (MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue)  _hCollSet->ucCollisionFlag |=   C_ucCollSet_NO_COLLISION_WITH_PROJECTILE;
            else  _hCollSet->ucCollisionFlag &= ~ C_ucCollSet_NO_COLLISION_WITH_PROJECTILE;
}
#endif

/* 0x00444A90 */
void fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter (MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue)  _hCollSet->ucCollisionFlag |=   C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER;
            else  _hCollSet->ucCollisionFlag &= ~ C_ucCollSet_NO_COLLISION_WITH_SECONDARY_CHARACTER;
}

/* 0x00444AB0 */
void fn_vCollSetSetCharacterNoCollisionWithMainCharacter (MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue)  _hCollSet->ucCollisionFlag |=   C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER;
            else  _hCollSet->ucCollisionFlag &= ~ C_ucCollSet_NO_COLLISION_WITH_MAIN_CHARACTER;
}

/* 0x00444AD0 */
void fn_vCollSetSetCharacterNoCollisionWithOtherSectors (MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue)  _hCollSet->ucCollisionFlag |=   C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS;
            else  _hCollSet->ucCollisionFlag &= ~ C_ucCollSet_NO_COLLISION_WITH_OTHER_SECTORS;
}

/* 0x00444AF0 */
void fn_vCollSetSetCharacterNoCollisionZdeWithProjectile (MS_tdxHandleToCollSet _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue)  _hCollSet->ucCollisionFlag |=   C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE;
            else  _hCollSet->ucCollisionFlag &= ~ C_ucCollSet_NO_COLLISION_ZDE_WITH_PROJECTILE;
}

/* 0x00444B10 */
ACP_tdxBool fn_bGetCharacterForceCollisionWhenNotMoving (HIE_tdxHandleToSuperObject _hSuperObject)
{
    MS_tdxHandleToCollSet h_CollSet = _hSuperObject ? M_GetMSHandle(_hSuperObject,CollSet) : NULL;

    return (ACP_tdxBool) (h_CollSet ? h_CollSet -> ucCollisionFlag & C_ucCollSet_FORCE_COLLISION_WHEN_NOT_MOVING : FALSE);
}


/* 0x00444B30 */
void fn_vCollSetSetCollComputeFrequency(MS_tdxHandleToCollSet _hCollSet,unsigned char _ucFrequency)
{
    _hCollSet -> ucCollComputeFrequency = _ucFrequency;
}





/* 0x00444B40 */
unsigned char fn_ucCollSetGetCollComputeFrequency(MS_tdxHandleToCollSet _hCollSet)
{
    return (unsigned char)(_hCollSet ? _hCollSet -> ucCollComputeFrequency : 1);
}

/* 0x00444B60 */
unsigned char fn_ucCollSetGetCollComputeFrequencySO(HIE_tdxHandleToSuperObject hSuperObj)
{
    MS_tdxHandleToCollSet h_CollSet = hSuperObj ? M_GetMSHandle(hSuperObj,CollSet) : NULL;

    return (unsigned char)( h_CollSet ? fn_ucCollSetGetCollComputeFrequency( h_CollSet ) : 1 );
}











long fn_bHadToCorrectActivationList(void *, long);

long fn_bHadToCorrectActivationList(void *, long);




void fn_vCorrectAllActivationLists(struct tdstEngineObject_ *_p_stObject)
{
	tdstCollSet *hCollSet = _p_stObject->h_CollSet;

	if (hCollSet)
	{
		long bWarningZdd = 0, bWarningZde = 0, bWarningZdm = 0, bWarningZdr = 0;
		long lNumberOfState = LST2_M_StaticGetNumberOfElements(&_p_stObject->h_3dData->h_Family->hForStateArray);

		if (hCollSet->hZddActivationList)
			bWarningZdd = fn_bHadToCorrectActivationList(hCollSet->hZddActivationList, lNumberOfState);
		if (hCollSet->hZdeActivationList)
			bWarningZde = fn_bHadToCorrectActivationList(hCollSet->hZdeActivationList, lNumberOfState);
		if (hCollSet->hZdmActivationList)
			bWarningZdm = fn_bHadToCorrectActivationList(hCollSet->hZdmActivationList, lNumberOfState);
		if (hCollSet->hZdrActivationList)
			bWarningZdr = fn_bHadToCorrectActivationList(hCollSet->hZdrActivationList, lNumberOfState);
		if (bWarningZde || bWarningZdd || bWarningZdm || bWarningZdr)
			{
				M_GameWarningError(E_uwGameBadNumberOfStatesInActivationList);
				Erm_M_ClearLastError(C_ucErmDefaultChannel);
			}
	}
}


void fn_vSetCurrentZoneSetOfType(unsigned char _ucZoneType,MS_tdxHandleToCollSet _hCollSet,ZDX_tdxHandleToZoneSetList _hCurrentZoneSet)
{
   switch( _ucZoneType )
   {
   case C_ucTypeZdd:
      _hCollSet->hZddCurrentActivation = _hCurrentZoneSet;
      break;
   case C_ucTypeZdr:
      _hCollSet->hZdrCurrentActivation = _hCurrentZoneSet;
      break;
   case C_ucTypeZde:
      _hCollSet->hZdeCurrentActivation = _hCurrentZoneSet;
      break;
   case C_ucTypeZdm:
      _hCollSet->hZdmCurrentActivation = _hCurrentZoneSet;
      break;
   }
}


ZDX_tdxHandleToZoneSetList fn_hGetCurrentZoneSetOfType(unsigned char _ucZoneType,MS_tdxHandleToCollSet _hCollSet)
{
   switch( _ucZoneType )
   {
   case C_ucTypeZdd:
      return( _hCollSet->hZddCurrentActivation );
      break;
   case C_ucTypeZdr:
      return( _hCollSet->hZdrCurrentActivation );
      break;
   case C_ucTypeZde:
      return( _hCollSet->hZdeCurrentActivation );
      break;
   case C_ucTypeZdm:
      return( _hCollSet->hZdmCurrentActivation );
      break;
   }
	return NULL;
}

/* 0x00444D10 */
unsigned int CS_fn_ulGetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet)
{
    switch (_ucZoneType)
    {
    case 0:
        return _hCollSet->ulFBZddPriviligedZones;
    case 3:
        return _hCollSet->ulFBZdrPriviligedZones;
    case 2:
        return _hCollSet->ulFBZdePriviligedZones;
    case 1:
        return _hCollSet->ulFBZdmPriviligedZones;
    }
    return 0;
}

/* 0x00444D60 */
void __cdecl CS_fn_vSetPrivilegedActivationZoneInCollSet(unsigned char ucZoneType, void *hCollSet,
                                                         unsigned long ulFB)
{
   switch( ucZoneType )
   {
   case C_ucTypeZdd:
      CS_M_SetPrivilegedZone(Zdd,((MS_tdxHandleToCollSet)hCollSet),ulFB);
      break;
   case C_ucTypeZdr:
      CS_M_SetPrivilegedZone(Zdr,((MS_tdxHandleToCollSet)hCollSet),ulFB);
      break;
   case C_ucTypeZde:
      CS_M_SetPrivilegedZone(Zde,((MS_tdxHandleToCollSet)hCollSet),ulFB);
      break;
   case C_ucTypeZdm:
      CS_M_SetPrivilegedZone(Zdm,((MS_tdxHandleToCollSet)hCollSet),ulFB);
      break;
   }
}






/* 0x00444DC0 */
void __cdecl CS_fn_vSetPrivilegedActivationZone(unsigned char ucZoneType, void *hCollSet,
                                                short wIndex, unsigned char ePrivilege)
{
    short         wDecal = (short)(wIndex << 1);
    unsigned long ulFB   = CS_fn_ulGetPrivilegedActivationZoneInCollSet(ucZoneType, hCollSet);
    switch (ePrivilege) {
    case 0:
        ulFB &= ~((unsigned long)(3 << wDecal));
        break;
    case 1:
        ulFB &= ~((unsigned long)(3 << wDecal));
        ulFB |= (unsigned long)(1 << wDecal);
        break;
    case 2:
        ulFB &= ~((unsigned long)(3 << wDecal));
        ulFB |= (unsigned long)(2 << wDecal);
        break;
    }
    CS_fn_vSetPrivilegedActivationZoneInCollSet(ucZoneType, hCollSet, ulFB);
}

/* 0x00444E60 */
unsigned char __cdecl CS_fn_eGetPrivilegedActivationZone(unsigned char ucZoneType, void *hCollSet,
                                                         short wIndex)
{
    unsigned long ulFB = CS_fn_ulGetPrivilegedActivationZoneInCollSet(ucZoneType, hCollSet);
    short         wDecal;
    unsigned char ucFlags;
    if (ulFB == 0)
        return 0;
    wDecal  = (short)(wIndex << 1);
    ucFlags = (unsigned char)((ulFB & (3 << wDecal)) >> wDecal);
    switch (ucFlags) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    }
    return 3;
}

/* 0x00444EB0 */
void __cdecl fn_vCollSetInitValueSAI(void *hCollSet)
{

    SAI_fn_bInsertCharInTable((void*)&((MS_tdxHandleToCollSet)hCollSet)->ucCollisionFlag,		CS_M_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void*)&((MS_tdxHandleToCollSet)hCollSet)->ucCollComputeFrequency,CS_M_SAIInitFlags);
}

/* 0x00444ED0 */
void __cdecl fn_vCollSetFreeInitValueSAI(void *hCollSet)
{

    SAI_fn_bRemoveValueFromTable((void*)&((MS_tdxHandleToCollSet)hCollSet)->ucCollisionFlag,		CS_M_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void*)&((MS_tdxHandleToCollSet)hCollSet)->ucCollComputeFrequency,	CS_M_SAIInitFlags);
}
