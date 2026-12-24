#include "NET/netbits.hpp"
#include "NET/netsession.hpp"

struct tdstUnknownDeleteBits
{
    template <class _Tp> void operator()(_Tp &r_stMessage) { delete r_stMessage.m_po_Bits; }
};

CUnknown005426B0::CUnknown005426B0(void)
    : m_oUnknown20(1)
{
    m_ulUnknown24 = 0;
    m_ulUnknown28 = 0;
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
    fn_vUnknownInlinedNop();
    fn_vUnknownInlinedNop();
    fn_vUnknownInlinedNop();
    fn_vUnknownInlinedNop();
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
    m_ulUnknown24 = 0;
    m_ulUnknown28 = 0;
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

void CUnknown00544A40::FUN_00542290(unsigned long ulValue, unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        FUN_00544B00(this, ulValue);
    else
        FUN_00544B60(this, ulValue, uiNbBits);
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
