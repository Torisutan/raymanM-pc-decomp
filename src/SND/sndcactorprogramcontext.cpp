#include "SND/sndclink.hpp"

static CResObjState *gs_d_poFinished[100];

usnd::CUnknown00626EE0 *usnd::CActorProgramContext::ms_poNotifTarget = NULL;

/* 0x00473FC0 */
usnd::CActorProgramContext::CActorProgramContext(CActorObj *po_Actor) : m_poActor(po_Actor)
{
    f_vSetVarAccess(&CGlobalVarAccess::fs_roGetInst(), this);
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown4(m_poActor);
}

usnd::CActorProgramContext::~CActorProgramContext()
{
    f_vKill();
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown5(m_poActor);
    for (CActorVarPtrMap::iterator it = m_oVars.begin(); it != m_oVars.end(); it++)
        delete (*it).second;
}

/* 0x00474250 */
void usnd::CActorProgramContext::fv_uiGetAllRunningObjs(slist<CResObj *> &ro_Objs)
{
    CCritSectUser oUser(m_oCritSect);

    for (CResObjState *po_State = m_oHead.m_poNext; po_State; po_State = po_State->m_poNext)
        ro_Objs.push_back(po_State->m_poObj);
}

/* 0x00474310 */
bool usnd::CActorProgramContext::fv_bGetRunningObjUserData(CResObj &ro_Obj, sstring &ro_Name, unsigned int &rui_Id)
{
    CCritSectUser oUser(m_oCritSect);
    CResObjState *po_State = FUN_00474BF0(ro_Obj);

    if (!po_State)
        return false;
    ro_Name = po_State->m_oName;
    rui_Id = po_State->m_uiInstanceId;
    return true;
}

/* 0x00474440 */
void usnd::CActorProgramContext::fv_vAddRunningObj(CResObj &ro_Obj, const sstring &ro_Name, bool bResident, CResObj *po_Parent)
{
    static const sstring so_Program("CProgramResData");
    bool bProgram = ro_Obj.f_roGetResData().fv_roGetClassInfo().m_oName == so_Program;

    if (bProgram)
        ro_Obj.fv_vExecCmd(0x3E8, this);

    CResObjState *po_State = FUN_00474B40(ro_Obj, ro_Name, po_Parent);

    if (bResident)
        po_State->m_iNbRefs++;
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown0(m_poActor, &ro_Obj);
    if (bProgram)
        ro_Obj.fv_vExecCmd(0x3E9, this);
    m_poActor->f_vRefreshObjState(*po_State, true);
}

void usnd::CActorProgramContext::fv_vUnknown2(const sstring &ro_Name, slist<CResObj *> &ro_Objs)
{
    CCritSectUser oUser(m_oCritSect);

    for (CResObjState *po_State = m_oHead.m_poNext; po_State; po_State = po_State->m_poNext)
    {
        if (po_State->m_oName == ro_Name)
            ro_Objs.push_back(po_State->m_poObj);
    }
}

/* 0x00474600 */
void usnd::CActorProgramContext::f_vUpdateRunningObjs(void)
{
    unsigned int uiNb = 0;
    unsigned int ui;
    CResObjState *po_State;

    for (po_State = m_oHead.m_poNext; po_State; po_State = po_State->m_poNext)
    {
        if (po_State->m_iNbRefs == 0 && !po_State->FUN_00482290())
            gs_d_poFinished[uiNb++] = po_State;
    }
    m_oCritSect.f_vEnter();

    CResObjState *po_Last = 0;

    for (ui = 0; ui < uiNb; ui++)
    {
        po_State = gs_d_poFinished[ui];
        po_State->f_vIsolate();
        po_State->m_poNext = po_Last;
        po_Last = po_State;
        for (CResObjState *po_Child = m_oHead.m_poNext; po_Child; po_Child = po_Child->m_poNext)
        {
            if (po_Child->m_poParent == po_State->m_poObj)
                po_Child->m_poParent = 0;
        }
        if (ms_poNotifTarget)
            ms_poNotifTarget->fv_vUnknown1(m_poActor, po_State->m_poObj);
    }
    m_oCritSect.f_vLeave();
    for (ui = 0; ui < uiNb; ui++)
    {
        po_State = gs_d_poFinished[ui];
        po_State->f_vInvalidate();
        CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
    }
}

/* 0x004746F0 */
void usnd::CActorProgramContext::fv_vRemoveRunningObj(CResObj &ro_Obj)
{
    CResObjState *po_State = FUN_00474BF0(ro_Obj);

    po_State->f_vIsolate();
    po_State->f_vInvalidate();
    CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown1(m_poActor, po_State->m_poObj);
}

