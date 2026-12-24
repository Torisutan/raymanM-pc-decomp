#include "NET/netgame.hpp"

int                          g_iNbPlayerResults = 0;
ExtAlloc::map<tString, int> *g_poPlayerResultNames = NULL;

clPlayerResult::~clPlayerResult()
{
    delete m_poUnknown1C;
    g_iNbPlayerResults--;
    if (g_iNbPlayerResults == 0)
    {
        if (g_poPlayerResultNames)
        {
            delete g_poPlayerResultNames;
            g_poPlayerResultNames = NULL;
        }
    }
}
