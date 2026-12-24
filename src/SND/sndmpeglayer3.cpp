#include "SND/sndmpeg.hpp"

#include <math.h>

using namespace usnd;

static const unsigned int gs_a2a16_uiNbBits[2][16] =
{
    { 0, 0, 0, 0, 3, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4 },
    { 0, 1, 2, 3, 0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 2, 3 }
};
static const int gs_a22_iPreFlags[22] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 3, 3, 2, 0
};

static const struct
{
    int m_a23_iLong[23];
    int m_a14_iShort[14];
} gs_a6_stBands[6] =
{
    {
        { 0, 6, 12, 18, 24, 30, 36, 44, 54, 66, 80, 96, 116, 140, 168, 200, 238, 284, 336, 396, 464, 522, 576 },
        { 0, 4, 8, 12, 18, 24, 32, 42, 56, 74, 100, 132, 174, 192 }
    },
    {
        { 0, 6, 12, 18, 24, 30, 36, 44, 54, 66, 80, 96, 114, 136, 162, 194, 232, 278, 330, 394, 464, 540, 576 },
        { 0, 4, 8, 12, 18, 26, 36, 48, 62, 80, 104, 136, 180, 192 }
    },
    {
        { 0, 6, 12, 18, 24, 30, 36, 44, 54, 66, 80, 96, 116, 140, 168, 200, 238, 284, 336, 396, 464, 522, 576 },
        { 0, 4, 8, 12, 18, 26, 36, 48, 62, 80, 104, 134, 174, 192 }
    },
    {
        { 0, 4, 8, 12, 16, 20, 24, 30, 36, 44, 52, 62, 74, 90, 110, 134, 162, 196, 238, 288, 342, 418, 576 },
        { 0, 4, 8, 12, 16, 22, 30, 40, 52, 66, 84, 106, 136, 192 }
    },
    {
        { 0, 4, 8, 12, 16, 20, 24, 30, 36, 42, 50, 60, 72, 88, 106, 128, 156, 190, 230, 276, 330, 384, 576 },
        { 0, 4, 8, 12, 16, 22, 28, 38, 50, 64, 80, 100, 126, 192 }
    },
    {
        { 0, 4, 8, 12, 16, 20, 24, 30, 36, 44, 54, 66, 82, 102, 126, 156, 194, 240, 296, 364, 448, 550, 576 },
        { 0, 4, 8, 12, 16, 22, 30, 42, 58, 78, 104, 138, 180, 192 }
    }
};
static const float gs_a64_fHalfPowers[64] =
{
    1.0f, 0.70710677f, 0.5f, 0.35355338f, 0.25f, 0.17677669f,
    0.125f, 0.088388346f, 0.0625f, 0.044194173f, 0.03125f, 0.022097087f,
    0.015625f, 0.011048543f, 0.0078125f, 0.0055242716f, 0.00390625f, 0.0027621358f,
    0.001953125f, 0.0013810679f, 0.0009765625f, 0.00069053395f, 0.00048828125f, 0.00034526698f,
    0.00024414062f, 0.00017263349f, 0.00012207031f, 8.6316744e-05f, 6.1035156e-05f, 4.3158372e-05f,
    3.0517578e-05f, 2.1579186e-05f, 1.5258789e-05f, 1.0789593e-05f, 7.6293945e-06f, 5.3947965e-06f,
    3.8146973e-06f, 2.6973983e-06f, 1.9073486e-06f, 1.3486991e-06f, 9.536743e-07f, 6.7434956e-07f,
    4.7683716e-07f, 3.3717478e-07f, 2.3841858e-07f, 1.6858739e-07f, 1.1920929e-07f, 8.4293696e-08f,
    5.9604645e-08f, 4.2146848e-08f, 2.9802322e-08f, 2.1073424e-08f, 1.4901161e-08f, 1.0536712e-08f,
    7.450581e-09f, 5.268356e-09f, 3.7252903e-09f, 2.634178e-09f, 1.8626451e-09f, 1.317089e-09f,
    9.313226e-10f, 6.585445e-10f, 4.656613e-10f, 3.2927225e-10f
};
static const float gs_a2a32_fStereo[2][32] =
{
    {
        1.0f, 0.8408964f, 0.70710677f, 0.59460354f, 0.5f, 0.4204482f, 0.35355338f, 0.29730177f,
        0.25f, 0.2102241f, 0.17677669f, 0.14865088f, 0.125f, 0.10511205f, 0.088388346f, 0.07432544f,
        0.0625f, 0.052556027f, 0.044194173f, 0.03716272f, 0.03125f, 0.026278013f, 0.022097087f, 0.01858136f,
        0.015625f, 0.013139007f, 0.011048543f, 0.00929068f, 0.0078125f, 0.0065695033f, 0.0055242716f, 0.00464534f
    },
    {
        1.0f, 0.70710677f, 0.5f, 0.35355338f, 0.25f, 0.17677669f, 0.125f, 0.088388346f,
        0.0625f, 0.044194173f, 0.03125f, 0.022097087f, 0.015625f, 0.011048543f, 0.0078125f, 0.0055242716f,
        0.00390625f, 0.0027621358f, 0.001953125f, 0.0013810679f, 0.0009765625f, 0.00069053395f, 0.00048828125f, 0.00034526698f,
        0.00024414062f, 0.00017263349f, 0.00012207031f, 8.6316744e-05f, 6.1035156e-05f, 4.3158372e-05f, 3.0517578e-05f, 2.1579186e-05f
    }
};
static const float gs_a8_fCs[8] =
{
    0.8574929f, 0.881742f, 0.94962865f, 0.9833146f, 0.9955178f, 0.9991606f, 0.9998992f, 0.99999315f
};
static const float gs_a8_fCa[8] =
{
    -0.51449573f, -0.47173196f, -0.31337744f, -0.1819132f, -0.09457419f, -0.040965583f, -0.014198569f, -0.0036999746f
};
static unsigned int gs_a6a3a4_uiNbBands[6][3][4] =
{
    { { 6, 5, 5, 5 }, { 9, 9, 9, 9 }, { 6, 9, 9, 9 } },
    { { 6, 5, 7, 3 }, { 9, 9, 12, 6 }, { 6, 9, 12, 6 } },
    { { 11, 10, 0, 0 }, { 18, 18, 0, 0 }, { 15, 18, 0, 0 } },
    { { 7, 7, 7, 0 }, { 12, 12, 12, 0 }, { 6, 15, 12, 0 } },
    { { 6, 6, 6, 3 }, { 12, 9, 9, 6 }, { 6, 12, 9, 6 } },
    { { 8, 8, 5, 0 }, { 15, 12, 9, 0 }, { 6, 18, 9, 0 } }
};
static unsigned int gs_a45_uiScales[45];

