#include "NET/netserver.hpp"
#include <stdlib.h>
#include <string.h>

CUnknown005986F0 *DAT_00766200 = NULL;

bool CUnknown005956C0::FUN_0054E610(unsigned long ulTime)
{
    if (abs((long)(ulTime - m_ulUnknown8)) >= m_ulUnknownC)
    {
        m_ulUnknown8 = ulTime;
        return true;
    }
    return false;
}

CUnknown005986D8::CUnknown005986D8(unsigned long ulPlayer, const char *szName, CUnknown005986F0 *po_Server, CUnknown0059852C *po_Way)
    : CUnknown005984E0(szName), m_poServer(po_Server), m_ulPlayer(ulPlayer), m_poWay(po_Way)
{
}

CUnknown005986D8::~CUnknown005986D8()
{
}

void CUnknown005986D8::fv_vUnknownC(unsigned long ulType, CUnknown00544800 *po_Bits)
{
    m_poServer->FUN_0054F170(ulType)->fv_vUnknown4(m_ulPlayer, po_Bits);
}

void CUnknown005986D8::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_poWay->fv_vUnknown28(m_ulPlayer, po_Bits);
}

void CUnknown005986D8::fv_vUnknown8(CUnknown00544A40 *po_Bits)
{
    m_poWay->fv_vUnknown2C(m_ulPlayer, po_Bits);
}

CUnknown005986F0::CUnknown005986F0(CUnknown0059852C *po_Way) : CUnknown00598678(po_Way), m_ulUnknown30(0)
{
    DAT_00766200 = this;
    fn_vUnknownInlinedClear();
}

CUnknown005986F0::~CUnknown005986F0()
{
    fn_vUnknownInlined(m_oHandlers);
    DAT_00766200 = NULL;
}

long CUnknown005986F0::FUN_0054EB10(unsigned long ulPlayer)
{
    for (long i = 0; i < 4; i++)
    {
        if (m_awPlayers[i] == -1)
        {
            m_awPlayers[i] = (short)ulPlayer;
            return i + 1;
        }
    }
    return 0;
}

void CUnknown005986F0::FUN_0054EB40(unsigned long ulPlayer)
{
    for (long i = 0; i < 4; i++)
    {
        if (m_awPlayers[i] == (short)ulPlayer)
        {
            m_awPlayers[i] = -1;
            return;
        }
    }
}

CUnknown005984E0 *CUnknown005986F0::fv_poUnknown40(unsigned long ulPlayer, const char *szName)
{
    return new CUnknown005986D8(ulPlayer, szName, this, fn_poUnknownInlinedSessionWay());
}

void CUnknown005986F0::fv_vUnknown3C(unsigned long ulPlayer, const char *szName)
{
    CUnknown00598678::fv_vUnknown3C(ulPlayer, szName);

    unsigned long ulNumber = FUN_0054EB10(ulPlayer);

    for (CUnknownMap<unsigned long, CUnknown005956C0 *>::iterator oIt = m_oHandlers.begin(); oIt != m_oHandlers.end(); ++oIt)
        (*oIt).second->fv_vUnknown8(ulPlayer, ulNumber);
}

void CUnknown005986F0::fv_vUnknown44(unsigned long ulPlayer)
{
    for (CUnknownMap<unsigned long, CUnknown005956C0 *>::iterator oIt = m_oHandlers.begin(); oIt != m_oHandlers.end(); ++oIt)
        (*oIt).second->fv_vUnknownC(ulPlayer);
    FUN_0054EB40(ulPlayer);
    CUnknown00598678::fv_vUnknown44(ulPlayer);
}

void CUnknown005986F0::fv_vUnknown48(void)
{
    CUnknown00598678::fv_vUnknown48();
}

void CUnknown005986F0::FUN_0054ECC0(unsigned long ulType, CUnknown005956C0 *po_Handler)
{
    m_oHandlers.insert(_STL::pair<const unsigned long, CUnknown005956C0 *>(ulType, po_Handler));
    po_Handler->fn_vUnknownInlinedType(ulType);
}

