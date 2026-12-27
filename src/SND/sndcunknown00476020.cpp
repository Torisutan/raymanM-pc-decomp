#include "SND/sndceventactormap.hpp"

void CUnknown00476020::fv_vVarAccessed(CVar &ro_Var)
{
    CEventActorMap   &ro_Actors = FUN_00476180();
    CExtraEventActor *po_Actor = ro_Actors.FUN_004763A0(&ro_Var);

    if (po_Actor)
    {
        static sstring o_SwitchMaterial("iSwitchMaterial");
        static sstring o_SwitchEnvironement("iSwitchEnvironement");
        int s32_Switch = -1;

        if (ro_Var.f_roUnknownGetName() == o_SwitchMaterial)
            s32_Switch = 1;
        if (ro_Var.f_roUnknownGetName() == o_SwitchEnvironement)
            s32_Switch = 0;
        if (s32_Switch != -1)
            ((TTypedVar<int> &)ro_Var).f_vSetValue(po_Actor->mpoActorType->mstIActor.Switch(po_Actor->ms32ACPObjectId, s32_Switch));
    }
}

CUnknown00476020 &FUN_00476130(void)
{
    static CUnknown00476020 o_Inst;

    return o_Inst;
}

CEventActorMap &FUN_00476180(void)
{
    static CEventActorMap o_Inst;

    return o_Inst;
}

unsigned char CEventActorMap::FUN_00476260(CVar *po_Var, CExtraEventActor *po_Actor)
{
    unsigned char b_Answer = 0;

    if (po_Var && po_Actor && !FUN_004763A0(po_Var))
    {
        insert(usnd::spair<CVar *const, CExtraEventActor *>(po_Var, po_Actor));
        b_Answer = 1;
    }
    return b_Answer;
}

CExtraEventActor *CEventActorMap::FUN_004763A0(CVar *po_Var)
{
    CExtraEventActor *po_Actor = 0;
    iterator it = find(po_Var);

    if (it != end())
        po_Actor = (*it).second;
    return po_Actor;
}