usnd::CUnknown00494F70::CUnknown00494F70(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2, CUnknown004975B0 *po_Buffer, int iChannels)
{
    m_poStream = po_Stream;
    m_poFilter1 = po_Filter1;
    m_poHeader = po_Header;
    m_poFilter2 = po_Filter2;
    m_poBuffer = po_Buffer;
    m_iChannels = iChannels;
    m_uiFrameStart = 0;
    m_uiNbChannels = (m_poHeader->f_iGetMode() == MPEG_C_SingleChannel) ? 1 : 2;
    m_uiNbGranules = (m_poHeader->f_uiGetVersion() == 1) ? 2 : 1;
    m_uiSampleRate = m_poHeader->f_uiGetSampleRate() + ((m_poHeader->f_uiGetVersion() == 1) ? 3 : 0);
    if (m_uiNbChannels == 2)
    {
        switch (m_iChannels)
        {
        case 1:
        case 3:
            m_uiFirstChannel = m_uiLastChannel = 0;
            break;
        case 2:
            m_uiFirstChannel = m_uiLastChannel = 1;
            break;
        case 0:
        default:
            m_uiFirstChannel = 0;
            m_uiLastChannel = 1;
            break;
        }
    }
    else
        m_uiFirstChannel = m_uiLastChannel = 0;
    for (int iChannel = 0; iChannel < 2; iChannel++)
        for (int i = 0; i < 576; i++)
            m_a2a576_fPrevious[iChannel][i] = 0.0f;
    m_a2_iNbNonZero[0] = m_a2_iNbNonZero[1] = 576;
    m_p_stSideInfo = new tdstMpegSideInfo;
}

usnd::CUnknown00494F70::~CUnknown00494F70()
{
    delete m_p_stSideInfo;
}

