#include "SND/sndclink.hpp"

/* 0x0046C3A0 */
CSoundSemaphore::CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize)
    : mu32ChannelId(u32_ChannelId), mu32ChannelSize(u32_ChannelSize)
{
}

/* 0x0046C3F0 */
CSoundSemaphore::~CSoundSemaphore()
{
    iterator it;

    for (it = begin(); it != end(); it++)
        delete (*it).second;
    clear();
}

/* 0x0046C580 */
unsigned char CSoundSemaphore::mfn_bAddSoundRequest(int s32_ObjectId, int s32_TypeId, int s32_HandleId)
{
    unsigned char b_Answer = 0;

    if (size() != mu32ChannelSize && find(s32_HandleId) == end())
    {
        CSoundSemaphoreInfo *po_Info = new CSoundSemaphoreInfo(s32_ObjectId, s32_TypeId, s32_HandleId);

        if (po_Info)
        {
            usnd::spair<const int, CSoundSemaphoreInfo *> o_Pair(s32_HandleId, po_Info);

            insert(o_Pair);
            b_Answer = 1;
        }
    }
    return b_Answer;
}

unsigned char CSoundSemaphore::FUN_0046C6F0(int s32_HandleId)
{
    unsigned char b_Answer = 0;
    iterator it;

    it = find(s32_HandleId);
    if (it != end())
    {
        delete (*it).second;
        erase(it);
        b_Answer = 1;
    }
    return b_Answer;
}
