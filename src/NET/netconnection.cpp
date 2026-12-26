#include "NET/netbits.hpp"
#include "NET/netsession.hpp"
#include <windows.h>
#include <time.h>

#undef min
#undef max

struct tdstUnknownDeleteBits
{
    template <class _Tp> void operator()(_Tp &r_stMessage) { delete r_stMessage.m_po_Bits; }
};

CUnknown005426B0::CUnknown005426B0(void)
    : m_oUnknown20(1)
{
    m_oUnknown24 = 0;
    m_oUnknown28 = 0;
    m_ulUnknown2C = 0;
    m_ulUnknown30 = 0;
    m_ulUnknown34 = 0;
    m_ulUnknown40 = 0;
    m_ulUnknown3C = 0;
    m_ulUnknown44 = 0;
    m_ulUnknown48 = 0;
    m_ulUnknown4C = 0;
    m_ulNbUnknown50 = 0;
    m_ulNbUnknown54 = 0;
    m_ulStart = 0;
    m_ulNbUnknown70 = 0;
    m_ulStart2 = 0;
    m_ulLastRead = 0;
    m_ulLastRead2 = 0;
}

CUnknown005426B0::~CUnknown005426B0()
{
}

unsigned long CUnknown005426B0::FUN_00541D90(void)
{
    return FUN_005426A0() + m_ulUnknown30;
}

void CUnknown005426B0::FUN_00541DA0(void)
{
    m_oUnknown20 = 1;
    m_oUnknown24 = 0;
    m_oUnknown28 = 0;
    m_ulUnknown2C = 0;

    CUnknownVector<tdstUnknown00548100> &r_oUnknown8 = m_oUnknown8;

    _STL::for_each(r_oUnknown8.begin(), r_oUnknown8.end(), tdstUnknownDeleteBits());
    _STL::for_each(m_oUnknown14.begin(), m_oUnknown14.end(), tdstUnknownDeleteBits());
    m_oUnknown8.clear();
    m_oUnknown14.clear();
    m_ulUnknown3C = 0;
    m_ulUnknown44 = 0;
    m_ulUnknown48 = 0;
    m_ulUnknown4C = 0;
    m_ulNbUnknown50 = 0;
    m_ulNbUnknown54 = 0;
    m_ulStart = 0;
    m_ulNbUnknown70 = 0;
    m_ulStart2 = 0;
}

struct tdstUnknown00543C20
{
    bool operator()(const tdstUnknown00548240 &r_stFirst, const tdstUnknown00548240 &r_stSecond) { return r_stFirst.m_oUnknown8.m_ulFlag > r_stSecond.m_oUnknown8.m_ulFlag; }
};

struct tdstUnknown00542B50
{
    bool operator()(const tdstUnknown00548240 &r_stMessage) { return r_stMessage.m_ulUnknownC == 0; }
};

inline void fn_vUnknownInlinedLess(unsigned long &r_ulNb)
{
    r_ulNb = (r_ulNb - 1) & 15;
}

struct tdstUnknownInlinedCount
{
    void operator()(tdstUnknown00548240 &r_stMessage)
    {
        if (r_stMessage.m_ulUnknownC < 15)
            fn_vUnknownInlinedLess(r_stMessage.m_ulUnknownC);
    }
};

struct tdstUnknownInlinedDelete
{
    void operator()(tdstUnknown00548240 &r_stMessage) { r_stMessage.FUN_005422C0(); }
};

typedef CUnknownVector<tdstUnknown00548240> tdoUnknownMessages;

inline tdoUnknownMessages::iterator fn_oUnknownInlinedRemove(tdoUnknownMessages::iterator oFirst, tdoUnknownMessages::iterator oLast)
{
    return _STL::remove_if(oFirst, oLast, tdstUnknown00542B50());
}

inline void fn_vUnknownInlinedEraseFirst(tdoUnknownMessages &r_oMessages, tdoUnknownMessages::iterator oLast)
{
    r_oMessages.erase(r_oMessages.begin(), oLast);
}

inline void fn_vUnknownInlinedType(CUnknown00544A40 *po_Bits, CUnknown005480F0 oType) { po_Bits->FUN_00542290(oType.m_ulFlag, 4); }

inline void fn_vUnknownInlinedBits(CUnknown00544A40 *po_Bits, CUnknown00544A40 *po_From) { FUN_00544D60(po_Bits, po_From); }

inline void fn_vUnknownInlinedTime(CUnknown00544A40 *po_Bits, unsigned long ulTime) { FUN_00544B00(po_Bits, ulTime); }

inline void fn_vUnknownInlinedNumber(CUnknown00544A40 *po_Bits, CUnknownInlinedNumber oNumber) { FUN_00544B60(po_Bits, oNumber.m_ulValue, 24); }

