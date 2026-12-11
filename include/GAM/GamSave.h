#ifndef __GAMSAVE_H__
#define __GAMSAVE_H__

#include "cpa_expt.h"

extern CPA_EXPORT unsigned char fn_bPlayerSaveGameGeneral(char *_szFileName);

extern CPA_EXPORT unsigned char fn_bLevelSaveGameItSelf(char *_szFileName);

unsigned char __cdecl GAM_PC_fn_bDeleteSaveSlot(unsigned int uSlot);

#endif
