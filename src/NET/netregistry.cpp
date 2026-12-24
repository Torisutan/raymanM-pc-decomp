#include "NET/netshared.hpp"
#include <stdlib.h>

struct tdstUnknownDelete
{
    template <class T> void operator()(T &r_oPair) { delete r_oPair.second; }
};

template <class M> inline void fn_vUnknownInlined(M &r_oMap)
{
    _STL::for_each(r_oMap.begin(), r_oMap.end(), tdstUnknownDelete());
}

CUnknown007661E0::CUnknown007661E0(int iUnknown) : m_iUnknown48(iUnknown)
{
    DAT_007661E0 = this;
}

CUnknown007661E0::~CUnknown007661E0()
{
    fn_vUnknownInlined(m_oObjects);
    fn_vUnknownInlined(m_oFactories);
    fn_vUnknownInlined(m_oTypes);
    DAT_007661E0 = NULL;
}

void CUnknown007661E0::fv_vUnknown8(void)
{
    fn_vUnknownInlined(m_oObjects);
    fn_vUnknownInlined(m_oWaiting);
    fn_vUnknownInlined(m_oTypes);
    m_oObjects.clear();
    m_oWaiting.clear();
    m_oTypes.clear();
}

void CUnknown007661E0::FUN_00545F30(unsigned long ulId, CUnknown005450F0 *po_Object)
{
    _STL::pair<_STL::map<unsigned long, CUnknown005450F0 *>::iterator, bool> oResult = m_oObjects.insert(_STL::pair<const unsigned long, CUnknown005450F0 *>(ulId, po_Object));

    if (!oResult.second)
    {
        delete (*oResult.first).second;
        (*oResult.first).second = po_Object;
    }
}

CUnknown005480F0 CUnknown007661E0::FUN_00545F80(CUnknown005450F0 *po_Object)
{
    CUnknown005480F0 oNumber;

    m_oLast.m_ulFlag = (m_oLast.m_ulFlag + 1) & 0xFF;
    oNumber = m_oLast;
    m_oWaiting[oNumber.m_ulFlag] = po_Object;
    return oNumber;
}

void CUnknown007661E0::FUN_00546010(unsigned long ulId)
{
    m_oObjects.erase(ulId);
}

void CUnknown007661E0::fv_vUnknown4(CUnknown00544800 *po_Bits)
{
    switch (FUN_005448A0(po_Bits, 3))
    {
    case 1:
        FUN_00546680(po_Bits);
        break;
    case 2:
        FUN_00546770(po_Bits);
        break;
    case 3:
        FUN_00546870(po_Bits);
        break;
    case 4:
        FUN_00546900(po_Bits);
        break;
    case 5:
        FUN_00546970(po_Bits);
        break;
    case 0:
        fn_vUnknownMode0(po_Bits);
        break;
    case 6:
        FUN_00546A10(po_Bits);
        break;
    }
}

void CUnknown007661E0::FUN_00546200(CUnknown005480F0 oKind, CUnknown0059574C *po_Factory)
{
    m_oFactories.insert(_STL::pair<const unsigned long, CUnknown0059574C *>(oKind.m_ulFlag, po_Factory));
}

void CUnknown007661E0::fv_vUnknown0(unsigned long ulTime)
{
    for (_STL::map<unsigned long, CUnknown005450F0 *>::iterator oIt = m_oObjects.begin(); oIt != m_oObjects.end(); ++oIt)
        (*oIt).second->fv_vUnknown14(ulTime);
}

bool CUnknown007661E0::FUN_00546420(unsigned long ulType)
{
    return m_oTypes.find(ulType) == m_oTypes.end();
}

tdstUnknown00545740 *CUnknown007661E0::FUN_00546630(unsigned long ulType)
{
    _STL::map<unsigned long, tdstUnknown00545740 *>::iterator oIt = m_oTypes.find(ulType);

    if (oIt != m_oTypes.end())
        return (*oIt).second;
    return NULL;
}

void CUnknown007661E0::FUN_00546680(CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oType;
    unsigned long ulTime = FUN_00544830(po_Bits);
    unsigned long ulId = FUN_005448A0(po_Bits, 16);
    unsigned long ulKind = FUN_005448A0(po_Bits, 8);

    oType.m_ulFlag = FUN_005448A0(po_Bits, 8);

    long                                                    lPlayer = FUN_005448A0(po_Bits, 8);
    _STL::map<unsigned long, CUnknown0059574C *>::iterator oIt = fn_oUnknownInlined20(oType);

    if (oIt == m_oFactories.end())
        FUN_0054E500("No factory registered for this slot type");

    CUnknown0059574C *po_Factory = (*oIt).second;

    try
    {
        CUnknown005450F0 *po_Object = po_Factory->fv_poUnknown4(ulKind, ulId, po_Bits);

        po_Object->m_ulTime = ulTime;
        po_Object->FUN_00545700(lPlayer);
        po_Object->fv_vUnknown4();
        FUN_00545F30(ulId, po_Object);
    }
    catch (CSlaveSlotFactoryException &r_oError)
    {
        r_oError.fv_vUnknown4();
    }
}

