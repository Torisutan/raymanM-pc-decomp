#include "SND/sndmpeg.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

#define MPEG_M_Swap(ui) ((((ui) << 16) | ((ui) & 0xFF00)) << 8) | ((((ui) & 0xFF0000) | ((ui) >> 16)) >> 8)

static unsigned int gs_a33_uiMasks[33] =
{
    0x00000000, 0x00000001, 0x00000003, 0x00000007, 0x0000000F, 0x0000001F, 0x0000003F, 0x0000007F, 0x000000FF,
    0x000001FF, 0x000003FF, 0x000007FF, 0x00000FFF, 0x00001FFF, 0x00003FFF, 0x00007FFF, 0x0000FFFF, 0x0001FFFF
};

usnd::CUnknown004992E0::CUnknown004992E0(CUnknown00487330 *po_Reader, unsigned int uiUnknown)
{
    m_poReader = po_Reader;
    m_uiUnknown4 = uiUnknown;
    m_p_uiWord = m_a433_uiBuffer;
    m_uiBit = 0;
    m_iCurrentFrame = -1;
    m_bUnknown6E4 = false;
}

bool usnd::CUnknown004992E0::FUN_00499320(unsigned int *p_uiHeader, int iSync)
{
    bool bSync;
    unsigned int uiNbRead;

    if (!m_poReader || m_poReader->fv_uiRead(p_uiHeader, 3) != 3)
        return false;
    while (true)
    {
        if (!f_bRead((unsigned char *)p_uiHeader + 3, 1, &uiNbRead) || uiNbRead != 1)
            return false;
        if (iSync == 0)
            bSync = (*p_uiHeader & 0xF0FF) == 0xF0FF;
        else
            bSync = (*p_uiHeader & 0xCF8FF) == m_uiSyncWord && ((*p_uiHeader & 0xC0000000) == 0xC0000000) == m_bSingleChannel;
        if (bSync)
            break;
        ((unsigned char *)p_uiHeader)[0] = ((unsigned char *)p_uiHeader)[1];
        ((unsigned char *)p_uiHeader)[1] = ((unsigned char *)p_uiHeader)[2];
        ((unsigned char *)p_uiHeader)[2] = ((unsigned char *)p_uiHeader)[3];
    }
    *p_uiHeader = SwapUnsigned(*p_uiHeader);
    m_iCurrentFrame++;
    return true;
}

unsigned int usnd::CUnknown004992E0::FUN_004994A0(unsigned int uiNbBits)
{
    unsigned int uiValue;
    unsigned int uiSum = m_uiBit + uiNbBits;

    if (uiSum <= 32)
    {
        uiValue = (*m_p_uiWord >> (32 - uiSum)) & gs_a33_uiMasks[uiNbBits];
        if ((m_uiBit += uiNbBits) == 32)
        {
            m_uiBit = 0;
            m_p_uiWord++;
        }
        return uiValue;
    }
    *((short *)&uiValue + 1) = *(short *)m_p_uiWord;
    m_p_uiWord++;
    *(short *)&uiValue = *((short *)m_p_uiWord + 1);
    uiValue >>= 48 - uiSum;
    uiValue &= gs_a33_uiMasks[uiNbBits];
    m_uiBit = uiSum - 32;
    return uiValue;
}

void usnd::CUnknown004992E0::FUN_00499540(unsigned int uiSyncWord)
{
    m_uiSyncWord = MPEG_M_Swap(uiSyncWord & 0xFFFFFF3F);
    m_bSingleChannel = (uiSyncWord & 0xC0) == 0xC0;
}
