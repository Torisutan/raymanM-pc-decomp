#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CPCWaveFileIdObj::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00470080 */
const CClassInfo &usnd::CPCWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CPCWaveFileIdObj", &CWaveFileIdObj::fs_roGetPrivateClassInfo(), sizeof(CPCWaveFileIdObj), 1, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00470180 */
CRTTIClass *usnd::CPCWaveFileIdObj::fs_poCreateObj(void)
{
    return new CPCWaveFileIdObj;
}

/* 0x004701E0 */
usnd::CPCWaveFileIdObj::CPCWaveFileIdObj(void) : m_poUnknown40(NULL)
{
    m_poEdiWaveFile = new CWaveFile;
}

/* 0x00470250 */
const CClassInfo &usnd::CPCWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x00470280 */
usnd::CPCWaveFileIdObj::~CPCWaveFileIdObj()
{
    if (m_poUnknown40)
    {
        delete m_poUnknown40;
        m_poUnknown40 = NULL;
    }
}

/* 0x004702E0 */
void usnd::CPCWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vReadFromFlow(ro_Flow);
    if (!m_bUnknown15 && !CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
    {
        CEdiWaveFile *po_Edi = f_poGetEdiWaveFile();
        const WAVEFORMATEX *p_stFormat = po_Edi->m_p_stFormat;
        CUnknown0047E660 o_Flow(po_Edi->m_pvData, po_Edi->m_uiSize);
        sUnknown0047DA30 st_Format(sUnknown0047DA30::ms_iUnknown00583F74, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
        CUnknown00584770 *po_Source = NULL;
        CUnknown0047DA30 *po_Sample = NULL;

        if (p_stFormat->wFormatTag == sUnknown0047DA30::ms_iUnknown00583F74)
        {
            unsigned int uiNbSamples = po_Edi->m_uiSize / st_Format.m_uwNbBlockBytes;

            po_Source = new CUnknown0047D990(&o_Flow);
            po_Sample = new CUnknown0047DA30(uiNbSamples, st_Format);
        }
        else if (p_stFormat->wFormatTag == sUnknown0047DA30::ms_iUnknown00583F88)
        {
            unsigned int uiNbSamples = po_Edi->m_p_stMpegInfo->m_uiNbSamples;

            po_Source = new CUnknown0047D660(&o_Flow, st_Format, uiNbSamples, po_Edi->m_p_stMpegInfo->m_uiOffset);
            po_Sample = new CUnknown0047DA30(uiNbSamples, st_Format);
        }
        po_Sample->fv_vUnknown0(po_Source, 0, 0);
        po_Sample->fv_bUnknown48();
        m_poUnknown40 = po_Sample;
        delete po_Source;
    }
}

/* 0x004704D0 */
void usnd::CPCWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vWriteToFlow(ro_Flow);
}
