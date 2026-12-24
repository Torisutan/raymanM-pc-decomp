#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x00471A90 */
const CClassInfo &usnd::CActorResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CActorResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CActorResData), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00471B90 */
CRTTIClass *usnd::CActorResData::fs_poCreateObj(void)
{
    return new CActorResData;
}

/* 0x00471CD0 */
const CClassInfo &usnd::CActorResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x00471F70 */
CResType &usnd::CActorResData::fv_roGetResType(void)
{
    return CActorResType::fs_roGetInst();
}
