#ifndef NET_NETSHAREDSERVER_HPP
#define NET_NETSHAREDSERVER_HPP

#include <set>
#include "NET/netserver.hpp"

inline void CUnknown00544A40::FUN_00542290(unsigned long ulValue, unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        FUN_00544B00(this, ulValue);
    else
        FUN_00544B60(this, ulValue, uiNbBits);
}
template <class T> class CUnknownSet : public _STL::set<T, _STL::less<T>, CUnknownAllocator<T> >
{
};

struct tdstUnknown00548C80Element
{
    unsigned long m_ulUnknown0;
    unsigned long m_ulUnknown4;
    unsigned long m_ulUnknown8;
};

struct tdstUnknown00548C80
{
    NET_M_UnknownNewDelete
    tdstUnknown00548C80(unsigned long ulType);
    unsigned long m_ulType;
    unsigned long m_ulUnknown4;
    unsigned long m_ulUnknown8;
    unsigned long m_ulNbBits;
    void fn_vUnknownInlinedAdd(unsigned long ulUnknown0, unsigned long ulUnknown4, unsigned long ulUnknown8)
    {
        tdstUnknown00548C80Element stElement;

        stElement.m_ulUnknown0 = ulUnknown0;
        stElement.m_ulUnknown4 = ulUnknown4;
        stElement.m_ulUnknown8 = ulUnknown8;
        m_oElements.push_back(stElement);
    }
    unsigned long fn_ulUnknownInlinedNbBytes(void) { return (m_ulNbBits + 7) >> 3; }
    CUnknownVector<tdstUnknown00548C80Element> m_oElements;
};

struct tdstUnknown00548CA0
{
    NET_M_UnknownNewDelete
    tdstUnknown00548CA0(void);
    unsigned long FUN_0054B6F0(void) { return m_ulOwner; }
    void          fn_vUnknownInlinedOwner(CUnknownInlinedBits<8> oOwner) { m_ulOwner = oOwner; }
    void          fn_vUnknownInlinedChanged(unsigned long ulSection) { m_oUnknown38.insert(ulSection); }
    void fn_vUnknownInlinedClear(void)
    {
        m_ulOwner = 0;
        m_p_stType = NULL;
        m_p_ucData = NULL;
        m_p_ucVars = NULL;
        m_bUnknown28 = false;
    }
    ~tdstUnknown00548CA0();
    void fn_vUnknownInlinedUnknown4(CUnknownInlinedBits<8> oUnknown4) { m_oUnknown4.m_ulFlag = oUnknown4; }
    unsigned long              m_ulOwner;
    CUnknown005480F0           m_oUnknown4;
    tdstUnknown00548C80       *m_p_stType;
    CUnknown0054CEA0           m_oFlags;
    unsigned char             *m_p_ucData;
    unsigned long              m_ulNbBits;
    unsigned char             *m_p_ucVars;
    tdNetString                m_oName;
    bool                       m_bUnknown28;
    CUnknownSet<unsigned long> m_oPlayers;
    CUnknownSet<unsigned long> m_oUnknown38;
    CUnknown005480F0           m_oId;
};

struct tdstUnknown005498C0
{
    tdstUnknown005498C0(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject) : m_ulSlot(ulSlot), m_p_stObject(p_stObject) {}

    CUnknown005451A0 *fn_po_Bits(void)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(m_p_stObject->m_ulNbBits + 0x61);
        unsigned long     ulOwner = m_p_stObject->FUN_0054B6F0();

        po_Bits->FUN_00542290(1, 3);
        po_Bits->FUN_00542290(m_p_stObject->m_oId.m_ulFlag, 32);
        po_Bits->FUN_00542290(m_ulSlot, 16);
        po_Bits->FUN_00542290(m_p_stObject->m_p_stType->m_ulType, 8);
        po_Bits->FUN_00542290(m_p_stObject->m_p_stType->m_ulUnknown4, 8);
        po_Bits->FUN_00542290(ulOwner, 8);
        if (!m_p_stObject->m_oName.empty())
            FUN_00544D20(po_Bits, m_p_stObject->m_oName.begin(), 8);
        else if (m_p_stObject->m_p_ucData)
            FUN_00544CC0(po_Bits, m_p_stObject->m_p_ucData, m_p_stObject->m_ulNbBits);
        return po_Bits;
    }
    unsigned long        m_ulSlot;
    tdstUnknown00548CA0 *m_p_stObject;
};

