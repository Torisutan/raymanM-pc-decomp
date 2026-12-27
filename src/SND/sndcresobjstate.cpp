#include "SND/sndcresobjstate.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

unsigned int usnd::CResObjState::ms_uiNextInstanceId = 0;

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

void usnd::CResObjState::f_vScanAvailableCommands(void)
{
    const CCmdInterface &ro_Commands = m_poObj->m_roResType.m_oCommands;
    static const sstring so_Playable("Playable");
    static const sstring so_Res2D("Res2D");
    static const sstring so_Res3D("Res3D");

    m_bPlayable = ro_Commands.FUN_00482B00(so_Playable) != 0;
    m_bRes2D = ro_Commands.FUN_00482B00(so_Res2D) != 0;

    CBoolRefParam oValue;

    m_poObj->fv_vExecCmd(0x17, &oValue);
    m_bUnknown16 = oValue.f_bGetValue();
    m_poObj->fv_vExecCmd(0x16, &oValue);
    if (oValue.f_bGetValue())
    {
        m_bRes3D = true;
        ro_Commands.FUN_00482B00(so_Res3D);
    }
    else
        m_bRes3D = false;

    static const sstring so_ProgramResData("CProgramResData");

    if (m_poParent)
    {
        m_bParentCmds = m_poParent->m_roResType.m_oDataClassName == so_ProgramResData;
        if (m_bParentCmds)
        {
            CBoolRefParam oDone;
            tdstParentCmd stCmd;
            unsigned int  uiCmd;

            stCmd.m_p_uiCmd = &uiCmd;
            stCmd.m_pvParam = &oDone;
            m_bUnknown18 = true;
            uiCmd = 6;
            m_poParent->fv_vExecCmd(0x3EA, &stCmd);
            if (oDone.f_bGetValue() == true)
                m_bUnknown18 = false;
            if (m_bUnknown18)
            {
                uiCmd = 9;
                m_poParent->fv_vExecCmd(0x3EA, &stCmd);
                if (oDone.f_bGetValue() == true)
                    m_bUnknown18 = false;
            }
            if (m_bUnknown18)
            {
                uiCmd = 12;
                m_poParent->fv_vExecCmd(0x3EA, &stCmd);
                if (oDone.f_bGetValue() == true)
                    m_bUnknown18 = false;
            }
            if (m_bUnknown18)
            {
                uiCmd = 14;
                m_poParent->fv_vExecCmd(0x3EA, &stCmd);
                if (oDone.f_bGetValue() == true)
                    m_bUnknown18 = false;
            }
        }
    }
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
