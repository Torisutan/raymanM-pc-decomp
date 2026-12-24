#include "NET/netgame.hpp"
#include <time.h>

typedef _STL::map<int, CUnknown004AB8E0, _STL::less<int>, ExtAlloc::Allocator<_STL::pair<const int, CUnknown004AB8E0> > > tSessions;
typedef _STL::map<int, CUnknown00595B80 *, _STL::less<int>, ExtAlloc::Allocator<_STL::pair<const int, CUnknown00595B80 *> > > tEnds;
typedef _STL::list<CUnknown004AC200 *, ExtAlloc::Allocator<CUnknown004AC200 *> > tMessages;
typedef _STL::list<int, ExtAlloc::Allocator<int> > tIds;
typedef _STL::set<int, _STL::less<int>, ExtAlloc::Allocator<int> > tIdSet;

static time_t gs_tUnknown8 = 0;

CArenaConnectionList::~CArenaConnectionList()
{
    m_oUnknownBC.FUN_00566A70();
    FUN_004AC200();
    clear();
}

bool CArenaConnectionList::FUN_004AB9B0(int iUnknown)
{
    int iId = FUN_004AC250(iUnknown);
    tSessions::iterator oIt = m_oUnknownDC.find(iId);

    if (oIt == m_oUnknownDC.end())
        return false;
    (*oIt).second.m_oUnknownB4.insert(iUnknown);
    return true;
}

bool CArenaConnectionList::FUN_004ABA90(void)
{
    int    iId;
    time_t tNow;

    while ((iId = FUN_00565960()) != 0)
        FUN_004AC5E0(iId);
    tNow = time(NULL);
    if (m_oUnknownDC.size() == 0 && m_oUnknownB4.size() == 0)
    {
        if (!gs_tUnknown8)
            gs_tUnknown8 = time(NULL);
        if (difftime(tNow, gs_tUnknown8) > 15.0)
            return false;
        return true;
    }

    tSessions::iterator oIt;

    gs_tUnknown8 = 0;
    for (oIt = m_oUnknownDC.begin(); oIt != m_oUnknownDC.end(); oIt++)
    {
        if ((*oIt).second.m_ucUnknownA8 == 2 && (*oIt).second.m_oUnknownAC.size() == 0)
        {
            if (!(*oIt).second.m_lUnknownC4)
                (*oIt).second.m_lUnknownC4 = tNow;
            else if (difftime(tNow, (*oIt).second.m_lUnknownC4) > 30.0)
                FUN_004AC170((*oIt).first);
        }
    }
    return true;
}

bool CArenaConnectionList::FUN_004ABD80(int iUnknown)
{
    tSessions::iterator oIt = m_oUnknownDC.find(iUnknown);

    if (oIt == m_oUnknownDC.end())
        return false;
    (*oIt).second.m_ucUnknownA8 = 2;
    for (tMessages::iterator oMsg = m_oUnknown9C.begin(); oMsg != m_oUnknown9C.end();)
    {
        if ((!(*oMsg)->m_bUnknownC && FUN_004AC250((*oMsg)->m_iUnknown0) == iUnknown) || ((*oMsg)->m_bUnknownC && (*oMsg)->m_iUnknown0 == iUnknown))
        {
            FUN_00565990(iUnknown, (*oMsg)->m_ucUnknown4, (*oMsg)->m_ucUnknown5, (*oMsg)->m_poData);
            delete (*oMsg)->m_poData;
            FUN_0049CB70(*oMsg);
            oMsg = m_oUnknown9C.erase(oMsg);
        }
        else
            oMsg++;
    }
    return true;
}

bool CArenaConnectionList::FUN_004AC170(int iUnknown)
{
    tSessions::iterator oIt = m_oUnknownDC.find(iUnknown);

    if (oIt == m_oUnknownDC.end())
        return false;
    (*oIt).second.m_ucUnknownA8 = 0;
    (*oIt).second.m_lUnknownC4 = 0;
    return FUN_00565910(iUnknown);
}

