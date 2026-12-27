#define D_MSSound_StructureDefine
#include <string.h>
#include "GAM.h"
#include "SND/SND.h"
#include "POS.h"
#include "MEC.h"
#include "GAM/Always.h"
#include "GAM/Actions/MSSound.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Micros.h"
#include "GAM/MainChar.h"
#include "SCT/SectExt.h"
#include "GAM/Actions/MS_Micro.h"
#include "MTH/MTH_Real.h"
#include "SND/sndreal.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "SND/sndspace.h"
#include "HIE/HieSpObj.h"

SND_tdstBlockEvent *ga_pstBlockEventSlotMemory[GAM_C_NBLOCKEVENTSLOTNUMBER];

long g_lSoundObjectTypeAnim = -1;
long g_lSoundObjectTypeVoice = -1;
long g_lSoundObjectTypeMenu = -1;
long g_lSoundObjectTypeMusic = -1;
long g_lSoundObjectTypeAmbiance = -1;

long g_lSoundVolumeLineVoices = -1;
long g_lSoundVolumeLineSound = -1;
long g_lSoundVolumeLineMusic = -1;
long g_lSoundVolumeLineAmbiance = -1;
long g_lSoundVolumeLineMenu = -1;

extern unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId);
extern int fn_bObjectTypeAnimationLink(int objet, int micro);
int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId);
int FUN_0043D440(int s32_ObjectId, RollOffParam* pst_RollOff);
extern void fn_vRetObjectExtraCoefNull(int s32_Unused, SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol);
extern int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId);

extern int fn_s32ObjectTypeAnimationVX(int s32_ObjectId);
extern int fn_s32ObjectTypeAnimationVY(int s32_ObjectId);
extern int fn_s32ObjectTypeAnimationVZ(int s32_ObjectId);
extern int fn_bObjectTypeAnimationVelocity(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector);

void __cdecl RetObjetSonoreExtraCoefAnim(long indice, SND_tduRefEvt evt, long *pitch, long *pan, long *vol)
{
    DNM_tdstDynamics *p_stDynamics;
    MTH3D_tdstVector stVertex;
    long rTmpPitch, rTmpVol, rTmpPan;

    if (((HIE_tdstSuperObject *)indice)->ulTypeOfLinkedObject != HIE_C_ulActor)
    {
        HIE_tdstSuperObject *hFather = ((HIE_tdstSuperObject *)indice)->hFatherDyn;

        while (hFather && hFather->ulTypeOfLinkedObject != HIE_C_ulActor)
            hFather = hFather->hFatherDyn;
        indice = (long)hFather;
        if (!indice)
        {
            *pitch = 0;
            *pan = 0;
            *vol = 0;
            return;
        }
    }

    rTmpPitch = C_SNDREAL_0;
    for (; pitch && rTmpPitch == C_SNDREAL_0;)
    {
        if (!M_GetMSHandle((HIE_tdstSuperObject *)indice, Dynam))
        {
            *pitch = C_SNDREAL_0;
            break;
        }
        if ((p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle((HIE_tdstSuperObject *)indice, Dynam))) == NULL)
        {
            *pitch = C_SNDREAL_0;
            break;
        }

        MTH3D_M_vCopyVector(&stVertex, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamics));

        rTmpPitch = M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(MTH3D_M_xNormVector(&stVertex)));

        if (rTmpPitch > M_DoubleToRealSnd(200.0))
            rTmpPitch = M_DoubleToRealSnd(200.0);
        else
            if (rTmpPitch < M_DoubleToRealSnd(0.1))
                rTmpPitch = M_DoubleToRealSnd(0.1);
        *pitch = rTmpPitch >> 7;
    }

    rTmpVol = C_SNDREAL_0;
    for (; vol && rTmpVol ==  C_SNDREAL_0;)
    {

        rTmpVol = C_SNDREAL_1;

        if (rTmpVol > M_DoubleToRealSnd(127.0))
            rTmpVol = M_DoubleToRealSnd(127.0);
        else
            if (rTmpVol < C_SNDREAL_0)
                break;
        *vol = rTmpVol;
    }

    rTmpPan = C_SNDREAL_0;
    for (; pan && rTmpPan ==  C_SNDREAL_0;)
    {

        rTmpPan = C_SNDREAL_1;

        if (rTmpPan > M_DoubleToRealSnd(127.0))
            rTmpPan = M_DoubleToRealSnd(127.0);
        else
            if (rTmpPan < C_SNDREAL_0)
                break;
        *pan = rTmpPan;
    }
}

