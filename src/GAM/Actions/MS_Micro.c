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
