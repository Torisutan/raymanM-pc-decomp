#include "GAM/PlayAnim.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Micros.h"
#include "GAM/ObjsTbls.h"
#include "TMP/Tmp_Ext.h"

#include "GAM/Actions/3dData.h"

#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/PlayAnim/Specif/PC_Playevts.h"

#include "GAM/STRUCTUR/Anim_s.h"

#include "SND/SND.h"
#include "SND/sound3D.h"
#include "HIE/HieSpObj.h"
#include "SND/sndtype.h"

extern int g_lSoundObjectTypeVoice;
extern unsigned short g_DEMO_AutoPlay;
extern int SND_CALL SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, int s32_ObjectId, int s32_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int));
extern unsigned char FUN_004488D0(tdstEvent *_p_stEvent);
#include "AI/FuncRay2.h"
/* 0x00448060 */
void fn_vInitAllEvents(HIE_tdstSuperObject *p_stSuperObject, unsigned short uwFirstFrame)
{
    MS_tdxHandleTo3dData h_3dData;
    tdxHandleToState h_State;
    tdstAnim3d *p_stAnim;
    tdstEvent *p_stEvent;
    unsigned char i;

    h_3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    h_State  = fn_h3dDataGetCurrentState(h_3dData);
    if (h_State == NULL) return;
    p_stAnim = fn_p_stGetAnimInState(h_State);

    p_stEvent = fn_p_GetEventsAddress(p_stAnim, uwFirstFrame, fn_h3dDataGetCurrentObjectsTable(h_3dData));

    if (p_stEvent != NULL) {

        fn_v3dDataAllocateEventActivation(h_3dData, p_stAnim->ucNumberOfEvents);

        if (uwFirstFrame) {

            for (i = 0; (i < p_stAnim->ucNumberOfEvents) && (p_stEvent[i].uwFrameNumber < uwFirstFrame); i++);

            fn_v3dDataSetNextEvent(h_3dData, i);
        }

        else {
            if (fn_scGetSpeedInState(h_State) > 0)
                fn_v3dDataSetNextEvent(h_3dData, 0);
            else
                fn_v3dDataSetNextEvent(h_3dData, (unsigned char)(p_stAnim->ucNumberOfEvents - 1));
        }

        for (i = 0; i < p_stAnim->ucNumberOfEvents; i++, p_stEvent++)
            fn_v3dDataSetEventActivationByIndex(h_3dData, i, GAM_fn_ucGetFirstCallOfEvent(p_stEvent));
    }
}