void usnd::CUnknown00494F70::FUN_00495730(unsigned int uiChannel, unsigned int uiGranule)
{
    int iBand;
    int iWindow;
    tdstMpegGranule *p_stGranule = &m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule];
    unsigned int uiCompress = p_stGranule->m_uiScaleCompress;
    unsigned int uiNbBits0 = gs_a2a16_uiNbBits[0][uiCompress];
    unsigned int uiNbBits1 = gs_a2a16_uiNbBits[1][uiCompress];

    if (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiBlockType == 2)
    {
        if (p_stGranule->m_uiMixedBlocks)
        {
            for (iBand = 0; iBand < 8; iBand++)
                m_a2_stScales[uiChannel].m_a23_iLong[iBand] = m_oReserve.FUN_0049A6F0(gs_a2a16_uiNbBits[0][p_stGranule->m_uiScaleCompress]);
            for (iBand = 3; iBand < 6; iBand++)
                for (iWindow = 0; iWindow < 3; iWindow++)
                    m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][iBand] = m_oReserve.FUN_0049A6F0(gs_a2a16_uiNbBits[0][p_stGranule->m_uiScaleCompress]);
            for (iBand = 6; iBand < 12; iBand++)
                for (iWindow = 0; iWindow < 3; iWindow++)
                    m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][iBand] = m_oReserve.FUN_0049A6F0(gs_a2a16_uiNbBits[1][p_stGranule->m_uiScaleCompress]);
            for (iWindow = 0; iWindow < 3; iWindow++)
                m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][12] = 0;
        }
        else
        {
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][0] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][0] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][0] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][1] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][1] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][1] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][2] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][2] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][2] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][3] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][3] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][3] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][4] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][4] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][4] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][5] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][5] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][5] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][6] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][6] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][6] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][7] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][7] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][7] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][8] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][8] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][8] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][9] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][9] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][9] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][10] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][10] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][10] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][11] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][11] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][11] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a3a13_iShort[0][12] = 0;
            m_a2_stScales[uiChannel].m_a3a13_iShort[1][12] = 0;
            m_a2_stScales[uiChannel].m_a3a13_iShort[2][12] = 0;
        }
    }
    else
    {
        if (m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a4_uiShared[0] == 0 || uiGranule == 0)
        {
            m_a2_stScales[uiChannel].m_a23_iLong[0] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[1] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[2] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[3] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[4] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[5] = m_oReserve.FUN_0049A6F0(uiNbBits0);
        }
        if (m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a4_uiShared[1] == 0 || uiGranule == 0)
        {
            m_a2_stScales[uiChannel].m_a23_iLong[6] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[7] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[8] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[9] = m_oReserve.FUN_0049A6F0(uiNbBits0);
            m_a2_stScales[uiChannel].m_a23_iLong[10] = m_oReserve.FUN_0049A6F0(uiNbBits0);
        }
        if (m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a4_uiShared[2] == 0 || uiGranule == 0)
        {
            m_a2_stScales[uiChannel].m_a23_iLong[11] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[12] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[13] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[14] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[15] = m_oReserve.FUN_0049A6F0(uiNbBits1);
        }
        if (m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a4_uiShared[3] == 0 || uiGranule == 0)
        {
            m_a2_stScales[uiChannel].m_a23_iLong[16] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[17] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[18] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[19] = m_oReserve.FUN_0049A6F0(uiNbBits1);
            m_a2_stScales[uiChannel].m_a23_iLong[20] = m_oReserve.FUN_0049A6F0(uiNbBits1);
        }
        m_a2_stScales[uiChannel].m_a23_iLong[21] = 0;
        m_a2_stScales[uiChannel].m_a23_iLong[22] = 0;
    }
}