struct tdstUnknown0054A180
{
    tdstUnknown0054A180(unsigned long ulSlot, unsigned long ulLocal, tdstUnknown00548CA0 *p_stObject) : m_ulSlot(ulSlot), m_ulLocal(ulLocal), m_p_stObject(p_stObject) {}

    CUnknown005451A0 *fn_po_Bits(void)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(0x43);

        po_Bits->FUN_00542290(2, 3);
        po_Bits->FUN_00542290(m_p_stObject->m_oId, 32);
        po_Bits->FUN_00542290(m_ulSlot, 16);
        po_Bits->FUN_00542290(m_ulLocal, 8);
        po_Bits->FUN_00542290(m_p_stObject->FUN_0054B6F0(), 8);
        return po_Bits;
    }
    unsigned long        m_ulSlot;
    unsigned long        m_ulLocal;
    tdstUnknown00548CA0 *m_p_stObject;
};

struct tdstUnknown0054A220
{
    tdstUnknown0054A220(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject) : m_ulSlot(ulSlot), m_p_stObject(p_stObject) {}

    CUnknown005451A0 *fn_po_Bits(void)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(m_p_stObject->m_p_stType->m_ulNbBits + 0x18);
        unsigned long     ulLast = m_p_stObject->m_p_stType->m_oElements.size() - 1;

        po_Bits->FUN_00542290(3, 3);
        po_Bits->FUN_00542290(m_ulSlot, 16);
        po_Bits->FUN_00542290(ulLast, 5);
        FUN_00544CC0(po_Bits, m_p_stObject->m_p_ucVars, m_p_stObject->m_p_stType->m_ulNbBits);
        return po_Bits;
    }
    unsigned long        m_ulSlot;
    tdstUnknown00548CA0 *m_p_stObject;
};

struct tdstUnknown0054A670
{
    tdstUnknown0054A670(unsigned long ulSlot) : m_ulSlot(ulSlot) {}

    CUnknown005451A0 *fn_po_Bits(void)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(0x13);

        po_Bits->FUN_00542290(5, 3);
        po_Bits->FUN_00542290(m_ulSlot, 16);
        return po_Bits;
    }
    unsigned long     m_ulSlot;
};

struct tdstUnknown0054B040
{
    tdstUnknown0054B040(unsigned long ulSlot, unsigned long ulOwner) : m_ulSlot(ulSlot), m_ulOwner(ulOwner) {}
    CUnknown005451A0 *fn_po_Bits(void)
    {
        CUnknown005451A0 *po_Bits = new CUnknown005451A0(0x1B);

        po_Bits->FUN_00542290(6, 3);
        po_Bits->FUN_00542290(m_ulSlot, 16);
        po_Bits->FUN_00542290(m_ulOwner, 8);
        return po_Bits;
    }
    unsigned long m_ulSlot;
    unsigned long m_ulOwner;
};

struct tdstUnknown0054B640
{
    tdstUnknown0054B640(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject, CUnknownInlinedBits<5> oSection)
        : m_ulSlot(ulSlot), m_p_stObject(p_stObject), m_ulSection(oSection)
    {
        m_p_stElement = &m_p_stObject->m_p_stType->m_oElements[m_ulSection];
    }
    CUnknown005451A0           *fn_po_Bits(void);
    CUnknown005451A0           *fn_po_UnknownInlinedBits(void)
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
    unsigned long               m_ulSlot;
    tdstUnknown00548CA0        *m_p_stObject;
    unsigned long               m_ulSection;
    tdstUnknown00548C80Element *m_p_stElement;
};

class CUnknown0054AC50 : public CUnknown0054CEA0
{
public:
    CUnknown0054AC50(void) {}
    void fn_vUnknownInlinedSet(CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New) { FUN_0054AC50(po_Old, po_New); }
    void FUN_0054AC50(CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New);
};

