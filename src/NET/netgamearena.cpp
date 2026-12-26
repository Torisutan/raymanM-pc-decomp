#include "NET/netgame.hpp"
#include <time.h>

typedef _STL::map<int, CUnknown004AB8E0, _STL::less<int>, ExtAlloc::Allocator<_STL::pair<const int, CUnknown004AB8E0> > > tSessions;
typedef _STL::map<int, CUnknown00595B80 *, _STL::less<int>, ExtAlloc::Allocator<_STL::pair<const int, CUnknown00595B80 *> > > tEnds;
typedef _STL::list<CUnknown004AC200 *, ExtAlloc::Allocator<CUnknown004AC200 *> > tMessages;
typedef _STL::list<int, ExtAlloc::Allocator<int> > tIds;
typedef _STL::set<int, _STL::less<int>, ExtAlloc::Allocator<int> > tIdSet;

static time_t gs_tUnknown8 = 0;
static time_t gs_tUnknownC = 0;

CArenaConnectionList::~CArenaConnectionList()
{
    m_oUnknownBC.FUN_00566A70();
    FUN_004AC200();
    clear();
}

bool CArenaConnectionList::FUN_004AB580(int iUnknown0, int iUnknown1, char *szUnknown2, char *szUnknown3)
{
    if (m_oUnknownDC.find(iUnknown0) != m_oUnknownDC.end())
        return false;
    if (!m_oUnknownBC.FUN_00566720(szUnknown2, szUnknown3, iUnknown0))
        return false;

    tSessions::iterator oIt;

    for (oIt = m_oUnknownDC.begin(); oIt != m_oUnknownDC.end() && (*oIt).first <= iUnknown0; oIt++)
        ;

    CUnknown004AB8E0 oSession;

    oSession.fn_vSetStateInlined(0);
    oSession.m_iUnknownA4 = iUnknown1;
    strcpy(oSession.m_a33_cUnknown0, szUnknown2);
    strcpy(oSession.m_a129_cUnknown21, szUnknown3);
    oSession.m_wUnknownA2 = 0;
    oSession.m_lUnknownC4 = 0;
    m_oUnknownDC.insert(oIt, tSessions::value_type(iUnknown0, oSession));
    m_oUnknownBC.FUN_00566BF0(iUnknown0, 3);
    return true;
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

void CArenaConnectionList::FUN_004ABC10(int iUnknown0, int iUnknown1)
{
    tSessions::iterator oIt = m_oUnknownDC.find(iUnknown0);

    if (oIt == m_oUnknownDC.end())
        return;
    (*oIt).second.m_ucUnknownA8 = 0;
    for (tMessages::iterator oMsg = m_oUnknown9C.begin(); oMsg != m_oUnknown9C.end();)
    {
        if (FUN_004AC250((*oMsg)->fn_iGetIdInlined()) == iUnknown0)
        {
            FUN_004AC9C0((*oMsg)->m_iUnknown0);

            CUnknown00595B80 *po_End = new CUnknown00595B80(iUnknown1, false);

            m_oUnknownB4.push_back((*oMsg)->m_iUnknown0);
            m_oUnknownA4[(*oMsg)->m_iUnknown0] = po_End;
            delete (*oMsg)->m_poData;
            FUN_0049CB70(*oMsg);
            oMsg = m_oUnknown9C.erase(oMsg);
        }
        else
            oMsg++;
    }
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

bool CArenaConnectionList::FUN_004ABE50(int iUnknown0, int iUnknown1)
{
    tSessions::iterator oIt;

    oIt = m_oUnknownDC.find(iUnknown0);

    if (oIt != m_oUnknownDC.end())
    {
        (*oIt).second.m_wUnknownA2 = iUnknown1;
        if (!FUN_00565AC0(iUnknown0) && (*oIt).second.m_ucUnknownA8 == 1)
        {
            bool bOk = fn_bOpenInlined((*oIt).second.m_a129_cUnknown21, (*oIt).second.m_wUnknownA2, 2, 30, iUnknown0, (*oIt).second.m_iUnknownA4);

            if (!bOk)
            {
                (*oIt).second.m_ucUnknownA8 = 0;
                FUN_004ABC10(iUnknown0, 40);
                return false;
            }

            CConnection *po_Connection = FUN_00565AC0(iUnknown0);
            clDataList   oList;

            oList.FUN_00557C50(m_a36_cName);
            bOk = po_Connection->FUN_005654E0(0x68, 2, &oList);
            if (!bOk)
            {
                (*oIt).second.m_ucUnknownA8 = 0;
                FUN_004ABC10(iUnknown0, 41);
                return false;
            }
            return true;
        }
    }
    return false;
}

bool CArenaConnectionList::FUN_004AC020(int iUnknown)
{
    tSessions::iterator oIt;

    oIt = m_oUnknownDC.find(iUnknown);

    if (oIt == m_oUnknownDC.end())
        return false;

    clDataList oList;

    oList.FUN_00557DB0(&iUnknown, sizeof(iUnknown));
    if (!m_poConnection->FUN_005654E0(0x52, 1, &oList))
        return false;
    (*oIt).second.m_ucUnknownA8 = 1;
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

CCurMessage *CArenaConnectionList::FUN_004AC350(void)
{
    time_t tNow = time(NULL);

    if (gs_tUnknownC + 30 < tNow)
    {
        m_oUnknownBC.FUN_00566A30();
        gs_tUnknownC = tNow;
    }
    if (m_oUnknownB4.size() != 0)
    {
        CCurMessage *po_Message = NULL;
        int               iId = m_oUnknownB4.front();
        tEnds::iterator   oIt = m_oUnknownA4.find(iId);

        if (oIt != m_oUnknownA4.end())
        {
            if ((*oIt).second->m_bUnknown8)
            {
                clDataList oList;

                oList.FUN_00557DB0(&iId, sizeof(iId));
                po_Message = new CCurMessage(0x91, &oList);
            }
            else
            {
                int        iUnknown = (*oIt).second->m_iUnknown4;
                clDataList oList;

                oList.FUN_00557DB0(&iId, sizeof(iId));
                oList.FUN_00557DB0(&iUnknown, sizeof(iUnknown));
                po_Message = new CCurMessage(0x8E, &oList);
            }
        }
        FUN_004AC9C0(iId);
        return po_Message;
    }
    return FUN_005659C0();
}

bool CArenaConnectionList::FUN_004AC5E0(int iUnknown)
{
    tSessions::iterator oIt;

    oIt = m_oUnknownDC.find(iUnknown);

    if (oIt == m_oUnknownDC.end())
        return false;
    for (tIds::iterator oId = (*oIt).second.m_oUnknownAC.begin(); oId != (*oIt).second.m_oUnknownAC.end(); oId++)
    {
        FUN_004AC9C0(*oId);

        CUnknown00595B80 *po_End = new CUnknown00595B80(44, false);

        m_oUnknownB4.push_back(*oId);
        m_oUnknownA4[*oId] = po_End;
    }
    for (tIdSet::iterator oId2 = (*oIt).second.m_oUnknownB4.begin(); oId2 != (*oIt).second.m_oUnknownB4.end(); oId2++)
    {
        FUN_004AC9C0(*oId2);

        CUnknown00595B80 *po_End = new CUnknown00595B80(0, true);

        m_oUnknownB4.push_back(*oId2);
        m_oUnknownA4[*oId2] = po_End;
    }
    FUN_004AC170(iUnknown);
    m_oUnknownDC.erase(oIt);
    m_oUnknownBC.FUN_00566A80(iUnknown);
    return true;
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
