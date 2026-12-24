#ifndef SND_SNDRESTYPE_HPP
#define SND_SNDRESTYPE_HPP

#include "SND/smap.hpp"
#include "SND/sndresdata.hpp"
#include "SND/slist.hpp"
#include "SND/sndcprogramhdr.hpp"
#include "SND/sndcrolloffparam.hpp"
#include "SND/sndvar.hpp"

namespace usnd
{

class CCmdDescr
{
public:
    CCmdDescr(unsigned int uiId, const sstring &ro_Declaration, bool bUnknown);
    CCmdDescr(const CCmdDescr &ro_Command);
    unsigned int f_uiGetId(void) const { return m_uiId; }
    bool f_bGetUnknown10(void) const { return m_bUnknown10; }
    unsigned int m_uiId;
    sstring      m_oDeclaration;
    bool         m_bUnknown10;
};

typedef slist<const CCmdDescr *> CCmdDescrList;

class CCmdInterface;

typedef smap<unsigned int, CCmdDescr, less<unsigned int> > CCmdDescrMapBase;

struct CCmdDescrMap1 : public CCmdDescrMapBase
{
    CCmdDescrMap1(const less<unsigned int> &ro_Pred = less<unsigned int>(), const sallocator<V> &ro_Alloc = sallocator<V>()) : CCmdDescrMapBase(ro_Pred, ro_Alloc) {}
};

struct CCmdDescrMap : public CCmdDescrMap1
{
    CCmdDescrMap(void) {}
};

typedef smap<sstring, const CCmdInterface *, less<sstring> > CCmdInterfacePtrMap;

struct CCmdInterfacePtrMap1 : public CCmdInterfacePtrMap
{
    CCmdInterfacePtrMap1(const less<sstring> &ro_Pred = less<sstring>(), const sallocator<V> &ro_Alloc = sallocator<V>()) : CCmdInterfacePtrMap(ro_Pred, ro_Alloc) {}
};

struct CInterfaceMap : public CCmdInterfacePtrMap1
{
    CInterfaceMap(void) {}
};

struct CSubInterfaceMap1 : public CCmdInterfacePtrMap
{
    CSubInterfaceMap1(void) : CCmdInterfacePtrMap(less<sstring>(), sallocator<V>()) {}
};

struct CSubInterfaceMap : public CSubInterfaceMap1
{
    CSubInterfaceMap(void) {}
};

class CCmdInterface
{
public:
    CCmdInterface(const sstring &ro_Name);
    void f_vAddCommand(unsigned int uiId, const sstring &ro_Declaration, bool bUnknown);
    void FUN_004828E0(const CCmdDescr &ro_Command);
    void f_vInsertInterface(const CCmdInterface &ro_Interface);
    void FUN_00482A00(CCmdDescrList &ro_List) const;
    void FUN_00482A80(CCmdDescrList &ro_List) const;
    const CCmdInterface *FUN_00482B00(const sstring &ro_Name) const;

    mutable CCmdDescrMap     m_oCommands;
    mutable CInterfaceMap    m_oInterfaces;
    mutable CSubInterfaceMap m_oSubInterfaces;
    sstring                     m_oName;
};

struct CStdInterfaceMap : public smap<sstring, CCmdInterface, less<sstring> >
{
};

class CStdCmdInterfaces
{
public:
    CStdCmdInterfaces(void);
    ~CStdCmdInterfaces();
    static CStdCmdInterfaces &fs_roGetInst(void);
    CCmdInterface *f_poGetInterface(const sstring &ro_Name);
    void FUN_00484280(const CCmdInterface &ro_Interface);
    CStdInterfaceMap m_oInterfaces;
};

struct CResTypeMap : public CCmdDescrMapBase
{
};

class CResType
{
public:
    CResType(const sstring &ro_DataClassName, const sstring &ro_Name);
    ~CResType();
    CResTypeMap   m_oUnknown00;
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

class CProgramResData;

typedef sset<CIdObjPtr<CProgramResData>, less<CIdObjPtr<CProgramResData> > > CProgramSet;

struct CVarDataMap : public smap<sstring, CVarData *, less<sstring> >
{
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
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    void FUN_00472110(const CUUID &ro_Id);
    void FUN_00472250(CVarData *po_Data, const sstring &ro_Name);
    void FUN_004723D0(void);
    void FUN_004A5F20(CVarAccess *po_VarAccess);
    bool          m_b3D;
    CProgramSet   m_oPrograms;
    CVarDataMap   m_oVars;
    CRolloffParam m_oRolloff;
    CVarAccess   *m_poVarAccess;
};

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
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    unsigned char *f_pcGetDataPtr(void);
    unsigned int FUN_00473D30(void) const;
    bool FUN_00473D50(void);
    void FUN_00473DB0(const CUUID &ro_Id);
    CProgramHdr             m_oHdr;
    slist< CIdObjPtr<CResData> > m_oUnknownEC;
    bool                    m_bUnknownF0;
    unsigned char          *m_p_ucData;
};

class CUnknown006271E4
{
public:
    virtual void fv_vUnknown0(CResData &ro_ResData, CResObj *po_ResObj) = 0;
};
}

extern usnd::CUnknown006271E4 *DAT_006271E4;

#endif
