#ifndef SND_SPECIF_PC_DRIVERS_H
#define SND_SPECIF_PC_DRIVERS_H

void __cdecl SND_PC_fn_vLoadSxdDistances(RollOffParam *p_stRollOff);

void __cdecl SND_PC_fn_vLoadDriversFromIni(long *plAppInfo);

void __cdecl SND_PC_fn_vFreeDriverDlls(void);

#endif
