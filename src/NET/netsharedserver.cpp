#include "NET/netsharedserver.hpp"

void FUN_0054E500(const char *szText);

tdstUnknown00548C80::tdstUnknown00548C80(unsigned long ulType) : m_ulType(ulType), m_ulUnknown4(0), m_ulUnknown8(0), m_ulNbBits(0)
{
}

tdstUnknown00548CA0::tdstUnknown00548CA0(void) : m_ulOwner(0), m_ulNbBits(0)
{
    fn_vUnknownInlinedClear();
}

inline void fn_vUnknownInlinedFree(void *p_vMem)
{
    HMU_fn_vFree(&p_vMem, 0);
}

tdstUnknown00548CA0::~tdstUnknown00548CA0()
{
    fn_vUnknownInlinedFree(m_p_ucData);
    fn_vUnknownInlinedFree(m_p_ucVars);
}

CUnknown0059857C::CUnknown0059857C(void) : m_oLast(0)
{
}

void CUnknown0059857C::fv_vUnknown4(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    switch (FUN_005448A0(po_Bits, 3))
    {
    case 0:
        FUN_0054AC60(ulPlayer, po_Bits);
        break;
    case 1:
        FUN_005499B0(ulPlayer, po_Bits);
        break;
    case 2:
        FUN_00549C60(ulPlayer, po_Bits);
        break;
    case 3:
        FUN_0054A310(ulPlayer, po_Bits);
        break;
    case 4:
        FUN_0054A450(ulPlayer, po_Bits);
        break;
    case 5:
        FUN_0054AFB0(ulPlayer, po_Bits);
        break;
    }
}

void CUnknown0054AC50::FUN_0054AC50(CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New)
{
    m_ulFlags = po_New->m_ulFlags;
}

void CUnknown0059857C::FUN_00549560(CUnknownSet<unsigned long> &r_oPlayers, tdstUnknown00548CA0 *p_stObject, unsigned char ucHas)
{
    for (CUnknownMap<unsigned long, CUnknown0054AC50 *>::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (((p_stObject->m_oPlayers.find((*oIt).first) != p_stObject->m_oPlayers.end()) ? 1 : 0) == ucHas && (*(*oIt).second & p_stObject->m_oFlags).m_ulFlags)
            r_oPlayers.insert((*oIt).first);
    }
}

void CUnknown0059857C::FUN_00549670(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject)
{
    CUnknownSet<unsigned long> oPlayers;

    FUN_00549560(oPlayers, p_stObject, false);
    fn_vUnknownInlinedSend(oPlayers, tdstUnknown005498C0(ulSlot, p_stObject));
    p_stObject->m_oPlayers.insert(oPlayers.begin(), oPlayers.end());
}

inline void fn_vUnknownInlinedRead(CUnknown00544800 *po_Bits, unsigned long &r_ulValue, unsigned int uiNbBits)
{
    r_ulValue = po_Bits->FUN_00542600(uiNbBits);
}

inline void fn_vUnknownInlinedReadPieces(CUnknown00544800 *po_Bits, unsigned long &r_ulValue, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned long ulValue = 0;

    do
    {
        ulValue |= po_Bits->FUN_00542600(uiNbBits) << iShift;
        iShift += uiNbBits;
    } while (FUN_005448A0(po_Bits, 1));
    r_ulValue = ulValue;
}

inline unsigned char *fn_p_ucUnknownInlinedAlloc(unsigned long ulNbBytes)
{
    return (unsigned char *)HMU_fn_p_vMalloc(ulNbBytes, 1);
}

inline void fn_vUnknownInlinedReadData(CUnknown00544800 *po_Bits, unsigned char *p_ucData, unsigned long ulNbBits)
{
    FUN_00544970(po_Bits, p_ucData, ulNbBits);
}

inline void fn_vUnknownInlinedSkip(CUnknown00544800 *po_Bits, tdstUnknown00548C80 *p_stType) { FUN_005449F0(po_Bits, p_stType->m_ulNbBits); }

