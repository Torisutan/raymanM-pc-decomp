#include "NET/netbits.hpp"
#include <math.h>

CUnknown00544800::CUnknown00544800(unsigned char *p_ucData, unsigned int uiNbBytes)
    : m_p_ucData(p_ucData), m_iNbBits(uiNbBytes * 8), m_ulCurrent(0), m_iNbCurrent(0)
{
}

long FUN_00544830(CUnknown00544800 *po_Bits)
{
    if (po_Bits->m_iNbBits < 32)
    {
        po_Bits->m_iNbBits = 0;
        return 0;
    }

    return (FUN_005448A0(po_Bits, 16) << 16) | FUN_005448A0(po_Bits, 16);
}

long FUN_00544870(CUnknown00544800 *po_Bits, unsigned int uiNbBits)
{
    int iShift = 32 - uiNbBits;

    return (long)(FUN_005448A0(po_Bits, uiNbBits) << iShift) >> iShift;
}

unsigned long FUN_005448A0(CUnknown00544800 *po_Bits, int iNbBits)
{
    unsigned long ulValue;

    po_Bits->m_iNbBits -= iNbBits;
    if (po_Bits->m_iNbBits < 0)
    {
        po_Bits->m_iNbBits = 0;
        return 0;
    }
    ulValue = po_Bits->m_ulCurrent;
    iNbBits -= po_Bits->m_iNbCurrent;
    while (iNbBits > 0)
    {
        ulValue = (ulValue << 8) | *po_Bits->m_p_ucData++;
        iNbBits -= 8;
    }
    if (iNbBits)
    {
        iNbBits = -iNbBits;
        po_Bits->m_ulCurrent = ulValue & (0xFFFFFFFF >> (32 - iNbBits));
        po_Bits->m_iNbCurrent = iNbBits;
        ulValue >>= iNbBits;
    }
    else
    {
        po_Bits->m_iNbCurrent = 0;
        po_Bits->m_ulCurrent = 0;
    }
    return ulValue;
}

void FUN_00544920(CUnknown00544800 *po_Bits, unsigned char *p_ucData, unsigned int uiNbBytes)
{
    if (po_Bits->m_iNbBits < (int)(uiNbBytes * 8))
    {
        po_Bits->m_iNbBits = 0;
        return;
    }
    unsigned char *p_ucByte = p_ucData;

    while (uiNbBytes--)
        *p_ucByte++ = (unsigned char)FUN_005448A0(po_Bits, 8);
}

void FUN_00544970(CUnknown00544800 *po_Bits, unsigned char *p_ucData, unsigned int uiNbBits)
{
    if (po_Bits->m_iNbBits < (int)uiNbBits)
    {
        po_Bits->m_iNbBits = 0;
        return;
    }

    unsigned int uiNbBytes = uiNbBits >> 3;
    unsigned int uiRest = uiNbBits & 7;

    FUN_00544920(po_Bits, p_ucData, uiNbBytes);
    if (uiRest)
        p_ucData[uiNbBytes] = (unsigned char)FUN_005448A0(po_Bits, uiRest);
}

unsigned int FUN_005449C0(CUnknown00544800 *po_Bits, char *szText, int iNbBits)
{
    unsigned int uiLength = FUN_005448A0(po_Bits, iNbBits);

    FUN_00544920(po_Bits, (unsigned char *)szText, uiLength);
    szText[uiLength] = 0;
    return uiLength;
}

void FUN_005449F0(CUnknown00544800 *po_Bits, unsigned int uiNbBits)
{
    if (po_Bits->m_iNbBits < (int)uiNbBits)
    {
        po_Bits->m_iNbBits = 0;
        return;
    }
    if (uiNbBits > 15)
    {
        unsigned int uiNbBytes = (uiNbBits >> 3) - 1;

        po_Bits->m_p_ucData += uiNbBytes;
        po_Bits->m_iNbBits -= uiNbBytes * 8;
        uiNbBits -= uiNbBytes * 8;
    }
    if (uiNbBits)
        FUN_005448A0(po_Bits, uiNbBits);
}

CUnknown00544A40::CUnknown00544A40(unsigned int uiNbBits)
{
    m_oData.reserve((uiNbBits + 7) >> 3);
    m_ulCurrent = 0;
    m_uiNbCurrent = 0;
}

void FUN_00544B00(CUnknown00544A40 *po_Bits, unsigned long ulValue)
{
    FUN_00544B60(po_Bits, ulValue >> 16, 16);
    FUN_00544B60(po_Bits, ulValue & 0xFFFF, 16);
}

void FUN_00544B30(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    FUN_00544B60(po_Bits, ulValue & (0xFFFFFFFF >> (32 - uiNbBits)), uiNbBits);
}

void FUN_00544B60(CUnknown00544A40 *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    uiNbBits += po_Bits->m_uiNbCurrent;
    ulValue = (ulValue << (32 - uiNbBits)) | po_Bits->m_ulCurrent;
    while (uiNbBits > 7)
    {
        po_Bits->m_oData.push_back((unsigned char)(ulValue >> 24));
        ulValue <<= 8;
        uiNbBits -= 8;
    }
    po_Bits->m_ulCurrent = ulValue;
    po_Bits->m_uiNbCurrent = uiNbBits;
}

