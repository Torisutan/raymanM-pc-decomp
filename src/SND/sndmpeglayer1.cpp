#include "SND/sndmpeg.hpp"

using namespace usnd;

static const float gs_a15_fFactors[15] =
{
    0.0f, 0.6666667f, 0.2857143f, 0.13333334f, 0.06451613f, 0.031746034f,
    0.015748031f, 0.007843138f, 0.0039138943f, 0.0019550342f, 0.0009770396f, 0.0004884005f,
    0.00024417043f, 0.00012207776f, 6.103702e-05f
};
static const float gs_a15_fOffsets[15] =
{
    0.0f, -0.6666667f, -0.85714287f, -0.93333334f, -0.9677419f, -0.984127f,
    -0.992126f, -0.99607843f, -0.99804306f, -0.9990225f, -0.9995115f, -0.9997558f,
    -0.9998779f, -0.99993896f, -0.9999695f
};

usnd::CUnknown0049A050::CUnknown0049A050(unsigned int uiSubBand)
{
    m_uiSubBand = uiSubBand;
    m_uiSample = 0;
}

void usnd::CUnknown0049A050::fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc)
{
    m_uiAllocation = po_Stream->FUN_004994A0(4);
    if (po_Crc)
        po_Crc->FUN_0049A610(m_uiAllocation, 4);
    if (m_uiAllocation)
    {
        m_uiNbBits = m_uiAllocation + 1;
        m_fFactor = gs_a15_fFactors[m_uiAllocation];
        m_fOffset = gs_a15_fOffsets[m_uiAllocation];
    }
}

void usnd::CUnknown0049A050::fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header)
{
    if (m_uiAllocation)
        m_fScale = g_a64_fMpegScales[po_Stream->FUN_004994A0(6)];
}

bool usnd::CUnknown0049A050::fv_bReadSample(CUnknown004992E0 *po_Stream)
{
    if (m_uiAllocation)
        m_fSample = (float)po_Stream->FUN_004994A0(m_uiNbBits);
    if (++m_uiSample == 12)
    {
        m_uiSample = 0;
        return true;
    }
    return false;
}

bool usnd::CUnknown0049A050::fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2)
{
    if (m_uiAllocation && iChannels != MPEG_C_Right)
    {
        float fSample = (m_fSample * m_fFactor + m_fOffset) * m_fScale;

        po_Filter1->f_vInputSample(fSample, m_uiSubBand);
    }
    return true;
}

usnd::CUnknown0049A180::CUnknown0049A180(unsigned int uiSubBand) : CUnknown0049A050(uiSubBand)
{
}

void usnd::CUnknown0049A180::fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc)
{
    CUnknown0049A050::fv_vReadAllocation(po_Stream, po_Header, po_Crc);
}

void usnd::CUnknown0049A180::fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header)
{
    if (m_uiAllocation)
    {
        m_fScale = g_a64_fMpegScales[po_Stream->FUN_004994A0(6)];
        m_fScale2 = g_a64_fMpegScales[po_Stream->FUN_004994A0(6)];
    }
}

bool usnd::CUnknown0049A180::fv_bReadSample(CUnknown004992E0 *po_Stream)
{
    return CUnknown0049A050::fv_bReadSample(po_Stream);
}

bool usnd::CUnknown0049A180::fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2)
{
    if (m_uiAllocation)
    {
        m_fSample = m_fSample * m_fFactor + m_fOffset;
        if (iChannels == MPEG_C_Both)
        {
            float fSample1 = m_fSample * m_fScale;
            float fSample2 = m_fSample * m_fScale2;

            po_Filter1->f_vInputSample(fSample1, m_uiSubBand);
            po_Filter2->f_vInputSample(fSample2, m_uiSubBand);
        }
        else if (iChannels == MPEG_C_Left)
        {
            float fSample1 = m_fSample * m_fScale;

            po_Filter1->f_vInputSample(fSample1, m_uiSubBand);
        }
        else
        {
            float fSample2 = m_fSample * m_fScale2;

            po_Filter1->f_vInputSample(fSample2, m_uiSubBand);
        }
    }
    return true;
}

usnd::CUnknown0049A290::CUnknown0049A290(unsigned int uiSubBand) : CUnknown0049A050(uiSubBand)
{
}

void usnd::CUnknown0049A290::fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc)
{
    m_uiAllocation = po_Stream->FUN_004994A0(4);
    m_uiAllocation2 = po_Stream->FUN_004994A0(4);
    if (po_Crc)
    {
        po_Crc->FUN_0049A610(m_uiAllocation, 4);
        po_Crc->FUN_0049A610(m_uiAllocation2, 4);
    }
    if (m_uiAllocation)
    {
        m_uiNbBits = m_uiAllocation + 1;
        m_fFactor = gs_a15_fFactors[m_uiAllocation];
        m_fOffset = gs_a15_fOffsets[m_uiAllocation];
    }
    if (m_uiAllocation2)
    {
        m_uiNbBits2 = m_uiAllocation2 + 1;
        m_fFactor2 = gs_a15_fFactors[m_uiAllocation2];
        m_fOffset2 = gs_a15_fOffsets[m_uiAllocation2];
    }
}

void usnd::CUnknown0049A290::fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header)
{
    if (m_uiAllocation)
        m_fScale = g_a64_fMpegScales[po_Stream->FUN_004994A0(6)];
    if (m_uiAllocation2)
        m_fScale2 = g_a64_fMpegScales[po_Stream->FUN_004994A0(6)];
}

bool usnd::CUnknown0049A290::fv_bReadSample(CUnknown004992E0 *po_Stream)
{
    bool bResult = CUnknown0049A050::fv_bReadSample(po_Stream);

    if (m_uiAllocation2)
        m_fSample2 = (float)po_Stream->FUN_004994A0(m_uiNbBits2);
    return bResult;
}

bool usnd::CUnknown0049A290::fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2)
{
    CUnknown0049A050::fv_bPutSample(iChannels, po_Filter1, po_Filter2);
    if (m_uiAllocation2 && iChannels != MPEG_C_Left)
    {
        float fSample2 = (m_fSample2 * m_fFactor2 + m_fOffset2) * m_fScale2;

        if (iChannels == MPEG_C_Both)
            po_Filter2->f_vInputSample(fSample2, m_uiSubBand);
        else
            po_Filter1->f_vInputSample(fSample2, m_uiSubBand);
    }
    return true;
}
