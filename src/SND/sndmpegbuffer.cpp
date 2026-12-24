#include "SND/sndmpeg.hpp"

using namespace usnd;

usnd::CUnknown004975B0::CUnknown004975B0(unsigned int uiNbChannels, CUnknown0048F6F0 *po_Args)
{
    m_uiNbChannels = uiNbChannels;
    m_uiSize = m_uiNbChannels * 4608;
    if (po_Args->m_poHeader->m_uiVersion == 0)
        m_uiSize /= 2;
    if (po_Args->m_poHeader->m_uiLayer == 1)
        m_uiSize /= 3;
    m_p_fBuffer = new float[m_uiSize * 3];
    for (unsigned int i = 0; i < m_uiNbChannels; i++)
        m_a2_uiPos[i] = i << 2;
}

float *usnd::CUnknown004975B0::FUN_00497630(unsigned int *p_uiSize)
{
    *p_uiSize = m_a2_uiPos[m_uiNbChannels - 1] - ((m_uiNbChannels - 1) << 2);
    for (unsigned int i = 0; i < m_uiNbChannels; i++)
        m_a2_uiPos[i] = i << 2;
    return m_p_fBuffer;
}

usnd::CUnknown004975B0::~CUnknown004975B0()
{
    delete m_p_fBuffer;
}

CUnknown004975B0 *usnd::FUN_00497680(CUnknown0048F6F0 *po_Args)
{
    int iMode = po_Args->m_poHeader->m_iMode;
    int iChannels = po_Args->m_iChannels;

    if (iMode == MPEG_C_SingleChannel || iChannels != MPEG_C_Both)
        return new CUnknown004975B0(1, po_Args);
    else
        return new CUnknown004975B0(2, po_Args);
}
