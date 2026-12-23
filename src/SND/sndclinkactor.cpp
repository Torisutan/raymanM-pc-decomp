#include "SND/sndclink.hpp"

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
