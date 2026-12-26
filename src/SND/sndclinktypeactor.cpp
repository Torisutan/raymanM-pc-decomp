#include "SND/sndclink.hpp"

/* 0x00465B70 */
CLinkTypeActor::CLinkTypeActor(TTypedVar<float> &ro_VolumeModifier, int s32_TypeId, int s32_LineId, const tdstAllRetObjectSound *pst_IActor)
    : mroVolumeModifier(ro_VolumeModifier), ms32TypeId(s32_TypeId), ms32LineId(s32_LineId)
{
    mstIActor.X = pst_IActor->X;
    mstIActor.Y = pst_IActor->Y;
    mstIActor.Z = pst_IActor->Z;
    mstIActor.VX = pst_IActor->VX;
    mstIActor.VY = pst_IActor->VY;
    mstIActor.VZ = pst_IActor->VZ;
    mstIActor.REVERB = pst_IActor->REVERB;
    mstIActor.ExtraCoef = pst_IActor->ExtraCoef;
    mstIActor.Switch = pst_IActor->Switch;
    mstIActor.MicroLink = pst_IActor->MicroLink;
    mstIActor.pfnPosition = pst_IActor->pfnPosition;
    mstIActor.pfnVelocity = pst_IActor->pfnVelocity;
    mstIActor.pfnMicroLink = pst_IActor->pfnMicroLink;
    mstIActor.pfnRollOff = pst_IActor->pfnRollOff;
    mstIActor.pfnInfo = pst_IActor->pfnInfo;
    mfn_poAddActorInTypeActorInstance(-1, -1);
}

CLinkTypeActor::~CLinkTypeActor()
{
}

/* 0x00465DB0 */
CLinkActor *CLinkTypeActor::mfn_poGetActorFromIdInTypeActorInstance(int s32_ObjectId)
{
    CLinkActor *poActor = NULL;
    iterator it;

    it = find(s32_ObjectId);
    if (it != end())
        poActor = (*it).second;
    return poActor;
}

/* 0x00465E10 */
CLinkActor *CLinkTypeActor::mfn_poAddActorInTypeActorInstance(int s32_ObjectId, int s32_ChannelId)
{
    CLinkActor *poActor = mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);

    if (!poActor)
    {
        CLinkActor *poNew = new CLinkActor(s32_ObjectId, this);

        if (poNew)
        {
            usnd::spair<const int, CLinkActor *> o_Pair(s32_ObjectId, poNew);

            iterator o_It = _Tr.insert(o_Pair).first;
            poActor = poNew;
        }
    }
    return poActor;
}

unsigned char CLinkTypeActor::FUN_00465F70(int s32_ObjectId)
{
    unsigned char b_Answer = 0;

    switch (s32_ObjectId)
    {
    case -2:
    {
        usnd::slist<int> o_Objects;

        for (iterator it = begin(); it != end(); it++)
            o_Objects.push_front((*it).first);
        b_Answer = FUN_00466480(o_Objects);
        break;
    }
    default:
    {
        iterator it;

        it = find(s32_ObjectId);
        if (it != end())
        {
            CLinkActor *poActor = (*it).second;

            poActor->mfn_bExecuteActorInstance(1, 0);
            if (s32_ObjectId != -1)
            {
                delete poActor;
                erase(it);
            }
            b_Answer = 1;
        }
        break;
    }
    }
    return b_Answer;
}

unsigned char CLinkTypeActor::FUN_00466480(usnd::slist<int> &ro_Objects)
{
    unsigned char b_Answer = 1;
    usnd::slist<int>::iterator it;

    for (it = ro_Objects.begin(); it != ro_Objects.end(); it++)
    {
        int s32_ObjectId = *it;

        b_Answer = FUN_00465F70(s32_ObjectId) && b_Answer;
        if (s32_ObjectId == -2)
            break;
    }
    return b_Answer;
}

unsigned char CLinkTypeActor::FUN_004664D0(void)
{
    usnd::slist<int> o_Objects;
    unsigned char b_Answer = 1;
    iterator it;

    for (it = begin(); it != end(); it++)
    {
        if (!(*it).second->mfn_bSynchroniseActorInstance())
        {
            o_Objects.push_front((*it).first);
            b_Answer = 0;
        }
    }
    if (!o_Objects.empty())
        FUN_00466480(o_Objects);
    return b_Answer;
}

/* 0x004665E0 */
unsigned char CLinkTypeActor::mfn_bExecuteActorInTypeActorInstance(int s32_CmdId, int s32_ObjectId)
{
    unsigned char b_Answer = 0;

    if (s32_ObjectId != -2)
    {
        iterator it = find(s32_ObjectId);
        if (it != end())
            b_Answer = (*it).second->mfn_bExecuteActorInstance(s32_CmdId, -2);
    }
    else
    {
        usnd::slist<int> o_Objects;
        iterator it;

        for (it = begin(); it != end(); it++)
            o_Objects.push_back((*it).first);
        b_Answer = FUN_00466730(s32_CmdId, o_Objects);
    }
    return b_Answer;
}

unsigned char CLinkTypeActor::FUN_00466730(int s32_CmdId, usnd::slist<int> &ro_Objects)
{
    unsigned char b_Answer = 0;
    usnd::slist<int>::iterator it = ro_Objects.begin();

    if (it != ro_Objects.end())
    {
        b_Answer = 1;
        for (; it != ro_Objects.end(); it++)
        {
            b_Answer = mfn_bExecuteActorInTypeActorInstance(s32_CmdId, *it) && b_Answer;
            if (*it == -2)
                break;
        }
    }
    return b_Answer;
}
