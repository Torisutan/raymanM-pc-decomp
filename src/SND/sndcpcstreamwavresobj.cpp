#include "SND/sndcboolrefparam.hpp"
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0047C4A0 */
usnd::CPCStreamWavResObj::CPCStreamWavResObj(CPCWavResData &ro_ResData)
    : CUnknown00486020(ro_ResData), m_poSource(NULL), m_poNext(NULL), m_poEndTarget(NULL), m_poLoopTarget(NULL), m_poAllTarget(NULL),
      m_poNameTarget(NULL), m_iPos(-1)
{
    CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;
    CStdFileSrcFlow *po_Flow = new CStdFileSrcFlow;

    m_poFile = po_Flow;
    po_Flow->f_bOpen(po_File->m_oUnknown20.m_oText.c_str());

    unsigned int uiPos = po_File->f_poGetEdiWaveFile()->m_uiDataPos;

    if (!po_File->m_bUnknown14)
        uiPos += po_File->m_uiUnknown18;
    m_poFile->fv_uiSetPos(uiPos, CFlow::E_Begin);
    m_poFlow = new CConfinedSrcFlow(*m_poFile, po_File->f_poGetEdiWaveFile()->m_uiSize);

    CEdiWaveFile *po_Edi = po_File->f_poGetEdiWaveFile();

    if (po_Edi->m_p_stFormat->wFormatTag == sUnknown0047DA30::ms_iUnknown00583F74)
        m_poSource = new CUnknown0047D990(m_poFlow);
    else if (po_Edi->m_p_stFormat->wFormatTag == sUnknown0047DA30::ms_iUnknown00583F88)
    {
        const WAVEFORMATEX *p_stFormat = po_Edi->m_p_stFormat;
        sUnknown0047DA30 st_Format(sUnknown0047DA30::ms_iUnknown00583F74, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->wBitsPerSample / 8 * p_stFormat->nChannels);

        m_poSource = new CUnknown0047D660(m_poFlow, st_Format, po_Edi->m_p_stMpegInfo->m_uiNbSamples, po_Edi->m_p_stMpegInfo->m_uiOffset);
    }
}

usnd::CPCStreamWavResObj::~CPCStreamWavResObj()
{
    if (m_pvHandle)
    {
        m_poSample->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
    if (m_poEndTarget)
        m_poEndTarget->fv_vUnknown1(this, NULL);
    if (m_poSample)
    {
        delete m_poSample;
        m_poSample = NULL;
    }
    delete m_poFile;
    delete m_poSource;
    delete m_poFlow;
}

void usnd::CPCStreamWavResObj::FUN_0047C920(CPCStreamWavResObj *po_Other)
{
    m_poSample = po_Other->m_poSample;
    if (m_oMarkers.size() != 0)
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486740(m_oMarkers);

    unsigned int uiPos = m_poFlow->fv_uiGetPos();

    ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_004A6360(uiPos);

    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (!m_poLoopTarget && !ro_ResData.m_bUnknown2C)
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486720(NULL, NULL);
    else
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486720(this, NULL);
    if (m_iPos != -1)
    {
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_004A6360(m_iPos);
        m_iPos = -1;
    }
    m_pvHandle = po_Other->m_pvHandle;
    m_o2DParams = po_Other->m_o2DParams;
    ((CUnknown00486E80 *)m_poSample)->fv_vUnknown0(m_poSource, 0, 0);
}

void usnd::CPCStreamWavResObj::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    if (m_poNext)
    {
        m_oCritSect.f_vEnter();
        if (!m_pvHandle)
        {
            m_oCritSect.f_vLeave();
            return;
        }
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486880();
        m_poNext->FUN_0047C920(this);
        m_poSample = NULL;
        m_pvHandle = NULL;
        m_oCritSect.f_vLeave();
        if (m_poEndTarget)
        {
            m_poEndTarget->fv_vNotify(pv_Sender, pv_Param);
            m_poEndTarget = NULL;
        }
        return;
    }
    if (m_poLoopTarget)
        m_poLoopTarget->fv_vNotify(pv_Sender, pv_Param);
    if (((CPCWavResData &)f_roGetResData()).m_bUnknown2C)
    {
        m_poFlow->fv_uiSetPos(0, CFlow::E_Begin);

        CUnknown0046FD30 *po_Sample = m_poSample;

        if (po_Sample)
            ((CUnknown00486E80 *)po_Sample)->m_oMarkers.FUN_004A6360(m_poFlow->fv_uiGetPos());
    }
}

