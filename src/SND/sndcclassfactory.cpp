#include "SND/sndcclassinfo.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

typedef smap<sstring, CClassInfo *, less<sstring> > CClassInfoMap;

SND_M_SingleInst(CClassFactory)

CClassFactory &DAT_00626F98 = SND_M_LookupSingleInst(CClassFactory);

/* 0x00478D50 */
usnd::CClassFactory::CClassFactory(void)
{
}

/* 0x00478F80 */
CClassFactory &usnd::CClassFactory::fs_roGetInst(void)
{
    static CClassFactory &ro_Inst = SND_M_LookupSingleInst(CClassFactory);

    return ro_Inst;
}

/* 0x00478FB0 */
CRTTIClass *usnd::CClassFactory::f_poCreateObj(const sstring &ro_Name)
{
    CClassInfo *po_Info = FUN_00478FD0(ro_Name);

    if (!po_Info)
        return 0;
    return po_Info->f_poCreateObj();
}

CClassInfo *usnd::CClassFactory::FUN_00478FD0(const sstring &ro_Name)
{
    CClassInfoMap::iterator it = m_oClasses.find(ro_Name);

    if (it == m_oClasses.end())
        return 0;
    return (*it).second;
}

/* 0x00478DE0 */
usnd::CClassFactory::~CClassFactory()
{
    for (CClassInfoMap::iterator it = m_oClasses.begin(); it != m_oClasses.end(); ++it)
        delete (*it).second;
}

CClassInfo *usnd::CClassFactory::FUN_00479050(const sstring &ro_Name, const CClassInfo *po_Base, unsigned int uiUnknownC, unsigned int uiUnknown10, CClassInfo::tdfnCreate fn_poCreate, CClassInfo::tdfnRead fn_poRead)
{
    CClassInfo *po_Info = FUN_00478FD0(ro_Name);

    if (po_Info)
        return po_Info;

    CClassInfo *po_New = new CClassInfo(ro_Name, uiUnknownC, uiUnknown10, po_Base, fn_poCreate, fn_poRead);

    m_oClasses.insert(spair<const sstring, CClassInfo *>(ro_Name, po_New));
    return po_New;
}
