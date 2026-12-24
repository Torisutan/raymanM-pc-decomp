#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CWavResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047B5B0 */
const CClassInfo &usnd::CWavResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CWavResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CWavResData), 2, 0, 0);

    return *po_Info;
}

/* 0x0047B6B0 */
usnd::CWavResData::CWavResData(void)
    : m_fUnknown20(0.0f), m_fUnknown24(1.0f), m_fUnknown28(0.5f), m_bUnknown2C(false), m_bUnknown38(false), m_bUnknown48(true), m_bUnknown49(true)
{
}

/* 0x0047B750 */
const CClassInfo &usnd::CWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047B900 */
CResType &usnd::CWavResData::fv_roGetResType(void)
{
    return CWavResType::fs_roGetInst();
}

/* 0x0047BDF0 */
void usnd::CWavResData::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
    if (m_oWaveFile)
    {
        CWaveFileIdObj *po_Obj = m_oWaveFile;

        ro_Objs.push_back(po_Obj);
    }
}

/* 0x0047BB50 */
void usnd::CWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oUnknown14);
    WriteToFlow(ro_Flow, m_fUnknown20);
    WriteToFlow(ro_Flow, m_fUnknown28);
    WriteToFlow(ro_Flow, m_fUnknown24);
    WriteToFlow(ro_Flow, m_bUnknown2C);
    if (fv_roGetClassInfo().m_uiVersion > 1)
    {
        WriteToFlow(ro_Flow, m_bUnknown49);
        WriteToFlow(ro_Flow, m_bUnknown48);
    }
    else
    {
        WriteToFlow(ro_Flow, true);
        WriteToFlow(ro_Flow, true);
        WriteToFlow(ro_Flow, true);
        WriteToFlow(ro_Flow, true);
    }
    m_oWaveFileId.f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_bUnknown38);
    if (m_bUnknown38)
    {
        WriteToFlow(ro_Flow, m_oWaveFileIds.size());
        for (smap<unsigned int, CUUID, less<unsigned int> >::iterator it = m_oWaveFileIds.begin(); it != m_oWaveFileIds.end(); it++)
        {
            unsigned int uiLanguage = (*it).first;
            CUUID o_Id = (*it).second;

            WriteToFlow(ro_Flow, uiLanguage);
            o_Id.f_vWriteToFlow(ro_Flow);
        }
    }
}
