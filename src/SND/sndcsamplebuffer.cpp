#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown004875D0::CUnknown004875D0(const sUnknown0047DA30 &ro_Format, unsigned int uiNbSamples, unsigned int uiNbBlocks)
    : m_uiUnknown8(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_uiNbBlocks(uiNbBlocks), m_p_ucBuffer(NULL), m_p_ucEnd(NULL), m_p_ucRead(NULL),
      m_p_ucWrite(NULL), m_uiNbBytes(0), m_bEnd(false), m_oFormat(ro_Format), m_poSource(NULL)
{
    unsigned int uiSize = m_oFormat.m_uwNbBlockBytes * uiNbSamples * uiNbBlocks;

    m_p_ucBuffer = (unsigned char *)usnd_malloc(uiSize);
    m_p_ucEnd = m_p_ucBuffer + uiSize;
    m_p_ucRead = m_p_ucBuffer;
    m_p_ucWrite = m_p_ucBuffer;
}

usnd::CUnknown004875D0::~CUnknown004875D0()
{
    usnd_free(m_p_ucBuffer);
}

void usnd::CUnknown004875D0::FUN_00487690(sUnknown0047D810 &ro_Data, unsigned int uiSize)
{
    unsigned int uiRest = m_p_ucEnd - m_p_ucRead;

    if (uiRest > uiSize)
    {
        FUN_00468070(ro_Data.f_pvGetData(), m_p_ucRead, uiSize);
        m_p_ucRead += uiSize;
        m_uiNbBytes -= uiSize;
    }
    else
    {
        FUN_00468070(ro_Data.f_pvGetData(), m_p_ucRead, uiRest);
        FUN_00468070((unsigned char *)ro_Data.f_pvGetData() + uiRest, m_p_ucBuffer, uiSize - uiRest);
        m_p_ucRead = m_p_ucBuffer + (uiSize - uiRest);
        m_uiNbBytes -= uiSize;
    }
}

bool usnd::CUnknown004875D0::FUN_00487710(void)
{
    int iEnd = 0;
    sUnknown0047D810 st_Data;

    st_Data.m_pvData = m_p_ucWrite;
    st_Data.m_uiNbSamples = m_uiNbSamples;
    st_Data.m_p_stFormat = &m_oFormat;
    m_poSource->fv_vGetData(st_Data, m_uiUnknown8, &iEnd);
    m_uiNbBytes += st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiUnknownGetNbSamples();
    m_p_ucWrite += st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiUnknownGetNbSamples();
    if (m_p_ucWrite == m_p_ucEnd)
        m_p_ucWrite = m_p_ucBuffer;
    return iEnd == 1;
}

void usnd::CUnknown004875D0::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown8 = uiUnknown;
}

void usnd::CUnknown004875D0::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiSize = ro_Data.f_roGetFormat().m_uwNbBlockBytes * ro_Data.f_uiUnknownGetNbSamples();

    while (!m_bEnd && m_uiNbBytes < (m_uiNbBlocks - 1) * m_oFormat.m_uwNbBlockBytes * m_uiNbSamples)
        m_bEnd = FUN_00487710();
    if (m_uiNbBytes >= uiSize)
    {
        FUN_00487690(ro_Data, uiSize);
        if (pi_End)
            *pi_End = 0;
    }
    else
    {
        ro_Data.m_uiNbSamples = m_uiNbBytes / m_oFormat.m_uwNbBlockBytes;
        FUN_00487690(ro_Data, m_uiNbBytes);
        if (pi_End)
            *pi_End = m_bEnd ? 1 : 0;
    }
}