void usnd::CUnknown00494F70::FUN_00495D30(unsigned int uiChannel, unsigned int uiGranule)
{
    unsigned int a4_uiNbBits[4];
    unsigned int uiCompress;
    unsigned int uiHalf;
    unsigned int uiModeExtension = m_poHeader->f_uiGetModeExtension();
    int iIndex;
    int iBlockType;
    int iBlock;
    tdstMpegGranule *p_stGranule = &m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule];

    uiCompress = p_stGranule->m_uiScaleCompress;
    if (p_stGranule->m_uiBlockType == 2)
    {
        if (p_stGranule->m_uiMixedBlocks == 0)
            iBlockType = 1;
        else if (p_stGranule->m_uiMixedBlocks == 1)
            iBlockType = 2;
        else
            iBlockType = 0;
    }
    else
        iBlockType = 0;
    if (!((uiModeExtension == 1 || uiModeExtension == 3) && uiChannel == 1))
    {
        if (uiCompress < 400)
        {
            a4_uiNbBits[0] = (uiCompress >> 4) / 5;
            a4_uiNbBits[1] = (uiCompress >> 4) % 5;
            a4_uiNbBits[2] = (uiCompress & 0xF) >> 2;
            a4_uiNbBits[3] = uiCompress & 3;
            m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiPreFlag = 0;
            iBlock = 0;
        }
        else if (uiCompress < 500)
        {
            a4_uiNbBits[0] = ((uiCompress - 400) >> 2) / 5;
            a4_uiNbBits[1] = ((uiCompress - 400) >> 2) % 5;
            a4_uiNbBits[2] = (uiCompress - 400) & 3;
            a4_uiNbBits[3] = 0;
            m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiPreFlag = 0;
            iBlock = 1;
        }
        else if (uiCompress < 512)
        {
            a4_uiNbBits[0] = (uiCompress - 500) / 3;
            a4_uiNbBits[1] = (uiCompress - 500) % 3;
            a4_uiNbBits[2] = 0;
            a4_uiNbBits[3] = 0;
            m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiPreFlag = 1;
            iBlock = 2;
        }
    }
    if ((uiModeExtension == 1 || uiModeExtension == 3) && uiChannel == 1)
    {
        uiHalf = uiCompress >> 1;
        if (uiHalf < 180)
        {
            a4_uiNbBits[0] = uiHalf / 36;
            a4_uiNbBits[1] = (uiHalf % 36) / 6;
            a4_uiNbBits[2] = (uiHalf % 36) % 6;
            a4_uiNbBits[3] = 0;
            m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiPreFlag = 0;
            iBlock = 3;
        }
        else if (uiHalf < 244)
        {
            a4_uiNbBits[0] = ((uiHalf - 180) & 0x3F) >> 4;
            a4_uiNbBits[1] = ((uiHalf - 180) & 0xF) >> 2;
            a4_uiNbBits[2] = (uiHalf - 180) & 3;
            a4_uiNbBits[3] = 0;
            m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiPreFlag = 0;
            iBlock = 4;
        }
        else if (uiHalf < 255)
        {
            a4_uiNbBits[0] = (uiHalf - 244) / 3;
            a4_uiNbBits[1] = (uiHalf - 244) % 3;
            a4_uiNbBits[2] = 0;
            a4_uiNbBits[3] = 0;
            m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiPreFlag = 0;
            iBlock = 5;
        }
    }
    for (unsigned int k = 0; k < 45; k++)
        gs_a45_uiScales[k] = 0;
    iIndex = 0;
    for (unsigned int i = 0; i < 4; i++)
    {
        for (unsigned int j = 0; j < gs_a6a3a4_uiNbBands[iBlock][iBlockType][i]; j++)
        {
            gs_a45_uiScales[iIndex] = (a4_uiNbBits[i] == 0) ? 0 : m_oReserve.FUN_0049A6F0(a4_uiNbBits[i]);
            iIndex++;
        }
    }
}

void usnd::CUnknown00494F70::FUN_00495FC0(unsigned int uiChannel, unsigned int uiGranule)
{
    unsigned int uiIndex = 0;
    int iBand;
    int iWindow;
    tdstMpegGranule *p_stGranule = &m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule];

    FUN_00495D30(uiChannel, uiGranule);
    if (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiBlockType == 2)
    {
        if (p_stGranule->m_uiMixedBlocks)
        {
            for (iBand = 0; iBand < 8; iBand++)
            {
                m_a2_stScales[uiChannel].m_a23_iLong[iBand] = gs_a45_uiScales[uiIndex];
                uiIndex++;
            }
            for (iBand = 3; iBand < 12; iBand++)
            {
                for (iWindow = 0; iWindow < 3; iWindow++)
                {
                    m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][iBand] = gs_a45_uiScales[uiIndex];
                    uiIndex++;
                }
            }
            for (iWindow = 0; iWindow < 3; iWindow++)
                m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][12] = 0;
        }
        else
        {
            for (iBand = 0; iBand < 12; iBand++)
            {
                for (iWindow = 0; iWindow < 3; iWindow++)
                {
                    m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][iBand] = gs_a45_uiScales[uiIndex];
                    uiIndex++;
                }
            }
            for (iWindow = 0; iWindow < 3; iWindow++)
                m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][12] = 0;
        }
    }
    else
    {
        for (uiIndex = 0; uiIndex < 21; uiIndex++)
            m_a2_stScales[uiChannel].m_a23_iLong[uiIndex] = gs_a45_uiScales[uiIndex];
        m_a2_stScales[uiChannel].m_a23_iLong[21] = 0;
        m_a2_stScales[uiChannel].m_a23_iLong[22] = 0;
    }
}

