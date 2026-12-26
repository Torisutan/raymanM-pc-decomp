#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

unsigned int usnd::gs_uiMaxNbUsed;
unsigned int usnd::gs_uiMaxUsed;
unsigned int usnd::gs_uiMaxSize;

usnd::CProgExecContextAllocator::CProgExecContextAllocator(void) : m_p_ucMemory(0), m_p_ucFree(0), m_uiNbUsed(0)
{
    m_uiSize = 1000;
    m_p_ucMemory = (unsigned char *)salloc::allocate(1000);
    m_p_ucFree = m_p_ucMemory;
}

/* 0x00494840 */
usnd::CProgExecContextAllocator::~CProgExecContextAllocator()
{
    salloc::deallocate(m_p_ucMemory, m_uiSize);
}

/* 0x00494860 */
CProgExecContextAllocator &usnd::CProgExecContextAllocator::fs_roGetInst(void)
{
    static CProgExecContextAllocator so_Inst;

    return so_Inst;
}

/* 0x004948B0 */
void *usnd::CProgExecContextAllocator::f_pvMalloc(unsigned int uiSize)
{
    m_oCritSect.f_vEnter();

    unsigned char *p_ucResult = m_p_ucFree;

    m_p_ucFree = p_ucResult + uiSize;
    m_uiNbUsed++;
    if (gs_uiMaxNbUsed < m_uiNbUsed)
        gs_uiMaxNbUsed = m_uiNbUsed;
    if ((unsigned int)(m_p_ucFree - m_p_ucMemory) > gs_uiMaxUsed)
        gs_uiMaxUsed = m_p_ucFree - m_p_ucMemory;
    if (gs_uiMaxSize < uiSize)
        gs_uiMaxSize = uiSize;
    m_oCritSect.f_vLeave();
    return p_ucResult;
}

/* 0x00494930 */
void usnd::CProgExecContextAllocator::f_vFree(void *pv)
{
    m_oCritSect.f_vEnter();
    if (--m_uiNbUsed == 0)
        m_p_ucFree = m_p_ucMemory;
    m_oCritSect.f_vLeave();
}
