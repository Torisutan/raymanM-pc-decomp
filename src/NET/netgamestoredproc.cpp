#include "NET/netgamehostlists.hpp"
#include <string.h>
#include <iostream>

void clProcArg::FUN_00560910(void)
{
    FUN_00576520("Arg : Type=%d COLZ=%d\n", m_iType, m_iSize);
}

void clProcArgList::FUN_00560930(int iType, int iSize)
{
    push_back(new clProcArg(iType, iSize));
}

void clProcArgList::FUN_005609A0(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->FUN_00560910();
}

clStoredProc::clStoredProc(const char *szName)
{
    strcpy(m_a32_cName, szName);
    m_iNbArgs = 0;
    m_poArgs = new clProcArgList;
}

void clStoredProc::FUN_00560A50(int iType, int iSize)
{
    m_poArgs->FUN_00560930(iType, iSize);
    m_iNbArgs++;
}

void clStoredProc::FUN_00560A70(void)
{
    m_poArgs->FUN_005609A0();
}

clStoredProc *clStoredProcList::FUN_00560A80(const char *szName)
{
    clStoredProc *po_Proc = new clStoredProc(szName);

    push_back(po_Proc);
    return po_Proc;
}

void clStoredProcList::FUN_00560AE0(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->FUN_00560A70();
}