/* 0x00474740 */
CVar *usnd::CActorProgramContext::fv_poCreateVar(const sstring &ro_Name, const CSndVarType &ro_Type, const CVarData *po_Data)
{
    CVar *po_Var = ro_Type.fv_poCreateVar(ro_Name.c_str(), po_Data);

    m_oVars.insert(CActorVarPtrMap::V(po_Var->f_roUnknownGetName().c_str(), po_Var));
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown2(m_poActor, po_Var);
    return po_Var;
}

/* 0x00474900 */
CVar *usnd::CActorProgramContext::fv_poGetVar(const char *sz_Name)
{
    CActorVarPtrMap::iterator it = m_oVars.find(sz_Name);

    if (it == m_oVars.end())
        return 0;
    return (*it).second;
}

/* 0x004749D0 */
void usnd::CActorProgramContext::fv_vCallHandler(const sstring &ro_Name, void *pv_Params)
{
    m_poActor->f_vInternalCallHandler(ro_Name, pv_Params);
}

/* 0x004749E0 */
void usnd::CActorProgramContext::fv_vAddRunningObjRef(CResObj &ro_Obj)
{
    CCritSectUser oUser(m_oCritSect);
    CResObjState *po_State = FUN_00474BF0(ro_Obj);

    po_State->m_iNbRefs++;
}

/* 0x00474A50 */
void usnd::CActorProgramContext::fv_vReleaseRunningObjRef(CResObj &ro_Obj)
{
    CCritSectUser oUser(m_oCritSect);
    CResObjState *po_State = FUN_00474BF0(ro_Obj);

    po_State->m_iNbRefs--;
}

/* 0x00474AC0 */
void usnd::CActorProgramContext::f_vRefresh(void)
{
    CCritSectUser oUser(m_oCritSect);

    for (CResObjState *po_State = m_oHead.m_poNext; po_State; po_State = po_State->m_poNext)
        m_poActor->f_vRefreshObjState(*po_State, false);
}

CResObjState *usnd::CActorProgramContext::FUN_00474B40(CResObj &ro_Obj, const sstring &ro_Name, CResObj *po_Parent)
{
    CCritSectUser oUser(m_oCritSect);
    CResObjState *po_State = CResObjStatePool::fs_roGetInst().f_poGetAState();

    po_State->f_vSetValue(ro_Obj, ro_Name, po_Parent);
    po_State->m_poPrev = &m_oHead;
    po_State->m_poNext = m_oHead.m_poNext;
    m_oHead.m_poNext = po_State;
    if (po_State->m_poNext)
        po_State->m_poNext->m_poPrev = po_State;
    return po_State;
}

/* 0x00474BE0 */
unsigned char usnd::CActorProgramContext::fv_bAreThereRunningObjs(void)
{
    return m_oHead.m_poNext ? 1 : 0;
}

CResObjState *usnd::CActorProgramContext::FUN_00474BF0(CResObj &ro_Obj)
{
    CResObjState *po_State = m_oHead.m_poNext;

    while (po_State && po_State->m_poObj != &ro_Obj)
        po_State = po_State->m_poNext;
    return po_State;
}

/* 0x00474C10 */
void usnd::CActorProgramContext::f_vKill(void)
{
    unsigned int uiNbLeft = 0;
    CResObjState *po_Next = m_oHead.m_poNext;

    while (po_Next)
    {
        CResObjState *po_State = po_Next;

        po_Next = po_State->m_poNext;
        if (po_State->m_poParent == (CResObj *)m_poActor)
            po_State->m_iNbRefs--;
        if (po_State->m_iNbRefs == 0)
        {
            po_State->f_vIsolate();
            po_State->f_vInvalidate();
            CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
        }
        else
            uiNbLeft++;
    }
    while (m_oHead.m_poNext)
    {
        unsigned int uiNb = 0;

        po_Next = m_oHead.m_poNext;
        while (po_Next)
        {
            CResObjState *po_State = po_Next;

            po_Next = po_State->m_poNext;
            if (po_State->m_iNbRefs == 0)
            {
                po_State->f_vIsolate();
                po_State->f_vInvalidate();
                CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
            }
            else
                uiNb++;
        }
        if (uiNb == uiNbLeft)
        {
            for (CResObjState *po_State = m_oHead.m_poNext; po_State; po_State = po_State->m_poNext)
            {
                while (po_State->m_iNbRefs)
                    po_State->m_iNbRefs--;
            }
        }
        uiNbLeft = uiNb;
    }
}