void CUnknown007661E0::FUN_00546770(CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oNumber;
    unsigned long ulTime = FUN_00544830(po_Bits);
    unsigned long ulId = FUN_005448A0(po_Bits, 16);

    oNumber.m_ulFlag = FUN_005448A0(po_Bits, 8);

    long                                                    lPlayer = FUN_005448A0(po_Bits, 8);
    _STL::map<unsigned long, CUnknown005450F0 *>::iterator oIt = fn_oUnknownInlined2C(oNumber);

    if (oIt != m_oWaiting.end())
    {
        CUnknown005450F0 *po_Object = (*oIt).second;

        m_oWaiting.erase(oIt);
        if (po_Object->m_iState == 4)
        {
            if (po_Object->m_ulId == 0)
                po_Object->m_ulId = ulId;
            po_Object->FUN_005451A0();
            if (po_Object->m_bUnknown10)
                delete po_Object;
        }
        else
        {
            po_Object->m_ulTime = ulTime;
            po_Object->m_ulId = ulId;
            po_Object->FUN_00545700(lPlayer);
            po_Object->fv_vUnknown4();
            FUN_00545F30(ulId, po_Object);
        }
    }
}

void CUnknown007661E0::FUN_00546870(CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oId;

    oId.m_ulFlag = FUN_005448A0(po_Bits, 16);

    _STL::map<unsigned long, CUnknown005450F0 *>::iterator oIt = fn_oUnknownInlined14(oId);

    if (oIt == m_oObjects.end())
        FUN_0054E500("Received update for non-existing slot");

    unsigned long     ulNbVars = FUN_005448A0(po_Bits, 5);
    CUnknown005450F0 *po_Object = (*oIt).second;

    for (unsigned long ulVar = 0; ulVar < ulNbVars; ulVar++)
        po_Object->fv_vUnknown8(ulVar, po_Bits);
}

void CUnknown007661E0::FUN_00546900(CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oId;

    oId.m_ulFlag = FUN_005448A0(po_Bits, 16);

    _STL::map<unsigned long, CUnknown005450F0 *>::iterator oIt = fn_oUnknownInlined14(oId);

    if (oIt == m_oObjects.end())
        FUN_0054E500("Received update for non-existing slot");

    CUnknown005480F0 oVar;

    oVar.m_ulFlag = FUN_005448A0(po_Bits, 5);
    (*oIt).second->fv_vUnknown8(oVar, po_Bits);
}

void CUnknown007661E0::FUN_00546970(CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oId;

    oId.m_ulFlag = FUN_005448A0(po_Bits, 16);

    _STL::map<unsigned long, CUnknown005450F0 *>::iterator oIt = fn_oUnknownInlined14(oId);

    if (oIt != m_oObjects.end())
    {
        CUnknown005450F0 *po_Object = (*oIt).second;

        if (po_Object->fv_bUnknownC(false))
            delete po_Object;
        else
            po_Object->m_iState = 4;
        m_oObjects.erase(oIt);
    }
}

void CUnknown007661E0::FUN_00546A10(CUnknown00544800 *po_Bits)
{
    CUnknown005480F0 oId;

    oId.m_ulFlag = FUN_005448A0(po_Bits, 16);

    long                                                    lPlayer = FUN_005448A0(po_Bits, 8);
    _STL::map<unsigned long, CUnknown005450F0 *>::iterator oIt = fn_oUnknownInlined14(oId);

    if (oIt != m_oObjects.end())
    {
        CUnknown005450F0 *po_Object = (*oIt).second;

        po_Object->FUN_00545700(lPlayer);
        po_Object->fv_vUnknown10();
    }
}

tdstUnknown00545740::tdstUnknown00545740(CUnknown005480F0 oUnknown0, unsigned long ulUnknown4) : m_oUnknown0(oUnknown0), m_ulUnknown4(ulUnknown4)
{
}

int tdstUnknown00545740::FUN_00546390(unsigned long ulNbBits, unsigned long ulFlags, unsigned long ulUnknown8, int iUnknown)
{
    m_oElements.push_back(tdstUnknown00545740Element(ulNbBits, ulFlags, ulUnknown8));
    return m_oElements.size() - 1;
}
