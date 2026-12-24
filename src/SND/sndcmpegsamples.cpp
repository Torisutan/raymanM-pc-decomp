#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown004872E0::CUnknown004872E0(CSrcFlow *po_Flow)
{
    m_poFlow = po_Flow;
}

unsigned int usnd::CUnknown004872E0::fv_uiRead(void *pv_Data, unsigned int uiSize)
{
    return m_poFlow->fv_uiRead(pv_Data, 1, uiSize) ? uiSize : 0;
}

usnd::CUnknown00487370::CUnknown00487370(CSrcFlow *po_Flow, const sUnknown0047DA30 &ro_Format, unsigned int uiNbSamples)
    : m_poDecoder(NULL), m_poReader(NULL), m_uiNbSamples(uiNbSamples), m_uiPos(0)
{
    m_poDecoder = new CUnknown0048F6A0;
    m_poReader = new CUnknown004872E0(po_Flow);
    if (!m_poDecoder->FUN_0048F750(m_poReader, uiNbSamples))
    {
        delete m_poDecoder;
        m_poDecoder = NULL;
    }
}

usnd::CUnknown00487370::~CUnknown00487370()
{
    delete m_poReader;
    if (m_poDecoder)
    {
        m_poDecoder->FUN_0048FEA0();
        delete m_poDecoder;
    }
}
