#ifndef SND_SNDCEVENTACTORMAP_HPP
#define SND_SNDCEVENTACTORMAP_HPP

#include "SND/sndclink.hpp"

class CEventActorMap : public usnd::smap<CVar *, CExtraEventActor *, usnd::less<CVar *> >
{
public:
    unsigned char FUN_00476260(CVar *po_Var, CExtraEventActor *po_Actor);
    CExtraEventActor *FUN_004763A0(CVar *po_Var);
};

extern CEventActorMap &FUN_00476180(void);

class CUnknown00476020 : public CVarNotifTarget
{
public:
    virtual void fv_vVarChanged(CVar &ro_Var);
    virtual void fv_vVarDestroyed(CVar &ro_Var) {}
    virtual void fv_vVarAccessed(CVar &ro_Var) {}
};

extern CUnknown00476020 &FUN_00476130(void);

#endif
