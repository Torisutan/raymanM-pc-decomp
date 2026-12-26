#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <exception>
#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <stdio.h>
#include <iostream>

extern CUnknown0056EDA0 *g_poUnknown0076621C;

clSimpleResultSet::clSimpleResultSet(int iId, const CUnknown00562C40 *po_Result)
{
    m_iId = iId;
    m_poResult = new CUnknown00562C40(po_Result);
}

clSimpleResultSet::~clSimpleResultSet()
{
    delete m_poResult;
}

clAsyncDBQuery::clAsyncDBQuery(void)
{
    m_iState = 0;
    m_ucMode = 1;
    m_iUnknown24 = 1;
}

int clAsyncDBQuery::FUN_00563F80(clBaseList *po_Bases, CUnknown00562C40 *po_Result)
{
    if (m_iState == 0)
    {
        clDataList    oList;
        unsigned char ucMode = po_Bases->FUN_00562420();

        if (ucMode >= 3 && ucMode <= 4)
            return -1;

        clDataList *po_Text = FUN_005631B0();

        if (po_Text == NULL)
        {
            m_iState = -1;
            return 1;
        }
        oList.FUN_00557E90(po_Text);
        m_iId = po_Bases->FUN_005624C0(m_ucMode, 0x6F, &oList);
        FUN_00563270(m_iId);
        delete po_Text;
        if (m_ucMode == 2)
            return 1;
        fn_vSetTimeInlined();
        m_iState = 1;
    }
    if (m_iState == 1)
    {
        clDataList    oAnswer;
        unsigned char ucType;

        if (po_Bases->FUN_005624F0(m_iId, &ucType, &oAnswer))
        {
            if (ucType == 0x26)
            {
                if (po_Result == NULL)
                {
                    m_iState = -1;
                    return -1;
                }
                po_Result->FUN_00562D70(&oAnswer);
                m_iState = -1;
                return 1;
            }
            printf("Query failed\n");
            m_iState = -1;
            return -1;
        }
        if (fn_iGetIdleTimeInlined() > 120)
        {
            g_poUnknown0076621C->FUN_0056F8F0(5, "DATABASE", "DATABASE", "COMMENTS", "Query timed out");
            m_iState = -1;
            return -2;
        }
    }
    return 0;
}