void CUnknown0059857C::FUN_005499B0(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    unsigned long ulSlot = ++m_oLast;

    _STL::auto_ptr<tdstUnknown00548CA0> oObject(new tdstUnknown00548CA0);
    CUnknown005480F0                    oType;
    CUnknownInlinedBits<32>             oId;

    oId.m_ulValue = po_Bits->FUN_00542600(32);

    CUnknownInlinedBits<8> oLocal = po_Bits->FUN_00542600(8);

    oType.m_ulFlag = po_Bits->FUN_00542600(8);
    fn_vUnknownInlinedRead(po_Bits, oObject->m_oUnknown4.m_ulFlag, 8);
    fn_vUnknownInlinedReadPieces(FUN_0054CEB0(po_Bits, oObject->m_oFlags), oObject->m_ulNbBits, 6);

    CUnknownMap<unsigned long, tdstUnknown00548C80 *>::iterator oIt = m_oTypes.find(oType.m_ulFlag);

    if (oIt == m_oTypes.end())
        return;
    oObject->m_p_stType = (*oIt).second;
    oObject->m_p_ucData = fn_p_ucUnknownInlinedAlloc(oObject->m_ulNbBits);
    fn_vUnknownInlinedReadData(po_Bits, oObject->m_p_ucData, oObject->m_ulNbBits);
    oObject->m_p_ucVars = fn_p_ucUnknownInlinedAlloc(oObject->m_p_stType->fn_ulUnknownInlinedNbBytes());
    fn_vUnknownInlinedReadData(po_Bits, oObject->m_p_ucVars, oObject->m_p_stType->m_ulNbBits);

    _STL::pair<CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator, bool> oResult = m_oObjects.insert(_STL::pair<const unsigned long, tdstUnknown00548CA0 *>(ulSlot, oObject.get()));

    if (!oResult.second)
        return;

    tdstUnknown00548CA0 *p_stObject = oObject.release();

    p_stObject->m_oId.m_ulFlag = oId;
    p_stObject->m_ulOwner = (p_stObject->m_oUnknown4.m_ulFlag & 1) ? ulPlayer : 0;
    fn_vUnknownInlinedLocal(ulPlayer, ulSlot, oLocal, p_stObject);
    FUN_00549670(ulSlot, p_stObject);
}

void CUnknown0059857C::FUN_00549C60(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    unsigned long           ulSlot = ++m_oLast;
    CUnknown005480F0        oType;
    CUnknown0054CEA0        oFlags;
    CUnknownInlinedBits<32> oId;

    oId.m_ulValue = po_Bits->FUN_00542600(32);

    CUnknownInlinedBits<8> oLocal = po_Bits->FUN_00542600(8);

    oType.m_ulFlag = po_Bits->FUN_00542600(8);

    unsigned long ulUnknown4 = po_Bits->FUN_00542600(8);
    char          a256_cName[260];

    FUN_0054CEB0(po_Bits, oFlags);
    FUN_005449C0(po_Bits, a256_cName, 8);

    CUnknownMap<unsigned long, tdstUnknown00548C80 *>::iterator oIt = m_oTypes.find(oType.m_ulFlag);

    if (oIt == m_oTypes.end())
        return;

    _STL::pair<CUnknownMap<tdNetString, unsigned long>::iterator, bool> oName = m_oNames.insert(_STL::pair<const tdNetString, unsigned long>(a256_cName, ulSlot));

    if (oName.second)
    {
        tdstUnknown00548CA0 *p_stObject = new tdstUnknown00548CA0;

        _STL::pair<CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator, bool> oResult = m_oObjects.insert(_STL::pair<const unsigned long, tdstUnknown00548CA0 *>(ulSlot, p_stObject));

        if (!oResult.second)
        {
            delete p_stObject;
            return;
        }
        p_stObject->m_oId.m_ulFlag = oId;
        p_stObject->m_p_stType = (*oIt).second;
        p_stObject->fn_vUnknownInlinedUnknown4(ulUnknown4);
        p_stObject->m_oName = a256_cName;
        p_stObject->m_oFlags = oFlags;
        p_stObject->m_p_ucVars = fn_p_ucUnknownInlinedAlloc(p_stObject->m_p_stType->fn_ulUnknownInlinedNbBytes());
        fn_vUnknownInlinedReadData(po_Bits, p_stObject->m_p_ucVars, p_stObject->m_p_stType->m_ulNbBits);
        p_stObject->m_ulOwner = (ulUnknown4 & 1) ? ulPlayer : 0;
        fn_vUnknownInlinedLocal(ulPlayer, ulSlot, oLocal, p_stObject);

        unsigned long ulServer = DAT_00766200->m_ulUnknown30;

        if (ulServer)
        {
            fn_vUnknownInlinedObject(ulServer, ulSlot, p_stObject);
            fn_vUnknownInlinedVars(ulServer, ulSlot, p_stObject);
        }
    }
    else
    {
        fn_vUnknownInlinedSkip(po_Bits, (*oIt).second);
        ulSlot = (*oName.first).second;

        tdstUnknown00548CA0 *p_stObject = (*m_oObjects.find(ulSlot)).second;

        if ((ulUnknown4 & 1) && p_stObject->m_ulOwner == 0)
            FUN_0054B040(ulSlot, p_stObject, ulPlayer, ulPlayer);
        fn_vUnknownInlinedLocal(ulPlayer, ulSlot, oLocal, p_stObject);
        if (!(ulUnknown4 & 4))
            fn_vUnknownInlinedVars(ulPlayer, ulSlot, p_stObject);
    }
}

