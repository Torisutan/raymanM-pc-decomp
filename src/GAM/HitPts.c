#include "GAM/HitPts.h"
#include "GAM.h"
#include "GAM/Actions/StdGame.h"

void fn_vSetHitPointsInit(tdstEngineObject* _p_stObject, unsigned char _ucValue)
{
    _p_stObject->h_StandardGame->ucSaveHitPoints = _ucValue;
}

void fn_vSetHitPoints(tdstEngineObject* _p_stObject, unsigned char _ucValue)
{
    _p_stObject->h_StandardGame->ucHitPoints = _ucValue;
}

void fn_vSetHitPointsToMaxValue(tdstEngineObject* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPoints = _p_stObject->h_StandardGame->ucHitPointsMax;
}

/* 0x005412D0 */
void fn_vAddHitPoints(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
 if (fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame)+_ucValue<=fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame))
  fn_vStandardGameSetHitPoints(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame)+_ucValue));
 else
  fn_vStandardGameSetHitPoints(_p_stObject->h_StandardGame,fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame));
}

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

unsigned char fn_ucGetHitPointsMax(tdstEngineObject* _p_stObject)
{
    return _p_stObject->h_StandardGame->ucHitPointsMax;
}

void fn_vSetHitPointsMax(tdstEngineObject* _p_stObject, unsigned char _ucValue)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _ucValue;
}

void fn_vSetHitPointsMaxToMaxValue(tdstEngineObject* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _p_stObject->h_StandardGame->ucHitPointsMaxMax;
}

/* 0x00541390 */
void fn_vAddHitPointsMax(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
 if (fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)+_ucValue<=fn_ucStandardGameGetHitPointsMaxMax(_p_stObject->h_StandardGame))
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)+_ucValue));
 else
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,fn_ucStandardGameGetHitPointsMaxMax(_p_stObject->h_StandardGame));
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
