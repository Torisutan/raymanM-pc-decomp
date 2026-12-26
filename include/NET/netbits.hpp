#ifndef NET_NETBITS_HPP
#define NET_NETBITS_HPP

#include "NET/netstl.hpp"

template <unsigned int N> class CUnknownInlinedBits
{
public:
    CUnknownInlinedBits(void) {}
    CUnknownInlinedBits(unsigned long ulValue) : m_ulValue(ulValue) {}
    operator unsigned long() const { return m_ulValue; }
    CUnknownInlinedBits &operator++() { m_ulValue = (m_ulValue + 1) & ((1 << N) - 1); return *this; }
    unsigned long m_ulValue;
};

class CUnknown00544800
{
public:
    CUnknown00544800(unsigned char *p_ucData, unsigned int uiNbBytes);
    unsigned long FUN_00542600(unsigned int uiNbBits);
    void FUN_00544F60(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits);
    unsigned char *m_p_ucData;
    int            m_iNbBits;
    unsigned long  m_ulCurrent;
    int            m_iNbCurrent;
};

class CUnknownNetMemory
{
public:
    void *operator new(size_t uiSize) { return HMU_fn_p_vMalloc(uiSize, 1); }
    void operator delete(void *p_vMem) { if (p_vMem) HMU_fn_vFree(&p_vMem, 1); }
};

class CUnknown00544A40 : public CUnknownNetMemory
{
public:
    CUnknown00544A40(unsigned int uiNbBits);
    void FUN_00542290(unsigned long ulValue, unsigned int uiNbBits);
    void FUN_00545010(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits);
    CUnknownVector<unsigned char> m_oData;
    unsigned long               m_ulCurrent;
    unsigned int                m_uiNbCurrent;
};

class CUnknown005451A0 : public CUnknown00544A40
{
public:
    CUnknown005451A0(unsigned int uiNbBits) : CUnknown00544A40(uiNbBits) {}
};

extern "C"
{
long          FUN_00544830(CUnknown00544800 *po_Bits);
long          FUN_00544870(CUnknown00544800 *po_Bits, unsigned int uiNbBits);
unsigned long FUN_005448A0(CUnknown00544800 *po_Bits, int iNbBits);
void          FUN_00544920(CUnknown00544800 *po_Bits, unsigned char *p_ucData, unsigned int uiNbBytes);
void          FUN_00544970(CUnknown00544800 *po_Bits, unsigned char *p_ucData, unsigned int uiNbBits);
unsigned int  FUN_005449C0(CUnknown00544800 *po_Bits, char *szText, int iNbBits);
void          FUN_005449F0(CUnknown00544800 *po_Bits, unsigned int uiNbBits);
void          FUN_00544B00(CUnknown00544A40 *po_Bits, unsigned long ulValue);
void          FUN_00544B30(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits);
void          FUN_00544B60(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits);
void          FUN_00544C90(CUnknown00544A40 *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBytes);
void          FUN_00544CC0(CUnknown00544A40 *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBits);
void          FUN_00544D20(CUnknown00544A40 *po_Bits, const char *szText, unsigned int uiNbBits);
void          FUN_00544D60(CUnknown00544A40 *po_Bits, CUnknown00544A40 *po_Other);
unsigned char *fn_p_ucUnknown00544A40Data(CUnknown00544A40 *po_Bits);
unsigned int  FUN_00544DA0(CUnknown00544A40 *po_Bits);
unsigned int  FUN_00544DC0(CUnknown00544A40 *po_Bits);
int           FUN_00544DE0(CUnknown00544800 *po_Bits);
void          FUN_00544DF0(CUnknown00544A40 *po_Bits);
float         FUN_00544EC0(CUnknown00544800 *po_Bits, unsigned int uiNbBits, unsigned int uiNbDecimalBits);
void          FUN_00544F10(CUnknown00544A40 *po_Bits, float fValue, unsigned int uiNbBits, unsigned int uiNbDecimalBits);
}

inline void fn_vUnknownInlinedByte(CUnknown00544A40 *po_Bits, unsigned long ulValue)
{
    FUN_00544B60(po_Bits, ulValue, 8);
}

inline void fn_vUnknownInlinedPieces(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    do
    {
        FUN_00544B60(po_Bits, ulValue & ((1 << uiNbBits) - 1), uiNbBits);
        ulValue >>= uiNbBits;

        bool bMore = ulValue != 0;

        FUN_00544B60(po_Bits, bMore, 1);
    } while (ulValue);
}

inline unsigned long fn_ulUnknownInlinedPiecesOf(CUnknown00544800 *po_Bits, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned long ulValue = 0;

    do
    {
        ulValue |= FUN_005448A0(po_Bits, uiNbBits) << iShift;
        iShift += uiNbBits;
    } while (FUN_005448A0(po_Bits, 1));
    return ulValue;
}

inline void fn_vUnknownInlinedBit(CUnknown00544A40 *po_Bits, bool bValue)
{
    FUN_00544B60(po_Bits, bValue, 1);
}

inline void fn_vUnknownInlinedPiecesTo(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    do
    {
        unsigned long ulPiece = ulValue & ((1 << uiNbBits) - 1);

        FUN_00544B60(po_Bits, ulPiece, uiNbBits);
        ulValue >>= uiNbBits;
        fn_vUnknownInlinedBit(po_Bits, ulValue != 0);
    } while (ulValue);
}

inline void fn_vUnknownInlinedPiecesOf(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    do
    {
        po_Bits->FUN_00542290(ulValue & ((1 << uiNbBits) - 1), uiNbBits);
        ulValue >>= uiNbBits;
        fn_vUnknownInlinedBit(po_Bits, ulValue != 0);
    } while (ulValue);
}

inline unsigned long fn_ulUnknownInlinedPieces(CUnknown00544800 *po_Bits, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned long ulValue = 0;

    do
    {
        ulValue |= po_Bits->FUN_00542600(uiNbBits) << iShift;
        iShift += uiNbBits;
    } while (FUN_005448A0(po_Bits, 1));
    return ulValue;
}

#endif
