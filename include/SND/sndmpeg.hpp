#ifndef SND_SNDMPEG_HPP
#define SND_SNDMPEG_HPP

#include "SND/sndsampledata.hpp"

namespace usnd
{

enum { MPEG_C_Both = 0, MPEG_C_Left = 1, MPEG_C_Right = 2 };

enum { MPEG_C_Stereo = 0, MPEG_C_JointStereo = 1, MPEG_C_DualChannel = 2, MPEG_C_SingleChannel = 3 };

class CUnknown0049A610
{
public:
    CUnknown0049A610(void) { m_uwCrc = 0xFFFF; }
    void FUN_0049A610(unsigned int uiBits, unsigned int uiNbBits);
    unsigned short f_uwGetCrc(void)
    {
        unsigned short uwCrc = m_uwCrc;

        m_uwCrc = 0xFFFF;
        return uwCrc;
    }
    unsigned short m_uwCrc;
};

class CUnknown004992E0
{
public:
    CUnknown004992E0(CUnknown00487330 *po_Reader, unsigned int uiUnknown);
    bool FUN_00499320(unsigned int *p_uiHeader, int iSync);
    ~CUnknown004992E0();
    bool FUN_00499420(unsigned int uiSize);
    unsigned int FUN_004994A0(unsigned int uiNbBits);
    void FUN_00499540(unsigned int uiSyncWord);
    bool f_bRead(void *pv_Data, unsigned int uiSize, unsigned int *p_uiNbRead)
    {
        if (!m_poReader)
            return false;
        *p_uiNbRead = m_poReader->fv_uiRead(pv_Data, uiSize);
        return *p_uiNbRead == uiSize;
    }
    CUnknown00487330 *m_poReader;
    unsigned int      m_uiUnknown4;
    unsigned int      m_a433_uiBuffer[433];
    unsigned int      m_uiFrameSize;
    unsigned int     *m_p_uiWord;
    unsigned int      m_uiBit;
    unsigned int      m_uiSyncWord;
    bool              m_bSingleChannel;
    int               m_iCurrentFrame;
    bool              m_bUnknown6E4;
};

class CUnknown00494C30
{
public:
    CUnknown00494C30(void);
    ~CUnknown00494C30();
    bool FUN_00494C60(CUnknown004992E0 *po_Stream, CUnknown0049A610 **ppo_Crc);
    unsigned int FUN_00494E50(void);
    unsigned int f_uiGetLayer(void) const { return m_uiLayer; }
    unsigned int f_uiGetVersion(void) const { return m_uiVersion; }
    unsigned int f_uiGetSampleRate(void) const { return m_uiSampleRate; }
    unsigned int f_uiGetModeExtension(void) const { return m_uiModeExtension; }
    unsigned int f_uiGetNbSlots(void) const { return m_uiNbSlots; }
    int f_iGetMode(void) const { return m_iMode; }
    unsigned int f_uiGetNbSubBands(void) const { return m_uiNbSubBands; }
    unsigned int f_uiGetStereoBound(void) const { return m_uiStereoBound; }
    bool f_bCheckSumOk(void) { return m_uwCheckSum == m_poCrc->f_uwGetCrc(); }
    unsigned int      m_uiLayer;
    unsigned int      m_uiProtection;
    unsigned int      m_uiBitRate;
    unsigned int      m_uiPadding;
    unsigned int      m_uiModeExtension;
    unsigned int      m_uiVersion;
    int               m_iMode;
    unsigned int      m_uiSampleRate;
    unsigned int      m_uiNbSubBands;
    unsigned int      m_uiStereoBound;
    bool              m_bCopyright;
    bool              m_bOriginal;
    bool              m_bInitialSync;
    CUnknown0049A610 *m_poCrc;
    unsigned int     *m_p_uiOffsets;
    unsigned short    m_uwCheckSum;
    unsigned int      m_uiFrameSize;
    unsigned int      m_uiNbSlots;
};

class CUnknown0048F6F0;

class CUnknown004975B0
{
public:
    CUnknown004975B0(unsigned int uiNbChannels, CUnknown0048F6F0 *po_Args);
    ~CUnknown004975B0();
    float *FUN_00497630(unsigned int *p_uiSize);
    void f_vAppend(unsigned int uiChannel, float fSample)
    {
        *(float *)((char *)m_p_fBuffer + m_a2_uiPos[uiChannel]) = fSample;
        m_a2_uiPos[uiChannel] += m_uiNbChannels << 2;
    }
    void FUN_0056FD50(int iUnknown);
    unsigned int m_a2_uiPos[2];
    unsigned int m_uiNbChannels;
    unsigned int m_uiSize;
    float       *m_p_fBuffer;
};
CUnknown004975B0 *FUN_00497680(CUnknown0048F6F0 *po_Args);

class CUnknown00497730
{
public:
    CUnknown00497730(unsigned int uiChannel, float fScale);
    void FUN_00497760(void);
    void FUN_004977C0(void);
    void FUN_00498620(CUnknown004975B0 *po_Buffer);
    void FUN_00499280(CUnknown004975B0 *po_Buffer);
    void f_vInputSample(float fSample, unsigned int uiSubBand) { m_a32_fSamples[uiSubBand] = fSample; }
    float        m_a512_fV1[512];
    float        m_a512_fV2[512];
    float       *m_p_fV;
    unsigned int m_uiPos;
    float        m_a32_fSamples[32];
    unsigned int m_uiChannel;
    float        m_fScale;
};

void FUN_0048F5F0(short *p_wDest, const float *p_fSource, unsigned int uiNb);
void FUN_0048F660(short *p_wDest, const float *p_fSource, unsigned int uiNb);

class CUnknown0058835C
{
public:
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc) = 0;
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header) = 0;
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream) = 0;
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2) = 0;
};