void usnd::CUnknown00494F70::FUN_00496100(unsigned int uiChannel, unsigned int uiGranule)
{
    int iX, iY, iV, iW;
    int iEnd = m_uiScalesStart + m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiNbBits;
    int iNbBits;
    int iRegion1;
    int iRegion2;
    int iIndex;
    tdstMpegHuffman *p_stTable;

    if (m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiWindowSwitching && m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiBlockType == 2)
    {
        iRegion1 = 36;
        iRegion2 = 576;
    }
    else
    {
        iRegion1 = gs_a6_stBands[m_uiSampleRate].m_a23_iLong[m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiRegion0 + 1];
        iRegion2 = gs_a6_stBands[m_uiSampleRate].m_a23_iLong[m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiRegion0 + m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiRegion1 + 2];
    }
    iIndex = 0;
    for (int i = 0; i < (m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiNbBigValues << 1); i += 2)
    {
        if (i < iRegion1)
            p_stTable = &g_a34_stMpegHuffman[m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_a3_uiTables[0]];
        else if (i < iRegion2)
            p_stTable = &g_a34_stMpegHuffman[m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_a3_uiTables[1]];
        else
            p_stTable = &g_a34_stMpegHuffman[m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_a3_uiTables[2]];
        FUN_0049A820(p_stTable, &iX, &iY, &iV, &iW, &m_oReserve);
        m_a576_iValues[iIndex++] = iX;
        m_a576_iValues[iIndex++] = iY;
    }
    p_stTable = &g_a34_stMpegHuffman[m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule].m_uiCount1Table + 32];
    iNbBits = m_oReserve.f_uiGetNbBitsRead();
    while (iNbBits < iEnd && iIndex < 576)
    {
        FUN_0049A820(p_stTable, &iX, &iY, &iV, &iW, &m_oReserve);
        m_a576_iValues[iIndex++] = iV;
        m_a576_iValues[iIndex++] = iW;
        m_a576_iValues[iIndex++] = iX;
        m_a576_iValues[iIndex++] = iY;
        iNbBits = m_oReserve.f_uiGetNbBitsRead();
    }
    if (iNbBits > iEnd)
    {
        m_oReserve.FUN_0049A7D0(iNbBits - iEnd);
        iIndex -= 4;
    }
    iNbBits = m_oReserve.f_uiGetNbBitsRead();
    if (iNbBits < iEnd)
        m_oReserve.FUN_0049A6F0(iEnd - iNbBits);
    if (iIndex < 576)
        m_a2_iNbNonZero[uiChannel] = iIndex;
    else
        m_a2_iNbNonZero[uiChannel] = 576;
    for (; iIndex < 576; iIndex++)
        m_a576_iValues[iIndex] = 0;
}

