#include "NET/netgame.hpp"

int                          DAT_006276D0 = 0;
ExtAlloc::map<tString, int> *g_poPlayerResultNames = NULL;

clPlayerResult::~clPlayerResult()
{
    delete m_poUnknown1C;
    DAT_006276D0--;
    if (DAT_006276D0 == 0)
    {
        if (g_poPlayerResultNames)
        {
            delete g_poPlayerResultNames;
            g_poPlayerResultNames = NULL;
        }
    }
}
