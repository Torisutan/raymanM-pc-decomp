#ifndef SND_SNDCWAVRESDATA_HPP
#define SND_SNDCWAVRESDATA_HPP

#include <string.h>
#include <windows.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndsampledata.hpp"
#include "SND/snddsound.hpp"

namespace usnd
{

struct tdstMpegInfo
{
    unsigned int m_uiOffset;
    unsigned int m_uiNbSamples;
};

struct tdstRiffHeader
{
    unsigned int m_uiId;
    int          m_iSize;
    unsigned int m_uiType;
};

struct tdstRiffChunk
{
    unsigned int m_uiId;
    int          m_iSize;
};

struct tdstCuePoint
{
    unsigned int m_uiId;
    unsigned int m_uiPosition;
    unsigned int m_uiChunkId;
    unsigned int m_uiChunkStart;
    unsigned int m_uiBlockStart;
    unsigned int m_uiSampleOffset;
};

struct tdstLabeledText
{
    unsigned int   m_uiCueId;
    unsigned int   m_uiSampleLength;
    unsigned int   m_uiPurposeId;
    unsigned short m_uwCountry;
    unsigned short m_uwLanguage;
    unsigned short m_uwDialect;
    unsigned short m_uwCodePage;
};

class CEdiWaveFile
{
public:
    class CCueDescriptor
    {
    public:
        CCueDescriptor(void);
        ~CCueDescriptor();
        sstring          m_oLabel;
        tdstLabeledText *m_p_stText;
        tdstCuePoint     m_stCue;
    };
    SND_M_UsndNewDelete
    CEdiWaveFile(void);
    virtual ~CEdiWaveFile();
    virtual bool fv_bRead(const sstring &ro_Name, bool bLoad);
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual bool fv_bUnknownC(CSrcFlow &ro_Flow) = 0;
    virtual void fv_vUnknown10(void) = 0;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    void f_vReinit(void);
    unsigned int f_uiReadPaddingBytes(CSrcFlow &ro_Flow);
    void f_vWriteMarkerInfo(CDestFlow &ro_Flow);
    unsigned int f_uiGetMarkerInfoSize(bool bWithCues);
    int           m_iFormatSize;
    unsigned int  m_uiSize;
    void         *m_pvData;
    unsigned int  m_uiDataPos;
    int           m_iNbCues;
    typedef smultimap_class<unsigned int, sstring, less<unsigned int> > tdoMarkers;
    tdoMarkers    m_oMarkers;
    WAVEFORMATEX *m_p_stFormat;
    tdstMpegInfo *m_p_stMpegInfo;
    CCueDescriptor *m_poCues;
};

class CWaveFile : public CEdiWaveFile
{
public:
    CWaveFile(void);
    virtual ~CWaveFile();
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual bool fv_bUnknownC(CSrcFlow &ro_Flow);
    virtual void fv_vUnknown10(void);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
};

int FUN_004620B0(const char *czFrom, const char *czTo, char *czResult, unsigned int uiSize);
int FUN_00462110(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize);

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
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    float         m_fUnknown10;
    bool          m_bUnknown14;
    bool          m_bUnknown15;
    unsigned int  m_uiUnknown18;
    unsigned int  m_uiUnknown1C;
    CUnknown0047E990 m_oUnknown20;
    CUnknown0047E990 m_oUnknown2C;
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
    static const CClassInfo &ms_oClassInfo;
    float        m_fUnknown20;
    float        m_fUnknown24;
    float        m_fUnknown28;
    bool         m_bUnknown2C;
    CUUID        m_oWaveFileId;
    bool         m_bUnknown38;
    typedef smap_class<unsigned int, CUUID, less<unsigned int> > tdoWaveFileIds;
    tdoWaveFileIds m_oWaveFileIds;
    bool         m_bUnknown48;
    bool         m_bUnknown49;
    CIdObjPtr<CWaveFileIdObj> m_oWaveFile;
};

class CUnknown0047DA30;

class CPCWaveFileIdObj : public CWaveFileIdObj
{
public:
    CPCWaveFileIdObj(void);
    virtual ~CPCWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    CUnknown0047DA30 *m_poUnknown40;
};

class CUnknown00584818 : public CUnknown00584760
{
public:
    SND_M_UsndNewDelete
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
    virtual void fv_vUnknown38(float f_Pan, void *pv_Handle) = 0;
    virtual float fv_fUnknown3C(void *pv_Handle) = 0;
    virtual void fv_vUnknown40(float f_Unknown, void *pv_Handle) {}
    virtual float fv_fUnknown44(void *pv_Handle) { return 0.5f; }
};

