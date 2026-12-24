#include "NET/netgamehost.hpp"

extern CUnknown0056EDA0 *g_poUnknown0076621C;

CUnknown0055BC50::~CUnknown0055BC50()
{
    if (m_poPlayers)
    {
        delete m_poPlayers;
        m_poPlayers = NULL;
    }
    if (m_poScores)
    {
        delete m_poScores;
        m_poScores = NULL;
    }
    if (m_poValues)
    {
        delete m_poValues;
        m_poValues = NULL;
    }
    if (m_poBases)
    {
        delete m_poBases;
        m_poBases = NULL;
    }
    if (m_poProcs)
    {
        delete m_poProcs;
        m_poProcs = NULL;
    }
    if (g_poUnknown0076621C)
    {
        delete g_poUnknown0076621C;
        g_poUnknown0076621C = NULL;
    }
    FUN_00567A70();
}
