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
