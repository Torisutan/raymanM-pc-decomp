#ifndef SND_SNDCWAVRESDATA_HPP
#define SND_SNDCWAVRESDATA_HPP

#include "SND/smap.hpp"
#include "SND/sndrestype.hpp"

namespace usnd
{

class CEdiWaveFile
{
public:
    SND_M_UsndNewDelete
    CEdiWaveFile(void);
    virtual ~CEdiWaveFile();
    char a44_cUnknown[44];
};

class CWaveFileIdObj : public CRefIdObj
{
public:
    CWaveFileIdObj(void);
    virtual ~CWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    CEdiWaveFile *f_poGetEdiWaveFile(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CRTTIClass *fs_poCreateObj(void);
    float         m_fUnknown10;
    bool          m_bUnknown14;
    bool          m_bUnknown15;
    unsigned int  m_uiUnknown18;
    unsigned int  m_uiUnknown1C;
    sstring       m_oUnknown20;
    sstring       m_oUnknown2C;
    CEdiWaveFile *m_poEdiWaveFile;
    unsigned int  m_uiUnknown3C;
};

class CWavResData : public CResData
{
public:
    CWavResData(void);
    virtual ~CWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs);
    virtual CResType &fv_roGetResType(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    float        m_fUnknown20;
    float        m_fUnknown24;
    float        m_fUnknown28;
    bool         m_bUnknown2C;
    CUUID        m_oWaveFileId;
    bool         m_bUnknown38;
    smap<unsigned int, CUUID, less<unsigned int> > m_oWaveFileIds;
    bool         m_bUnknown48;
    bool         m_bUnknown49;
    CIdObjPtr<CWaveFileIdObj> m_oWaveFile;
};

class CPCWaveFileIdObj : public CWaveFileIdObj
{
public:
    CPCWaveFileIdObj(void);
    virtual ~CPCWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CRTTIClass *fs_poCreateObj(void);
    void *m_pvUnknown40;
};

class CUnknown0046FD30
{
public:
    virtual void fv_vUnknown0(void) = 0;
    virtual void fv_vDelete(int i_Delete) = 0;
};

class CPCWavResData : public CWavResData
{
public:
    CPCWavResData(void);
    virtual ~CPCWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual CResObj *fv_poCreateResObj(void);
    void FUN_0046FD20(CResObj *po_Obj);
    void FUN_0046FD30(void);
    void FUN_0046FF90(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CRTTIClass *fs_poCreateObj(void);
    int               m_iUnknown50;
    CUnknown0046FD30 *m_poUnknown54;
};

class CUnknown0047D610 : public CResObj
{
public:
    CUnknown0047D610(CPCWavResData &ro_ResData);
    char a24_cUnknown[24];
};

class CUnknown0047D480 : public CResObj
{
public:
    CUnknown0047D480(CPCWavResData &ro_ResData);
    char a32_cUnknown[32];
};

class CPCStreamWavResObj : public CResObj
{
public:
    CPCStreamWavResObj(CPCWavResData &ro_ResData);
    char a120_cUnknown[120];
};
}

#endif