void usnd::CUnknown00494F70::FUN_00496330(float *p_fSamples, unsigned int uiChannel, unsigned int uiGranule)
{
    tdstMpegGranule *p_stGranule = &m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule];
    int iBand = 0;
    int iNextBand;
    int iBandBegin;
    int iBandWidth;
    int iIndex = 0;
    int iWindow;
    int j;
    float fGain;

    if (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiBlockType == 2)
    {
        if (p_stGranule->m_uiMixedBlocks)
            iNextBand = gs_a6_stBands[m_uiSampleRate].m_a23_iLong[1];
        else
        {
            iBandWidth = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[1];
            iNextBand = (iBandWidth << 2) - iBandWidth;
            iBandBegin = 0;
        }
    }
    else
        iNextBand = gs_a6_stBands[m_uiSampleRate].m_a23_iLong[1];
    fGain = (float)pow(2.0, 0.25 * ((double)p_stGranule->m_uiGain - 210.0));
    for (j = 0; j < m_a2_iNbNonZero[uiChannel]; j++)
    {
        if (m_a576_iValues[j] == 0)
            p_fSamples[j] = 0.0f;
        else
        {
            int iValue = m_a576_iValues[j];

            if (iValue > 0)
                p_fSamples[j] = fGain * g_a8192_fMpegPowers[iValue];
            else
                p_fSamples[j] = -fGain * g_a8192_fMpegPowers[-iValue];
        }
    }
    for (j = 0; j < m_a2_iNbNonZero[uiChannel]; j++)
    {
        if (iIndex == iNextBand)
        {
            if (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiBlockType == 2)
            {
                if (p_stGranule->m_uiMixedBlocks)
                {
                    if (iIndex == gs_a6_stBands[m_uiSampleRate].m_a23_iLong[8])
                    {
                        iNextBand = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[4];
                        iNextBand = (iNextBand << 2) - iNextBand;
                        iBand = 3;
                        iBandWidth = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[4] - gs_a6_stBands[m_uiSampleRate].m_a14_iShort[3];
                        iBandBegin = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[3];
                        iBandBegin = (iBandBegin << 2) - iBandBegin;
                    }
                    else if (iIndex < gs_a6_stBands[m_uiSampleRate].m_a23_iLong[8])
                        iNextBand = gs_a6_stBands[m_uiSampleRate].m_a23_iLong[(++iBand) + 1];
                    else
                    {
                        iNextBand = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[(++iBand) + 1];
                        iNextBand = (iNextBand << 2) - iNextBand;
                        iBandBegin = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[iBand];
                        iBandWidth = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[iBand + 1] - iBandBegin;
                        iBandBegin = (iBandBegin << 2) - iBandBegin;
                    }
                }
                else
                {
                    iNextBand = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[(++iBand) + 1];
                    iNextBand = (iNextBand << 2) - iNextBand;
                    iBandBegin = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[iBand];
                    iBandWidth = gs_a6_stBands[m_uiSampleRate].m_a14_iShort[iBand + 1] - iBandBegin;
                    iBandBegin = (iBandBegin << 2) - iBandBegin;
                }
            }
            else
                iNextBand = gs_a6_stBands[m_uiSampleRate].m_a23_iLong[(++iBand) + 1];
        }
        if (p_stGranule->m_uiWindowSwitching && ((p_stGranule->m_uiBlockType == 2 && p_stGranule->m_uiMixedBlocks == 0) || (p_stGranule->m_uiBlockType == 2 && p_stGranule->m_uiMixedBlocks && j >= 36)))
        {
            unsigned int uiPower;

            iWindow = (iIndex - iBandBegin) / iBandWidth;
            uiPower = m_a2_stScales[uiChannel].m_a3a13_iShort[iWindow][iBand] << p_stGranule->m_uiScaleShift;
            uiPower += p_stGranule->m_a3_uiGains[iWindow] << 2;
            p_fSamples[j] *= gs_a64_fHalfPowers[uiPower];
        }
        else
        {
            int iPower = m_a2_stScales[uiChannel].m_a23_iLong[iBand];

            if (p_stGranule->m_uiPreFlag)
                iPower += gs_a22_iPreFlags[iBand];
            iPower = iPower << p_stGranule->m_uiScaleShift;
            p_fSamples[j] *= gs_a64_fHalfPowers[iPower];
        }
        iIndex++;
    }
    for (j = m_a2_iNbNonZero[uiChannel]; j < 576; j++)
        p_fSamples[j] = 0.0f;
}

void usnd::CUnknown00494F70::FUN_00496740(unsigned int uiPos, unsigned int uiType, unsigned int uiSample)
{
    if (uiPos == 0)
    {
        m_a2a576_fFactors[0][uiSample] = 1.0f;
        m_a2a576_fFactors[1][uiSample] = 1.0f;
    }
    else if (uiPos & 1)
    {
        m_a2a576_fFactors[0][uiSample] = gs_a2a32_fStereo[uiType][(uiPos + 1) >> 1];
        m_a2a576_fFactors[1][uiSample] = 1.0f;
    }
    else
    {
        m_a2a576_fFactors[0][uiSample] = 1.0f;
        m_a2a576_fFactors[1][uiSample] = gs_a2a32_fStereo[uiType][uiPos >> 1];
    }
}

