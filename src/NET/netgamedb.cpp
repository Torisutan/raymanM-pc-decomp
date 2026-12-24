#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <time.h>

extern CUnknown0056EDA0 *g_poUnknown0076621C;

int CUnknown005619D0::FUN_00561CD0(unsigned char ucMode, unsigned char ucType, clDataList *po_Data)
{
    clDataList oList;
    int        iId = FUN_00561E40(ucMode);

    oList.FUN_00557DB0(&iId, sizeof(iId));
    oList.FUN_00557E90(po_Data);
    g_poUnknown0076621C->FUN_0056F230(5, m_a32_cName, "DATABASE", "SEND", ucType, 1, 6, &oList);
    FUN_0056CDC0(ucType, 1, 6, &oList);
    return iId;
}

int CUnknown005619D0::FUN_00561E40(unsigned char ucMode)
{
    static int s_iId = 1;

    if (++s_iId > 1000000)
        s_iId = 1;
    switch (ucMode)
    {
    case 2:
        return s_iId | 0x80000000;
    }
    return s_iId;
}

bool CUnknown005619D0::FUN_00561E80(void)
{
    clGSMessage *po_Message;
    clDBMessage *po_New = NULL;

    while ((po_Message = (clGSMessage *)FUN_0056D0B0()) != NULL)
    {
        if (po_Message->m_ucUnknown8 == 0)
        {
            g_poUnknown0076621C->FUN_0056EEA0(5, m_a32_cName, "DATABASE", "RCV", po_Message);
            if (po_Message->m_ucType != 0x3A)
            {
                clDataList oList;
                int        iId;

                po_Message->m_poData->FUN_00558740(&iId, sizeof(iId), 0);
                po_Message->m_poData->FUN_00558140(&oList, 1);
                po_New = new clDBMessage(iId, po_Message->m_ucType, &oList);
                m_oAnswers.push_back(po_New);
            }
        }
        delete po_Message;
    }
    return true;
}

bool CUnknown005619D0::FUN_00562070(int iId, unsigned char *p_ucType, clDataList *po_Data)
{
    for (clPointerList<clDBMessage *>::iterator oIt = m_oAnswers.begin(); oIt != m_oAnswers.end(); ++oIt)
    {
        if ((*oIt)->m_iId == iId)
        {
            po_Data->FUN_00557410((*oIt)->m_poData);
            *p_ucType = (*oIt)->m_ucType;
            m_oAnswers.erase(oIt);
            return true;
        }
    }
    return false;
}

void CUnknown005619D0::FUN_005620E0(void)
{
    int iTime = time(NULL);
    clPointerList<clDBMessage *>::iterator oIt = m_oAnswers.begin();

    while (oIt != m_oAnswers.end())
    {
        if ((*oIt)->m_iTime < iTime)
            oIt = m_oAnswers.erase(oIt);
        else
            ++oIt;
    }
}