void CUnknown005426B0::FUN_00541EA0(void)
{
    unsigned long ulTime = FUN_005426A0();

    if (ulTime == m_ulUnknown40)
        return;
    if (m_ulUnknown3C && ulTime - m_ulUnknown40 < m_ulUnknown3C)
    {
        _STL::for_each(m_oUnknown14.begin(), m_oUnknown14.end(), tdstUnknownInlinedDelete());
        m_oUnknown14.clear();
        return;
    }
    m_ulUnknown40 = ulTime;
    {
        _STL::auto_ptr<CUnknown005451A0> oBits;
        unsigned long                    ulNbMessages = 0;
        unsigned long                    ulNbBits = 0;

        if (!m_oUnknown8.empty())
        {
            oBits.__set(new CUnknown005451A0(0x2000));
            for (CUnknownVector<tdstUnknown00548100>::iterator oIt = m_oUnknown8.begin(); oIt != m_oUnknown8.end(); ++oIt)
            {
                unsigned long ulSize = FUN_00544DA0((*oIt).m_po_Bits) + 4;
                unsigned long ulNew = ulNbBits + ulSize;

                if (ulNew > 0x2000)
                    break;
                ulNbBits = ulNew;
                fn_vUnknownInlinedPiecesOf(oBits.get(), ulSize, 8);
                fn_vUnknownInlinedType(oBits.get(), (*oIt).m_oType);
                fn_vUnknownInlinedBits(oBits.get(), (*oIt).m_po_Bits);
                ulNbMessages++;
            }
        }
        if (!m_oUnknown14.empty())
        {
            if (!oBits.get())
                oBits.__set(new CUnknown005451A0(0x2000));
            _STL::stable_sort(m_oUnknown14.begin(), m_oUnknown14.end(), tdstUnknown00543C20());

            tdoUnknownMessages::iterator oIt = m_oUnknown14.begin();

            for (; oIt != m_oUnknown14.end(); ++oIt)
            {
                unsigned long ulSize = FUN_00544DA0((*oIt).m_po_Bits) + 4;
                unsigned long ulNew = ulNbBits + ulSize;

                if (ulNew > 0x2000)
                    break;
                ulNbBits = ulNew;
                fn_vUnknownInlinedType(oBits.get(), (*oIt).m_oType);
                fn_vUnknownInlinedBits(oBits.get(), (*oIt).m_po_Bits);
                (*oIt).fn_vUnknownInlinedDelete();
            }
            fn_vUnknownInlinedEraseFirst(m_oUnknown14, oIt);
            m_oUnknown14.erase(fn_oUnknownInlinedRemove(m_oUnknown14.begin(), m_oUnknown14.end()), m_oUnknown14.end());
            _STL::for_each(m_oUnknown14.begin(), m_oUnknown14.end(), tdstUnknownInlinedCount());
        }
        if (oBits.get())
        {
            CUnknown00544A40 oMessage(FUN_00544DC0(oBits.get()) + 8);

            fn_vUnknownInlinedTime(&oMessage, FUN_005426A0());
            fn_vUnknownInlinedTime(&oMessage, m_ulUnknown2C);
            fn_vUnknownInlinedNumber(&oMessage, m_oUnknown28);
            fn_vUnknownInlinedNumber(&oMessage, m_oUnknown24);
            fn_vUnknownInlinedPiecesTo(&oMessage, ulNbMessages, 6);
            FUN_00544D60(&oMessage, oBits.get());
            FUN_00544DF0(&oMessage);
            fv_vUnknown4(&oMessage);
            if (!m_ulStart2)
                m_ulStart2 = FUN_005426A0();
            m_ulNbUnknown70 += FUN_00544DA0(&oMessage);
        }
    }
}

void CUnknown00544A40::FUN_00542290(unsigned long ulValue, unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        FUN_00544B00(this, ulValue);
    else
        FUN_00544B60(this, ulValue, uiNbBits);
}

inline void fn_vUnknownInlinedDeleteBits(tdstUnknown00548100 &r_stMessage) { delete r_stMessage.m_po_Bits; }

inline void CUnknown005426B0::fn_vUnknownInlinedReceived(CUnknownInlinedNumber oNumber)
{
    if (oNumber > m_oUnknown24)
    {
        CUnknownVector<tdstUnknown00548100>::iterator oEnd = &m_oUnknown8[_STL::min((unsigned int)(oNumber - m_oUnknown24), m_oUnknown8.size())];

        for (CUnknownVector<tdstUnknown00548100>::iterator oIt = m_oUnknown8.begin(); oIt != oEnd; ++oIt)
            fn_vUnknownInlinedDeleteBits(*oIt);
        m_oUnknown8.erase(m_oUnknown8.begin(), oEnd);
        m_oUnknown24 = oNumber;
    }
}

