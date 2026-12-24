#include <windows.h>
#include <mmsystem.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"

struct tdstLock
{
    int           m_iNb;
    unsigned long m_ulThread;
    HANDLE        m_hMutex;
};

struct tdstTimer
{
    void        *m_pvParam;
    tdpfn_vTimer m_pfnTimer;
    MMRESULT     m_uiId;
};

tdstLock *FUN_0047B450(void)
{
    tdstLock *p_stLock = (tdstLock *)usnd_malloc(sizeof(tdstLock));

    if (!p_stLock)
        return p_stLock;
    p_stLock->m_hMutex = CreateMutexA(0, 0, 0);
    p_stLock->m_iNb = 0;
    p_stLock->m_ulThread = 0;
    return p_stLock;
}

void FUN_0047B490(tdstLock *p_stLock)
{
    if (p_stLock)
    {
        CloseHandle(p_stLock->m_hMutex);
        usnd_free(p_stLock);
    }
}

unsigned int FUN_0047B4B0(tdstLock *p_stLock)
{
    while (WaitForSingleObject(p_stLock->m_hMutex, 100) == WAIT_TIMEOUT)
        ;
    p_stLock->m_ulThread = GetCurrentThreadId();
    return ++p_stLock->m_iNb;
}

void FUN_0047B4E0(tdstLock *p_stLock)
{
    ReleaseMutex(p_stLock->m_hMutex);
    p_stLock->m_ulThread = 0;
    p_stLock->m_iNb--;
}

void CALLBACK FUN_0047B500(UINT uiId, UINT uiMsg, DWORD ulUser, DWORD ul1, DWORD ul2)
{
    tdstTimer *p_stTimer = (tdstTimer *)ulUser;

    p_stTimer->m_pfnTimer(uiId, p_stTimer->m_pvParam);
}

tdstTimer *FUN_0047B520(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param)
{
    tdstTimer *p_stTimer = (tdstTimer *)GlobalAlloc(0, sizeof(tdstTimer));

    p_stTimer->m_pfnTimer = pfn_vTimer;
    p_stTimer->m_pvParam = pv_Param;
    p_stTimer->m_uiId = timeSetEvent(uiDelay, uiResolution, FUN_0047B500, (DWORD)p_stTimer, TIME_PERIODIC);
    if (!p_stTimer->m_uiId)
    {
        GlobalFree(p_stTimer);
        return 0;
    }
    return p_stTimer;
}

void FUN_0047B570(tdstTimer *p_stTimer)
{
    timeKillEvent(p_stTimer->m_uiId);
    GlobalFree(p_stTimer);
}
