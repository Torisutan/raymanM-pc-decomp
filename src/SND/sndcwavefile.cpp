#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0047F2E0 */
usnd::CWaveFile::CWaveFile(void)
{
}

/* 0x0047F320 */
usnd::CWaveFile::~CWaveFile()
{
    fv_vUnknown10();
}

void usnd::CWaveFile::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CEdiWaveFile::fv_vWriteToFlow(ro_Flow);
}

void usnd::CWaveFile::fv_vUnknown10(void)
{
    if (m_pvData)
    {
        usnd_free(m_pvData);
        m_pvData = NULL;
    }
}

bool usnd::CWaveFile::fv_bUnknownC(CSrcFlow &ro_Flow)
{
    bool bOk = false;

    m_pvData = usnd_malloc(m_uiSize);

    unsigned int uiPos = ro_Flow.fv_uiGetPos();

    ro_Flow.fv_uiSetPos(m_uiDataPos, CFlow::E_Begin);
    if (ro_Flow.fv_uiRead(m_pvData, m_uiSize, 1) == 1)
        bOk = true;
    ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);
    return bOk;
}

bool usnd::CWaveFile::fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad)
{
    bool bOk = CEdiWaveFile::fv_bReadFromFlow(ro_Flow, bLoad);

    if (bLoad)
        bOk = bOk && fv_bUnknownC(ro_Flow);
    return bOk;
}
