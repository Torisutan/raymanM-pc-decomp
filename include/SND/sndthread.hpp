#ifndef SND_SNDTHREAD_HPP
#define SND_SNDTHREAD_HPP

extern "C"
{

struct tdstLock;
tdstLock *FUN_0047B450(void);
void FUN_0047B490(tdstLock *p_stLock);
unsigned int FUN_0047B4B0(tdstLock *p_stLock);
void FUN_0047B4E0(tdstLock *p_stLock);

typedef void (*tdpfn_vTimer)(unsigned int uiId, void *pv_Param);
struct tdstTimer;
tdstTimer *FUN_0047B520(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param);
void FUN_0047B570(tdstTimer *p_stTimer);
}

namespace usnd
{
class CCritSect
{
public:
    CCritSect(void) : m_p_stLock(FUN_0047B450()) {}
    ~CCritSect() { if (m_p_stLock) FUN_0047B490(m_p_stLock); }
    void f_vEnter(void) { if (m_p_stLock) FUN_0047B4B0(m_p_stLock); }
    void f_vLeave(void) { if (m_p_stLock) FUN_0047B4E0(m_p_stLock); }
    tdstLock *m_p_stLock;
};

class CCritSectUser
{
public:
    CCritSectUser(CCritSect &ro_CritSect) : m_roCritSect(ro_CritSect) { m_roCritSect.f_vEnter(); }
    ~CCritSectUser() { m_roCritSect.f_vLeave(); }
    CCritSect &m_roCritSect;
};
}

#endif
