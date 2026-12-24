#include "SND/sndcflowcontext.hpp"

using namespace usnd;

/* 0x00478AF0 */
usnd::CFlowContext::CFlowContext(bool bUnknown, const sstring &ro_Name, CFlow &ro_Flow, unsigned int uiUnknown)
    : m_oName(ro_Name), m_bUnknownC(bUnknown), m_roFlow(ro_Flow), m_uiUnknown14(uiUnknown)
{
    CFlowContextManager::fs_roGetInst().fv_vRegisterFlowContext(*this);
}

/* 0x00478C50 */
usnd::CFlowContext::~CFlowContext()
{
    CFlowContextManager::fs_roGetInst().fv_bUnregisterContext(m_roFlow);
}

/* 0x00478CB0 */
CFlowContext *usnd::CFlowContext::fs_poGetFlowContext(CFlow &ro_Flow)
{
    return CFlowContextManager::fs_roGetInst().fv_poGetFlowContext(ro_Flow);
}

/* 0x00478CD0 */
bool usnd::CFlowContext::f_bInEditor(void)
{
    return CFlowContextManager::fs_roGetInst().fv_bInEditor();
}
