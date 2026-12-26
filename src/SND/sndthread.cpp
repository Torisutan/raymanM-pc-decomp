#include <windows.h>
#include <mmsystem.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"

struct tdstCritSect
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

unsigned int usnd_uiCreateCritSect(void)
{
    tdstCritSect *p_stCritSect = (tdstCritSect *)usnd_malloc(sizeof(tdstCritSect));

    if (!p_stCritSect)
        return (unsigned int)p_stCritSect;
    p_stCritSect->m_hMutex = CreateMutexA(0, 0, 0);
    p_stCritSect->m_iNb = 0;
    p_stCritSect->m_ulThread = 0;
    return (unsigned int)p_stCritSect;
}

void usnd_vDeleteCritSect(unsigned int uiCS)
{
    tdstCritSect *p_stCritSect = (tdstCritSect *)uiCS;

    if (p_stCritSect)
    {
        CloseHandle(p_stCritSect->m_hMutex);
        usnd_free(p_stCritSect);
    }
}

void usnd_vEnterCritSect(unsigned int uiCS)
{
    tdstCritSect *p_stCritSect = (tdstCritSect *)uiCS;

    while (WaitForSingleObject(p_stCritSect->m_hMutex, 100) == WAIT_TIMEOUT)
        ;
    p_stCritSect->m_ulThread = GetCurrentThreadId();
    p_stCritSect->m_iNb++;
}

void usnd_vLeaveCritSect(unsigned int uiCS)
{
    tdstCritSect *p_stCritSect = (tdstCritSect *)uiCS;

    ReleaseMutex(p_stCritSect->m_hMutex);
    p_stCritSect->m_ulThread = 0;
    p_stCritSect->m_iNb--;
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