void CUnknown0059857C::FUN_0054A310(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oSlot;

    oSlot.m_ulFlag = FUN_005448A0(po_Bits, 16);

    CUnknownInlinedBits<5> oSection = FUN_005448A0(po_Bits, 5);
    CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oIt = m_oObjects.find(oSlot.m_ulFlag);

    if (oIt == m_oObjects.end())
        FUN_0054E500("Update received for non-existent slot");

    tdstUnknown00548CA0 *p_stObject = (*oIt).second;
    tdstUnknown00548C80 *p_stType = p_stObject->m_p_stType;

    if (oSection >= p_stType->m_oElements.size())
        FUN_0054E500("Update received with invalid section ID");
    po_Bits->FUN_00544F60(p_stObject->m_p_ucVars, p_stType->m_oElements[oSection].m_ulUnknown0, p_stType->m_oElements[oSection + 1].m_ulUnknown0 - p_stType->m_oElements[oSection].m_ulUnknown0);
    p_stObject->m_oUnknown38.insert(oSection);
}

void CUnknown0059857C::FUN_0054A450(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oSlot;

    oSlot.m_ulFlag = FUN_005448A0(po_Bits, 16);

    CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oObject = m_oObjects.find(oSlot.m_ulFlag);

    if (oObject != m_oObjects.end())
    {
        tdstUnknown00548CA0 *p_stObject = (*oObject).second;

        p_stObject->m_oPlayers.erase(ulPlayer);

        CUnknownSet<unsigned long> oPlayers;

        FUN_00549560(oPlayers, p_stObject, true);
        fn_vUnknownInlinedSend(oPlayers, tdstUnknown0054A670(oSlot.m_ulFlag));
        for (CUnknownSet<unsigned long>::iterator oIt = oPlayers.begin(); oIt != oPlayers.end(); oIt++)
            p_stObject->m_oPlayers.erase(*oIt);
        FUN_0054A6E0(oObject);
    }
}

void CUnknown0059857C::FUN_0054A6E0(CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oObject)
{
    unsigned long        ulSlot = (*oObject).first;
    tdstUnknown00548CA0 *p_stObject = (*oObject).second;
    unsigned long        ulPlayer = DAT_00766200->fn_ulUnknownInlinedServer();

    if (p_stObject->m_oPlayers.size() == 1 && p_stObject->m_oPlayers.find(ulPlayer) != p_stObject->m_oPlayers.end())
    {
        tdstUnknown0054A670 stMessage(ulSlot);

        fn_vUnknownInlinedSendTo(ulPlayer, stMessage.fn_po_Bits());
        p_stObject->m_oPlayers.clear();
    }
    if (p_stObject->m_oPlayers.size() == 0)
        m_oObjects.erase(oObject);
    else
        p_stObject->m_bUnknown28 = true;
}

