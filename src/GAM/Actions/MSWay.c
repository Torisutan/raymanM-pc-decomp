













#include <string.h>
#include "AI/WPgraphe.h"
#define D_MSWay_StructureDefine
#include "GAM/Actions/MSWay.h"
#include "ERM/CpaError.h"
#include "GAM.h"







#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#include "GAM/ZeMem.h"



unsigned long fn_ulMSWaySizeOf()
{
  return(sizeof(struct tdstMSWay_));
}

/* 0x00443F20 */
void fn_vMSWayAlloc(struct tdstEngineObject_ *p_stObject)
{
  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  if (MSWAY_M_hGetMSWayFromEngineObject(p_stObject)!=MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

  MSWAY_M_hGetMSWayFromEngineObject(p_stObject) = fn_h_MSWayRealAlloc();
}

void MSWay_fn_vInitPath (MS_tdxHandleToMSWay hWay);


MS_tdxHandleToMSWay fn_h_MSWayRealAlloc()
{
  MS_tdxHandleToMSWay h_MSWay;

  h_MSWay = (MS_tdxHandleToMSWay)M_p_GameMallocInHLM(fn_ulMSWaySizeOf());
  MSWay_fn_vInitPath (h_MSWay);
  return(h_MSWay);
}

/* 0x00443FB0 */
void fn_vMSWayInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
  MS_tdxHandleToMSWay hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vInitPath (hMSWay);

}




void fn_vMSWayFree(struct tdstEngineObject_ *p_stObject)
{
  MS_tdxHandleToMSWay hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}

/* 0x00444020 */
void fn_vMSWayDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
  MS_tdxHandleToMSWay hMSWay;

  if (p_stObject==NULL)
    M_GameFatalError(E_uwGameMiniStructObjectNull);

  hMSWay = MSWAY_M_hGetMSWayFromEngineObject(p_stObject);
  if (hMSWay==MSWAY_M_hInvalidMsWayHandle)
    M_GameFatalError(E_uwGameMiniStructNull);

  MSWay_fn_vDesinitPath(hMSWay);
}

/* 0x00444090 */
void __cdecl fn_vMSWayCopyClone(struct tdstEngineObject_ *_p_stObjectDest, struct tdstEngineObject_ *_p_stObjectSrc)
{
    MSWay_fn_vDesinitPath(_p_stObjectDest->h_MSWay);

    memcpy(_p_stObjectDest->h_MSWay, _p_stObjectSrc->h_MSWay, fn_ulMSWaySizeOf());
    MSWay_fn_vInitPath(_p_stObjectDest->h_MSWay);
}







void MSWay_fn_vInitPath (MS_tdxHandleToMSWay hWay)
{







  MSWay_fn_vDesinitPath(hWay);
}

/* 0x004440E0 */
void MSWay_fn_vDesinitPath(MS_tdxHandleToMSWay hWay)
{
  if ( hWay )
  {
    if ( hWay->m_hPath )
    {
        WPG_fn_vDestroy (hWay->m_hPath) ;
    }
    hWay->m_hPath = NULL ;
    hWay->m_lIndex = -1 ;
    hWay->m_bIsCircular = 0;
  }
}

/* 0x00444110 */
void MSWay_fn_vSetPath(MS_tdxHandleToMSWay hWay, WP_tdHandleOfGraph hPath, char _bIsCircular)
{
  if ( hWay && hPath )
  {
    if ( hWay->m_hPath != NULL )
    {
        WPG_fn_vDestroy (hWay->m_hPath) ;
    }
    hWay->m_hPath = hPath ;

    hWay->m_lIndex = 0 ;
    hWay->m_bIsCircular = _bIsCircular;
  }
}


/* 0x00444150 */
long MSWay_fn_lGetNumberWayPointInPath (MS_tdxHandleToMSWay hWay)
{
  if ( hWay && hWay->m_hPath )
    return (LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode)) ;
  return (-1) ;
}



