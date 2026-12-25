#ifndef __FUNCRAY2_H__
#define __FUNCRAY2_H__

#include "MTH/MTH3D.h"

#include "GAM/PlayAnim/PlayEvts.h"

typedef struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn
{
	struct CINE_tdstCineActor_ * hFirstElementDyn;
	struct CINE_tdstCineActor_ * hLastElementDyn;
	long lNumberOfElementsDyn;
} LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn;

typedef struct CINE_tdstCine_
{
	struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn hActorList;
	struct CINE_tdstCine_ * hNextBrotherDyn;
	struct CINE_tdstCine_ * hPrevBrotherDyn;
	struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn * hFatherDyn;
	unsigned char bPlaying;
	long lGenerateEvent;
	char szName[255];
} CINE_tdstCine;

struct tdstEngineObject_;
struct tdstState_;
struct tdstComport_;

struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn
{
	struct CINE_tdstChannelLink_ * hFirstElementDyn;
	struct CINE_tdstChannelLink_ * hLastElementDyn;
	long lNumberOfElementsDyn;
};

typedef struct CINE_tdstChannelLink_
{
	struct HIE_tdstSuperObject_ * hSPOLinked;
	long lIndexOfChannel;
	struct CINE_tdstChannelLink_ * hNextBrotherDyn;
	struct CINE_tdstChannelLink_ * hPrevBrotherDyn;
	struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn * hFatherDyn;
} CINE_tdstChannelLink;

typedef struct CINE_tdstCineActor_
{
	tdstSubAnim stSubAnim;
	struct tdstSubAnimInUse_ * hSubAnimInUse;
	char szAnimation[255];
	struct tdstEngineObject_ * p_stActor;
	struct tdstState_ * p_stStateAfterCine;
	struct tdstState_ * p_stStateDuringCine;
	struct tdstState_ * p_stTmpStateForActor;
	unsigned char bSkipIA;
	unsigned char bSkipMeca;
	unsigned char bPreviousIAState;
	unsigned char bPreviousMecaState;
	unsigned char ucRepeatAnimation;
	signed char scSpeedAnim;
	unsigned char bMoveActorAtTheBegin;
	struct HIE_tdstSuperObject_ * hSPORef;
	unsigned char bMoveActorAtTheEnd;
	unsigned short usChannel;
	unsigned char bPlayingAnim;
	unsigned char bIsASubAnim;
	unsigned char bChangeComportBegin;
	struct tdstComport_ * p_stIntelBegin;
	unsigned char bChangeReflexBegin;
	struct tdstComport_ * p_stReflexBegin;
	unsigned char bChangeComportEnd;
	struct tdstComport_ * p_stIntelEnd;
	unsigned char bChangeReflexEnd;
	struct tdstComport_ * p_stReflexEnd;
	unsigned char bUseSoundRequestBegin;
	unsigned char bUseVoiceRequestBegin;
	unsigned char bUseMusicRequestBegin;
	unsigned char bUseAmbianceRequestBegin;
	void * pSoundRequestBegin;
	void * pVoiceRequestBegin;
	void * pMusicRequestBegin;
	void * pAmbianceRequestBegin;
	unsigned char bUseSoundRequestEnd;
	unsigned char bUseVoiceRequestEnd;
	unsigned char bUseMusicRequestEnd;
	unsigned char bUseAmbianceRequestEnd;
	void * pSoundRequestEnd;
	void * pVoiceRequestEnd;
	void * pMusicRequestEnd;
	void * pAmbianceRequestEnd;
	struct CINE_tdstCine_ * pCine;
	struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn hChannelLink;
	struct CINE_tdstCineActor_ * hNextBrotherDyn;
	struct CINE_tdstCineActor_ * hPrevBrotherDyn;
	struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn * hFatherDyn;
} CINE_tdstCineActor;

#endif