void CUnknown005426B0::FUN_00542320(CUnknown00544800 *po_Bits)
{
    if (!m_ulStart)
        m_ulStart = FUN_005426A0();
    m_ulNbUnknown50 += FUN_00544DE0(po_Bits);

    unsigned long ulTime = po_Bits->FUN_00542600(32);

    if (ulTime <= m_ulUnknown2C)
    {
        m_ulNbUnknown54 += po_Bits->m_iNbBits;
        po_Bits->FUN_00542600(32);
        fn_vUnknownInlinedReceived(po_Bits->FUN_00542600(24));
        return;
    }
    m_ulUnknown2C = ulTime;

    unsigned long ulSent = po_Bits->FUN_00542600(32);
    unsigned long ulNow = FUN_005426A0();

    m_ulUnknown34 = ulNow - ulSent;
    m_ulUnknown30 = m_ulUnknown2C - (ulNow + ulSent) / 2;
    if (m_ulUnknown34 < 5000)
    {
        m_ulUnknown44 += m_ulUnknown34;
        m_ulUnknown48++;
    }

    unsigned long ulReceived = FUN_005448A0(po_Bits, 24);

    if (ulReceived > m_oUnknown24)
    {
        CUnknownVector<tdstUnknown00548100>::iterator oEnd = &m_oUnknown8[_STL::min((unsigned int)(ulReceived - m_oUnknown24), m_oUnknown8.size())];

        for (CUnknownVector<tdstUnknown00548100>::iterator oIt = m_oUnknown8.begin(); oIt != oEnd; ++oIt)
            fn_vUnknownInlinedDeleteBits(*oIt);
        m_oUnknown8.erase(m_oUnknown8.begin(), oEnd);
        m_oUnknown24 = ulReceived;
    }

    unsigned long ulFirst = FUN_005448A0(po_Bits, 24);
    unsigned long ulNbMessages = fn_ulUnknownInlinedPiecesOf(po_Bits, 6);

    if (ulFirst + ulNbMessages < m_oUnknown28)
        FUN_0054E500("Inconsistency in received message ID field");

    int iNbOld = _STL::max(0, (int)(m_oUnknown28.m_ulValue - ulFirst));

    ulNbMessages -= iNbOld;
    while (iNbOld--)
    {
        unsigned long ulNbBits = fn_ulUnknownInlinedPiecesOf(po_Bits, 8);

        FUN_005449F0(po_Bits, ulNbBits);
        m_ulNbUnknown54 += ulNbBits;
    }
    if (ulNbMessages)
    {
        do
        {
            fn_ulUnknownInlinedPiecesOf(po_Bits, 8);

            unsigned long ulType = FUN_005448A0(po_Bits, 4);

            fv_vUnknownC(ulType, po_Bits);
            ++m_oUnknown28;
        } while (--ulNbMessages);
    }
    while (true)
    {
        unsigned long ulType = FUN_005448A0(po_Bits, 4);

        if (!po_Bits->m_iNbBits || !ulType)
            break;
        fv_vUnknownC(ulType, po_Bits);
    }
}

unsigned long CUnknown00544800::FUN_00542600(unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        return FUN_00544830(this);
    return FUN_005448A0(this, uiNbBits);
}

inline unsigned long fn_ulUnknownInlined(unsigned long ulSum, unsigned long ulNb)
{
    if (ulNb == 0)
        return 0;
    return ulSum / ulNb;
}

unsigned long CUnknown005426B0::FUN_00542630(void)
{
    if (!m_ulUnknown4C)
        m_ulUnknown4C = FUN_005426A0();

    unsigned long ulTime = FUN_005426A0();

    if (abs((int)(ulTime - m_ulUnknown4C)) > 10000)
    {
        m_ulUnknown4C = ulTime;
        m_ulUnknown44 = fn_ulUnknownInlined(m_ulUnknown44, m_ulUnknown48) * 10;
        m_ulUnknown48 = 10;
    }
    return fn_ulUnknownInlined(m_ulUnknown44, m_ulUnknown48);
}

unsigned long FUN_005426A0(void)
{
    return clock();
}

double CUnknown005426B0::FUN_005426B0(void)
{
    if (!m_ulLastRead)
        m_ulLastRead = FUN_005426A0();

    unsigned long ulTime = FUN_005426A0();

    if (ulTime != m_ulStart && ulTime - m_ulLastRead > 300)
    {
        m_ulLastRead = ulTime;
        m_dRate = m_ulNbUnknown50 * (1000.0 / 8192.0) / (ulTime - m_ulStart);
    }

    double dRate = m_dRate;

    if (ulTime - m_ulStart > 10000)
    {
        m_ulStart = 0;
        m_ulNbUnknown50 = 0;
        m_ulNbUnknown54 = 0;
    }
    return dRate;
}

double CUnknown005426B0::FUN_00542730(void)
{
    double dNb = m_ulNbUnknown50;

    if (dNb != 0.0)
        return m_ulNbUnknown54 / dNb * 100.0;
    return 0.0;
}

double CUnknown005426B0::FUN_00542780(void)
{
    if (!m_ulLastRead2)
        m_ulLastRead2 = FUN_005426A0();

    unsigned long ulTime = FUN_005426A0();

    if (ulTime != m_ulStart2 && ulTime - m_ulLastRead2 > 300)
    {
        m_ulLastRead2 = ulTime;
        m_dRate2 = m_ulNbUnknown70 * (1000.0 / 8192.0) / (ulTime - m_ulStart2);
    }

    double dRate = m_dRate2;

    if (ulTime - m_ulStart2 > 10000)
    {
        m_ulStart2 = 0;
        m_ulNbUnknown70 = 0;
    }
    return dRate;
}
