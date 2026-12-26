#include "SND/sndrestype.hpp"
#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

const CClassInfo &usnd::CProgramResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00472F70 */
const CClassInfo &usnd::CProgramResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CProgramResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CProgramResData), 6, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00473080 */
CRTTIClass *usnd::CProgramResData::fs_poCreateObj(void)
{
    return new CProgramResData;
}

/* 0x00473160 */
const CClassInfo &usnd::CProgramResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CProgramResData::~CProgramResData()
{
    if (m_p_ucData)
        usnd_free(m_p_ucData);
    m_p_ucData = NULL;
}

/* 0x00473360 */
CResType &usnd::CProgramResData::fv_roGetResType(void)
{
    return CProgramResType::fs_roGetInst();
}

/* 0x00473370 */
CResObj *usnd::CProgramResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj = new CProgramResObj(*this);

    if (DAT_006271E4)
        DAT_006271E4->fv_vUnknown0(*this, po_Obj);
    return po_Obj;
}

/* 0x004730E0 */
usnd::CProgramResData::CProgramResData(void) : m_oUnknownEC(0), m_bUnknownF0(false), m_p_ucData(0)
{
}

/* 0x00473DA0 */
unsigned char *usnd::CProgramResData::f_pcGetDataPtr(void)
{
    return m_p_ucData;
}

/* 0x00473E80 */
void usnd::CProgramResData::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
    for (slist< CIdObjPtr<CResData> >::iterator it = m_oUnknownEC.begin(); it != m_oUnknownEC.end(); ++it)
    {
        CResData *po_Obj = *it;

        if (po_Obj)
            ro_Objs.push_back(po_Obj);
    }
}

/* 0x004733E0 */
void usnd::CProgramResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int uiVersion;

    CResData::fv_vReadFromFlow(ro_Flow);
    uiVersion = m_uiVersion;
    if (uiVersion == 4)
    {
        sstring o_Unknown;

        ReadFromFlow(ro_Flow, o_Unknown);
        m_oUnknown14 = o_Unknown;
    }
    else
        m_oUnknown14 = sstring("");
    m_bUnknownF0 = false;
    if (uiVersion < 3)
        return;

    unsigned int uiHdrSize;

    ReadFromFlow(ro_Flow, uiHdrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown00);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown04);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstrStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiNbHandlers);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiNbFns);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiGlobalsSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiStringsPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiStringsSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstrPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHandlersPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHandlersSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown48);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown4C);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown50);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown54);
    if (uiVersion < 6)
    {
        unsigned int uiUnknown;

        ReadFromFlow(ro_Flow, uiUnknown);
        ReadFromFlow(ro_Flow, uiUnknown);
    }
    else
    {
        ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown58);
        ReadFromFlow(ro_Flow, m_oHdr.m_uiUnknown5C);
    }

    unsigned int uiSize = FUN_00473D30();
    bool bAllocated = FUN_00473D50();

    if (uiSize == 0)
    {
        m_bUnknownF0 = false;
        return;
    }
    for (unsigned int ui = 0; ui < uiSize; ui++)
        ReadFromFlow(ro_Flow, m_p_ucData[ui]);
    m_bUnknownF0 = bAllocated;

    unsigned int uiNb;

    ReadFromFlow(ro_Flow, uiNb);
    for (unsigned int uiObj = 0; uiObj < uiNb; uiObj++)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        FUN_00473DB0(o_Id);
    }
    m_oHdr.f_vInitHandlers(m_p_ucData);
}

/* 0x00473700 */
void usnd::CProgramResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    unsigned int uiHdrSize = m_oHdr.m_uiUnknown00 + m_oHdr.m_uiUnknown04 * 8;

    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion == 4)
        WriteToFlow(ro_Flow, m_oUnknown14);
    WriteToFlow(ro_Flow, uiHdrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown00);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown04);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstrStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiNbHandlers);
    WriteToFlow(ro_Flow, m_oHdr.m_uiNbFns);
    WriteToFlow(ro_Flow, m_oHdr.m_uiGlobalsSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiStringsPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiStringsSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstrPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHandlersPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHandlersSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown48);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown4C);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown50);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown54);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown58);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnknown5C);

    unsigned int uiSize = FUN_00473D30();

    if (uiSize)
    {
        for (unsigned int ui = 0; ui < uiSize; ui++)
        {
            char cByte = m_p_ucData[ui];

            WriteToFlow(ro_Flow, cByte);
        }
        unsigned int uiNb = m_oUnknownEC.size();

        WriteToFlow(ro_Flow, uiNb);

        slist< CIdObjPtr<CResData> >::iterator it;

        for (it = m_oUnknownEC.begin(); it != m_oUnknownEC.end(); ++it)
            (*it).f_vWriteToFlow(ro_Flow);
    }
}

unsigned int usnd::CProgramResData::FUN_00473D30(void) const
{
    if (m_oHdr.m_uiHandlersPos == -1)
        return 0;
    return m_oHdr.m_uiHandlersPos + m_oHdr.m_uiHandlersSize;
}

bool usnd::CProgramResData::FUN_00473D50(void)
{
    unsigned int uiSize = FUN_00473D30();

    if (m_p_ucData)
        usnd_free(m_p_ucData);
    m_p_ucData = NULL;
    if (!uiSize)
        return true;
    m_p_ucData = (unsigned char *)usnd_malloc(uiSize);
    return m_p_ucData != NULL;
}

void usnd::CProgramResData::FUN_00473DB0(const CUUID &ro_Id)
{
    m_oUnknownEC.push_back(CIdObjPtr<CResData>(ro_Id));
}
