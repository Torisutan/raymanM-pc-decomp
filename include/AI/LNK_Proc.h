#ifndef __LNK_PROC_H__
#define __LNK_PROC_H__

#include "MTH/MTH3D.h"

typedef enum LinkState_ {
    LS_Launch = 0,
    LS_CheckCollision = 1,
    LS_Unlaunch = 2,
    LS_Destroying = 3,
    LS_Sleep = 4,
} LinkState;

typedef struct LNK_CutPoint_
{
	MTH3D_tdstVector Position;
	MTH3D_tdstVector Speed;
	MTH3D_tdstVector Normal;
	MTH3D_tdstVector prevPosition;
	long isAgainstActor;
} LNK_CutPoint;

typedef struct LinkActorType_
{
	signed char iLinkID;
	struct HIE_tdstSuperObject_ * p_LinkSPO;
	struct HIE_tdstSuperObject_ * p_GhostLinkSPO;
	struct HIE_tdstSuperObject_ * p_RefFisher;
	struct HIE_tdstSuperObject_ * p_RefFish;
	int bIsGhost;
	LinkState State;
	unsigned char ui_CutPointNb;
	unsigned char ui_Material;
	float xLaunchSpeed;
	int bStraightLink;
	float xEnergy;
	float xRay;
	float xGaugeSpeedFactor;
	struct LNK_CutPoint_ a_Cutpoint[100];
	unsigned char uiLag;
	unsigned long ulSendDataPeriod;
	unsigned long ulSendStatusPeriod;
	unsigned short ulAvailableBand;
	long ui_BCPTimeRead;
	long ui_BCPTimeWrite;
	unsigned long ulInitTime;
	unsigned long ulPrevFrameTime;
	unsigned long ulCurrentTime;
	unsigned long ulLastFrameDuration;
	unsigned long ulLastSendDataTime;
	unsigned long ulLastSendStatusTime;
	int bIsMessageSent;
} LinkActorType;

typedef enum LinkNetEventType_
{
	LNE_CreateCP = 100,
	LNE_SetCPNormal,
	LNE_SetCPSpeed,
	LNE_DeleteCP,
	LNE_MoveCP,
	LNE_SetEnergy,
	LNE_Kill,
	LNE_CPsStatus
} LinkNetEventType;

typedef struct LNK_NetEvent_
{
	signed char iLinkID;
	LinkNetEventType Event;
	long Time;
	unsigned char iValue;
	union
	{
		MTH3D_tdstVector vValue;
		float fValue;
	};
} LNK_NetEvent;

#endif
