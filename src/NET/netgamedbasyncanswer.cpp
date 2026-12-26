#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <stdio.h>
#include <time.h>

extern CUnknown0056EDA0 *g_poUnknown0076621C;

inline void fn_vUnknownInlinedNop(void) {}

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
        m_iTime = time(NULL);
        m_iState = 1;
    }
    if (m_iState == 1)
    {
        clDataList    oAnswer;
        unsigned char ucType;

        fn_vUnknownInlinedNop();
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
            fn_vUnknownInlinedNop();
            printf("Query failed\n");
            m_iState = -1;
            return -1;
        }
        if (time(NULL) - m_iTime > 120)
        {
            g_poUnknown0076621C->FUN_0056F8F0(5, "DATABASE", "DATABASE", "COMMENTS", "Query timed out");
            m_iState = -1;
            return -2;
        }
    }
    return 0;
}