void usnd::CUnknown00494F70::FUN_00497000(unsigned int uiChannel, unsigned int uiGranule)
{
    tdstMpegGranule *p_stGranule = &m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule];
    int iLimit;

    if (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiBlockType == 2 && !p_stGranule->m_uiMixedBlocks)
        return;
    if (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiMixedBlocks && p_stGranule->m_uiBlockType == 2)
        iLimit = 18;
    else
        iLimit = 558;
    for (int i = 0; i < iLimit; i += 18)
    {
        for (int j = 0; j < 8; j++)
        {
            int iPos1 = i + 17 - j;
            int iPos2 = i + 18 + j;
            float fUp = m_a576_fOut[iPos1];
            float fDown = m_a576_fOut[iPos2];

            m_a576_fOut[iPos1] = (float)(fUp * gs_a8_fCs[j]) - (float)(fDown * gs_a8_fCa[j]);
            m_a576_fOut[iPos2] = (float)(fDown * gs_a8_fCs[j]) + (float)(fUp * gs_a8_fCa[j]);
        }
    }
}

void usnd::CUnknown00494F70::FUN_004970C0(unsigned int uiChannel, unsigned int uiGranule)
{
    float a36_fRaw[36];
    unsigned int uiBlockType;
    tdstMpegGranule *p_stGranule = &m_p_stSideInfo->m_a2_stChannels[uiChannel].m_a2_stGranules[uiGranule];

    for (int i = 0; i < 576; i += 18)
    {
        float *p_fOut;
        float *p_fPrevious = m_a2a576_fPrevious[uiChannel] + i;

        uiBlockType = (p_stGranule->m_uiWindowSwitching && p_stGranule->m_uiMixedBlocks && i < 36) ? 0 : p_stGranule->m_uiBlockType;
        p_fOut = m_a576_fOut + i;
        FUN_0049AA50(p_fOut, a36_fRaw, uiBlockType);
        p_fOut[0] = a36_fRaw[0] + p_fPrevious[0];
        p_fPrevious[0] = a36_fRaw[18];
        p_fOut[1] = a36_fRaw[1] + p_fPrevious[1];
        p_fPrevious[1] = a36_fRaw[19];
        p_fOut[2] = a36_fRaw[2] + p_fPrevious[2];
        p_fPrevious[2] = a36_fRaw[20];
        p_fOut[3] = a36_fRaw[3] + p_fPrevious[3];
        p_fPrevious[3] = a36_fRaw[21];
        p_fOut[4] = a36_fRaw[4] + p_fPrevious[4];
        p_fPrevious[4] = a36_fRaw[22];
        p_fOut[5] = a36_fRaw[5] + p_fPrevious[5];
        p_fPrevious[5] = a36_fRaw[23];
        p_fOut[6] = a36_fRaw[6] + p_fPrevious[6];
        p_fPrevious[6] = a36_fRaw[24];
        p_fOut[7] = a36_fRaw[7] + p_fPrevious[7];
        p_fPrevious[7] = a36_fRaw[25];
        p_fOut[8] = a36_fRaw[8] + p_fPrevious[8];
        p_fPrevious[8] = a36_fRaw[26];
        p_fOut[9] = a36_fRaw[9] + p_fPrevious[9];
        p_fPrevious[9] = a36_fRaw[27];
        p_fOut[10] = a36_fRaw[10] + p_fPrevious[10];
        p_fPrevious[10] = a36_fRaw[28];
        p_fOut[11] = a36_fRaw[11] + p_fPrevious[11];
        p_fPrevious[11] = a36_fRaw[29];
        p_fOut[12] = a36_fRaw[12] + p_fPrevious[12];
        p_fPrevious[12] = a36_fRaw[30];
        p_fOut[13] = a36_fRaw[13] + p_fPrevious[13];
        p_fPrevious[13] = a36_fRaw[31];
        p_fOut[14] = a36_fRaw[14] + p_fPrevious[14];
        p_fPrevious[14] = a36_fRaw[32];
        p_fOut[15] = a36_fRaw[15] + p_fPrevious[15];
        p_fPrevious[15] = a36_fRaw[33];
        p_fOut[16] = a36_fRaw[16] + p_fPrevious[16];
        p_fPrevious[16] = a36_fRaw[34];
        p_fOut[17] = a36_fRaw[17] + p_fPrevious[17];
        p_fPrevious[17] = a36_fRaw[35];
    }
}

