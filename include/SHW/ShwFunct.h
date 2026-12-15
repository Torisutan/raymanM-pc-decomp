#ifndef __SHW_FUNCT_H__
#define __SHW_FUNCT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"
#include "SPO/HieHand.h"
#include "GLD/GLD_Pub.h"
struct GLD_tdstViewportAttributes_;

extern CPA_EXPORT void SHW_fn_vDrawShadow( struct GLD_tdstViewportAttributes_ *p_stVpt,
            HIE_tdxHandleToSuperObject hHandleOfCharacter,
            HIE_tdxHandleToSuperObject _hSprObjSector,
            long SectorDrawmask
            );

extern CPA_EXPORT void SHW_fn_vInitShadow(GLD_tdhDevice _hGLDDevice);

extern CPA_EXPORT void SHW_fn_vInitShadowCounter(void);

#ifdef __cplusplus
}
#endif

#endif
