#ifndef SND_SNDCWAVRESDATA_HPP
#define SND_SNDCWAVRESDATA_HPP

#include <windows.h>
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

struct sUnknown0047DA30
{
    int            m_iUnknown0;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

class CUnknown00584818
{
public:
    SND_M_UsndNewDelete
    virtual void fv_vUnknown0(void *pv_Data, unsigned int uiSize, int iUnknown) = 0;
    virtual ~CUnknown00584818() {}
    virtual void *fv_pvUnknown8(void) = 0;
    virtual void fv_vUnknownC(void *pv_Handle) = 0;
    virtual bool fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User) { return false; }
    virtual bool fv_bUnknown14(void *pv_Handle) = 0;
    virtual void fv_vUnknown18(void *pv_Handle) = 0;
    virtual void fv_vUnknown1C(void *pv_Handle) = 0;
    virtual void fv_vUnknown20(void *pv_Handle) = 0;
    virtual bool fv_bUnknown24(void *pv_Handle) = 0;
    virtual void fv_vUnknown28(float f_Volume, void *pv_Handle) = 0;
    virtual float fv_fUnknown2C(void *pv_Handle) = 0;
    virtual void fv_vUnknown30(float f_Pitch, void *pv_Handle) = 0;
    virtual float fv_fUnknown34(void *pv_Handle) = 0;
};

class CUnknown0046FD30 : public CUnknown00584818
{
public:
    CUnknown0046FD30(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format)
        : m_oFormat(ro_Format), m_uiUnknown14(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_bUnknown1C(false) {}
    virtual void fv_vUnknown38(float f_Pan, void *pv_Handle) = 0;
    virtual float fv_fUnknown3C(void *pv_Handle) = 0;
    virtual void fv_vUnknown40(float f_Unknown, void *pv_Handle) {}
    virtual float fv_fUnknown44(void *pv_Handle) { return 0.5f; }
    void FUN_0047E610(void);
    sUnknown0047DA30 m_oFormat;
    unsigned int     m_uiUnknown14;
    unsigned int     m_uiNbSamples;
    bool             m_bUnknown1C;
};

class CUnknown0047DEA0
{
public:
    static const int ms_iUnknown0058439C;
    static const int ms_iUnknown005843A0;
    static const int ms_iUnknown005843A4;
    static const int ms_iUnknown005843A8;
    static const int ms_iUnknown005843AC;
    static const int ms_iUnknown005843B0;
    virtual ~CUnknown0047DEA0();
    bool FUN_0047DD40(int iFrom, int iTo)
    {
        return InterlockedCompareExchange((void **)&m_lState, (void *)iTo, (void *)iFrom) == (void *)iFrom ? true : false;
    }
    void *m_pvUnknown4;
    void *m_pvUnknown8;
    long  m_lState;
    void (*m_pfn_vProc)(void *);
    void *m_pvUser;
    void *m_pvUnknown18;
    int   m_iUnknown1C;
    bool  m_bUnknown20;
    float m_fVolume;
    float m_fPitch;
    bool  m_bUnknown2C;
    float m_fPan;
};

class CUnknown0047DA30 : public CUnknown0046FD30
{
public:
    CUnknown0047DA30(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format);
    virtual void fv_vUnknown0(void *pv_Data, unsigned int uiSize, int iUnknown);
    virtual ~CUnknown0047DA30();
    virtual void *fv_pvUnknown8(void);
    virtual void fv_vUnknownC(void *pv_Handle);
    virtual bool fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bUnknown14(void *pv_Handle);
    virtual void fv_vUnknown18(void *pv_Handle);
    virtual void fv_vUnknown1C(void *pv_Handle);
    virtual void fv_vUnknown20(void *pv_Handle);
    virtual bool fv_bUnknown24(void *pv_Handle);
    virtual void fv_vUnknown28(float f_Volume, void *pv_Handle);
    virtual float fv_fUnknown2C(void *pv_Handle);
    virtual void fv_vUnknown30(float f_Pitch, void *pv_Handle);
    virtual float fv_fUnknown34(void *pv_Handle);
    virtual void fv_vUnknown38(float f_Pan, void *pv_Handle);
    virtual float fv_fUnknown3C(void *pv_Handle);
    virtual bool fv_bUnknown48(void);
    slist<CUnknown0047DEA0 *> m_oSounds;
    void *m_pvUnknown24;
    void *m_pvUnknown28;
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

class C2DParams
{
public:
    C2DParams(void);
    float m_fPan;
    float m_fPitch;
    float m_fVol;
    float m_fUnknownC;
};

class CWavResObj : public CResObj
{
public:
    CWavResObj(CWavResData &ro_ResData);
    virtual ~CWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual bool fv_bIsPlaying(void);
    void FUN_00486DB0(float f_Volume);
    float FUN_00486E10(void);
    void f_vSet2DParams(const C2DParams &ro_Params);
    C2DParams         m_o2DParams;
    void             *m_pvHandle;
    CUnknown0046FD30 *m_poSample;
};

class CUnknown00486020 : public CWavResObj
{
public:
    CUnknown00486020(CPCWavResData &ro_ResData);
};

class CUnknown00487240
{
public:
    typedef void (*tdfnProc)(void *);
    virtual void fv_vUnknown0(CResObj *po_ResObj, unsigned int uiUnknown) = 0;
    static void *FUN_00509FC0(CUnknown00487240 *po_This);
    static tdfnProc FUN_00487230(void);
    static void FUN_00487240(void *pv_This);
};

class CUnknown0047D610 : public CUnknown00486020
{
public:
    CUnknown0047D610(CPCWavResData &ro_ResData);
};

class CUnknown0047D480 : public CUnknown00486020, public CUnknown00487240
{
public:
    CUnknown0047D480(CPCWavResData &ro_ResData);
    virtual ~CUnknown0047D480();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vUnknown0(CResObj *po_ResObj, unsigned int uiUnknown);
    CUnknown00487240 *m_poUnknown28;
};

class CPCStreamWavResObj : public CResObj
{
public:
    CPCStreamWavResObj(CPCWavResData &ro_ResData);
    char a120_cUnknown[120];
};
}

#endif
