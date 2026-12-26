#include "SND/sndresdata.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CIdObjPtrMgr)

CIdObjPtrMgr &DAT_00626B7C = SND_M_LookupSingleInst(CIdObjPtrMgr);

usnd::CIdObjPtrMgr::CLookupTable::CLookupTable(unsigned int uiNbElements) : m_po_Elements(NULL), m_uiNbUsed(0)
{
    m_po_Elements = (CLookupElement *)usnd_malloc(uiNbElements * sizeof(CLookupElement));
    CLookupElement *po_Element = m_po_Elements;

    for (unsigned int ui = 0; ui < uiNbElements; ui++, po_Element++)
        po_Element->f_vReset();
    m_uiNbElements = uiNbElements;
}

usnd::CIdObjPtrMgr::CLookupTable::~CLookupTable()
{
    if (m_po_Elements)
        usnd_free(m_po_Elements);
}

CLookupElement *usnd::CIdObjPtrMgr::CLookupTable::FUN_0046AD50(void)
{
    if (!FUN_0046ADA0())
    {
        CLookupElement *po_Element = m_po_Elements;

        for (unsigned int ui = 0; ui < m_uiNbElements; ui++, po_Element++)
        {
            if (po_Element->m_iNbReferences == -1)
            {
                m_uiNbUsed++;
                po_Element->m_iNbReferences = 0;
                return po_Element;
            }
        }
    }
    return NULL;
}

bool usnd::CIdObjPtrMgr::CLookupTable::FUN_0046AD90(void)
{
    return m_uiNbUsed == 0;
}

bool usnd::CIdObjPtrMgr::CLookupTable::FUN_0046ADA0(void)
{
    return m_uiNbUsed == m_uiNbElements;
}

void usnd::CIdObjPtrMgr::CLookupTable::FUN_0046ADC0(CLookupElement &ro_Element)
{
    m_uiNbUsed--;
    ro_Element.f_vReset();
}

/* 0x0046ADE0 */
usnd::CIdObjPtrMgr::CIdObjPtrMgr(void) : m_bUnknown18(true)
{
}

/* 0x0046AE50 */
usnd::CIdObjPtrMgr::~CIdObjPtrMgr()
{
    for (tdoTables::iterator o_It = m_oTables.begin(); o_It != m_oTables.end(); ++o_It)
        delete *o_It;
}

/* 0x0046B0B0 */
CIdObjPtrMgr &usnd::CIdObjPtrMgr::fs_roGetInst(void)
{
    static CIdObjPtrMgr &ro_Inst = SND_M_LookupSingleInst(CIdObjPtrMgr);

    return ro_Inst;
}

/* 0x0046B0E0 */
void usnd::CIdObjPtrMgr::f_vAddIdObj(CIdObj &ro_Obj)
{
    if (m_bUnknown18)
        f_roFindOrCreateLUTElement(ro_Obj.m_oId).m_poObj = &ro_Obj;
}

/* 0x0046B100 */
void usnd::CIdObjPtrMgr::f_vRemoveIdObj(CIdObj &ro_Obj)
{
    if (m_bUnknown18)
    {
        tdoElements::iterator o_It;

        o_It = m_oElements.find(ro_Obj.m_oId);

        CLookupTable *po_Table = (*o_It).second.first;
        CLookupElement *po_Element = (*o_It).second.second;

        po_Element->m_poObj = NULL;
        if (po_Element->m_iNbReferences == 0)
        {
            po_Table->FUN_0046ADC0(*po_Element);
            if (po_Table->FUN_0046AD90())
            {
                m_oTables.erase(po_Table);
                delete po_Table;
            }
            m_oElements.erase(o_It);
        }
    }
}

/* 0x0046B230 */
CIdObj *usnd::CIdObjPtrMgr::f_poGetIdObj(const CUUID &ro_Id)
{
    tdoElements::iterator o_It = m_oElements.find(ro_Id);

    if (o_It == m_oElements.end())
        return NULL;
    return (*o_It).second.second->m_poObj;
}

void usnd::CIdObjPtrMgr::FUN_0046B2B0(sset<CUUID, less<CUUID> > &ro_Ids)
{
    for (tdoElements::iterator o_It = m_oElements.begin(); o_It != m_oElements.end(); o_It++)
    {
        CLookupElement *po_Element = (*o_It).second.second;

        if (po_Element->m_iNbReferences > 0 && po_Element->m_poObj == NULL)
            ro_Ids.insert(po_Element->m_oId);
    }
}

/* 0x0046B400 */
void usnd::CIdObjPtrMgr::f_vRemoveElement(CLookupElement &ro_Element)
{
    tdoElements::iterator o_It = m_oElements.find(ro_Element.m_oId);

    (*o_It).second.first->FUN_0046ADC0(*(*o_It).second.second);
    ro_Element.f_vReset();
    m_oElements.erase(o_It);
}

/* 0x0046B4C0 */
CLookupElement &usnd::CIdObjPtrMgr::f_roFindOrCreateLUTElement(const CUUID &ro_Id)
{
    CLookupElement *po_Element;

    if (CUUID::ms_NULL == ro_Id)
        return CLookupElement::ms_NULL;

    tdoElements::iterator o_It;

    o_It = m_oElements.find(ro_Id);

    if (o_It != m_oElements.end())
        po_Element = (*o_It).second.second;
    else
    {
        CLookupTable *po_Table = NULL;

        for (tdoTables::iterator o_Table = m_oTables.begin(); o_Table != m_oTables.end(); ++o_Table)
        {
            if (!(*o_Table)->FUN_0046ADA0())
            {
                po_Table = (*o_Table);
                break;
            }
        }
        if (po_Table == NULL)
        {
            po_Table = new CLookupTable(64);
            m_oTables.insert(po_Table);
        }
        po_Element = po_Table->FUN_0046AD50();
        po_Element->m_oId = ro_Id;
        m_oElements.insert(spair<const CUUID, tdoPlace>(ro_Id, tdoPlace(po_Table, po_Element)));
    }
    return *po_Element;
}

/* 0x0046B690 */
CLookupElement &usnd::CIdObjPtrMgr::f_roAddIdObjReference(const CUUID &ro_Id)
{
    CLookupElement &ro_Element = f_roFindOrCreateLUTElement(ro_Id);

    if (!(CUUID::ms_NULL == ro_Element.m_oId))
        ro_Element.m_iNbReferences++;
    return ro_Element;
}