void CUnknown0059857C::fv_vUnknownC(unsigned long ulPlayer)
{
    for (CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oIt = m_oObjects.begin(), oNext = oIt; oIt != m_oObjects.end(); oIt = oNext)
    {
        ++oNext;

        unsigned long        ulSlot = (*oIt).first;
        tdstUnknown00548CA0 *p_stObject = (*oIt).second;

        p_stObject->m_oPlayers.erase(ulPlayer);
        if (ulPlayer == p_stObject->FUN_0054B6F0())
        {
            if (p_stObject->m_oUnknown4.m_ulFlag & 2)
                FUN_0054A6E0(oIt);
            else
                FUN_0054B040(ulSlot, p_stObject, 0, ulPlayer);
        }
    }
    CUnknown0059859C<CUnknown0054AC50>::fv_vUnknownC(ulPlayer);
    if (m_oPlayers.size() == 0)
    {
        fn_vUnknownInlined(m_oObjects);
        m_oObjects.clear();
        fn_vUnknownInlined(m_oTypes);
        m_oTypes.clear();
        m_oNames.clear();
        DAT_00766200->fn_vUnknownInlinedClear();
    }
}

void CUnknown0059857C::fv_vUnknown18(unsigned long ulPlayer, CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New)
{
    CUnknown0054CEA0 oNew = *po_New;

    oNew.fn_vUnknownInlinedRemoveDefault();

    if (oNew.m_ulFlags)
    {
        for (CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oIt = m_oObjects.begin(); oIt != m_oObjects.end();)
        {
            CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oObject = oIt++;
            unsigned long        ulSlot = (*oObject).first;
            tdstUnknown00548CA0 *p_stObject = (*oObject).second;

            if (p_stObject->m_oName.empty() && (p_stObject->m_oFlags & oNew).m_ulFlags)
            {
                int iHas = (p_stObject->m_oPlayers.find(ulPlayer) != p_stObject->m_oPlayers.end()) ? 1 : 0;

                if (!p_stObject->m_bUnknown28)
                {
                    if (!iHas)
                        fn_vUnknownInlinedObject(ulPlayer, ulSlot, p_stObject);
                    fn_vUnknownInlinedVars(ulPlayer, ulSlot, p_stObject);
                }
                else if (iHas)
                {
                    fn_vUnknownInlinedSendTo(ulPlayer, tdstUnknown0054A670(ulSlot).fn_po_Bits());
                    p_stObject->m_oPlayers.erase(ulPlayer);
                    FUN_0054A6E0(oObject);
                }
            }
        }
    }

    CUnknown0054CEA0 oOld = *po_Old;

    oOld.fn_vUnknownInlinedRemoveDefault();
    CUnknown0059859C<CUnknown0054AC50>::fv_vUnknown18(ulPlayer, po_Old, po_New);
}

void CUnknown0059857C::FUN_0054AC60(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oType;

    oType.m_ulFlag = po_Bits->FUN_00542600(8);

    unsigned long ulNbElements = fn_ulUnknownInlinedPieces(po_Bits, 5);

    if (fn_bUnknownInlinedIsFree(oType.m_ulFlag))
    {
        tdstUnknown00548C80 *p_stType = new tdstUnknown00548C80(oType.m_ulFlag);
        unsigned long        ulBit = 0;

        p_stType->m_ulUnknown4 = FUN_005448A0(po_Bits, 8);
        for (unsigned long ulElement = 0; ulElement < ulNbElements; ulElement++)
        {
            unsigned long ulNbBits = fn_ulUnknownInlinedPieces(po_Bits, 6);
            unsigned long ulUnknown4 = FUN_005448A0(po_Bits, 8);
            unsigned long ulUnknown8 = FUN_005448A0(po_Bits, 2);

            p_stType->fn_vUnknownInlinedAdd(ulBit, ulUnknown4, ulUnknown8);
            ulBit += ulNbBits;
        }
        p_stType->m_ulNbBits = ulBit;
        p_stType->fn_vUnknownInlinedAdd(ulBit, 0, 0);
        fn_vUnknownInlinedType(oType.m_ulFlag, p_stType);
    }
    else
    {
        FUN_005449F0(po_Bits, 8);
        for (unsigned long ulElement = 0; ulElement < ulNbElements; ulElement++)
        {
            fn_ulUnknownInlinedPieces(po_Bits, 6);
            FUN_005448A0(po_Bits, 8);
            FUN_005448A0(po_Bits, 2);
        }
    }
}