class CUnknown0049A050 : public CUnknown0058835C
{
public:
    CUnknown0049A050(unsigned int uiSubBand);
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc);
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header);
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream);
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2);
    unsigned int m_uiSubBand;
    unsigned int m_uiSample;
    unsigned int m_uiAllocation;
    float        m_fScale;
    unsigned int m_uiNbBits;
    float        m_fSample;
    float        m_fFactor;
    float        m_fOffset;
};

class CUnknown0049A180 : public CUnknown0049A050
{
public:
    CUnknown0049A180(unsigned int uiSubBand);
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc);
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header);
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream);
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2);
    float m_fScale2;
};

class CUnknown0049A290 : public CUnknown0049A050
{
public:
    CUnknown0049A290(unsigned int uiSubBand);
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc);
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header);
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream);
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2);
    unsigned int m_uiAllocation2;
    float        m_fScale2;
    unsigned int m_uiNbBits2;
    float        m_fSample2;
    float        m_fFactor2;
    float        m_fOffset2;
};

class CUnknown00499590 : public CUnknown0058835C
{
public:
    CUnknown00499590(unsigned int uiSubBand);
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc);
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header);
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream);
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2);
    virtual void fv_vReadScaleSelection(CUnknown004992E0 *po_Stream, CUnknown0049A610 *po_Crc);
    unsigned int FUN_004995B0(CUnknown00494C30 *po_Header);
    void FUN_00499630(CUnknown00494C30 *po_Header, unsigned int uiAllocation, const float **pp_fTable, float *p_fFactor, unsigned int *p_uiNbBits, float *p_fC, float *p_fD);
    unsigned int m_uiSubBand;
    unsigned int m_uiAllocation;
    unsigned int m_uiSelection;
    float        m_fScale1;
    float        m_fScale2;
    float        m_fScale3;
    unsigned int m_uiNbBits;
    const float *m_p_fTable;
    float        m_fFactor;
    unsigned int m_uiGroup;
    unsigned int m_uiSample;
    float        m_a3_fSamples[3];
    float        m_fC;
    float        m_fD;
};

class CUnknown00499A90 : public CUnknown00499590
{
public:
    CUnknown00499A90(unsigned int uiSubBand);
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc);
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header);
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream);
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2);
    virtual void fv_vReadScaleSelection(CUnknown004992E0 *po_Stream, CUnknown0049A610 *po_Crc);
    unsigned int m_ui2Selection;
    float        m_f2Scale1;
    float        m_f2Scale2;
    float        m_f2Scale3;
};

class CUnknown00499CF0 : public CUnknown00499590
{
public:
    CUnknown00499CF0(unsigned int uiSubBand);
    virtual void fv_vReadAllocation(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown0049A610 *po_Crc);
    virtual void fv_vReadScale(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header);
    virtual bool fv_bReadSample(CUnknown004992E0 *po_Stream);
    virtual bool fv_bPutSample(int iChannels, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2);
    virtual void fv_vReadScaleSelection(CUnknown004992E0 *po_Stream, CUnknown0049A610 *po_Crc);
    unsigned int m_ui2Allocation;
    unsigned int m_ui2Selection;
    float        m_f2Scale1;
    float        m_f2Scale2;
    float        m_f2Scale3;
    unsigned int m_uiUnknown58;
    unsigned int m_ui2NbBits;
    const float *m_p_f2Table;
    float        m_f2Factor;
    float        m_a3_f2Samples[3];
    float        m_f2C;
    float        m_f2D;
};

class CUnknown0049A660
{
public:
    CUnknown0049A660(void);
    ~CUnknown0049A660();
    unsigned int f_uiGetNbBitsRead(void) const { return m_uiNbBitsRead; }
    unsigned int FUN_0049A6F0(unsigned int uiNbBits);
    unsigned int FUN_0049A760(void);
    void FUN_0049A7B0(unsigned int uiValue);
    void FUN_0049A7D0(unsigned int uiNbBits);
    void FUN_0049A800(unsigned int uiNbBytes);
    unsigned int  m_uiOffset;
    unsigned int  m_uiNbBitsRead;
    unsigned int  m_uiWord;
    unsigned int *m_p_uiBuffer;
    unsigned int  m_uiBit;
    int          *m_p_iMasks;
};

