#include "SND/sndclink.hpp"

/* 0x00463800 */
extern "C" void SND_fn_vDestroyMicroSound(long s32_MicroId)
{
    CLinkMicroCont::mfn_roGetInstance().mfn_bRemoveMicroInstance(s32_MicroId);
}

/* 0x00463820 */
extern "C" void SND_fn_vSetRetMicroSound(tdstAllRetMicroSound *pst_IMicro)
{
    CLinkMicroCont::mfn_roGetInstance().mfn_bSetMicroInterface(pst_IMicro);
}