class CUnknown0059857C : public CUnknown0059859C<CUnknown0054AC50>
{
public:
    CUnknown0059857C(void);
    virtual void fv_vUnknown0(unsigned long ulTime);
    virtual void fv_vUnknown4(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    virtual void fv_vUnknownC(unsigned long ulPlayer);
    virtual void fv_vUnknown10(unsigned long ulPlayer);
    virtual void fv_vUnknown18(unsigned long ulPlayer, CUnknown00547710 *po_Old, CUnknown0054CEA0 *po_New);
    void FUN_005499B0(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    void FUN_00549C60(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    void FUN_0054A310(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    void FUN_0054A450(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    bool fn_bUnknownInlinedHasType(const unsigned long &r_ulType) { return m_oTypes.find(r_ulType) != m_oTypes.end(); }
    void fn_vUnknownInlinedType(const unsigned long &r_ulType, tdstUnknown00548C80 *p_stType) { m_oTypes[r_ulType] = p_stType; }
    void FUN_0054AC60(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    void FUN_0054AFB0(unsigned long ulPlayer, CUnknown00544800 *po_Bits);
    void FUN_00549560(CUnknownSet<unsigned long> &r_oPlayers, tdstUnknown00548CA0 *p_stObject, unsigned char ucHas);
    void FUN_00549670(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject);
    void FUN_0054A6E0(CUnknownMap<unsigned long, tdstUnknown00548CA0 *>::iterator oObject);
    void FUN_0054B040(unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject, unsigned long ulOwner, unsigned long ulPlayer);
    void FUN_0054B330(unsigned long ulPlayer, unsigned long ulSlot, CUnknown005480F0 oSection, tdstUnknown00548CA0 *p_stObject);
    void fn_vUnknownInlinedObject(unsigned long ulPlayer, unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject)
    {
        fn_vUnknownInlinedSendTo(ulPlayer, tdstUnknown005498C0(ulSlot, p_stObject).fn_po_Bits());
        p_stObject->m_oPlayers.insert(ulPlayer);
    }
    void fn_vUnknownInlinedLocal(unsigned long ulPlayer, unsigned long ulSlot, unsigned long ulLocal, tdstUnknown00548CA0 *p_stObject)
    {
        fn_vUnknownInlinedSendTo(ulPlayer, tdstUnknown0054A180(ulSlot, ulLocal, p_stObject).fn_po_Bits());
        p_stObject->m_oPlayers.insert(ulPlayer);
    }
    void fn_vUnknownInlinedVars(unsigned long ulPlayer, unsigned long ulSlot, tdstUnknown00548CA0 *p_stObject)
    {
        tdstUnknown0054A220 stMessage(ulSlot, p_stObject);

        fn_vUnknownInlinedSendTo(ulPlayer, stMessage.fn_po_Bits());
    }
    template <class M> void fn_vUnknownInlinedSend(CUnknownSet<unsigned long> &r_oPlayers, M &r_stMessage)
    {
        CUnknown005451A0 *po_Bits = NULL;

        for (CUnknownSet<unsigned long>::iterator oIt = r_oPlayers.begin(); oIt != r_oPlayers.end(); ++oIt)
        {
            if (po_Bits == NULL)
                po_Bits = r_stMessage.fn_po_Bits();
            else
                po_Bits = new CUnknown005451A0(*po_Bits);
            fn_vUnknownInlinedSendTo(*oIt, po_Bits);
        }
    }
    template <class M> void fn_vUnknownInlinedSend(CUnknownSet<unsigned long> &r_oPlayers, M &r_stMessage, unsigned long ulUnknown)
    {
        CUnknown00544A40 *po_Bits = NULL;

        for (CUnknownSet<unsigned long>::iterator oIt = r_oPlayers.begin(); oIt != r_oPlayers.end(); ++oIt)
        {
            if (po_Bits == NULL)
                po_Bits = r_stMessage.fn_po_UnknownInlinedBits();
            else
                po_Bits = new CUnknown00544A40(*po_Bits);
            FUN_0054B610(*oIt, po_Bits, ulUnknown, 0);
        }
    }
    CUnknown005480F0                                   m_oLast;
    CUnknownMap<unsigned long, tdstUnknown00548C80 *>  m_oTypes;
    CUnknownMap<unsigned long, tdstUnknown00548CA0 *>  m_oObjects;
    CUnknownMap<tdNetString, unsigned long>            m_oNames;
    CUnknownSet<unsigned long>                         m_oUnknown44;
};

#endif
