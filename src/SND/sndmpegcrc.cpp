#include "SND/sndmpeg.hpp"

using namespace usnd;

void usnd::CUnknown0049A610::FUN_0049A610(unsigned int uiBits, unsigned int uiNbBits)
{
    unsigned int uiMask = 1 << (uiNbBits - 1);

    do
    {
        if (!(m_uwCrc & 0x8000) ^ !(uiBits & uiMask))
        {
            m_uwCrc <<= 1;
            m_uwCrc ^= 0x8005;
        }
        else
            m_uwCrc <<= 1;
    } while (uiMask >>= 1);
}
