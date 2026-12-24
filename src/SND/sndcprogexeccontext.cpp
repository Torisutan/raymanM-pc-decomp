#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

/* 0x0048DD00 */
usnd::CProgExecContext::CProgExecContext(CResObj &ro_ResObj, const tdpfn_poGetFn &ro_pfnGetFn)
    : m_ro_pfnGetFn(ro_pfnGetFn), m_poHdlrMgr(0), m_uiStackPos(0), m_uiCodePos(0), m_uiCallerBasePos(0), m_p_ucStack(0), m_czStrings(0), m_p_ucGlobals(0), m_p_ucCode(0), m_p_ucProgram(0), m_uiCodeSize(0), m_uiStackSize(0), m_poContext(0), m_poResObj(&ro_ResObj), m_p_ucParams(0), m_uiBasePos(0), m_p_ucUnknown44(0), m_poCaller(0), m_poVarAccess4C(0), m_poVarAccess50(0)
{
}

usnd::CProgExecContext::~CProgExecContext()
{
    f_vRelease();
}

/* 0x0048DD60 */
bool usnd::CProgExecContext::f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CProgGlobals &ro_Globals, unsigned char *p_ucParams)
{
    f_vRelease();
    if (!p_ucProgram)
        return false;
    m_p_ucParams = p_ucParams;
    m_poHdlrMgr = &ro_Globals.f_roGetHdlrMgr();
    m_p_ucGlobals = ro_Globals.m_p_ucGlobals;
    m_p_stFnHdrs = ro_Globals.m_p_stFnHdrs;
    if (ro_Hdr.m_uiStringsSize)
        m_czStrings = (char *)&p_ucProgram[ro_Hdr.m_uiStringsPos];
    m_p_ucProgram = p_ucProgram;
    return true;
}

/* 0x0048DDC0 */
bool usnd::CProgExecContext::f_bSetForHdlr(CProgHdlr &ro_Handler)
{
    m_uiStackSize = 0;
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    if (!m_p_ucProgram)
        return false;

    tdstNamedHandlerHdr *p_stHdr = ro_Handler.m_p_stHdr;

    m_uiStackPos = 0;
    m_uiCodePos = 0;
    m_p_ucCode = &m_p_ucProgram[p_stHdr->m_uiCodePos];
    m_uiCodeSize = p_stHdr->m_uiCodeSize;
    if (p_stHdr->m_uiStackSize)
    {
        m_p_ucUnknown44 = m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(p_stHdr->m_uiStackSize);
        if (!m_p_ucStack)
            return false;
    }
    m_uiStackSize = p_stHdr->m_uiStackSize;
    if (m_uiCodePos == -1)
        return false;
    if (!m_p_ucStack)
        m_uiStackSize = 0;
    return true;
}

/* 0x0048DE60 */
bool usnd::CProgExecContext::f_bSetForMain(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;

    unsigned int uiPos = ro_Hdr.m_uiMainPos;

    if (uiPos == -1)
        return ro_Hdr.m_uiMainSize == 0 ? true : false;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_p_ucCode = &m_p_ucProgram[uiPos];
    m_uiCodeSize = ro_Hdr.m_uiMainSize;
    if (ro_Hdr.m_uiMainStackSize)
    {
        m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(ro_Hdr.m_uiMainStackSize);
        if (!m_p_ucStack)
        {
            m_p_ucUnknown44 = 0;
            return false;
        }
    }
    else
        m_p_ucStack = 0;
    m_p_ucUnknown44 = m_p_ucStack;
    m_uiStackSize = ro_Hdr.m_uiMainStackSize;
    return true;
}

/* 0x0048DEF0 */
bool usnd::CProgExecContext::f_bSetForConstr(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    if (ro_Hdr.m_uiConstrPos == -1)
        return ro_Hdr.m_uiConstrSize == 0 ? true : false;
    m_uiCodeSize = ro_Hdr.m_uiConstrSize;
    m_p_ucCode = &m_p_ucProgram[ro_Hdr.m_uiConstrPos];
    if (ro_Hdr.m_uiConstrStackSize)
    {
        m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(ro_Hdr.m_uiConstrStackSize);
        if (!m_p_ucStack)
        {
            m_p_ucUnknown44 = 0;
            return false;
        }
    }
    m_p_ucUnknown44 = m_p_ucStack;
    m_uiStackSize = ro_Hdr.m_uiConstrStackSize;
    return true;
}

/* 0x0048DF80 */
bool usnd::CProgExecContext::f_bSetForDestr(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;
    if (ro_Hdr.m_uiDestrPos == -1)
        return ro_Hdr.m_uiDestrSize == 0 ? true : false;
    if (!m_p_ucProgram)
        return false;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_uiCodeSize = ro_Hdr.m_uiDestrSize;
    m_p_ucCode = &m_p_ucProgram[ro_Hdr.m_uiDestrPos];
    if (ro_Hdr.m_uiDestrStackSize)
    {
        m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(ro_Hdr.m_uiDestrStackSize);
        if (!m_p_ucStack)
        {
            m_p_ucUnknown44 = 0;
            return false;
        }
    }
    else
        m_p_ucStack = 0;
    m_p_ucUnknown44 = m_p_ucStack;
    m_uiStackSize = ro_Hdr.m_uiDestrStackSize;
    return true;
}

/* 0x0048E020 */
void usnd::CProgExecContext::f_vRelease(void)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_uiStackSize = 0;
    m_uiCodeSize = 0;
    m_p_ucProgram = 0;
    m_p_ucCode = 0;
    m_p_ucGlobals = 0;
    m_czStrings = 0;
    m_p_ucStack = 0;
}

void usnd::CProgExecContext::FUN_0048E060(CProgramContext &ro_Context)
{
    m_poContext = &ro_Context;
    m_poVarAccess50 = ro_Context.f_poGetVarAccess08();
    m_poVarAccess4C = ro_Context.f_poGetVarAccess04();
}

void usnd::CProgExecContext::FUN_0048E090(CProgExecContext &ro_Context)
{
    m_p_ucGlobals = ro_Context.m_p_ucGlobals;
    m_czStrings = ro_Context.m_czStrings;
    m_p_stFnHdrs = ro_Context.m_p_stFnHdrs;
    m_p_ucProgram = ro_Context.m_p_ucProgram;
}

bool usnd::CProgExecContext::FUN_0048E0B0(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;
    if (ro_Hdr.m_uiUnknown58 == -1)
        return ro_Hdr.m_uiUnknown5C == 0 ? true : false;
    if (!m_p_ucProgram)
        return false;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_uiCodeSize = ro_Hdr.m_uiUnknown5C;
    m_p_ucCode = &m_p_ucProgram[ro_Hdr.m_uiUnknown58];
    m_p_ucStack = 0;
    m_p_ucUnknown44 = 0;
    m_uiStackSize = 0;
    return true;
}
