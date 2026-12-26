#include "SND/sndcflowcontext.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

/* 0x00470890 */
int usnd::CFlowContextManager::f_eGetWritingMode(void)
{
    return m_eWritingMode;
}

SND_M_SingleInst(CFlowContextManager)

CFlowContextManager &DAT_00626D08 = SND_M_LookupSingleInst(CFlowContextManager);

/* 0x00470B60 */
usnd::CFlowContextManager::CFlowContextManager(void)
    : m_bInEditor(false), m_eWritingMode(0)
{
}

/* 0x00470BB0 */
usnd::CFlowContextManager::~CFlowContextManager()
{
}

/* 0x00470C50 */
CFlowContext *usnd::CFlowContextManager::fv_poGetFlowContext(CFlow &ro_Flow)
{
    smap<CFlow *, CFlowContext *, less<CFlow *> >::iterator o_It = m_oContexts.find(&ro_Flow);

    if (o_It == m_oContexts.end())
        return 0;
    return (*o_It).second;
}

bool usnd::CFlowContextManager::fv_bUnregisterContext(CFlow &ro_Flow)
{
    smap<CFlow *, CFlowContext *, less<CFlow *> >::iterator o_It;

    o_It = m_oContexts.find(&ro_Flow);
    if (o_It == m_oContexts.end())
        return false;
    m_oContexts.erase(&ro_Flow);
    return true;
}

/* 0x00470E20 */
void usnd::CFlowContextManager::fv_vRegisterFlowContext(CFlowContext &ro_Context)
{
    m_oContexts.insert(spair<CFlow *const, CFlowContext *>(&ro_Context.m_roFlow, &ro_Context));
}

/* 0x00470F30 */
bool usnd::CFlowContextManager::fv_bInEditor(void)
{
    return m_bInEditor;
}

/* 0x00470F40 */
void usnd::CFlowContextManager::fv_vSetEditorMode(bool bInEditor)
{
    m_bInEditor = bInEditor;
}

/* 0x00470F50 */
CFlowContextManager &usnd::CFlowContextManager::fs_roGetInst(void)
{
    static CFlowContextManager &ro_Inst = SND_M_LookupSingleInst(CFlowContextManager);

    return ro_Inst;
}
