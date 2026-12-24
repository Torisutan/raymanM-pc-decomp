#include "SND/sndcresobjstate.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x00481EF0 */
usnd::CResObjState::CResObjState(void) : m_poObj(0), m_bRes3D(true), m_bUnknown18(true), m_bParentCmds(false), m_poNext(0), m_poPrev(0), m_iNbRefs(0)
{
}

/* 0x00481F70 */
usnd::CResObjState::~CResObjState()
{
    if (m_poObj)
        delete m_poObj;
}

char usnd::CResObjState::FUN_00482290(void)
{
    if (!m_bPlayable)
        return true;

    CBoolRefParam oPlaying;

    f_vExecCmd(4, &oPlaying);
    return oPlaying.f_bGetValue();
}

/* 0x00482320 */
void usnd::CResObjState::f_vInvalidate(void)
{
    if (m_poObj)
    {
        delete m_poObj;
        m_poObj = 0;
    }
}

/* 0x00482340 */
void usnd::CResObjState::f_vSetValue(CResObj &ro_Obj, const sstring &ro_Name, CResObj *po_Parent)
{
    m_poObj = &ro_Obj;
    m_iNbRefs = 0;
    m_oName = ro_Name;
    m_poParent = po_Parent;
    m_uiInstanceId = ms_uiNextInstanceId;
    ms_uiNextInstanceId++;
    f_vScanAvailableCommands();
}

/* 0x00482400 */
void usnd::CResObjState::f_vIsolate(void)
{
    if (m_poPrev)
        m_poPrev->m_poNext = m_poNext;
    if (m_poNext)
        m_poNext->m_poPrev = m_poPrev;
    m_poNext = 0;
    m_poPrev = 0;
}