/* 0x00444170 */
long MSWay_fn_lGetCurrentIndexInPath (MS_tdxHandleToMSWay hWay)
{
  if (hWay && hWay->m_hPath)
    return (hWay->m_lIndex) ;
  return (-1) ;
}

/* 0x00444190 */
long MSWay_fn_lGetLastIndexInPath (MS_tdxHandleToMSWay hWay)
{
  if ( hWay && hWay->m_hPath )
    return (LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode)-1) ;

  return (-1) ;
}

/* 0x004441B0 */
long MSWay_fn_lGetFirstIndexInPath (MS_tdxHandleToMSWay hWay)
{
  if ( hWay && hWay->m_hPath )
    return (0) ;
  return (-1) ;
}

/* 0x004441D0 */
long MSWay_fn_lSetCurrentIndexInPath (MS_tdxHandleToMSWay hWay, long _lIndex)
{
  long lNbOfElts;
  if ( hWay != NULL && hWay->m_hPath )
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode);
    if (hWay->m_bIsCircular)
    {
      _lIndex %= lNbOfElts;
      if (_lIndex<0) _lIndex+=lNbOfElts;
    }
    if (_lIndex>=lNbOfElts)
      _lIndex = lNbOfElts-1;
    if (_lIndex<0)
      _lIndex = 0;
    hWay->m_lIndex = _lIndex ;
    return (hWay->m_lIndex) ;
  }
  return (-1) ;
}

/* 0x00444210 */
long MSWay_fn_lLookForWPInMSWay(MS_tdxHandleToMSWay _hWay, void *_hWayPoint)
{
  long lNbOfElts;
  int iIndex;
  WP_tdhGraphNode hElement;

  if ( _hWay && _hWay->m_hPath )
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&_hWay->m_hPath->m_hListOfNode);

    LST2_M_DynamicForEachElementOf(&_hWay->m_hPath->m_hListOfNode, hElement, iIndex)
    {
      if (_hWayPoint == hElement->m_hWayPoint)
        return ((long)(lNbOfElts - iIndex - 1) );
    }
  }
  return(-1);
}

/* 0x00444250 */
long MSWay_fn_lIncrementCurrentIndexInPath (MS_tdxHandleToMSWay hWay, int iStep)
{
  long lNbOfElts;

  if (hWay == NULL)
    return (-1);

  if ( hWay->m_hPath )
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode);
    if (hWay->m_bIsCircular)
    {
      hWay->m_lIndex += iStep;
      hWay->m_lIndex %= lNbOfElts;
      if (hWay->m_lIndex<0) hWay->m_lIndex+=lNbOfElts;
      return (hWay->m_lIndex);
    }
    else
    {
      if ( (hWay->m_lIndex + iStep >= 0) &&
        (hWay->m_lIndex + iStep < lNbOfElts ) )
      {
        hWay->m_lIndex += iStep  ;
        return (hWay->m_lIndex) ;
      }
    }
  }
  return (-1) ;
}



/* 0x004442A0 */
struct WP_tdstWayPoint_* MSWay_fn_hGetWayPointOfPath(struct tdstMSWay_* hWay, int iIndex)
{
    int lNbOfElts;
    struct WP_tdstGraphNode_* hElement;
    int i;
    int k;

    if ((hWay != NULL) && (hWay->m_hPath != NULL))
    {
        lNbOfElts = hWay->m_hPath->m_hListOfNode.lNumberOfElementsDyn;
        if (hWay->m_bIsCircular)
        {
            if (lNbOfElts == 0)
                return NULL;
            iIndex %= lNbOfElts;
            if (iIndex < 0)
                iIndex += lNbOfElts;
        }
        else
        {
            if ((iIndex < 0) || (iIndex >= lNbOfElts))
                return NULL;
        }
        k = lNbOfElts - iIndex - 1;
        for (i = 0, hElement = hWay->m_hPath->m_hListOfNode.hFirstElementDyn; i < k; i++, hElement = hElement->hNextBrotherDyn) ;
        return hElement->m_hWayPoint;
    }
    return NULL;
}


