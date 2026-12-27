#include "NET/netshared.hpp"
#include <stdlib.h>

CUnknown00598480 *DAT_007661E4 = NULL;

bool CUnknown00598460::FUN_005479E0(unsigned long ulTime)
{
    if (abs((long)(ulTime - m_ulUnknownC)) >= m_ulUnknown10)
    {
        m_ulUnknownC = ulTime;
        return true;
    }
    return false;
}

CUnknown00598480::CUnknown00598480(CUnknown0059852C *po_Way) : CUnknown00598678(po_Way)
{
    DAT_007661E4 = this;
}

CUnknown00598480::~CUnknown00598480()
{
    fn_vUnknownInlined(m_oMessages);
    DAT_007661E4 = NULL;
}

long CUnknown00598480::fv_lUnknown38(void)
{
    return FUN_00541D90();
}

long CUnknown00598480::fv_lUnknown28(void)
{
    return FUN_00542630();
}

CUnknown005984E0 *CUnknown00598480::fv_poUnknown40(unsigned long ulPlayer, const char *szName)
{
    return new CUnknown005984E0(szName);
}

void CUnknown00598480::FUN_00547E40(unsigned long ulType, CUnknown00598460 *po_Message)
{
    m_oMessages.insert(_STL::pair<const unsigned long, CUnknown00598460 *>(ulType, po_Message));
    po_Message->fn_vUnknownInlinedSession(this);
    po_Message->fn_vUnknownInlinedType(ulType);
}

void CUnknown00598480::fv_vUnknown34(unsigned long ulTime, bool bUnknown)
{
    if (bUnknown)
    {
        for (CUnknownMap<unsigned long, CUnknown00598460 *>::iterator oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
        {
            if ((*oIt).second->FUN_005479E0(ulTime))
                (*oIt).second->fv_vUnknown0(ulTime);
        }
        FUN_00541EA0();
    }
    CUnknown00598678::fv_vUnknown34(ulTime, bUnknown);
}

void CUnknown00598480::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_poWay->fv_vUnknown20(po_Bits);
}

void CUnknown00598480::fv_vUnknown8(CUnknown00544A40 *po_Bits)
{
    m_poWay->fv_vUnknown24(po_Bits);
}

void CUnknown00598480::fv_vUnknownC(unsigned long ulType, CUnknown00544800 *po_Bits)
{
    CUnknownMap<unsigned long, CUnknown00598460 *>::iterator oIt = m_oMessages.find(ulType);

    if (oIt == m_oMessages.end())
        FUN_0054E500("Unknown port ID received");
    (*oIt).second->fv_vUnknown4(po_Bits);
}

void CUnknown00598480::fv_vUnknown4C(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    FUN_00542320(po_Bits);
}

void CUnknown00598480::fv_vUnknown5C(void)
{
    for (CUnknownMap<unsigned long, CUnknown00598460 *>::iterator oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
        (*oIt).second->fv_vUnknown8();
    FUN_00541DA0();
    CUnknown00598678::fv_vUnknown5C();
}