void usnd::CPCStreamWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    m_oCritSect.f_vEnter();
    switch (uiCmd)
    {
    case 0:
        fv_vPlay();
        break;
    case 1:
        if (m_poEndTarget)
        {
            m_poEndTarget->fv_vUnknown1(this, NULL);
            m_poEndTarget = NULL;
        }
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    case 4:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(fv_bIsPlaying());
        break;
    case 0x3E8:
        m_poNext = *(CPCStreamWavResObj **)pv_Param;
        break;
    case 0x3E9:
        if (m_poNext)
        {
            CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();
            CNotifTarget *po_Target = *(CNotifTarget **)pv_Param;

            if (m_poEndTarget)
                m_poEndTarget->fv_vUnknown1(this, NULL);
            m_poEndTarget = po_Target;
            if (m_poSample)
                ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486720(this, NULL);
            else
                m_poLoopTarget = this;
        }
        break;
    case 0x3EA:
    {
        CPCStreamWavResObj *po_Other = *(CPCStreamWavResObj **)pv_Param;
        CUnknown00486E80 *po_Stream = ((CUnknown00486E80 *)m_poSample);

        po_Stream->m_oMarkers.FUN_00486880();
        po_Stream->m_oMarkers2.FUN_00486880();
        po_Other->FUN_0047C920(this);
        m_poSample = NULL;
        m_pvHandle = NULL;
        break;
    }
    case 0x3EE:
    {
        CWaveFileIdObj *po_File = ((CPCWavResData &)f_roGetResData()).m_oWaveFile;
        const sstring *po_Name = ((tdstMarkerTarget *)pv_Param)->m_po_Name;
        CNotifTarget *po_Target = ((tdstMarkerTarget *)pv_Param)->m_poTarget;

        for (smultimap<unsigned int, sstring, less<unsigned int> >::iterator o_It = po_File->m_poEdiWaveFile->m_oMarkers.begin(); o_It != po_File->m_poEdiWaveFile->m_oMarkers.end(); ++o_It)
        {
            sstring &ro_Name = (*o_It).second;
            unsigned int uiPos = (*o_It).first;

            if (m_poSample && ro_Name == *po_Name)
                ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486590(uiPos, po_Target, &ro_Name);
            else if (ro_Name == *po_Name)
                m_oMarkers.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, &ro_Name)));
        }
        break;
    }
    case 0x3EF:
    {
        CEdiWaveFile *po_Edi = ((CWaveFileIdObj *)((CPCWavResData &)f_roGetResData()).m_oWaveFile)->m_poEdiWaveFile;
        const sstring *po_Name = *(const sstring **)pv_Param;

        for (smultimap<unsigned int, sstring, less<unsigned int> >::iterator o_It = po_Edi->m_oMarkers.begin(); o_It != po_Edi->m_oMarkers.end(); ++o_It)
            if ((*o_It).second == *po_Name)
            {
                unsigned int uiPos = (*o_It).first;
                unsigned int uiOffset = po_Edi->m_p_stFormat->wBitsPerSample / 8 * po_Edi->m_p_stFormat->nChannels * uiPos;

                if (m_poSample)
                    ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_004A6360(uiPos);
                else
                    m_iPos = uiPos;
                m_poFlow->fv_uiSetPos(uiOffset, CFlow::E_Begin);
                break;
            }
        break;
    }
    case 0x3F0:
    {
        CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

        m_poLoopTarget = *(CNotifTarget **)pv_Param;
        if (m_poSample)
            ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486720(this, NULL);
        break;
    }
    case 0x3F1:
    {
        CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

        m_poFlow->fv_uiSetPos(0, CFlow::E_Begin);

        CUnknown0046FD30 *po_Sample = m_poSample;

        if (po_Sample)
            ((CUnknown00486E80 *)po_Sample)->m_oMarkers.FUN_004A6360(m_poFlow->fv_uiGetPos());
        break;
    }
    case 0x3F2:
    {
        CNotifTarget *po_Target = *(CNotifTarget **)pv_Param;

        if (m_poSample)
            FUN_0047D050(NULL, po_Target);
        else
            m_poAllTarget = po_Target;
        break;
    }
    case 0x3F3:
    {
        const sstring *po_Name = ((tdstMarkerTarget *)pv_Param)->m_po_Name;
        CNotifTarget *po_Target = ((tdstMarkerTarget *)pv_Param)->m_poTarget;

        if (m_poSample)
            FUN_0047D050(po_Name, po_Target);
        else
        {
            m_poNameTarget = po_Target;
            m_poName = po_Name;
        }
        break;
    }
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
    m_oCritSect.f_vLeave();
}

