#ifndef IPT_SPECIF_PC_MAIN_H
#define IPT_SPECIF_PC_MAIN_H

#define IPT_C_JoyKeywordDeviceActive   4

void __cdecl IPT_fn_vCreateMouseDevice(long _lParam);

IPT_tdxHandleToEntryElement __cdecl IPT_fn_hGetEntryActionHandleForOptions(char *szName);

void __cdecl IPT_fn_vDesactivateAllEntryElements(void);

#endif
