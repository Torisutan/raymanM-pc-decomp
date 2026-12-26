#ifndef SND_SNDCUNKNOWN00479B70_HPP
#define SND_SNDCUNKNOWN00479B70_HPP

#include "SND/sndresdata.hpp"

namespace usnd
{

class CUnknown0047A030
{
public:
    CUnknown0047A030(void);
    CUnknown0047A030(const CUnknown0047A030 &ro_Refs);
    void FUN_0047A0A0(CSrcFlow &ro_Flow);

    struct tdoRefs : public smultimap<unsigned int, CUUID, less<unsigned int> >
    {
    };
    tdoRefs m_oUnknown0;
    struct tdoIds : public sset<CUUID, less<CUUID> >
    {
    };
    tdoIds m_oUnknownC;
};

class CUnknown00479B70
{
public:
    SND_M_UsndNewDelete
    CUnknown00479B70(const CUUID &ro_Id, const sstring &ro_ClassName, unsigned int uiPos);
    CUnknown00479B70(const CUnknown00479B70 &ro_Info);
    void FUN_00479E60(CSrcFlow &ro_Flow);
    static unsigned int ms_uiLoadedVersion;
    sstring          m_oClassName;
    CUUID            m_oId;
    unsigned int     m_uiPos;
    sstring          m_oFileName;
    bool             m_bUnknown24;
    bool             m_bUnknown25;
    unsigned int     m_uiSize;
    CUnknown0047A030 m_oUnknown2C;
};

class CUnknown00468100
{
public:
    CUnknown00468100(void);
    ~CUnknown00468100();
    virtual CIdObj *fv_poUnknown0(const CUUID &ro_Id);
    virtual bool fv_bUnknown4(const sstring &ro_FileName);
    virtual void fv_vUnknown8(sset<CUUID, less<CUUID> > &ro_Ids);
    void FUN_004694A0(void);
    void FUN_004695B0(void);

    struct tdoInfos : public smap<CUUID, CUnknown00479B70, less<CUUID> >
    {
    };
    struct tdoObjs : public smap<CUUID, CIdObj *, less<CUUID> >
    {
    };
    struct tdoSorted : public smultimap<const char *, CUnknown00479B70, less<const char *> >
    {
    };
    tdoInfos m_oUnknown4;
    tdoObjs  m_oUnknown10;
};
}

#endif
