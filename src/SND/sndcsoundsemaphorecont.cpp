#include "SND/sndclink.hpp"

/* 0x00460150 */
CSoundSemaphoreCont::CSoundSemaphoreCont()
{
}

/* 0x004669A0 */
CSoundSemaphoreCont::~CSoundSemaphoreCont()
{
    iterator it;

    for (it = begin(); it != end(); it++)
        delete (*it).second;
}

/* 0x00466B00 */
void CSoundSemaphoreCont::mfn_vDelete(void)
{
    int i;

    for (i = 0; begin() != end() && i < 30000; i++)
    {
        delete (*begin()).second;
        erase(begin());
    }
}

/* 0x00466B70 */
CSoundSemaphore *CSoundSemaphoreCont::mfn_poAddSoundSemaphore(int s32_ChannelId, int s32_ChannelSize)
{
    CSoundSemaphore *po_Answer = NULL;

    if (s32_ChannelId != -3 && s32_ChannelId != -2 && s32_ChannelId != -1)
    {
        po_Answer = mfn_poFindSoundSemaphore(s32_ChannelId);
        if (po_Answer)
        {
            if (po_Answer->mu32ChannelSize != s32_ChannelSize)
                po_Answer->mu32ChannelSize = s32_ChannelSize;
        }
        else
        {
            po_Answer = new CSoundSemaphore(s32_ChannelId, s32_ChannelSize);
            if (po_Answer)
            {
                usnd::spair<const int, CSoundSemaphore *> oPair(s32_ChannelId, po_Answer);

                insert(oPair);
            }
        }
    }
    return po_Answer;
}

/* 0x00466D10 */
unsigned char CSoundSemaphoreCont::mfn_bSynchroSoundSemaphore(void)
{
    iterator it_Cont;

    for (it_Cont = begin(); it_Cont != end(); it_Cont++)
    {
        CSoundSemaphore *po_Channel = (*it_Cont).second;
        usnd::slist<int> o_Handles;
        usnd::slist<int>::iterator itHandle;
        CSoundSemaphore::iterator it;

        for (it = po_Channel->begin(); it != po_Channel->end(); it++)
        {
            CSoundSemaphoreInfo *ro_Info = (*it).second;

            switch (SND_fn_s32GetSoundHandleState(ro_Info->ms32ObjectId, ro_Info->ms32TypeId, ro_Info->ms32HandleId))
            {
            case 0:
            case 1:
                break;
            default:
                o_Handles.push_back(ro_Info->ms32HandleId);
                break;
            }
        }
        for (itHandle = o_Handles.begin(); itHandle != o_Handles.end(); itHandle++)
            po_Channel->FUN_0046C6F0(*itHandle);
    }
    return 1;
}

/* 0x00466E40 */
unsigned char CSoundSemaphoreCont::mfn_bRemoveSoundSemaphore(int s32_ChannelId)
{
    unsigned char b_Answer = 0;
    iterator it;

    it = find(s32_ChannelId);
    if (it != end())
    {
        delete (*it).second;
        erase(it);
        b_Answer = 1;
    }
    return b_Answer;
}

CSoundSemaphore *CSoundSemaphoreCont::mfn_poFindSoundSemaphore(int s32_ChannelId)
{
    CSoundSemaphore *po_Answer = NULL;
    iterator oIt;

    oIt = find(s32_ChannelId);
    if (oIt != end())
        po_Answer = (*oIt).second;
    return po_Answer;
}