void CUnknown0059857C::FUN_0054AFB0(unsigned long ulPlayer, CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oSlot;

    oSlot.m_ulFlag = FUN_005448A0(po_Bits, 16);

    bool bTake = FUN_005448A0(po_Bits, 1) != 0;
    CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oIt = m_oObjects.find(oSlot.m_ulFlag);

    if (oIt != m_oObjects.end())
    {
        tdstUnknown00548CA0 *p_stObject = (*oIt).second;

        if (bTake)
        {
            if (p_stObject->FUN_0054B6F0() == 0)
                FUN_0054B040(oSlot.m_ulFlag, p_stObject, ulPlayer, 0);
        }
        else if (p_stObject->FUN_0054B6F0() == ulPlayer)
            FUN_0054B040(oSlot.m_ulFlag, p_stObject, 0, ulPlayer);
    }
}

void CUnknown0059857C::FUN_0054B040(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject, unsigned long ulOwner, unsigned long ulPlayer)
{
    CUnknownSet<unsigned long> oPlayers;

    FUN_00549560(oPlayers, p_stObject, true);
    if (ulPlayer)
        oPlayers.erase(ulPlayer);
    fn_vUnknownInlinedSend(oPlayers, tdstUnknown0054B040(ulSlot, ulOwner));
    p_stObject->fn_vUnknownInlinedOwner(ulOwner);
}

void CUnknown0059857C::fv_vUnknown0(unsigned long ulTime)
{
    for (CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oIt = m_oObjects.begin(); oIt != m_oObjects.end(); ++oIt)
    {
        tdstUnknown00548CA0 *p_stObject = (*oIt).second;

        for (CUnknownSet<unsigned long>::iterator oSection = p_stObject->m_oUnknown38.begin(); oSection != p_stObject->m_oUnknown38.end(); ++oSection)
            FUN_0054B330(p_stObject->FUN_0054B6F0(), (*oIt).first, *oSection, p_stObject);
        p_stObject->m_oUnknown38.clear();
    }
}

void CUnknown0059857C::FUN_0054B330(unsigned long ulPlayer, unsigned long ulSlot, CUnknown005480F0 oSection, tdstUnknown00548CA0 *p_stObject)
{
    CUnknownSet<unsigned long> oPlayers;

    FUN_00549560(oPlayers, p_stObject, true);
    oPlayers.erase(ulPlayer);

    tdstUnknown0054B640 stMessage(ulSlot, p_stObject, oSection.m_ulFlag);

    if (stMessage.m_p_stElement->m_ulUnknown4 & 1)
        fn_vUnknownInlinedSend(oPlayers, stMessage);
    else
        fn_vUnknownInlinedSend(oPlayers, stMessage, stMessage.m_p_stElement->m_ulUnknown8);
}

CUnknown005451A0 *tdstUnknown0054B640::fn_po_Bits(void)
{
    unsigned long     ulFirst = m_p_stElement[0].m_ulUnknown0;
    unsigned long     ulNbBits = m_p_stElement[1].m_ulUnknown0 - ulFirst;
    CUnknown005451A0 *po_Bits = new CUnknown005451A0(ulNbBits + 0x18);

    po_Bits->FUN_00542290(4, 3);
    po_Bits->FUN_00542290(m_ulSlot, 16);
    po_Bits->FUN_00542290(m_ulSection, 5);
    po_Bits->FUN_00545010(m_p_stObject->m_p_ucVars, ulFirst, ulNbBits);
    return po_Bits;
}
