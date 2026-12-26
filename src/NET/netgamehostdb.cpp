#include "NET/netgamehost.hpp"

bool CUnknown0055BC50::FUN_0055D240(clAsyncDBQuery *po_Query)
{
    m_oQueries.push_back(po_Query);
    return true;
}

bool CUnknown0055BC50::FUN_0055D280(clSimpleResultSet *po_Result)
{
    m_oResults.push_back(po_Result);
    return true;
}

bool CUnknown0055BC50::FUN_0055F6D0(void)
{
    if (m_poBases == NULL)
        return false;
    m_poBases->FUN_005622C0();
    m_poBases->FUN_00562440();
    if (!FUN_0055F870())
        return false;
    return FUN_0055F710() ? true : false;
}

inline int fn_iUnknownInlinedId(clAsyncDBQuery *po_Query) { return po_Query->m_iUnknown10; }
inline int fn_iUnknownInlinedPlayer(clAsyncDBQuery *po_Query) { return ((CUnknown00563D40 *)po_Query)->m_iPlayer; }

bool CUnknown0055BC50::FUN_0055F710(void)
{
    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oUnknown118.begin();

    while (oIt != m_oUnknown118.end())
    {
        CUnknown00562C40 oResult;

        switch ((*oIt)->FUN_00563F80(m_poBases, &oResult))
        {
        case -1:
            oIt = m_oUnknown118.erase(oIt);
            break;
        case -2:
            m_poBases->FUN_00562430(4);
            oIt = m_oUnknown118.erase(oIt);
            break;
        case 1:
            FUN_0055D280(new clSimpleResultSet(fn_iUnknownInlinedId(*oIt), &oResult));
            oIt = m_oUnknown118.erase(oIt);
            break;
        case 0:
            ++oIt;
            break;
        default:
            ++oIt;
            break;
        }
    }
    return true;
}

bool CUnknown0055BC50::FUN_0055F870(void)
{
    char  szName[16];
    int   iSize;
    int   iPlayer;
    char *p_cData;

    if (m_poScores == NULL)
        return false;
    m_poScores->FUN_00402EA0();
    while ((p_cData = m_poScores->FUN_00561610(szName, &iSize)) != NULL)
    {
        FUN_0055D240(m_poValues->FUN_00560E70(m_poBases, 0, szName, p_cData));
        FUN_0049CB70(p_cData);
    }

    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oQueries.begin();

    while (oIt != m_oQueries.end())
    {
        CUnknown00562C40 oResult;

        if ((*oIt)->m_ucMode == 2)
        {
            (*oIt)->FUN_00563F80(m_poBases, &oResult);
            oIt = m_oQueries.erase(oIt);
        }
        else
        {
            iPlayer = fn_iUnknownInlinedPlayer(*oIt);
            switch ((*oIt)->FUN_00563F80(m_poBases, &oResult))
            {
            case -1:
                p_cData = m_poValues->m_poGet->FUN_005648D0(&iSize);
                oIt = m_oQueries.erase(oIt);
                break;
            case -2:
                p_cData = m_poValues->m_poGet->FUN_005648D0(&iSize);
                m_poBases->FUN_00562430(4);
                oIt = m_oQueries.erase(oIt);
                break;
            case 1:
                if (oResult.m_uiUnknown8 > 0)
                {
                    clData *po_Row = oResult.FUN_00562D60(0);

                    m_poValues->m_poSet->FUN_005646D0((clDataList *)po_Row, szName);
                    p_cData = m_poValues->m_poSet->FUN_005648D0(&iSize);
                }
                else
                    p_cData = m_poValues->m_poGet->FUN_005648D0(&iSize);
                oIt = m_oQueries.erase(oIt);
                break;
            case 0:
                ++oIt;
                break;
            default:
                ++oIt;
                break;
            }
            if (p_cData)
            {
                printf("Player:ID: %d SIZE=%d\n", iPlayer, iSize);
                m_poScores->FUN_005615B0(iPlayer, iPlayer, p_cData, iSize);
                FUN_0055F4B0(iPlayer, iPlayer);
                FUN_0055EA70(0, 0xEF, (char *)&iPlayer, sizeof(unsigned short));
                FUN_0049CB70(p_cData);
                p_cData = NULL;
            }
        }
    }
    return true;
}
