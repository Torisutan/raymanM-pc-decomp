#include "SND/sndrestype.hpp"

using namespace usnd;

const CClassInfo &usnd::CEventResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00471300 */
const CClassInfo &usnd::CEventResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CEventResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CEventResData), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00471400 */
CRTTIClass *usnd::CEventResData::fs_poCreateObj(void)
{
    return new CEventResData;
}

/* 0x00471460 */
usnd::CEventResData::CEventResData(void) : m_fCoeffA(1.0f), m_fCoeffB(1.0f), m_fCoeffC(1.0f), m_fCoeffD(1.0f), m_eEventType(0), m_oTargetRes(NULL)
{
}

/* 0x004714C0 */
const CClassInfo &usnd::CEventResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x00471570 */
CResObj *usnd::CEventResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj = new CEventResObj(*this);

    if (DAT_006271E4)
        DAT_006271E4->fv_vUnknown0(*this, po_Obj);
    return po_Obj;
}

/* 0x004715E0 */
CResType &usnd::CEventResData::fv_roGetResType(void)
{
    return CEventResType::fs_roGetInst();
}

/* 0x004715F0 */
void usnd::CEventResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int uiVersion;
    unsigned int e_Type;

    CResData::fv_vReadFromFlow(ro_Flow);
    uiVersion = m_uiVersion;
    if (uiVersion > 1)
    {
        sstring o_Unknown;

        ReadFromFlow(ro_Flow, o_Unknown);
        m_oUnknown14 = o_Unknown;
    }
    ReadFromFlow(ro_Flow, e_Type);
    m_eEventType = e_Type;
    m_oTargetRes.f_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_fCoeffA);
    ReadFromFlow(ro_Flow, m_fCoeffB);
    ReadFromFlow(ro_Flow, m_fCoeffC);
    ReadFromFlow(ro_Flow, m_fCoeffD);
}

/* 0x00471780 */
void usnd::CEventResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);

    const CClassInfo &ro_Info = fv_roGetClassInfo();

    if (ro_Info.m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oUnknown14);
    WriteToFlow(ro_Flow, m_eEventType);
    m_oTargetRes.f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_fCoeffA);
    WriteToFlow(ro_Flow, m_fCoeffB);
    WriteToFlow(ro_Flow, m_fCoeffC);
    WriteToFlow(ro_Flow, m_fCoeffD);
}

/* 0x004719F0 */
void usnd::CEventResData::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
    CResData *po_Obj = m_oTargetRes;

    if (po_Obj)
        ro_Objs.push_back(po_Obj);
}
