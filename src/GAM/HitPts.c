#include "GAM/HitPts.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"

/* 0x00541310 */
unsigned char fn_ucSubHitPoints(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
	if ((long)fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame)-(long)_ucValue>0)
		fn_vStandardGameSetHitPoints(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame)-_ucValue));
	else
	{
		fn_vStandardGameSetHitPoints(_p_stObject->h_StandardGame,0);
	}
	return(fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame));
}

/* 0x005413D0 */
unsigned char fn_ucSubHitPointsMax(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
 if ((long)fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)-(long)_ucValue>0)
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)-_ucValue));
 else
 {
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,0);
 }
 fn_vAddHitPoints(_p_stObject,0);
 return(fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame));
}