void usnd::CUnknown00494F70::FUN_004972B0(void)
{
    for (unsigned int i = 0; i < 18; i++)
    {
        for (unsigned int j = 0; j < 18; j += 3)
        {
            m_a2a32a18_fStereo[0][i][j] = (m_a2a32a18_fStereo[0][i][j] + m_a2a32a18_fStereo[1][i][j]) * 0.5f;
            m_a2a32a18_fStereo[0][i][j + 1] = (m_a2a32a18_fStereo[0][i][j + 1] + m_a2a32a18_fStereo[1][i][j + 1]) * 0.5f;
            m_a2a32a18_fStereo[0][i][j + 2] = (m_a2a32a18_fStereo[0][i][j + 2] + m_a2a32a18_fStereo[1][i][j + 2]) * 0.5f;
        }
    }
}

void usnd::CUnknown00494F70::FUN_00497300(void)
{
    unsigned int uiNbSlots = m_poHeader->f_uiGetNbSlots();
    unsigned int uiRest;
    unsigned int uiGranule;
    unsigned int uiChannel;
    int iSample;
    int iSubBand;
    int iPos;
    int iEnd;
    int iDiscard;
    unsigned int i;

    FUN_00495110();
    for (i = 0; i < uiNbSlots; i++)
        m_oReserve.FUN_0049A7B0(m_poStream->FUN_004994A0(8));
    iEnd = m_oReserve.f_uiGetNbBitsRead() >> 3;
    if ((uiRest = m_oReserve.f_uiGetNbBitsRead() & 7) != 0)
    {
        m_oReserve.FUN_0049A6F0(8 - uiRest);
        iEnd++;
    }
    iDiscard = m_uiFrameStart - iEnd - m_p_stSideInfo->m_uiDataBegin;
    m_uiFrameStart += uiNbSlots;
    if (iDiscard < 0)
        return;
    if (iEnd > 4096)
    {
        m_uiFrameStart -= 4096;
        m_oReserve.FUN_0049A800(4096);
    }
    for (; iDiscard > 0; iDiscard--)
        m_oReserve.FUN_0049A6F0(8);
    for (uiGranule = 0; uiGranule < m_uiNbGranules; uiGranule++)
    {
        for (uiChannel = 0; uiChannel < m_uiNbChannels; uiChannel++)
        {
            m_uiScalesStart = m_oReserve.f_uiGetNbBitsRead();
            if (m_poHeader->f_uiGetVersion() == 1)
                FUN_00495730(uiChannel, uiGranule);
            else
                FUN_00495FC0(uiChannel, uiGranule);
            FUN_00496100(uiChannel, uiGranule);
            FUN_00496330((float *)m_a2a32a18_fSamples[uiChannel], uiChannel, uiGranule);
        }
        FUN_004967C0(uiGranule);
        if (m_iChannels == 3 && m_uiNbChannels > 1)
            FUN_004972B0();
        for (uiChannel = m_uiFirstChannel; uiChannel <= m_uiLastChannel; uiChannel++)
        {
            FUN_004965E0((float *)m_a2a32a18_fStereo[uiChannel], uiChannel, uiGranule);
            FUN_00497000(uiChannel, uiGranule);
            FUN_004970C0(uiChannel, uiGranule);
            for (iPos = 18; iPos < 576; iPos += 36)
                for (iSample = 1; iSample < 18; iSample += 2)
                    m_a576_fOut[iPos + iSample] = -m_a576_fOut[iPos + iSample];
            if (uiChannel == 0 || m_iChannels == MPEG_C_Right)
            {
                for (iSample = 0; iSample < 18; iSample++)
                {
                    iSubBand = 0;
                    for (iPos = 0; iPos < 576; iPos += 18)
                    {
                        m_poFilter1->f_vInputSample(m_a576_fOut[iPos + iSample], iSubBand);
                        iSubBand++;
                    }
                    m_poFilter1->FUN_00499280(m_poBuffer);
                }
            }
            else
            {
                for (iSample = 0; iSample < 18; iSample++)
                {
                    iSubBand = 0;
                    for (iPos = 0; iPos < 576; iPos += 18)
                    {
                        m_poFilter2->f_vInputSample(m_a576_fOut[iPos + iSample], iSubBand);
                        iSubBand++;
                    }
                    m_poFilter2->FUN_00499280(m_poBuffer);
                }
            }
        }
    }
    m_poBuffer->FUN_0056FD50(1);
}
