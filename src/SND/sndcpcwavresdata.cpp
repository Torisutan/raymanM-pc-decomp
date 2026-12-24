#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CPCWavResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0046F9C0 */
const CClassInfo &usnd::CPCWavResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CPCWavResData", &CWavResData::fs_roGetPrivateClassInfo(), sizeof(CPCWavResData), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x0046FAC0 */
CRTTIClass *usnd::CPCWavResData::fs_poCreateObj(void)
{
    return new CPCWavResData;
}

/* 0x0046FB20 */
usnd::CPCWavResData::CPCWavResData(void) : m_iUnknown50(0), m_poUnknown54(NULL)
{
}

/* 0x0046FB40 */
const CClassInfo &usnd::CPCWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0046FB70 */
usnd::CPCWavResData::~CPCWavResData()
{
    FUN_0046FF90();
    if (!(CUUID::ms_NULL == m_oWaveFile.f_roGetId()))
    {
        delete (CWaveFileIdObj *)m_oWaveFile;
        m_oWaveFile = NULL;
    }
}

/* 0x0046FC30 */
CResObj *usnd::CPCWavResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj;
    CWaveFileIdObj *po_File = m_oWaveFile;

    if (!po_File)
        po_Obj = new CUnknown0047D610(*this);
    else if (!po_File->m_bUnknown15)
    {
        if (!m_poUnknown54)
            FUN_0046FD30();
        m_iUnknown50++;
        po_Obj = new CUnknown0047D480(*this);
    }
    else
        po_Obj = new CPCStreamWavResObj(*this);
    if (DAT_006271E4)
        DAT_006271E4->fv_vUnknown0(*this, po_Obj);
    return po_Obj;
}

void usnd::CPCWavResData::FUN_0046FD20(CResObj *po_Obj)
{
    m_iUnknown50--;
}

void usnd::CPCWavResData::FUN_0046FD30(void)
{
    CPCWaveFileIdObj *po_File = (CPCWaveFileIdObj *)(CWaveFileIdObj *)m_oWaveFile;

    CUnknown0047DA30 *po_Shared = po_File->m_poUnknown40;

    if (po_Shared)
    {
        m_poUnknown54 = po_Shared;
        if (m_bUnknown2C)
            po_Shared->FUN_0047E610();
        po_File->m_poUnknown40 = NULL;
        return;
    }

    CEdiWaveFile *po_Edi = ((CWaveFileIdObj *)m_oWaveFile)->f_poGetEdiWaveFile();
    const WAVEFORMATEX *p_stFormat = po_Edi->m_p_stFormat;
    CUnknown0047E660 o_Flow(po_Edi->m_pvData, po_Edi->m_uiSize);
    sUnknown0047DA30 st_Format(sUnknown0047DA30::ms_iUnknown00583F74, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);

    if (p_stFormat->wFormatTag == sUnknown0047DA30::ms_iUnknown00583F74)
    {
        unsigned int uiNbSamples = po_Edi->m_uiSize / st_Format.m_uwNbBlockBytes;
        CUnknown0047D990 o_Source(&o_Flow);
        CUnknown0047DA30 *po_Sample = new CUnknown0047DA30(uiNbSamples, st_Format);

        if (m_bUnknown2C)
            po_Sample->FUN_0047E610();
        po_Sample->fv_vUnknown0(&o_Source, 0, 0);
        po_Sample->fv_bUnknown48();
        m_poUnknown54 = po_Sample;
    }
    else if (p_stFormat->wFormatTag == sUnknown0047DA30::ms_iUnknown00583F88)
    {
        const tdstMpegInfo *p_stInfo = po_Edi->m_p_stMpegInfo;
        unsigned int uiNbSamples = p_stInfo->m_uiNbSamples;
        CUnknown0047D660 o_Source(&o_Flow, st_Format, uiNbSamples, p_stInfo->m_uiOffset);
        CUnknown0047DA30 *po_Sample = new CUnknown0047DA30(uiNbSamples, st_Format);

        if (m_bUnknown2C)
            po_Sample->FUN_0047E610();
        po_Sample->fv_vUnknown0(&o_Source, 0, 0);
        po_Sample->fv_bUnknown48();
        m_poUnknown54 = po_Sample;
    }
}

void usnd::CPCWavResData::FUN_0046FF90(void)
{
    if (m_poUnknown54)
    {
        delete m_poUnknown54;
        m_poUnknown54 = NULL;
    }
}

/* 0x0046FFB0 */
void usnd::CPCWavResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWavResData::fv_vReadFromFlow(ro_Flow);
    if (!CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        m_oWaveFile.f_vSetId(m_oWaveFileId);
}

/* 0x00470050 */
void usnd::CPCWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWavResData::fv_vWriteToFlow(ro_Flow);
}
