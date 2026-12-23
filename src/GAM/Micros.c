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
#include "SCT/SectExt.h"
#include "GAM/Actions/MS_Micro.h"
#include "MTH/MTH_Real.h"
#include "SND/sndreal.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "SND/sndspace.h"
#include "HIE/HieSpObj.h"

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

unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId)
{
    return 0;
}

void fn_vRetObjectExtraCoefNull(int s32_Unused, SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol)
{
    if (pr_Pitch != NULL)
        *pr_Pitch = 0x10000;
    if (pr_Pan != NULL)
        *pr_Pan = 0x400000;
    if (pr_Vol != NULL)
        *pr_Vol = 0x400000;
}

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

int fn_s32ObjectTypeAnimationVX(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

int fn_s32ObjectTypeAnimationVY(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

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

void GAM_fn_vSaveBlockEventSlotMemory(SND_tdstBlockEvent* pst_BlockEvent, int s32_Index)
{
    ga_pstBlockEventSlotMemory[s32_Index] = (int)pst_BlockEvent;
}

SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index)
{
    return (SND_tdstBlockEvent*)ga_pstBlockEventSlotMemory[s32_Index];
}
