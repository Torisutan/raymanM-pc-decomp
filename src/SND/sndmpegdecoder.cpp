#include "SND/sndmpeg.hpp"

using namespace usnd;

void usnd::FUN_0048F5F0(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    for (unsigned int i = 0; i < uiNb; i++)
    {
        if (p_fSource[i] > 1.0f)
            p_wDest[i] = 32767;
        else if (p_fSource[i] < -1.0f)
            p_wDest[i] = -32767;
        else
            p_wDest[i] = (short)(p_fSource[i] * 32767.0f);
    }
}

void usnd::FUN_0048F660(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    for (unsigned int i = 0; i < uiNb; i++)
    {
        float fLeft = p_fSource[2 * i] * 16384.0f;
        float fRight = p_fSource[2 * i + 1] * 16384.0f;

        p_wDest[i] = (short)(fLeft + fRight);
    }
}

usnd::CUnknown0048F6A0::CUnknown0048F6A0(void)
{
    m_bOpen = false;
    m_iUnknown4 = 0;
    m_poFilter1 = NULL;
    m_poFilter2 = NULL;
    m_poBuffer = NULL;
    m_poLayer3 = NULL;
    m_poStream = NULL;
    m_poHeader = NULL;
    m_bEnd = false;
    m_poArgs = &m_oArgs;
}

usnd::CUnknown0048F6A0::~CUnknown0048F6A0()
{
}

bool usnd::CUnknown0048F6A0::FUN_0048F750(CUnknown00487330 *po_Reader, unsigned int uiUnknown)
{
    m_bOpen = true;
    m_bEnd = false;
    m_poStream = new CUnknown004992E0(po_Reader, uiUnknown);
    m_poHeader = new CUnknown00494C30;
    if (!m_poHeader->FUN_00494C60(m_poStream, &m_poCrc))
        return false;
    m_poCrc = NULL;
    m_iChannels = MPEG_C_Both;
    m_bEnd = false;
    m_uiLayer = m_poHeader->f_uiGetLayer();
    m_iMode = m_poHeader->f_iGetMode();
    if (m_iMode == MPEG_C_SingleChannel)
        m_iChannels = MPEG_C_Left;
    m_poFilter1 = new CUnknown00497730(0, 32768.0f);
    if (m_iMode != MPEG_C_SingleChannel && m_iChannels == MPEG_C_Both)
        m_poFilter2 = new CUnknown00497730(1, 32768.0f);
    m_poArgs->m_poHeader = m_poHeader;
    m_poArgs->m_iChannels = m_iChannels;
    m_poBuffer = FUN_00497680(m_poArgs);
    if (!m_poBuffer)
    {
        delete m_poFilter1;
        delete m_poFilter2;
        return false;
    }
    if (m_uiLayer == 3)
        m_poLayer3 = new CUnknown00494F70(m_poStream, m_poHeader, m_poFilter1, m_poFilter2, m_poBuffer, m_iChannels);
    return true;
}