HIE_tdstSuperObject* fn_hGetSuperObjectActorHandle(int s32_ObjectId)
{
    HIE_tdstSuperObject* h_Object;
    HIE_tdstSuperObject* h_Answer;

    h_Answer = NULL;
    if (s32_ObjectId != 0 && s32_ObjectId != -1)
    {
        for (h_Object = (HIE_tdstSuperObject*)s32_ObjectId; h_Object != NULL; h_Object = h_Object->hFatherDyn)
        {
            if (h_Object->ulTypeOfLinkedObject == 2)
            {
                h_Answer = h_Object;
                break;
            }
        }
    }
    return h_Answer;
}

HIE_tdstSuperObject* fn_hGetSuperObjectActorHandle(int s32_ObjectId);
extern HIE_tdstSuperObject *fn_hMSSoundGetMechaCharacter(MS_tdxHandleToMSSound hMSSound);

int fn_s32ObjectTypeAnimationSwitch(int s32_ObjectId, int s32_InfoId)
{
    int s32_Answer;
    HIE_tdstSuperObject *h_Micro;
    DNM_tdstDynamics *pst_Dynamics;
    DNM_tdstReport *pst_Report;
    DNM_tdstObstacle *pst_Obstacle;
    unsigned long u32_State;
    MS_tdxHandleToMSSound h_Sound;
    struct tdstDynam_ *h_Dynam;

    s32_Answer = 0;
    if (s32_InfoId != -1 && fn_hGetSuperObjectActorHandle(s32_ObjectId))
    {
        if (h_Sound = M_GetMSHandle(((HIE_tdstSuperObject *)s32_ObjectId), MSSound))
        {
            h_Micro = fn_hMSSoundGetMechaCharacter(h_Sound);
            if (h_Micro)
                s32_ObjectId = (int)h_Micro;
        }
        if (h_Dynam = M_GetMSHandle(((HIE_tdstSuperObject *)s32_ObjectId), Dynam))
        {
            pst_Dynamics = fn_p_stDynamGetDynamics(h_Dynam);
            if (pst_Dynamics)
            {
                switch (s32_InfoId)
                {
                case 1:
                    pst_Report = pst_Dynamics->m_tdstDynamicsBaseBlock.m_pstReport;
                    if (pst_Report)
                    {
                        u32_State = pst_Report->m_ulCurrSurfaceState;
                        if (u32_State & 1)
                            pst_Obstacle = &pst_Report->m_stGround;
                        else if (u32_State & 0x10)
                            pst_Obstacle = &pst_Report->m_stCeil;
                        else if (u32_State & 4)
                            pst_Obstacle = &pst_Report->m_stWall;
                        else
                            pst_Obstacle = NULL;
                        if (pst_Obstacle && pst_Obstacle->hCollidedMaterial)
                        {
                            int s32_Mat = (int)GMT_fn_hGetSoundMaterial(pst_Obstacle->hCollidedMaterial);
                            if (s32_Mat >= 0)
                                s32_Answer = s32_Mat;
                        }
                    }
                    break;
                }
            }
        }
    }
    return s32_Answer;
}

