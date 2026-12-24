#include "NET/netgamesocket.hpp"

static LARGE_INTEGER g_llClockStart;
static LARGE_INTEGER g_llClockFrequency;
static bool g_bClockToInit = true;

bool FUN_0056C820(void)
{
    if (!QueryPerformanceCounter(&g_llClockStart))
        return false;
    if (!QueryPerformanceFrequency(&g_llClockFrequency))
        return false;
    g_bClockToInit = false;
    return true;
}

int FUN_0056C850(void)
{
    LARGE_INTEGER llNow;

    if (g_bClockToInit)
        FUN_0056C820();
    QueryPerformanceCounter(&llNow);
    return (int)((llNow.QuadPart - g_llClockStart.QuadPart) * 1000 / g_llClockFrequency.QuadPart);
}

void FUN_0056FD60(struct timeval *p_stTime)
{
    int iTime = FUN_0056C850();

    p_stTime->tv_sec = iTime / 1000;
    p_stTime->tv_usec = iTime % 1000 * 1000;
}

int FUN_0056FD90(void)
{
    return FUN_0056C850();
}

int FUN_004B0A70(const char *p_cHead)
{
    int iSize = 0;

    memcpy((char *)&iSize + 1, p_cHead, 3);
    return ntohl(iSize);
}