void CArenaConnectionList::FUN_004AC1B0(void)
{
    tSessions::iterator oIt;

    for (oIt = m_oUnknownDC.begin(); oIt != m_oUnknownDC.end(); oIt++)
        FUN_004AC170((*oIt).first);
}

void CArenaConnectionList::FUN_004AC200(void)
{
    for (tMessages::iterator oMsg = m_oUnknown9C.begin(); oMsg != m_oUnknown9C.end();)
    {
        delete (*oMsg)->m_poData;
        FUN_0049CB70(*oMsg);
        oMsg = m_oUnknown9C.erase(oMsg);
    }
}

int CArenaConnectionList::FUN_004AC250(int iUnknown)
{
    tSessions::iterator oIt;

    for (oIt = m_oUnknownDC.begin(); oIt != m_oUnknownDC.end(); oIt++)
    {
        if (iUnknown >= (*oIt).first && iUnknown < (*oIt).first + (*oIt).second.m_iUnknownA4)
            return (*oIt).first;
    }
    return 0;
}

void CArenaConnectionList::FUN_004AC2C0(int iUnknown)
{
    tSessions::iterator oIt = m_oUnknownDC.find(FUN_004AC250(iUnknown));

    if (oIt == m_oUnknownDC.end())
        return;
    (*oIt).second.m_lUnknownC4 = 0;
    for (tIds::iterator oId = (*oIt).second.m_oUnknownAC.begin(); oId != (*oIt).second.m_oUnknownAC.end(); oId++)
    {
        if (*oId == iUnknown)
            return;
    }
    (*oIt).second.m_oUnknownAC.push_back(iUnknown);
}

bool CArenaConnectionList::FUN_004AC850(int iUnknown)
{
    tSessions::iterator oIt = m_oUnknownDC.find(FUN_004AC250(iUnknown));

    if (oIt == m_oUnknownDC.end())
        return false;
    (*oIt).second.m_oUnknownB4.erase(iUnknown);
    return true;
}

void CArenaConnectionList::FUN_004AC9C0(int iUnknown)
{
    tEnds::iterator oIt = m_oUnknownA4.find(iUnknown);

    if (oIt == m_oUnknownA4.end())
        return;
    for (tIds::iterator oId = m_oUnknownB4.begin(); oId != m_oUnknownB4.end(); oId++)
    {
        if (*oId == iUnknown)
        {
            delete (*oIt).second;
            m_oUnknownA4.erase(oIt);
            m_oUnknownB4.erase(oId);
            return;
        }
    }
}

void CArenaConnectionList::FUN_004ACA50(void)
{
    FUN_004AC1B0();
    m_oUnknownDC.clear();
    m_oUnknownBC.FUN_00566A70();
    FUN_004AC200();
    for (tEnds::iterator oIt = m_oUnknownA4.begin(); oIt != m_oUnknownA4.end(); oIt++)
        delete (*oIt).second;
    m_oUnknownA4.clear();
    m_oUnknownB4.clear();
    strcpy(m_a36_cName, "");
}

bool CArenaConnectionList::FUN_004ACB70(int iUnknown0, unsigned char ucType, unsigned char ucUnknown2, clDataList *po_Data)
{
    tSessions::iterator oIt = m_oUnknownDC.find(iUnknown0);

    if (oIt == m_oUnknownDC.end())
        return false;
    if (!FUN_00565AC0(iUnknown0) && ucType == 0xB6)
    {
        if (!(*oIt).second.m_ucUnknownA8)
            FUN_004AC020(iUnknown0);

        clDataList       *po_Copy = new clDataList(po_Data);
        CUnknown004AC200 *po_Message = (CUnknown004AC200 *)FUN_0049CB30(sizeof(CUnknown004AC200));

        po_Message->m_iUnknown0 = iUnknown0;
        po_Message->m_poData = po_Copy;
        po_Message->m_ucUnknown5 = ucUnknown2;
        po_Message->m_ucUnknown4 = 0xB6;
        po_Message->m_bUnknownC = true;
        m_oUnknown9C.push_back(po_Message);
        return true;
    }
    return FUN_00565990(iUnknown0, ucType, ucUnknown2, po_Data);
}