int fn_bObjectTypeAnimationLink(int objet, int micro)
{
    HIE_tdstSuperObject *hMicroSector;
    HIE_tdstSuperObject *hMainActor;
    HIE_tdstSuperObject *hObjectSector;
    MC_tdxHandleToMainCharacterNode hMCN;
    SECT_tdxHandleOfElementLstSoundInteraction hSoundList;
    unsigned long ulI;

    if (((HIE_tdstSuperObject *)objet)->ulTypeOfLinkedObject != HIE_C_ulActor)
    {
        HIE_tdstSuperObject *hFather = ((HIE_tdstSuperObject *)objet)->hFatherDyn;

        while (hFather && hFather->ulTypeOfLinkedObject != HIE_C_ulActor)
            hFather = hFather->hFatherDyn;
        objet = (int)hFather;
        if (!objet)
            return 1;
    }
    if (M_GetMSHandle(((HIE_tdstSuperObject *)objet), SectInfo))
    {
        hMicroSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(((HIE_tdstSuperObject *)objet), SectInfo));
        hMainActor = fn_h_StandardGameGetSuperObject(fn_hReturnHandleMicroFromIndex(micro)->h_StandardGame);
        hMCN = MC_fn_hGetFirstMainCharNode();
        while (hMCN)
        {
            if (((HIE_tdstSuperObject *)objet) == MC_fn_hGetCharacterInMainCharacterNode(hMCN))
                return 1;
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
        }
        hObjectSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hMainActor, SectInfo));
        if (hMicroSector == hObjectSector)
            return 1;
        SECT_M_ForEachSoundNodeInSoundInteractionList(hObjectSector, hSoundList, ulI)
        {
            if (hSoundList->hPointerOfSectorSO == hMicroSector)
                return hSoundList->lVolume != 0;
        }
    }
    return 1;
}

/* 0x0043D1A0 */
unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId)
{
    return 0;
}

/* 0x0043D1B0 */
void fn_vRetObjectExtraCoefNull(int s32_Unused, SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol)
{
    if (pr_Pitch != NULL)
        *pr_Pitch = 0x10000;
    if (pr_Pan != NULL)
        *pr_Pan = 0x400000;
    if (pr_Vol != NULL)
        *pr_Vol = 0x400000;
}

/* 0x0043D1E0 */
int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId)
{
    return 1;
}