class CUnknown0047DC80
{
public:
    SND_M_UsndNewDelete
    CUnknown0047DC80(void *pv_Data, unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format)
        : m_lNbUsers(0), m_p_ucData((unsigned char *)pv_Data), m_uiSize(ro_Format.m_uwNbBlockBytes * uiNbSamples), m_oBuffers(0)
    {
        f_vSetFormat(ro_Format);
    }

    CUnknown0047DC80(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format)
        : m_lNbUsers(0), m_p_ucData(NULL), m_uiSize(ro_Format.m_uwNbBlockBytes * uiNbSamples)
    {
        f_vSetFormat(ro_Format);
    }
    ~CUnknown0047DC80()
    {
        if (m_p_ucData)
            usnd_free(m_p_ucData);
        while (!m_oBuffers.empty())
        {
            IDirectSoundBuffer *p_stBuffer = m_oBuffers.front();

            if (p_stBuffer)
                p_stBuffer->Release();
            m_oBuffers.pop_front();
        }
    }
    void f_vSetFormat(const sUnknown0047DA30 &ro_Format)
    {
        memset(&m_stFormat, 0, sizeof(m_stFormat));
        m_stFormat.wFormatTag = WAVE_FORMAT_PCM;
        m_stFormat.nChannels = (WORD)ro_Format.m_uiNbChannels;
        m_stFormat.nSamplesPerSec = ro_Format.m_uiFrequency;
        m_stFormat.wBitsPerSample = ro_Format.m_ucNbBits;
        m_stFormat.nBlockAlign = m_stFormat.wBitsPerSample / 8 * m_stFormat.nChannels;
        m_stFormat.nAvgBytesPerSec = m_stFormat.nBlockAlign * m_stFormat.nSamplesPerSec;
    }
    CUnknown0047DC80 *f_poAddUser(void)
    {
        InterlockedIncrement(&m_lNbUsers);
        return this;
    }
    void f_vRemoveUser(void) { if (InterlockedDecrement(&m_lNbUsers) < 0) fn_vUnknownInlinedDelete(); }
    void fn_vUnknownInlinedDelete(void) { delete this; }
    unsigned char *f_p_ucGetData(void)
    {
        if (!m_p_ucData)
            m_p_ucData = (unsigned char *)usnd_malloc(m_uiSize);
        return m_p_ucData;
    }
    void f_vAddBuffer(IDirectSoundBuffer *p_stBuffer) { m_oBuffers.push_front(p_stBuffer); }
    IDirectSoundBuffer *f_p_stGetBuffer(void)
    {
        IDirectSoundBuffer *p_stBuffer = NULL;

        if (!m_oBuffers.empty())
        {
            p_stBuffer = m_oBuffers.front();
            m_oBuffers.pop_front();
        }
        return p_stBuffer;
    }
    long           m_lNbUsers;
    unsigned char *m_p_ucData;
    unsigned int   m_uiSize;
    WAVEFORMATEX   m_stFormat;
    struct tdoBuffers : public slist<IDirectSoundBuffer *>
    {
        tdoBuffers(void) {}
        tdoBuffers(int) : slist<IDirectSoundBuffer *>(0) {}
    };
    tdoBuffers m_oBuffers;
};

