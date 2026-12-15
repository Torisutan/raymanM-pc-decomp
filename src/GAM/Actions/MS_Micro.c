#define D_Micro_StructureDefine
#include <string.h>
#include "GAM/GAM_types.h"
#include "SND/SND.h"
#include "GAM/GAM_globals.h"
#include "POS/POS_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "DNM/DNM_types.h"
#include "DNM/DNM.h"
#include "MEC/DNMRepor.h"
#include "SND/sndreal.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/InitEnum.h"
#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"

/* 0x0043F820 */
void fn_vMicroDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
   if (p_stObject==NULL)
      M_GameFatalError(E_uwGameMiniStructObjectNull);

   if (p_stObject->h_Micro==NULL)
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

/* 0x0043F910 */
struct tdstEngineObject_ * fn_hReturnHandleMicroFromIndex(long lIndex)
{
   MIC_tdxHandleToMicro hMicro;
   int i;

   LST2_M_DynamicForEachElementOf(&(g_stIndexMicrosList.hMicrosList),hMicro,i)
   {
      if( ((tdstIndexMicros*)hMicro)->lIndex == lIndex )
         return( ((tdstIndexMicros*)hMicro)->hMicroObj );
   }
   return NULL;
}

/* 0x0043FA70 */
void fn_vRemoveAllMicros()
{
   MIC_tdxHandleToMicro hMicro,hNextElement;
   long lI;

   LST2_M_DynamicForEachMovingElementOf( &g_stIndexMicrosList.hMicrosList,hMicro,hNextElement,lI )
   {
      SND_fn_vDestroyMicroSound( hMicro->lIndex );
      LST2_M_DynamicIsolate( hMicro );

   }
   LST2_M_DynamicInitAnchor( &g_stIndexMicrosList.hMicrosList );
}
