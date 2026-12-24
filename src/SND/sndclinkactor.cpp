#include "SND/sndclink.hpp"

class CActorResData : public CResData
{
public:
    unsigned char m_b3D;
};

class CClassFactory
{
public:
    void *FUN_00478FB0(const usnd::sstring &ro_Name);
};
extern CClassFactory &FUN_00478F80(void);

/* 0x0046C790 */
CLinkActor::~CLinkActor()
{
    iterator it;

    for (it = begin(); it != end(); it++)
        delete *it;
    clear();
}

/* 0x0046C860 */
CExtraEventActor *CLinkActor::mfn_poGetExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData)
{
    CExtraEventActor *po_Answer = NULL;
    int e_Type = 0;
    iterator it;

    if (po_ResData)
        e_Type = po_ResData->m_eEventType;
    for (it = begin(); it != end(); it++)
    {
        CExtraEventActor *poEEActor = *it;

        if (poEEActor->meExtraCoeff == e_Type && poEEActor->ms32ACPChannelId == s32_ChannelId)
        {
            po_Answer = poEEActor;
            break;
        }
    }
    return po_Answer;
}

/* 0x0046C8A0 */
CExtraEventActor *CLinkActor::mfn_poAddExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData)
{
    static int s32_InstanceId = 0;
    CExtraEventActor *po_Answer = mfn_poGetExtraEventActorInstance(s32_ChannelId, po_ResData);

    if (po_Answer)
        return po_Answer;
    {
        usnd::sstring o_Name;
        static CActorResData *po_ActorResData = (CActorResData *)FUN_00478F80().FUN_00478FB0(usnd::sstring("CActorResData"));
        CExtraEventActor *poEventActor;
        CActorObj *po_ActorObj;
        int e_Type;
        float f_CoeffA, f_CoeffB, f_CoeffC, f_CoeffD;

        po_ActorResData->m_b3D = ms32ACPObjectId != -1;
        po_ActorObj = (CActorObj *)po_ActorResData->fv_poCreateResObj();
        e_Type = 0;
        f_CoeffA = 0.0f;
        f_CoeffB = 0.0f;
        f_CoeffC = 0.0f;
        f_CoeffD = 0.0f;
        if (po_ResData)
        {
            f_CoeffA = po_ResData->m_fCoeffA;
            f_CoeffB = po_ResData->m_fCoeffB;
            f_CoeffC = po_ResData->m_fCoeffC;
            f_CoeffD = po_ResData->m_fCoeffD;
            e_Type = po_ResData->m_eEventType;
        }
        poEventActor = new CExtraEventActor(po_ActorObj, mpoType, ms32ACPObjectId, s32_ChannelId, e_Type, f_CoeffA, f_CoeffB, f_CoeffC, f_CoeffD);
        if (poEventActor)
        {
            if (poEventActor->mfn_bIsValid())
            {
                push_back(poEventActor);
                po_Answer = poEventActor;
            }
            else
                delete poEventActor;
        }
        s32_InstanceId++;
    }
    return po_Answer;
}

/* 0x0046CB00 */
unsigned char CLinkActor::mfn_bExecuteActorInstance(int s32_CmdId, int s32_ChannelId)
{
    unsigned char b_Answer;
    iterator it;

    if (s32_ChannelId != -2)
    {
        b_Answer = 1;
        for (it = begin(); it != end(); it++)
        {
            if ((*it)->ms32ACPChannelId == s32_ChannelId)
                b_Answer = (*it)->mpoActorObj->f_bExecCmd(s32_CmdId, NULL) && b_Answer;
        }
    }
    else
    {
        usnd::slist<int> o_Channels;

        for (it = begin(); it != end(); it++)
            o_Channels.push_back((*it)->ms32ACPChannelId);
        b_Answer = FUN_0046CC30(s32_CmdId, o_Channels);
    }
    return b_Answer;
}

unsigned char CLinkActor::FUN_0046CC30(int s32_CmdId, usnd::slist<int> &ro_Channels)
{
    unsigned char b_Answer = 0;
    usnd::slist<int>::iterator it = ro_Channels.begin();

    if (it != ro_Channels.end())
    {
        b_Answer = 1;
        for (; it != ro_Channels.end(); it++)
        {
            b_Answer = mfn_bExecuteActorInstance(s32_CmdId, *it) && b_Answer;
            if (*it == -2)
                break;
        }
    }
    return b_Answer;
}

/* 0x0046CC80 */
unsigned char CLinkActor::mfn_bSynchroniseActorInstance(void)
{
    unsigned char b_Answer = 0;
    iterator it;

    for (it = begin(); it != end(); it++)
        b_Answer = (*it)->mfn_bApplyAllParams(0) || b_Answer;
    return b_Answer;
}