void FUN_00544C90(CUnknown00544A40 *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBytes)
{
    const unsigned char *p_ucByte = p_ucData;

    while (uiNbBytes--)
        FUN_00544B60(po_Bits, *p_ucByte++, 8);
}

void FUN_00544CC0(CUnknown00544A40 *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBits)
{
    unsigned int uiNbBytes = uiNbBits >> 3;
    unsigned int uiRest = uiNbBits & 7;

    while (uiNbBytes--)
        FUN_00544B60(po_Bits, *p_ucData++, 8);
    if (uiRest)
        FUN_00544B60(po_Bits, *p_ucData >> (8 - uiRest), uiRest);
}

void FUN_00544D20(CUnknown00544A40 *po_Bits, const char *szText, unsigned int uiNbBits)
{
    unsigned int uiLength = strlen(szText);

    FUN_00544B60(po_Bits, uiLength, uiNbBits);
    FUN_00544C90(po_Bits, (const unsigned char *)szText, uiLength);
}

void FUN_00544D60(CUnknown00544A40 *po_Bits, CUnknown00544A40 *po_Other)
{
    FUN_00544C90(po_Bits, po_Other->m_oData.begin(), po_Other->m_oData.size());
    if (po_Other->m_uiNbCurrent)
        FUN_00544B60(po_Bits, po_Other->m_ulCurrent >> (32 - po_Other->m_uiNbCurrent), po_Other->m_uiNbCurrent);
}

unsigned int FUN_00544DA0(CUnknown00544A40 *po_Bits)
{
    return po_Bits->m_oData.size() * 8 + po_Bits->m_uiNbCurrent;
}

unsigned int FUN_00544DC0(CUnknown00544A40 *po_Bits)
{
    return po_Bits->m_oData.size() + (po_Bits->m_uiNbCurrent ? 1 : 0);
}

int FUN_00544DE0(CUnknown00544800 *po_Bits)
{
    return po_Bits->m_iNbBits + po_Bits->m_iNbCurrent;
}

void FUN_00544DF0(CUnknown00544A40 *po_Bits)
{
    if (po_Bits->m_uiNbCurrent)
    {
        po_Bits->m_oData.push_back((unsigned char)(po_Bits->m_ulCurrent >> 24));
        po_Bits->m_uiNbCurrent = 0;
    }
}

float FUN_00544EC0(CUnknown00544800 *po_Bits, unsigned int uiNbBits, unsigned int uiNbDecimalBits)
{
    long lValue;

    if (uiNbBits + uiNbDecimalBits < 24)
        lValue = FUN_00544870(po_Bits, uiNbBits + uiNbDecimalBits);
    else
        lValue = FUN_00544830(po_Bits);
    return (float)ldexp(lValue, -(int)uiNbDecimalBits);
}

void FUN_00544F10(CUnknown00544A40 *po_Bits, float fValue, unsigned int uiNbBits, unsigned int uiNbDecimalBits)
{
    long lValue = (long)ldexp(fValue, uiNbDecimalBits);

    if (uiNbBits + uiNbDecimalBits < 24)
        FUN_00544B30(po_Bits, lValue, uiNbBits + uiNbDecimalBits);
    else
        FUN_00544B00(po_Bits, lValue);
}

void CUnknown00544800::FUN_00544F60(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits)
{
    unsigned char *p_ucByte = p_ucData + (uiFirstBit >> 3);
    unsigned int   uiBit = uiFirstBit & 7;

    if (uiBit)
    {
        unsigned int uiRest = 8 - uiBit;

        *p_ucByte &= ~((1 << uiRest) - 1);
        if (uiRest <= uiNbBits)
        {
            *p_ucByte++ |= FUN_005448A0(this, uiRest);
            uiNbBits -= uiRest;
        }
        else
        {
            *p_ucByte |= FUN_005448A0(this, uiNbBits) << (uiRest - uiNbBits);
            return;
        }
    }
    while (uiNbBits > 8)
    {
        *p_ucByte++ = (unsigned char)FUN_005448A0(this, 8);
        uiNbBits -= 8;
    }
    if (uiNbBits)
        *p_ucByte = (unsigned char)FUN_005448A0(this, uiNbBits) << (8 - uiNbBits);
}

void CUnknown00544A40::FUN_00545010(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits)
{
    unsigned char *p_ucByte = p_ucData + (uiFirstBit >> 3);
    unsigned int   uiBit = uiFirstBit & 7;

    if (uiBit)
    {
        unsigned int uiRest = 8 - uiBit;
        unsigned int uiValue = *p_ucByte++ & ((1 << uiRest) - 1);

        if (uiRest <= uiNbBits)
        {
            FUN_00544B60(this, uiValue, uiRest);
            uiNbBits -= uiRest;
        }
        else
            FUN_00544B60(this, uiValue >> (uiRest - uiNbBits), uiNbBits);
    }
    while (uiNbBits >= 8)
    {
        FUN_00544B60(this, *p_ucByte++, 8);
        uiNbBits -= 8;
    }
    if (uiNbBits)
        FUN_00544B60(this, *p_ucByte >> (8 - uiNbBits), uiNbBits);
}

unsigned char *fn_p_ucUnknown00544A40Data(CUnknown00544A40 *po_Bits)
{
    return po_Bits->m_oData.begin();
}