typedef struct tdstMpegHuffman_
{
    char           m_a3_cName[3];
    unsigned int   m_uiNbX;
    unsigned int   m_uiNbY;
    unsigned int   m_uiNbLinBits;
    unsigned int   m_uiLinMax;
    int            m_iReference;
    unsigned int  *m_p_uiCodes;
    unsigned char *m_p_ucNbBits;
    unsigned char (*m_pa2_ucValues)[2];
    unsigned int   m_uiNbValues;
} tdstMpegHuffman;
int FUN_0049A820(const tdstMpegHuffman *p_stTable, int *p_iX, int *p_iY, int *p_iV, int *p_iW, CUnknown0049A660 *po_Reserve);
extern tdstMpegHuffman g_a34_stMpegHuffman[34];

typedef struct tdstMpegGranule_
{
    unsigned int m_uiNbBits;
    unsigned int m_uiNbBigValues;
    unsigned int m_uiGain;
    unsigned int m_uiScaleCompress;
    unsigned int m_uiWindowSwitching;
    unsigned int m_uiBlockType;
    unsigned int m_uiMixedBlocks;
    unsigned int m_a3_uiTables[3];
    unsigned int m_a3_uiGains[3];
    unsigned int m_uiRegion0;
    unsigned int m_uiRegion1;
    unsigned int m_uiPreFlag;
    unsigned int m_uiScaleShift;
    unsigned int m_uiCount1Table;
} tdstMpegGranule;
typedef struct tdstMpegSideInfo_
{
    unsigned int m_uiDataBegin;
    unsigned int m_uiPrivateBits;
    struct
    {
        unsigned int    m_a4_uiShared[4];
        tdstMpegGranule m_a2_stGranules[2];
    } m_a2_stChannels[2];
} tdstMpegSideInfo;
typedef struct tdstMpegScales_
{
    int m_a23_iLong[23];
    int m_a3a13_iShort[3][13];
} tdstMpegScales;

class CUnknown00494F70
{
public:
    CUnknown00494F70(CUnknown004992E0 *po_Stream, CUnknown00494C30 *po_Header, CUnknown00497730 *po_Filter1, CUnknown00497730 *po_Filter2, CUnknown004975B0 *po_Buffer, int iChannels);
    ~CUnknown00494F70();
    bool FUN_00495110(void);
    void FUN_00495730(unsigned int uiChannel, unsigned int uiGranule);
    void FUN_00495D30(unsigned int uiChannel, unsigned int uiGranule);
    void FUN_00495FC0(unsigned int uiChannel, unsigned int uiGranule);
    void FUN_00496100(unsigned int uiChannel, unsigned int uiGranule);
    void FUN_00496330(float *p_fSamples, unsigned int uiChannel, unsigned int uiGranule);
    void FUN_004965E0(float *p_fSamples, unsigned int uiChannel, unsigned int uiGranule);
    void FUN_00496740(unsigned int uiPos, unsigned int uiType, unsigned int uiSample);
    void FUN_004967C0(unsigned int uiGranule);
    void FUN_00497000(unsigned int uiChannel, unsigned int uiGranule);
    void FUN_004970C0(unsigned int uiChannel, unsigned int uiGranule);
    void FUN_004972B0(void);
    void FUN_00497300(void);
    int               m_a576_iValues[576];
    float             m_a2a32a18_fSamples[2][32][18];
    float             m_a2a32a18_fStereo[2][32][18];
    float             m_a576_fOut[576];
    float             m_a2a576_fPrevious[2][576];
    float             m_a2a576_fFactors[2][576];
    int               m_a2_iNbNonZero[2];
    CUnknown004992E0 *m_poStream;
    CUnknown00494C30 *m_poHeader;
    CUnknown00497730 *m_poFilter1;
    CUnknown00497730 *m_poFilter2;
    CUnknown004975B0 *m_poBuffer;
    int               m_iChannels;
    CUnknown0049A660  m_oReserve;
    tdstMpegSideInfo *m_p_stSideInfo;
    tdstMpegScales    m_a2_stScales[2];
    unsigned int      m_uiNbGranules;
    unsigned int      m_uiFrameStart;
    unsigned int      m_uiScalesStart;
    unsigned int      m_uiNbChannels;
    unsigned int      m_uiFirstChannel;
    unsigned int      m_uiLastChannel;
    unsigned int      m_uiSampleRate;
};
void FUN_0049AA50(float *p_fIn, float *p_fOut, int iBlockType);

extern const float g_a8192_fMpegPowers[8192];
extern const float g_a64_fMpegScales[64];

class CUnknown0049A600
{
public:
    CUnknown0049A600(unsigned int uiUnknown);
    bool         m_bUnknown0;
    unsigned int m_uiUnknown4;
};
}

#endif