HIE_tdstSuperObject* fn_hGetSuperObjectActorHandle(int s32_ObjectId);
int fn_bObjectTypeAnimationPosition(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector)
{
    MTH3D_tdstVector st_Vertex;
    HIE_tdstSuperObject* h_Object;
    HIE_tdstSuperObject* h_Channel;
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        h_Object = fn_hGetSuperObjectActorHandle(s32_ObjectId);
        if (h_Object != NULL)
        {
            h_Channel = fn_hGetSuperObjectActorHandle(s32_ChannelId);
            if (h_Channel != NULL)
                h_Object = h_Channel;
            if (h_Object->hGlobalMatrix != NULL)
            {
                MTH3D_M_vCopyVector(&st_Vertex, (MTH3D_tdstVector *)&h_Object->hGlobalMatrix->stTransformMatrix.stCol_3);
                pst_Vector->f32x = st_Vertex.xX;
                pst_Vector->f32y = st_Vertex.xY;
                pst_Vector->f32z = st_Vertex.xZ;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

int fn_bObjectTypeAnimationVelocity(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector)
{
    MTH3D_tdstVector st_Vertex;
    HIE_tdstSuperObject* h_Object;
    HIE_tdstSuperObject* h_Channel;
    DNM_tdstDynamics* pst_Dynamics;
    MS_tdxHandleToDynam h_Dynamic;
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        h_Object = fn_hGetSuperObjectActorHandle(s32_ObjectId);
        if (h_Object != NULL)
        {
            h_Channel = fn_hGetSuperObjectActorHandle(s32_ChannelId);
            if (h_Channel != NULL)
                h_Object = h_Channel;
            h_Dynamic = M_GetMSHandle(h_Object, Dynam);
            if (h_Dynamic != NULL)
            {
                pst_Dynamics = fn_p_stDynamGetDynamics(h_Dynamic);
                if (pst_Dynamics != NULL)
                {
                    MTH3D_M_vCopyVector(&st_Vertex, &pst_Dynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed);
                    pst_Vector->f32x = st_Vertex.xX;
                    pst_Vector->f32y = st_Vertex.xY;
                    pst_Vector->f32z = st_Vertex.xZ;
                    b_Answer = 1;
                }
            }
        }
    }
    return b_Answer;
}

int fn_bObjectTypeAnimationPosition(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector);
int fn_s32ObjectTypeAnimationX(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationPosition(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

int fn_bObjectTypeAnimationPosition(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector);
int fn_s32ObjectTypeAnimationY(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationPosition(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

int fn_bObjectTypeAnimationPosition(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector);
int fn_s32ObjectTypeAnimationZ(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32z = 0.0f;
    fn_bObjectTypeAnimationPosition(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32z * 65536.0f;
    return s32_Answer;
}

/* 0x0043D370 */
int fn_s32ObjectTypeAnimationVX(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

/* 0x0043D3A0 */
int fn_s32ObjectTypeAnimationVY(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

/* 0x0043D3D0 */
int fn_s32ObjectTypeAnimationVZ(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32z = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32z * 65536.0f;
    return s32_Answer;
}

int fn_bObjectTypeAnimationLink(int objet, int micro);
int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId)
{
    return fn_bObjectTypeAnimationLink(s32_Unused, s32_MicroId);
}

/* 0x0043D420 */
int fn_bObjectTypeAnimationRollOff(int s32_ObjectId, int s32_Unused, RollOffParam* pst_RollOff)
{
    return FUN_0043D440(s32_ObjectId, pst_RollOff);
}

#include <stdio.h>
int fn_bObjectTypeMusicInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size)
{
    sprintf(pch_String, "Object type music n\xb0 %d\n", s32_ObjectId);
    return 1;
}

int fn_bObjectTypeAmbianceInfo(int s32_ObjectId, int s32_Unused, char* pch_Buffer, int s32_Size)
{
    sprintf(pch_Buffer, "Object type ambiance n\xb0 %d\n", s32_ObjectId);
    return 1;
}

int FUN_0043D440(int s32_ObjectId, RollOffParam* pst_RollOff)
{
    HIE_tdstSuperObject* h_Object;
    MS_tdxHandleToMSSound h_MSSound;
    int b_Answer = 0;

    h_Object = fn_hGetSuperObjectActorHandle(s32_ObjectId);
    if (h_Object != NULL)
    {
        h_MSSound = M_GetMSHandle(h_Object, MSSound);
        if (h_MSSound != NULL)
            *pst_RollOff = h_MSSound->stRollOff;
        else
            SND_fn_vGetDefaultRollOff(pst_RollOff);
        b_Answer = 1;
    }
    return b_Answer;
}

int fn_bObjectTypeVoiceInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size)
{
    HIE_tdstSuperObject* h_Actor;
    tdstEngineObject* pst_Character;
    char* pch_StringToCat;
    int b_Answer;

    b_Answer = 0;
    if (s32_ObjectId != -1)
    {
        h_Actor = fn_hGetSuperObjectActorHandle(s32_ObjectId);
        if (h_Actor != NULL)
        {
            pst_Character = h_Actor->hLinkedObject.p_stCharacter;
            if (strncpy(pch_String, "Lips:", s32_Size) != 0)
            {
                if (((HIE_tdstSuperObject*)s32_ObjectId)->ulTypeOfLinkedObject == 2)
                {
                    pch_StringToCat = "Always";
                    if (!fn_ucIsAnAlwaysObject(pst_Character))
                        pch_StringToCat = "";
                    b_Answer = strncat(pch_String, pch_StringToCat, s32_Size - strlen(pch_String)) != 0;
                }
            }
        }
    }
    else
        b_Answer = strncpy(pch_String, "Ghost Object", s32_Size) != 0;
    return b_Answer;
}

int fn_bObjectTypeAnimationInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size)
{
    tdstEngineObject* pst_Character;
    int b_Answer;
    HIE_tdstSuperObject* h_Link;
    char* pch_PersoName;

    b_Answer = 0;
    h_Link = fn_hGetSuperObjectActorHandle(s32_ObjectId);
    if (h_Link != NULL)
    {
        if (h_Link->hLinkedObject.p_stCharacter->h_3dData != NULL)
        {
            pst_Character = h_Link->hLinkedObject.p_stCharacter;
            if (pst_Character != NULL)
            {
                if (strncpy(pch_String, "Perso:", s32_Size) != 0)
                {
                    pch_PersoName = "Always";
                    if (!fn_ucIsAnAlwaysObject(pst_Character))
                    {
                        if (pst_Character->h_Brain != NULL)
                            pch_PersoName = "";
                        else
                            pch_PersoName = "No intelligence";
                    }
                    if (strncat(pch_String, pch_PersoName, s32_Size - strlen(pch_String)) != 0)
                        b_Answer = 1;
                }
            }
        }
    }
    else if (s32_ObjectId == -1)
        b_Answer = (strncpy(pch_String, "Ghost Object", s32_Size) != 0);
    return b_Answer;
}

/* 0x0043D590 */
void GAM_fn_vSaveBlockEventSlotMemory(SND_tdstBlockEvent* pst_BlockEvent, int s32_Index)
{
    ga_pstBlockEventSlotMemory[s32_Index] = (int)pst_BlockEvent;
}

/* 0x0043D5A0 */
SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index)
{
    return (SND_tdstBlockEvent*)ga_pstBlockEventSlotMemory[s32_Index];
}

extern int fn_s32RetObjectCoordinateNull(int s32_ObjectId);
extern int fn_s32RetObjectSwitchNull(int s32_ObjectId, int s32_InfoId);
extern int fn_bRetObjectLinkNull(int s32_ObjectId, int s32_MicroId);
extern int fn_bObjectPositionNull(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector);
extern int fn_bRetObjectRollOffNull(int s32_ObjectId, int s32_Unused, RollOffParam* pst_RollOff);
extern long __stdcall SND_fn_s32AddVolumeLineSound(void);

int GAM_fn_bInitSoundTypes(void)
{
    tdstAllRetObjectSound st_IObjectTypeAnimation = {
        (void *)fn_s32ObjectTypeAnimationX,
        (void *)fn_s32ObjectTypeAnimationY,
        (void *)fn_s32ObjectTypeAnimationZ,
        (void *)fn_s32ObjectTypeAnimationVX,
        (void *)fn_s32ObjectTypeAnimationVY,
        (void *)fn_s32ObjectTypeAnimationVZ,
        (void *)fn_u8RetObjectReverbNull,
        (void *)RetObjetSonoreExtraCoefAnim,
        (void *)fn_s32ObjectTypeAnimationSwitch,
        (void *)fn_bObjectTypeAnimationLink,
        (void *)fn_bObjectTypeAnimationPosition,
        (void *)fn_bObjectTypeAnimationVelocity,
        (void *)fn_bObjectTypeAnimationLinkBis,
        (void *)fn_bObjectTypeAnimationRollOff,
        (void *)fn_bObjectTypeAnimationInfo
    };
    tdstAllRetObjectSound st_IObjectTypeVoice = {
        (void *)fn_s32ObjectTypeAnimationX,
        (void *)fn_s32ObjectTypeAnimationY,
        (void *)fn_s32ObjectTypeAnimationZ,
        (void *)fn_s32ObjectTypeAnimationVX,
        (void *)fn_s32ObjectTypeAnimationVY,
        (void *)fn_s32ObjectTypeAnimationVZ,
        (void *)fn_u8RetObjectReverbNull,
        (void *)RetObjetSonoreExtraCoefAnim,
        (void *)fn_s32ObjectTypeAnimationSwitch,
        (void *)fn_bObjectTypeAnimationLink,
        (void *)fn_bObjectTypeAnimationPosition,
        (void *)fn_bObjectTypeAnimationVelocity,
        (void *)fn_bObjectTypeAnimationLinkBis,
        (void *)fn_bObjectTypeAnimationRollOff,
        (void *)fn_bObjectTypeVoiceInfo
    };
    tdstAllRetObjectSound st_IObjectTypeMusic = {
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_u8RetObjectReverbNull,
        (void *)fn_vRetObjectExtraCoefNull,
        (void *)fn_s32RetObjectSwitchNull,
        (void *)fn_bRetObjectLinkNull,
        (void *)fn_bObjectPositionNull,
        (void *)fn_bObjectPositionNull,
        (void *)fn_bRetObjectLinkBisNull,
        (void *)fn_bRetObjectRollOffNull,
        (void *)fn_bObjectTypeMusicInfo
    };
    tdstAllRetObjectSound st_IObjectTypeAmbiance = {
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_s32RetObjectCoordinateNull,
        (void *)fn_u8RetObjectReverbNull,
        (void *)fn_vRetObjectExtraCoefNull,
        (void *)fn_s32RetObjectSwitchNull,
        (void *)fn_bRetObjectLinkNull,
        (void *)fn_bObjectPositionNull,
        (void *)fn_bObjectPositionNull,
        (void *)fn_bRetObjectLinkBisNull,
        (void *)fn_bRetObjectRollOffNull,
        (void *)fn_bObjectTypeAmbianceInfo
    };

    g_lSoundVolumeLineSound = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeAnim = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeAnimation, g_lSoundVolumeLineSound);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineSound, 0x7F);
    g_lSoundVolumeLineVoices = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeVoice = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeVoice, g_lSoundVolumeLineVoices);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineVoices, 0x7F);
    g_lSoundVolumeLineMusic = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeMusic = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeMusic, g_lSoundVolumeLineMusic);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMusic, 0x7F);
    g_lSoundVolumeLineMenu = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeMenu = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeMusic, g_lSoundVolumeLineMenu);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMenu, 0x7F);
    g_lSoundVolumeLineAmbiance = SND_fn_s32AddVolumeLineSound();
    g_lSoundObjectTypeAmbiance = SND_fn_lAddObjectTypeSound2(&st_IObjectTypeAmbiance, g_lSoundVolumeLineAmbiance);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineAmbiance, 0x7F);
    memset(ga_pstBlockEventSlotMemory, 0, sizeof(ga_pstBlockEventSlotMemory));
    return 1;
}

int fn_s32RetObjectCoordinateNull(int s32_ObjectId)
{
    return 0;
}

int fn_s32RetObjectSwitchNull(int s32_ObjectId, int s32_InfoId)
{
    return 0;
}

int fn_bRetObjectLinkNull(int s32_ObjectId, int s32_MicroId)
{
    return 1;
}

int fn_bObjectPositionNull(int s32_ObjectId, int s32_ChannelId, _stVector *pst_Vector)
{
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        pst_Vector->f32x = 0.0f;
        pst_Vector->f32y = 0.0f;
        pst_Vector->f32z = 0.0f;
        b_Answer = 1;
    }
    return b_Answer;
}

int fn_bRetObjectRollOffNull(int s32_ObjectId, int s32_Unused, RollOffParam *pst_RollOff)
{
    int b_Answer = 0;

    if (pst_RollOff != NULL)
    {
        pst_RollOff->rDistBackGround = 0;
        pst_RollOff->rDistSatur = 0;
        b_Answer = 1;
    }
    return b_Answer;
}