class CUnknown0047DFF0
{
public:
    static const int ms_iUnknown0058439C;
    static const int ms_iUnknown005843A0;
    static const int ms_iUnknown005843A4;
    static const int ms_iUnknown005843A8;
    static const int ms_iUnknown005843AC;
    static const int ms_iUnknown005843B0;
    SND_M_UsndNewDelete
    CUnknown0047DFF0(CUnknown0047DC80 *po_Samples)
        : m_p_stBuffer(NULL), m_uiPos(0), m_lState(ms_iUnknown005843B0), m_pfn_vProc(NULL), m_pvUser(NULL), m_poSamples(po_Samples->f_poAddUser()),
          m_poNext(NULL), m_bUnknown20(false), m_fVolume(1.0f), m_fPitch(1.0f), m_bUnknown2C(false)
    {
        ms_oUnknown00626CA8.f_vEnter();
        ms_oUnknown00626CA0.push_front(this);
        ms_oUnknown00626CA8.f_vLeave();
    }
    virtual ~CUnknown0047DFF0() { m_poSamples->f_vRemoveUser(); }
    virtual bool fv_bUnknown4(void);
    virtual bool fv_bUnknown8(bool bUnknown);
    virtual unsigned int fv_uiUnknownC(void);
    bool FUN_0047DD40(int iFrom, int iTo)
    {
        return InterlockedCompareExchange((void **)&m_lState, (void *)iTo, (void *)iFrom) == (void *)iFrom ? true : false;
    }
    void f_vStop(void)
    {
        if (FUN_0047DD40(ms_iUnknown005843A0, ms_iUnknown005843AC) || FUN_0047DD40(ms_iUnknown005843A4, ms_iUnknown005843AC))
            return;
        if (FUN_0047DD40(ms_iUnknown0058439C, ms_iUnknown005843B0))
        {
            if (m_pfn_vProc)
                m_pfn_vProc(m_pvUser);
        }
        else if (FUN_0047DD40(ms_iUnknown005843A8, ms_iUnknown005843B0))
        {
            if (m_pfn_vProc)
                m_pfn_vProc(m_pvUser);
        }
    }
    void f_vSetProc(void (*pfn_vProc)(void *), void *pv_User)
    {
        m_pvUser = pv_User;
        m_pfn_vProc = pfn_vProc;
    }
    bool f_bIsRunning(void) { return InterlockedExchangeAdd(&m_lState, 0) != ms_iUnknown005843B0 ? true : false; }
    void f_vReleaseBuffer(void)
    {
        m_p_stBuffer->Stop();

        unsigned int uiPos = fn_uiGetPos(m_p_stBuffer);

        m_uiPos = uiPos;
        m_poSamples->f_vAddBuffer(m_p_stBuffer);
        m_p_stBuffer = NULL;
    }
    void f_vCallProc(void)
    {
        if (m_pfn_vProc)
            m_pfn_vProc(m_pvUser);
    }
    bool f_bUpdate(void)
    {
        return fn_bSetVolume(m_p_stBuffer, m_fVolume) && fn_bSetFrequency(m_p_stBuffer, m_poSamples->m_stFormat.nSamplesPerSec * m_fPitch);
    }
    IDirectSoundBuffer *m_p_stBuffer;
    unsigned int        m_uiPos;
    long                m_lState;
    void              (*m_pfn_vProc)(void *);
    void               *m_pvUser;
    CUnknown0047DC80   *m_poSamples;
    CUnknown0047DFF0   *m_poNext;
    bool                m_bUnknown20;
    float               m_fVolume;
    float               m_fPitch;
    bool                m_bUnknown2C;
    static slist_class<CUnknown0047DFF0 *> ms_oUnknown00626CA0;
    static CCritSect                 ms_oUnknown00626CA8;
};

class CUnknown0047DEA0 : public CUnknown0047DFF0
{
public:
    CUnknown0047DEA0(CUnknown0047DC80 *po_Samples) : CUnknown0047DFF0(po_Samples), m_fPan(0.5f) {}
    virtual bool fv_bUnknown8(bool bUnknown);
    virtual unsigned int fv_uiUnknownC(void);
    float m_fPan;
};

