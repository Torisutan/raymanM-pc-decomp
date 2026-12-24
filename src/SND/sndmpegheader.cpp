#include "SND/sndmpeg.hpp"

#include <stdio.h>

using namespace usnd;

static const unsigned int gs_a2a4_uiSampleRates[2][4] =
{
    { 22050, 24000, 16000, 1 },
    { 44100, 48000, 32000, 1 }
};
static const unsigned int gs_a2a3a16_uiBitRates[2][3][16] =
{
    {
        { 0, 32000, 48000, 56000, 64000, 80000, 96000, 112000, 128000, 144000, 160000, 176000, 192000, 224000, 256000, 0 },
        { 0, 8000, 16000, 24000, 32000, 40000, 48000, 56000, 64000, 80000, 96000, 112000, 128000, 144000, 160000, 0 },
        { 0, 8000, 16000, 24000, 32000, 40000, 48000, 56000, 64000, 80000, 96000, 112000, 128000, 144000, 160000, 0 }
    },
    {
        { 0, 32000, 64000, 96000, 128000, 160000, 192000, 224000, 256000, 288000, 320000, 352000, 384000, 416000, 448000, 0 },
        { 0, 32000, 48000, 56000, 64000, 80000, 96000, 112000, 128000, 160000, 192000, 224000, 256000, 320000, 384000, 0 },
        { 0, 32000, 40000, 48000, 56000, 64000, 80000, 96000, 112000, 128000, 160000, 192000, 224000, 256000, 320000, 0 }
    }
};

usnd::CUnknown00494C30::CUnknown00494C30(void)
{
    m_uiFrameSize = 0;
    m_uiNbSlots = 0;
    m_poCrc = NULL;
    m_p_uiOffsets = NULL;
    m_bInitialSync = false;
}

usnd::CUnknown00494C30::~CUnknown00494C30()
{
    if (m_p_uiOffsets)
        delete m_p_uiOffsets;
}

bool usnd::CUnknown00494C30::FUN_00494C60(CUnknown004992E0 *po_Stream, CUnknown0049A610 **ppo_Crc)
{
    unsigned int uiHeader;
    unsigned int uiBitRate;

    if (!m_bInitialSync)
    {
        if (!po_Stream->FUN_00499320(&uiHeader, 0))
            return false;
        m_uiVersion = (uiHeader >> 19) & 1;
        if ((m_uiSampleRate = (uiHeader >> 10) & 3) == 3)
        {
            printf("Unknown sample frequency!");
            return false;
        }
        po_Stream->FUN_00499540(uiHeader & 0xFFF80CC0);
        m_bInitialSync = true;
    }
    else
    {
        if (!po_Stream->FUN_00499320(&uiHeader, 1))
            return false;
    }
    m_uiLayer = (4 - (uiHeader >> 17)) & 3;
    m_uiProtection = (uiHeader >> 16) & 1;
    m_uiBitRate = (uiHeader >> 12) & 0xF;
    m_uiPadding = (uiHeader >> 9) & 1;
    m_iMode = (uiHeader >> 6) & 3;
    m_uiModeExtension = (uiHeader >> 4) & 3;
    if (m_iMode == MPEG_C_JointStereo)
        m_uiStereoBound = (m_uiModeExtension << 2) + 4;
    else
        m_uiStereoBound = 0;
    m_bCopyright = ((uiHeader >> 3) & 1) != 0;
    m_bOriginal = ((uiHeader >> 2) & 1) != 0;
    if (m_uiLayer == 1)
        m_uiNbSubBands = 32;
    else
    {
        uiBitRate = m_uiBitRate;
        if (m_iMode != MPEG_C_SingleChannel)
        {
            if (uiBitRate == 4)
                uiBitRate = 1;
            else
                uiBitRate -= 4;
        }
        if (uiBitRate == 1 || uiBitRate == 2)
        {
            if (m_uiSampleRate == 2)
                m_uiNbSubBands = 12;
            else
                m_uiNbSubBands = 8;
        }
        else
        {
            if (m_uiSampleRate == 1 || (uiBitRate >= 3 && uiBitRate <= 5))
                m_uiNbSubBands = 27;
            else
                m_uiNbSubBands = 30;
        }
    }
    if (m_uiStereoBound > m_uiNbSubBands)
        m_uiStereoBound = m_uiNbSubBands;
    FUN_00494E50();
    if (!po_Stream->FUN_00499420(m_uiFrameSize))
        return false;
    if (!m_uiProtection)
    {
        m_uwCheckSum = (unsigned short)po_Stream->FUN_004994A0(16);
        if (!m_poCrc)
            m_poCrc = new CUnknown0049A610;
        m_poCrc->FUN_0049A610(uiHeader, 16);
        *ppo_Crc = m_poCrc;
        return true;
    }
    else
    {
        *ppo_Crc = NULL;
        return true;
    }
}

unsigned int usnd::CUnknown00494C30::FUN_00494E50(void)
{
    if (m_uiLayer == 1)
    {
        m_uiFrameSize = (12 * gs_a2a3a16_uiBitRates[m_uiVersion][0][m_uiBitRate]) / gs_a2a4_uiSampleRates[m_uiVersion][m_uiSampleRate];
        if (m_uiPadding)
            m_uiFrameSize++;
        m_uiFrameSize <<= 2;
        m_uiNbSlots = 0;
    }
    else
    {
        m_uiFrameSize = (144 * gs_a2a3a16_uiBitRates[m_uiVersion][m_uiLayer - 1][m_uiBitRate]) / gs_a2a4_uiSampleRates[m_uiVersion][m_uiSampleRate];
        if (m_uiVersion == 0)
            m_uiFrameSize >>= 1;
        if (m_uiPadding)
            m_uiFrameSize++;
        if (m_uiLayer == 3)
        {
            if (m_uiVersion == 1)
                m_uiNbSlots = m_uiFrameSize - ((m_iMode == MPEG_C_SingleChannel) ? 17 : 32) - (m_uiProtection ? 0 : 2) - 4;
            else
                m_uiNbSlots = m_uiFrameSize - ((m_iMode == MPEG_C_SingleChannel) ? 9 : 17) - (m_uiProtection ? 0 : 2) - 4;
        }
        else
            m_uiNbSlots = 0;
    }
    m_uiFrameSize -= 4;
    return m_uiFrameSize;
}