/* 0x004442F0 */
unsigned long MSWay_fn_ulGetCapsForNextWayPointOfPath (MS_tdxHandleToMSWay hWay, int iIndex)
{
  WP_tdhWayPoint hWayPoint1, hWayPoint2 ;
  unsigned long ulNewCaps ;
  long lNbOfElts;

  if ( hWay && hWay->m_hPath != NULL)
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode);
    if (hWay->m_bIsCircular)
    {
      iIndex %= lNbOfElts;
      if (iIndex<0) iIndex+=lNbOfElts;
    }
    if ( iIndex >= 0 && iIndex < lNbOfElts )
    {
      hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex ) ;
      hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex+1 ) ;
      if ( hWayPoint2 )
      {
        if (WPG_fn_lGetLinkCapabilities (hWay->m_hPath, hWayPoint1, hWayPoint2, &ulNewCaps)== -1 )
          return (0);
        return ( ulNewCaps ) ;
      }
    }
  }
  return (0) ;
}


/* 0x00444370 */
long MSWay_fn_lChangeCapsForNextWayPointOfPath (MS_tdxHandleToMSWay hWay, int iIndex, unsigned long ulNewCaps, long lValue)
{
  WP_tdhWayPoint hWayPoint1, hWayPoint2 ;
  long lNbOfElts;

  if ( hWay && hWay->m_hPath != NULL)
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode);
    if (hWay->m_bIsCircular)
    {
      iIndex %= lNbOfElts;
      if (iIndex<0) iIndex+=lNbOfElts;
    }
    if ( iIndex >= 0 && iIndex < lNbOfElts )
    {
      hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex ) ;
      hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex+1 ) ;
      if ( hWayPoint2 )
      {
        return (WPG_fn_lChangeLinkCapabilities (hWay->m_hPath, hWayPoint1, hWayPoint2, ulNewCaps, lValue));
      }
    }
  }
  return (-1) ;
}


/* 0x004443F0 */
long MSWay_fn_lGetWeightForNextWayPointOfPath (MS_tdxHandleToMSWay hWay, int iIndex)
{
  WP_tdhWayPoint hWayPoint1, hWayPoint2 ;
  long lValue ;
  long lNbOfElts;

  if ( hWay && hWay->m_hPath != NULL)
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode);
    if (hWay->m_bIsCircular)
    {
      iIndex %= lNbOfElts;
      if (iIndex<0) iIndex+=lNbOfElts;
    }
    if ( iIndex >= 0 && iIndex < lNbOfElts )
    {
      hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex ) ;
      hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex+1 ) ;
      if ( hWayPoint2 )
      {
        if (WPG_fn_lGetLinkWeight (hWay->m_hPath, hWayPoint1, hWayPoint2, &lValue)== -1 )
          return (0);
        return ( lValue ) ;
      }
    }
  }
  return (0) ;
}



/* 0x00444470 */
long MSWay_fn_lChangeWeightForNextWayPointOfPath (MS_tdxHandleToMSWay hWay, int iIndex, long lWeight)
{
  WP_tdhWayPoint hWayPoint1, hWayPoint2 ;
  long lNbOfElts;

  if ( hWay && hWay->m_hPath != NULL)
  {
    lNbOfElts = LST2_M_DynamicGetNumberOfElements(&hWay->m_hPath->m_hListOfNode);
    if (hWay->m_bIsCircular)
    {
      iIndex %= lNbOfElts;
      if (iIndex<0) iIndex+=lNbOfElts;
    }
    if ( iIndex >= 0 && iIndex < lNbOfElts )
    {
      hWayPoint1 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex ) ;
      hWayPoint2 = MSWay_fn_hGetWayPointOfPath(hWay, iIndex+1 ) ;
      if ( hWayPoint2 )
      {
        return (WPG_fn_lChangeLinkWeight (hWay->m_hPath, hWayPoint1, hWayPoint2, lWeight));
      }
    }
  }
  return (-1) ;
}
