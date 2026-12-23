#include "SND/sndclink.hpp"

/* 0x0047B330 */
CLinkCallbackResObj::CLinkCallbackResObj(CActorObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int))
    : mroActorObj(ro_ActorObj), mroResObj(ro_ResObj), mpfnProc(pfn_Proc), ms32Param(s32_Param)
{
    mroActorObj.FUN_004649C0().fv_vAddRunningObjRef(mroResObj);
}

/* 0x0047B370 */
CLinkCallbackResObj::~CLinkCallbackResObj()
{
    mroActorObj.FUN_004649C0().fv_vReleaseRunningObjRef(mroResObj);
}

/* 0x0047B390 */
unsigned char CLinkCallbackResObj::mfn_bSynchroCallbackResObj(void)
{
    usnd::slist<CResObj *> o_ResObjs;
    usnd::slist<CResObj *>::iterator it;
    unsigned char b_Answer = 0;

    mroActorObj.FUN_004649C0().fv_uiGetAllRunningObjs(o_ResObjs);
    for (it = o_ResObjs.begin(); it != o_ResObjs.end(); it++)
    {
        if (*it == &mroResObj)
        {
            b_Answer = 1;
            break;
        }
    }
    if (!b_Answer && mpfnProc)
        mpfnProc(ms32Param);
    return b_Answer;
}
