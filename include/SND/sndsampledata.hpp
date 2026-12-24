#ifndef SND_SNDSAMPLEDATA_HPP
#define SND_SNDSAMPLEDATA_HPP

#include <windows.h>
#include "SND/sndflow.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndcprogramresobj.hpp"

namespace usnd
{

struct sUnknown0047DA30
{
    sUnknown0047DA30(void) : m_iUnknown0(0), m_uiNbChannels(0), m_uiFrequency(0), m_ucNbBits(0), m_uwNbBlockBytes(0) {}
    int            m_iUnknown0;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

struct sUnknown0047D810
{
    void                   *m_pvData;
    unsigned int            m_uiNbSamples;
    const sUnknown0047DA30 *m_p_stFormat;
};

class CUnknown0058476C
{
public:
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End) = 0;
};

class CUnknown00584760
{
public:
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown) = 0;
};

class CUnknown00584770 : public CUnknown0058476C
{
public:
    SND_M_UsndNewDelete
    virtual ~CUnknown00584770() {}
};

class CUnknown0047D990 : public CUnknown00584770
{
public:
    CUnknown0047D990(CSrcFlow *po_Flow);
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    CSrcFlow *m_poFlow;
};

class CUnknown0047D7E0 : public CUnknown0058476C, public CUnknown00584760
{
public:
    CUnknown0047D7E0(void) {}
    ~CUnknown0047D7E0() {}
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    unsigned int      m_uiUnknown8;
    unsigned int      m_uiNbSamples;
    CUnknown0058476C *m_poSource;
};

class CUnknown00487250 : public CUnknown00584760, public CUnknown0058476C
{
public:
    CUnknown00487250(unsigned int uiNbSamples) : m_uiUnknown8(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_bDone(false), m_poSource(NULL) {}
    ~CUnknown00487250();
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    unsigned int      m_uiUnknown8;
    unsigned int      m_uiNbSamples;
    bool              m_bDone;
    CUnknown0058476C *m_poSource;
};

class CUnknown004875D0 : public CUnknown0058476C, public CUnknown00584760
{
public:
    CUnknown004875D0(const sUnknown0047DA30 &ro_Format, unsigned int uiNbSamples, unsigned int uiNbBlocks);
    ~CUnknown004875D0();
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    void FUN_00487690(sUnknown0047D810 &ro_Data, unsigned int uiSize);
    bool FUN_00487710(void);
    unsigned int      m_uiUnknown8;
    unsigned int      m_uiNbSamples;
    unsigned int      m_uiNbBlocks;
    unsigned char    *m_p_ucBuffer;
    unsigned char    *m_p_ucEnd;
    unsigned char    *m_p_ucRead;
    unsigned char    *m_p_ucWrite;
    unsigned int      m_uiNbBytes;
    bool              m_bEnd;
    sUnknown0047DA30  m_oFormat;
    CUnknown0058476C *m_poSource;
};

class CUnknown0048E5A0
{
public:
    CUnknown0048E5A0(void);
    ~CUnknown0048E5A0();
    unsigned int FUN_0048E630(void **p_pvData);
    void FUN_0048E680(unsigned int uiSize);
    unsigned int FUN_0048E6D0(void **p_pvData);
    void FUN_0048E740(unsigned int uiSize);
    bool FUN_0048E790(void);
    CCritSect    m_oCritSect;
    char        *m_pcBuffer;
    char        *m_pcRead;
    char        *m_pcWrite;
    unsigned int m_uiSize;
    bool         m_bEmpty;
    char        *m_pcEnd;
};

class CUnknown0048E7B0 : public CUnknown00584760, public CUnknown0058476C, public CNotifTarget
{
public:
    CUnknown0048E7B0(void);
    ~CUnknown0048E7B0();
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    void FUN_0048EA10(void);
    void FUN_0048EA50(void);
    bool FUN_0048EAD0(void);
    void FUN_0048EAF0(void);
    CUnknown0048E5A0  m_oRing;
    CTimer            m_oTimer;
    sUnknown0047DA30  m_oFormat;
    CNotifTarget     *m_poTarget;
    CUnknown0058476C *m_poSource;
    unsigned int      m_uiUnknown50;
    bool              m_bEnd;
    bool              m_bUnknown55;
};

class CUnknown0048E4E0 : public CUnknown0058476C, public CUnknown00584760
{
public:
    CUnknown0048E4E0(void);
    ~CUnknown0048E4E0();
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    CStdFileDestFlow  m_oFile;
    unsigned int      m_uiUnknown24;
    bool              m_bWrite;
    CUnknown0058476C *m_poSource;
};

class CUnknown00487330
{
public:
    virtual ~CUnknown00487330() {}
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize) = 0;
};
class CUnknown004872E0 : public CUnknown00487330
{
public:
    SND_M_UsndNewDelete
    CUnknown004872E0(CSrcFlow *po_Flow);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize);
    CSrcFlow *m_poFlow;
};
class CUnknown0048F6A0
{
public:
    SND_M_UsndNewDelete
    CUnknown0048F6A0(void);
    ~CUnknown0048F6A0();
    bool FUN_0048F750(CUnknown00487330 *po_Reader, unsigned int uiUnknown);
    unsigned int FUN_0048F950(void *pv_Data, unsigned int uiNbChannels);
    void FUN_0048FEA0(void);
    int a21_iUnknown[21];
};

class CUnknown00487370 : public CUnknown00584770
{
public:
    CUnknown00487370(CSrcFlow *po_Flow, unsigned int uiUnknown, unsigned int uiNbSamples);
    virtual ~CUnknown00487370();
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    CUnknown0048F6A0 *m_poDecoder;
    CUnknown004872E0 *m_poReader;
    unsigned int      m_uiNbSamples;
    unsigned int      m_uiPos;
};
}

#endif
