#ifndef SND_SNDCCLASSINFO_HPP
#define SND_SNDCCLASSINFO_HPP

#include "SND/sndvar.hpp"

namespace usnd
{
class CRTTIClass;

class CClassInfo
{
public:
    typedef CRTTIClass *(*tdfnCreate)(void);
    typedef CRTTIClass *(*tdfnRead)(CSrcFlow &ro_Flow);

    SND_M_UsndNewDelete
    CClassInfo(const sstring &ro_Name, unsigned int uiUnknownC, unsigned int uiUnknown10, const CClassInfo *po_Base, tdfnCreate fn_poCreate, tdfnRead fn_poRead);
    ~CClassInfo();
    bool f_bIs(const CClassInfo &ro_Info) const;
    bool f_bIsKindOf(const CClassInfo &ro_Info) const;
    CRTTIClass *f_poCreateObj(void) const;
    sstring           m_oName;
    unsigned int      m_uiUnknownC;
    unsigned int      m_uiUnknown10;
    tdfnCreate        m_fnpoCreate;
    tdfnRead          m_fnpoRead;
    const CClassInfo *m_poBase;
};

class CClassFactory
{
public:
    CClassFactory(void);
    ~CClassFactory();
    static CClassFactory &fs_roGetInst(void);
    CRTTIClass *f_poCreateObj(const sstring &ro_Name);
    CClassInfo *FUN_00478FD0(const sstring &ro_Name);
    CClassInfo *FUN_00479050(const sstring &ro_Name, const CClassInfo *po_Base, unsigned int uiUnknownC, unsigned int uiUnknown10, CClassInfo::tdfnCreate fn_poCreate, CClassInfo::tdfnRead fn_poRead);
    sstring m_oUnknown0;
    smap<sstring, CClassInfo *, less<sstring> > m_oClasses;
};
}

#endif
