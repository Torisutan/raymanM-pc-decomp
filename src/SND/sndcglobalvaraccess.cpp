#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x0046F000 */
usnd::CGlobalVarAccess::CGlobalVarAccess(void)
{
}

/* 0x0046F050 */
usnd::CGlobalVarAccess::~CGlobalVarAccess()
{
    for (CGlobalVarMap::iterator it = m_oVars.begin(); it != m_oVars.end(); ++it)
        delete (*it).second;
}

/* 0x0046F1E0 */
CVar *usnd::CGlobalVarAccess::fv_poGetVar(const char *sz_Name)
{
    CGlobalVarMap::iterator it = m_oVars.find(sz_Name);

    if (it == m_oVars.end())
        return NULL;
    return (*it).second;
}

/* 0x0046F210 */
CVar *usnd::CGlobalVarAccess::fv_poCreateVar(const sstring &ro_Name, const CSndVarType &ro_Type, const CVarData *po_Data)
{
    CVar *po_Var = ro_Type.fv_poCreateVar(ro_Name, po_Data);

    m_oVars.insert(CGlobalVarMap::V(po_Var->f_roUnknownGetName().c_str(), po_Var));
    return po_Var;
}

/* 0x0046F3E0 */
CGlobalVarAccess &usnd::CGlobalVarAccess::fs_roGetInst(void)
{
    static CGlobalVarAccess o_Inst;
    return o_Inst;
}

unsigned char usnd::CGlobalVarAccess::FUN_0046F430(const sstring &ro_Name)
{
    CVar *po_Var = fv_poGetVar(ro_Name.c_str());

    if (!po_Var)
        return false;
    m_oVars.erase(ro_Name.c_str());
    delete po_Var;
    return true;
}