void fn_vDesInitAllEvents(HIE_tdstSuperObject *p_stSuperObject,tdxHandleToState hNextState,BOOL bStopEvents)
{
	MS_tdxHandleTo3dData h_3dData;
	tdxHandleToState h_State;
	tdstAnim3d * p_stAnim;
	tdstEvent * p_stEvent;
	int i,j;
	unsigned short uwFrameNumber;

	h_3dData = M_GetMSHandle( p_stSuperObject, 3dData );
	h_State  = fn_h3dDataGetCurrentState(h_3dData);
	if ( h_State == NULL )
		return;
	p_stAnim = fn_p_stGetAnimInState(h_State);

	if ((p_stAnim)&&(p_stAnim->ucNumberOfEvents!=0))
	{
		uwFrameNumber=h_3dData->xCurrentFrame;
		if ( uwFrameNumber >= p_stAnim -> uwNumberOfFrames )
			uwFrameNumber = ( unsigned short ) ( p_stAnim -> uwNumberOfFrames - 1 );

		p_stEvent=	fn_p_GetEventsAddress( p_stAnim,uwFrameNumber,fn_h3dDataGetCurrentObjectsTable(h_3dData) );

		if ( p_stEvent != NULL )
		{
			if ( bStopEvents )
			{
				tdstAnim3d * p_stNextAnim = NULL;
				tdstEvent * p_stNextEvent = NULL;
				tdstEvent * p_stNextEvent2;

				if (hNextState)
				{
					p_stNextAnim = fn_p_stGetAnimInState(hNextState);
					if ((p_stNextAnim)&&(p_stNextAnim->ucNumberOfEvents!=0))
					{
						p_stNextEvent = fn_p_GetEventsAddress(p_stNextAnim,0,fn_h3dDataGetCurrentObjectsTable(h_3dData));

						if(p_stNextEvent!=NULL)
						{
							p_stNextEvent2 = (tdstEvent*)TMP_M_p_Malloc(sizeof(tdstEvent) * p_stNextAnim->ucNumberOfEvents);
							memcpy(p_stNextEvent2,p_stNextEvent,sizeof(tdstEvent) * p_stNextAnim->ucNumberOfEvents);
							p_stNextEvent=p_stNextEvent2;

							p_stEvent = fn_p_GetEventsAddress(p_stAnim,uwFrameNumber,fn_h3dDataGetCurrentObjectsTable(h_3dData));

							for (i = 0; i < p_stAnim->ucNumberOfEvents;i++,p_stEvent++)
							{
								int bNeverPlayFound = FALSE;

								if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == C_ucNeverPlay )
								{

									p_stNextEvent=p_stNextEvent2;

									for (j = 0;j < p_stNextAnim->ucNumberOfEvents;j++,p_stNextEvent++)
									{

										if (GAM_fn_ucGetFirstCallOfEvent(p_stNextEvent) == C_ucNeverPlay)
										{

											if (GAM_fn_p_xGetEventOfEvent(p_stEvent) == GAM_fn_p_xGetEventOfEvent(p_stNextEvent))
											{
												bNeverPlayFound = TRUE;
												break;
											}
										}

										else
											break;
									}

									if (!bNeverPlayFound)
										fn_vPlayEvent(p_stEvent,C_ucStopEvent,p_stSuperObject);
								}

								else
									break;
							}
							TMP_M_Free(p_stNextEvent2);
						}
						else
						{

							p_stEvent = fn_p_GetEventsAddress(p_stAnim,0,fn_h3dDataGetCurrentObjectsTable(h_3dData));

							for (i = 0; i < p_stAnim->ucNumberOfEvents;i++,p_stEvent++)
							{
								if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == C_ucNeverPlay )
									fn_vPlayEvent(p_stEvent,C_ucStopEvent,p_stSuperObject);
							}
						}
					}
					else
					{

						p_stEvent = fn_p_GetEventsAddress(p_stAnim,0,fn_h3dDataGetCurrentObjectsTable(h_3dData));

						for (i = 0; i < p_stAnim->ucNumberOfEvents;i++,p_stEvent++)
						{
							if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == C_ucNeverPlay )
								fn_vPlayEvent(p_stEvent,C_ucStopEvent,p_stSuperObject);
						}
					}
				}
			}
		}
	}

	fn_v3dDataSetNextEvent(h_3dData,0);

	fn_v3dDataFreeEventActivation(h_3dData);
}