void CUnknown005986F0::fv_vUnknown34(unsigned long ulTime, bool bUnknown)
{
    for (CUnknownMap<unsigned long, CUnknown005956C0 *>::iterator oIt = m_oHandlers.begin(); oIt != m_oHandlers.end(); ++oIt)
    {
        if ((*oIt).second->FUN_0054E610(ulTime))
            (*oIt).second->fv_vUnknown0(ulTime);
    }
    for (CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt2 = m_oPlayers.begin(); oIt2 != m_oPlayers.end(); ++oIt2)
        ((CUnknown005986D8 *)(*oIt2).second)->FUN_00541EA0();
    CUnknown00598678::fv_vUnknown34(ulTime, bUnknown);
}

void CUnknown005986F0::FUN_0054EE10(unsigned long ulType, unsigned long ulPlayer, CUnknown00544A40 *po_Bits, unsigned long ulUnknown1, unsigned long ulUnknown2)
{
    tdstUnknown00548240 stMessage(ulType, po_Bits, ulUnknown1, ulUnknown2);

    if (ulPlayer)
        ((CUnknown005986D8 *)CUnknown00598678::fv_poUnknown8(ulPlayer))->fn_vUnknownInlinedAdd(stMessage);
    else
    {
        bool bFirst = true;

        for (CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
        {
            if (bFirst)
                bFirst = false;
            else
                stMessage.FUN_0054EF70();
            ((CUnknown005986D8 *)(*oIt).second)->fn_vUnknownInlinedAdd(stMessage);
        }
        if (bFirst)
            delete po_Bits;
    }
}

void tdstUnknown00548240::FUN_0054EF70(void)
{
    m_po_Bits = new CUnknown00544A40(*m_po_Bits);
}

void CUnknown005986F0::FUN_0054F040(unsigned long ulType, unsigned long ulPlayer, CUnknown00544A40 *po_Bits)
{
    tdstUnknown00548100 stMessage(ulType, po_Bits);

    if (ulPlayer)
        ((CUnknown005986D8 *)CUnknown00598678::fv_poUnknown8(ulPlayer))->fn_vUnknownInlinedAdd(stMessage);
    else
    {
        bool bFirst = true;

        for (CUnknownMap<unsigned long, CUnknown005984E0 *>::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
        {
            if (bFirst)
                bFirst = false;
            else
                stMessage.FUN_0054EF70();
            ((CUnknown005986D8 *)(*oIt).second)->fn_vUnknownInlinedAdd(stMessage);
        }
        if (bFirst)
            delete po_Bits;
    }
}

CUnknown005956C0 *CUnknown005986F0::FUN_0054F170(unsigned long ulType)
{
    CUnknownMap<unsigned long, CUnknown005956C0 *>::iterator oIt = m_oHandlers.find(ulType);

    if (oIt == m_oHandlers.end())
        FUN_0054E500("Unknown port ID received");
    return (*oIt).second;
}

void CUnknown005986F0::fv_vUnknown4C(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    ((CUnknown005986D8 *)CUnknown00598678::fv_poUnknown8(ulPlayer))->FUN_00542320(po_Bits);
}

void CUnknown005986F0::fv_vUnknown50(unsigned long ulPlayer)
{
    CUnknown00598678::fv_vUnknown3C(ulPlayer, "Administrator");
    m_ulUnknown30 = ulPlayer;
    for (CUnknownMap<unsigned long, CUnknown005956C0 *>::iterator oIt = m_oHandlers.begin(); oIt != m_oHandlers.end(); ++oIt)
        (*oIt).second->fv_vUnknown10(ulPlayer);
}

void CUnknown005986F0::fv_vUnknown54(unsigned long ulPlayer)
{
    for (CUnknownMap<unsigned long, CUnknown005956C0 *>::iterator oIt = m_oHandlers.begin(); oIt != m_oHandlers.end(); ++oIt)
        (*oIt).second->fv_vUnknown14(ulPlayer);
    m_ulUnknown30 = 0;
    CUnknown00598678::fv_vUnknown44(ulPlayer);
}

void tdstUnknown00548100::FUN_0054EF70(void)
{
    m_po_Bits = new CUnknown00544A40(*m_po_Bits);
}