unsigned int usnd::CUnknown0048F6A0::FUN_0048F950(void *pv_Data, unsigned int uiNbChannels)
{
    CUnknown0058835C *ap_oSubBands[32];
    bool bReadReady = false;
    bool bWriteReady = false;
    unsigned int uiNbSubBands;
    unsigned int i;
    unsigned int uiSize;
    unsigned int uiNbSamples;
    float *p_fSamples;

    if (m_bEnd)
        return 0;
    if (m_poHeader->f_uiGetLayer() != m_uiLayer)
    {
        if (m_poHeader->f_uiGetLayer() == 3)
            m_poLayer3 = new CUnknown00494F70(m_poStream, m_poHeader, m_poFilter1, m_poFilter2, m_poBuffer, m_iChannels);
        else if (m_uiLayer == 3)
        {
            delete m_poLayer3;
            m_poLayer3 = NULL;
        }
        m_uiLayer = m_poHeader->f_uiGetLayer();
    }
    if (m_uiLayer != 3)
    {
        uiNbSubBands = m_poHeader->f_uiGetNbSubBands();
        m_iMode = m_poHeader->f_iGetMode();
        if (m_uiLayer == 1)
        {
            if (m_iMode == MPEG_C_SingleChannel)
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new CUnknown0049A050(i);
            }
            else if (m_iMode == MPEG_C_JointStereo)
            {
                for (i = 0; i < m_poHeader->f_uiGetStereoBound(); i++)
                    ap_oSubBands[i] = new CUnknown0049A290(i);
                for (; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new CUnknown0049A180(i);
            }
            else
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new CUnknown0049A290(i);
            }
        }
        else
        {
            if (m_iMode == MPEG_C_SingleChannel)
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new CUnknown00499590(i);
            }
            else if (m_iMode == MPEG_C_JointStereo)
            {
                for (i = 0; i < m_poHeader->f_uiGetStereoBound(); i++)
                    ap_oSubBands[i] = new CUnknown00499CF0(i);
                for (; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new CUnknown00499A90(i);
            }
            else
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new CUnknown00499CF0(i);
            }
        }
        for (i = 0; i < uiNbSubBands; i++)
            ap_oSubBands[i]->fv_vReadAllocation(m_poStream, m_poHeader, m_poCrc);
        if (m_uiLayer == 2)
        {
            for (i = 0; i < uiNbSubBands; i++)
                ((CUnknown00499590 *)ap_oSubBands[i])->fv_vReadScaleSelection(m_poStream, m_poCrc);
        }
        if (!m_poCrc || m_poHeader->f_bCheckSumOk())
        {
            for (i = 0; i < uiNbSubBands; i++)
                ap_oSubBands[i]->fv_vReadScale(m_poStream, m_poHeader);
            do
            {
                for (i = 0; i < uiNbSubBands; i++)
                    bReadReady = ap_oSubBands[i]->fv_bReadSample(m_poStream);
                do
                {
                    for (i = 0; i < uiNbSubBands; i++)
                        bWriteReady = ap_oSubBands[i]->fv_bPutSample(m_iChannels, m_poFilter1, m_poFilter2);
                    m_poFilter1->FUN_00499280(m_poBuffer);
                    if (m_iChannels == MPEG_C_Both && m_iMode != MPEG_C_SingleChannel)
                        m_poFilter2->FUN_00499280(m_poBuffer);
                } while (!bWriteReady);
            } while (!bReadReady);
            m_poBuffer->FUN_0056FD50(1);
        }
        for (i = 0; i < uiNbSubBands; i++)
            delete ap_oSubBands[i];
    }
    else
        m_poLayer3->FUN_00497300();
    if (!m_poHeader->FUN_00494C60(m_poStream, &m_poCrc))
        m_bEnd = true;
    p_fSamples = m_poBuffer->FUN_00497630(&uiSize);
    switch (m_poHeader->f_iGetMode())
    {
    case MPEG_C_Stereo:
    case MPEG_C_JointStereo:
    case MPEG_C_DualChannel:
        uiNbSamples = uiSize / 8;
        switch (uiNbChannels)
        {
        case 1:
            FUN_0048F660((short *)pv_Data, p_fSamples, uiNbSamples);
            break;
        case 2:
            FUN_0048F5F0((short *)pv_Data, p_fSamples, uiNbSamples * 2);
            break;
        }
        break;
    case MPEG_C_SingleChannel:
        uiNbSamples = uiSize / 4;
        switch (uiNbChannels)
        {
        case 1:
            FUN_0048F5F0((short *)pv_Data, p_fSamples, uiNbSamples);
            break;
        case 2:
            FUN_0048F660((short *)pv_Data, p_fSamples, uiNbSamples);
            break;
        }
        break;
    }
    return uiNbSamples;
}

void usnd::CUnknown0048F6A0::FUN_0048FEA0(void)
{
    delete m_poBuffer;
    delete m_poFilter1;
    delete m_poFilter2;
    delete m_poLayer3;
    if (m_bOpen)
    {
        delete m_poStream;
        m_poStream = NULL;
        delete m_poHeader;
        m_poHeader = NULL;
    }
}