/* 0x004483F0 */
void fn_vPlayEventsSinceLastOneNoLoop( HIE_tdstSuperObject *p_stSuperObject )
{
	MS_tdxHandleTo3dData h_3dData;
	tdxHandleToState h_State;
	tdstAnim3d * p_stAnim;
	tdstEvent * p_stEvent;

	h_3dData = M_GetMSHandle( p_stSuperObject, 3dData );
	h_State  = fn_h3dDataGetCurrentState(h_3dData);
	if ( h_State == NULL ) return;
	p_stAnim = fn_p_stGetAnimInState(h_State);

	p_stEvent=	fn_p_GetEventsAddress( p_stAnim, fn_uw3dDataGetCurrentFrame(h_3dData),fn_h3dDataGetCurrentObjectsTable(h_3dData) );

	if ( p_stEvent != NULL )
	{
		if ( fn_scGetSpeedInState(h_State) > 0 )
		{

			while ( fn_uc3dDataGetNextEvent(h_3dData) !=p_stAnim->ucNumberOfEvents && p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ].uwFrameNumber <= fn_uw3dDataGetCurrentFrame(h_3dData))
			{

				if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData)) == 0 )
				{

					fn_vPlayEvent( &p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ], C_ucNormal ,p_stSuperObject);

					fn_v3dDataSetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ])));
				}
				else
				{

					if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData)) != C_ucNeverPlay )
						fn_v3dDataAddEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),-1);
				}

				fn_v3dDataAddNextEvent(h_3dData,1);
			}
		}

		else
		{

			while ( fn_uc3dDataGetNextEvent(h_3dData) != 255 && p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ].uwFrameNumber >= fn_uw3dDataGetCurrentFrame(h_3dData))
			{

				if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData)) == 0 )
				{
					fn_vPlayEvent( &p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ], C_ucReverse ,p_stSuperObject);
					fn_v3dDataSetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ])));
				}
				else
				{

					if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData) ) != C_ucNeverPlay )
						fn_v3dDataAddEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),-1);
				}
				fn_v3dDataAddNextEvent(h_3dData,-1);

			}
		}
	}
}

#include "GLI/PixFmt.h"
#include "FIL/FIL_Pub.h"

static long GAM_PC_g_lSnapShotCounter;

/* 0x00448580 */
void fn_vPlayLastEventsBeforeRestart(HIE_tdstSuperObject *p_stSuperObject)
{
    MS_tdxHandleTo3dData h_3dData;
    tdxHandleToState h_State;
    tdstAnim3d *p_stAnim;
    tdstEvent *p_stEvent;
    char i;

    h_3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    h_State = fn_h3dDataGetCurrentState(h_3dData);
    if (h_State == NULL)
        return;
    p_stAnim = fn_p_stGetAnimInState(h_State);
    p_stEvent = fn_p_GetEventsAddress(p_stAnim, fn_uw3dDataGetCurrentFrame(h_3dData) - 1, fn_h3dDataGetCurrentObjectsTable(h_3dData));

    if (p_stEvent != NULL)
    {
        if (fn_scGetSpeedInState(h_State) > 0)
        {
            for (i = fn_uc3dDataGetNextEvent(h_3dData); i < p_stAnim->ucNumberOfEvents; i++)
            {
                if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) == 0)
                {
                    fn_vPlayEvent(&p_stEvent[i], 0, p_stSuperObject);
                    fn_v3dDataSetEventActivationByIndex(h_3dData, i, GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[i])));
                }
                else
                {
                    if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) != 0xFF)
                        fn_v3dDataAddEventActivationByIndex(h_3dData, i, -1);
                }
            }
            fn_v3dDataSetNextEvent(h_3dData, 0);
        }
        else
        {
            if (fn_uc3dDataGetNextEvent(h_3dData) != 255)
            {
                for (i = fn_uc3dDataGetNextEvent(h_3dData); i >= 0; i--)
                {
                    if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) == 0)
                    {
                        fn_vPlayEvent(&p_stEvent[i], 1, p_stSuperObject);
                        fn_v3dDataSetEventActivationByIndex(h_3dData, i, GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[i])));
                    }
                    else
                    {
                        if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) != 0xFF)
                            fn_v3dDataAddEventActivationByIndex(h_3dData, i, -1);
                    }
                }
            }
            fn_v3dDataSetNextEvent(h_3dData, (unsigned char)(p_stAnim->ucNumberOfEvents - 1));
        }
    }
}

