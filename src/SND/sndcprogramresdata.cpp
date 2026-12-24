#include "SND/sndrestype.hpp"

using namespace usnd;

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