class CUnknown0047DA30 : public CUnknown0046FD30
{
public:
    CUnknown0047DA30(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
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
    void FUN_0047E610(void);
    CUnknown0047DEA0 *f_poGetSound(void)
    {
        CUnknown0047DEA0 *po_Sound = m_oSounds.front();

        m_oSounds.pop_front();
        return po_Sound;
    }
    sUnknown0047DA30 m_oFormat;
    unsigned int     m_uiUnknown14;
    unsigned int              m_uiNbSamples;
    bool                      m_bUnknown1C;
    slist<CUnknown0047DEA0 *> m_oSounds;
    CUnknown0058476C         *m_poSource;
    CUnknown0047DC80         *m_poSamples;
};

class CUnknown0048EB10;

class CUnknown0048EE80 : public CUnknown0047DFF0
{
public:
    CUnknown0048EE80(CUnknown0047DC80 *po_Samples)
        : CUnknown0047DFF0(po_Samples), m_fPan(0.5f), m_poStream(NULL), m_hEvent(NULL), m_iNbBytes(0), m_bSecondHalf(true),
          m_bSilent(false)
    {
        m_hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    }
    virtual ~CUnknown0048EE80() { CloseHandle(m_hEvent); }
    virtual bool fv_bUnknown4(void);
    virtual bool fv_bUnknown8(bool bUnknown);
    virtual unsigned int fv_uiUnknownC(void);
    bool FUN_0048F2E0(unsigned int uiSize);
    static bool fs_bSetNotify(IDirectSoundBuffer *p_stBuffer, DSBPOSITIONNOTIFY *a_stNotify, unsigned int uiNb)
    {
        bool bOk = true;
        IDirectSoundNotify *p_stNotify = NULL;

        if (p_stBuffer->QueryInterface(IID_IDirectSoundNotify, (void **)&p_stNotify) < 0 || p_stNotify->SetNotificationPositions(uiNb, a_stNotify) < 0)
            bOk = false;
        if (p_stNotify)
            p_stNotify->Release();
        return bOk;
    }
    bool f_bStart(CUnknown0048EB10 *po_Stream)
    {
        m_oCritSect.f_vEnter();
        m_poStream = po_Stream;
        m_bSecondHalf = true;
        m_oCritSect.f_vLeave();
        m_bUnknown2C = true;
        return FUN_0047DD40(ms_iUnknown005843B0, ms_iUnknown0058439C);
    }
    void f_vSetStream(CUnknown0048EB10 *po_Stream)
    {
        m_oCritSect.f_vEnter();
        m_poStream = po_Stream;
        m_oCritSect.f_vLeave();
    }
    void f_vSetSilent(bool bSilent)
    {
        m_oCritSect.f_vEnter();
        m_bSilent = bSilent;
        m_oCritSect.f_vLeave();
    }
    float             m_fPan;
    CUnknown0048EB10 *m_poStream;
    HANDLE            m_hEvent;
    int               m_iNbBytes;
    bool              m_bSecondHalf;
    bool              m_bSilent;
    CCritSect         m_oCritSect;
};

class CUnknown0048EB10 : public CUnknown0046FD30
{
public:
    CUnknown0048EB10(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    virtual ~CUnknown0048EB10();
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
    unsigned int FUN_0048EBD0(void *pv_Data);
    sUnknown0047DA30 m_oFormat;
    unsigned int     m_uiUnknown14;
    unsigned int      m_uiNbSamples;
    CUnknown0048EE80 *m_poSound;
    CUnknown0058476C *m_poSource;
    CUnknown0047DC80 *m_poSamples;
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
    static const CClassInfo &ms_oClassInfo;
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
    virtual ~CUnknown00486020();
};

class CUnknown00487240 : public CNotifTarget
{
public:
    typedef void (*tdfnProc)(void *);
    static void *FUN_00509FC0(CNotifTarget *po_This);
    static tdfnProc FUN_00487230(void);
    static void FUN_00487240(void *pv_This);
};

class CUnknown0047D610 : public CUnknown00486020
{
public:
    CUnknown0047D610(CPCWavResData &ro_ResData);
    virtual ~CUnknown0047D610() {}
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param) {}
};

class CUnknown0047D480 : public CUnknown00486020, public CNotifTarget
{
public:
    CUnknown0047D480(CPCWavResData &ro_ResData);
    virtual ~CUnknown0047D480();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    CNotifTarget *m_poUnknown28;
};

class CUnknown00486E80 : public CNotifTarget, public CUnknown0046FD30
{
public:
    CUnknown00486E80(const sUnknown0047DA30 &ro_Format);
    virtual ~CUnknown00486E80();
    SND_M_UsndNewDelete
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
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
    CUnknown0048E7B0  m_oAhead;
    CUnknown00486080  m_oMarkers;
    CUnknown00486080  m_oMarkers2;
    CUnknown0048E4E0  m_oDump;
    void             *m_pvHandle;
    bool              m_bWaiting;
    CUnknown0048EB10 *m_poStream;
};

struct tdstMarkerTarget
{
    const sstring *m_po_Name;
    CNotifTarget  *m_poTarget;
};

class CPCStreamWavResObj : public CUnknown00486020, public CNotifTarget
{
public:
    CPCStreamWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCStreamWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    void FUN_0047C920(CPCStreamWavResObj *po_Other);
    void FUN_0047D050(const sstring *po_Name, CNotifTarget *po_Target);
    CSrcFlow         *m_poFlow;
    CCritSect         m_oCritSect;
    CSrcFlow         *m_poFile;
    CUnknown00584770 *m_poSource;
    CPCStreamWavResObj *m_poNext;
    CNotifTarget     *m_poEndTarget;
    int               a6_iUnknown40[6];
    tdoMarkers        m_oMarkers;
    tdoMarkers        m_oMarkers64;
    CNotifTarget     *m_poLoopTarget;
    CNotifTarget     *m_poAllTarget;
    CNotifTarget     *m_poNameTarget;
    const sstring    *m_poName;
    int               m_iPos;
};
}

#endif