void __cdecl fn_vPlayEvent( tdstEvent * p_stEvent, unsigned char ucMode ,HIE_tdstSuperObject *p_stSuperObject)
{
    SND_tduRefEvt SoundEvt;

	switch( GAM_fn_ucGetTypeOfEvent(p_stEvent) )
	{
	case C_ucSOUND_EVENT :
		{
			long lChannel, lType, lSemaphore, lPriority;

			if (p_stEvent->uwIsLocalized)
			{
				lChannel = (long)fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(p_stSuperObject,3dData)),p_stEvent->uwChannelNumber);
				if (!lChannel)
					lChannel = -1;
			}
			else
				lChannel = -1;
			lType = g_lSoundObjectTypeAnim;
			SoundEvt.pstPtr=GAM_fn_p_xGetEventOfEvent(p_stEvent);
			lPriority = FUN_004488D0(p_stEvent);
			lSemaphore = GAM_fn_ulGetBinaryEventIdOfEvent(p_stEvent);
			if (lSemaphore != -3)
				lType = g_lSoundObjectTypeVoice;
			if (!g_DEMO_AutoPlay)
				SND_fn_s32SendRequestSemaphoreSound(lSemaphore,(long)p_stSuperObject,lChannel,lType,SoundEvt,lPriority,NULL);
		}
		break;

	case C_ucGENERATE_EVENT :
		{
			MS_tdxHandleTo3dData h3dData = M_GetMSHandle(p_stSuperObject,3dData);

			if (h3dData->h_CurrentCineActor && h3dData->h_CurrentCineActor->pCine)
				h3dData->h_CurrentCineActor->pCine->lGenerateEvent = (long)GAM_fn_p_xGetEventOfEvent(p_stEvent);
		}
		break;

	case C_ucGENERIC_EVENT :
		{
			long lEvent;
			unsigned char ucTypeOfEvent;
			HIE_tdstSuperObject *hSupObjTakenObject;

			lEvent=(long)GAM_fn_p_xGetEventOfEvent(p_stEvent);
			ucTypeOfEvent=(unsigned char)(lEvent&0xff);

			if ( (ucTypeOfEvent >= C_ucEvent_User0) && (ucTypeOfEvent <= C_ucEvent_User7) )
			{
				MTH3D_tdstVector stPosition;

				hSupObjTakenObject = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(p_stSuperObject,3dData)),p_stEvent->uwChannelNumber);
				if ( hSupObjTakenObject )
				{
					unsigned long ulCustomBits = fn_ulStandardGameGetCustomBitsSO(p_stSuperObject);

					if(!(ulCustomBits & GAM_C_CustBitNeedModuleMatrices))
					{
						fn_vStandardGameSetCustomBitsSO(p_stSuperObject,ulCustomBits|GAM_C_CustBitNeedModuleMatrices);
						PLA_fn_vRefreshGlobalMatrixUnderCharacter(p_stSuperObject);
						fn_vStandardGameSetCustomBitsSO(p_stSuperObject,ulCustomBits);
					}

					POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hSupObjTakenObject), &stPosition);
					fn_v3dDataSetUserEventFlag
						(
						M_GetMSHandle(p_stSuperObject,3dData),
						(unsigned char) (ucTypeOfEvent - C_ucEvent_User0),
						TRUE,
						&stPosition
						);
				}
			}
		}
		break;
	default :
		break;
	}
}

unsigned short __cdecl fn_uwGetNbEngineFrameSinceLastMechEvent(HIE_tdstSuperObject *p_stSuperObject)
{
    return M_GetMSHandle(p_stSuperObject, 3dData)->uwNbEngineFrameSinceLastMechEvent;
}

unsigned char GAM_fn_ucGetTypeOfEvent(tdstEvent *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucTypeOfEvent;
}

void *GAM_fn_p_xGetEventOfEvent(tdstEvent *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->p_xEvent;
}

unsigned char GAM_fn_ucGetFirstCallOfEvent(tdstEvent *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucFirstCall;
}

unsigned char GAM_fn_ucGetPeriodOfEvent(tdstEvent *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucPeriod;
}

unsigned char FUN_004488D0(tdstEvent *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucPriority;
}

unsigned long GAM_fn_ulGetBinaryEventIdOfEvent(tdstEvent *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ulBinaryEventId;
}

