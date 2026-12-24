#ifndef SND_SNDRESTYPE_HPP
#define SND_SNDRESTYPE_HPP

#include "SND/smap.hpp"
#include "SND/sndresdata.hpp"

namespace usnd
{
class CCmdInterface
{
public:
    CCmdInterface(const sstring &ro_Name);
    ~CCmdInterface();
    void FUN_00482660(unsigned int uiId, const sstring &ro_Declaration, bool bUnknown);
    void FUN_004826E0(const CCmdInterface &ro_Interface);
    char    a36_cUnknown[36];
    sstring m_oName;
};

class CResType
{
public:
    CResType(const sstring &ro_DataClassName, const sstring &ro_Name);
    ~CResType();
    char          a12_cUnknown[12];
    CCmdInterface m_oCommands;
    sstring       m_oDataClassName;
};

class CEventResType : public CResType
{
public:
    CEventResType(void);
    static CEventResType &fs_roGetInst(void);
};

class CActorResType : public CResType
{
public:
    CActorResType(void);
    static CActorResType &fs_roGetInst(void);
};

class CProgramResType : public CResType
{
public:
    CProgramResType(void);
    static CProgramResType &fs_roGetInst(void);
};

class CWavResType : public CResType
{
public:
    CWavResType(void);
    static CWavResType &fs_roGetInst(void);
};

class CEventResObj : public CResObj
{
public:
    CEventResObj(CResData &ro_ResData);
};

class CActorResData : public CResData
{
public:
    CActorResData(void);
    virtual ~CActorResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CRTTIClass *fs_poCreateObj(void);
    bool m_b3D;
    char a40_cUnknown[40];
};

typedef smap<sstring, unsigned int, less<sstring> > CHandlerMap;

class CProgramResData : public CResData
{
public:
    CProgramResData(void);
    virtual ~CProgramResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CRTTIClass *fs_poCreateObj(void);
    char        a96_cUnknown[96];
    CHandlerMap m_oHandlerIds;
    char        a108_cUnknown[108];
};

class CProgramResObj : public CResObj
{
public:
    CProgramResObj(CProgramResData &ro_ResData);
    char a52_cUnknown[52];
};

class CUnknown006271E4
{
public:
    virtual void fv_vUnknown0(CResData &ro_ResData, CResObj *po_ResObj) = 0;
};
}

extern usnd::CUnknown006271E4 *DAT_006271E4;

#endif