void usnd::CPCStreamWavResObj::FUN_0047D050(const sstring *po_Name, CNotifTarget *po_Target)
{
    bool bAll = po_Name == NULL;
    unsigned int uiPos = ((CUnknown00486E80 *)m_poSample)->m_oMarkers.f_uiGetPos();
    smultimap<unsigned int, sstring, less<unsigned int> > &ro_Markers = ((CWaveFileIdObj *)((CPCWavResData &)f_roGetResData()).m_oWaveFile)->m_poEdiWaveFile->m_oMarkers;
    smultimap<unsigned int, sstring, less<unsigned int> >::iterator o_It = ro_Markers.upper_bound(uiPos - 1);
    unsigned int uiMarker = (*o_It).first;
    sstring &ro_Marker = (*o_It).second;

    if (bAll)
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486590(uiMarker, po_Target, &ro_Marker);
    else if (ro_Marker == *po_Name)
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486590(uiMarker, po_Target, &ro_Marker);
}

/* 0x0047D110 */
void usnd::CPCStreamWavResObj::fv_vPlay(void)
{
    m_oCritSect.f_vEnter();

    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    OutputDebugString("CPCStreamWavResObj::fv_vPlay ()\n");

    const WAVEFORMATEX *p_stFormat = ((CWaveFileIdObj *)ro_ResData.m_oWaveFile)->f_poGetEdiWaveFile()->m_p_stFormat;
    sUnknown0047DA30 st_Format(sUnknown0047DA30::ms_iUnknown00583F74, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->wBitsPerSample / 8 * p_stFormat->nChannels);

    m_poSample = new CUnknown00486E80(st_Format);
    if (m_poAllTarget)
        FUN_0047D050(m_poName, m_poAllTarget);
    if (m_poNameTarget)
        FUN_0047D050(NULL, m_poNameTarget);
    if (m_poLoopTarget || ro_ResData.m_bUnknown2C)
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486720(this, NULL);
    if (m_iPos != -1)
    {
        ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_004A6360(m_iPos);
        m_iPos = -1;
    }
    ((CUnknown00486E80 *)m_poSample)->fv_vUnknown0(m_poSource, 0, 0);
    if (m_oMarkers.size() != 0)
        for (tdoMarkers::iterator o_It = m_oMarkers.begin(); o_It != m_oMarkers.end(); ++o_It)
        {
            unsigned int uiPos = (*o_It).first;
            CNotifTarget *po_Target = (*o_It).second.m_poTarget;

            ((CUnknown00486E80 *)m_poSample)->m_oMarkers.FUN_00486590(uiPos, po_Target, (*o_It).second.m_pvParam);
        }
    m_pvHandle = m_poSample->fv_pvUnknown8();
    FUN_00486DB0(m_o2DParams.m_fVol);
    if (!m_poSample->fv_bUnknown14(m_pvHandle))
        m_pvHandle = NULL;
    m_oCritSect.f_vLeave();
}