void fn_vInitAllSubEvents(HIE_tdstSuperObject *_hCharacter, tdstSubAnimInUse *hNewSubAnimInUse)
{
    tdstEvent *p_stEvent;
    unsigned char ucNumberOfEvents;
    unsigned char i;

    p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
    if (p_stEvent)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        hNewSubAnimInUse->d_ucEventActivation = (unsigned char *)HMU_fn_p_vMalloc(ucNumberOfEvents, 1);
        hNewSubAnimInUse->ucNextEvent = 0;
        for (i = 0; i < ucNumberOfEvents; i++, p_stEvent++)
            hNewSubAnimInUse->d_ucEventActivation[i] = GAM_fn_ucGetFirstCallOfEvent(p_stEvent);
    }
    else
    {
        hNewSubAnimInUse->d_ucEventActivation = NULL;
        hNewSubAnimInUse->ucNextEvent = 0;
    }
}

void fn_vDesInitAllSubEvents(HIE_tdstSuperObject *_hCharacter, tdstSubAnimInUse *hNewSubAnimInUse)
{
    tdstEvent *p_stEvent;
    unsigned char ucNumberOfEvents;
    unsigned char i;

    if (hNewSubAnimInUse->d_ucEventActivation)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
        for (i = 0; i < ucNumberOfEvents; i++, p_stEvent++)
        {
            if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == 0xFF)
                fn_vPlayEvent(p_stEvent, 2, _hCharacter);
        }
        HMU_fn_vFree((void **)&hNewSubAnimInUse->d_ucEventActivation, 1);
        hNewSubAnimInUse->d_ucEventActivation = 0;
        hNewSubAnimInUse->ucNextEvent = 0;
    }
}

extern HIE_tdstSuperObject* fn_hGetChannelSuperObject(tdst3dData* h_3dData, unsigned short uwChannel);
extern int g_lSoundObjectTypeAmbiance;

void fn_vPlaySubEventsSinceLastOneNoLoop(HIE_tdstSuperObject* _hCharacter, tdstSubAnimInUse* hNewSubAnimInUse)
{
    tdstEvent* p_stEvent;
    unsigned char ucNumberOfEvents;

    p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
    if (p_stEvent != NULL)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        while ((unsigned char)hNewSubAnimInUse->ucNextEvent != ucNumberOfEvents &&
               (float)(unsigned int)p_stEvent[hNewSubAnimInUse->ucNextEvent].uwFrameNumber <= hNewSubAnimInUse->xFrameNumber)
        {
            if (hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] == 0)
            {
                fn_vPlayEvent(&p_stEvent[hNewSubAnimInUse->ucNextEvent], 0, _hCharacter);
                hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] = GAM_fn_ucGetPeriodOfEvent(&p_stEvent[hNewSubAnimInUse->ucNextEvent]);
            }
            else if (hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] != 0xFF)
            {
                hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] = hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] - 1;
            }
            hNewSubAnimInUse->ucNextEvent = (signed char)(hNewSubAnimInUse->ucNextEvent + 1);
        }
    }
}

void fn_vPlayLastSubEventsBeforeRestart(HIE_tdstSuperObject* _hCharacter, tdstSubAnimInUse* hNewSubAnimInUse)
{
    tdstEvent* p_stEvent;
    unsigned char ucNumberOfEvents;
    unsigned char i;

    p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
    if (p_stEvent != NULL)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        for (i = hNewSubAnimInUse->ucNextEvent; i < ucNumberOfEvents; i++)
        {
            if (hNewSubAnimInUse->d_ucEventActivation[i] == 0)
            {
                fn_vPlayEvent(&p_stEvent[i], 0, _hCharacter);
                hNewSubAnimInUse->d_ucEventActivation[i] = GAM_fn_ucGetPeriodOfEvent(&p_stEvent[i]);
            }
            else if (hNewSubAnimInUse->d_ucEventActivation[i] != 0xFF)
            {
                hNewSubAnimInUse->d_ucEventActivation[i] = hNewSubAnimInUse->d_ucEventActivation[i] - 1;
            }
        }
        hNewSubAnimInUse->ucNextEvent = 0;
    }
}
