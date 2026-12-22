#ifndef IPT_SPECIF_PC_MAIN_H
#define IPT_SPECIF_PC_MAIN_H

#define IPT_C_JoyKeywordDeviceActive   4

#if defined(WIN32) && defined(_WINDEF_)
void __cdecl IPT_PC_fn_vInitInputDevices(short sHistoricSize, HINSTANCE hInstance, HWND hWindow, long lParam);
#endif

void __cdecl IPT_PC_fn_vCreateMouseDevice(long _lParam);

IPT_tdxHandleToEntryElement __cdecl IPT_PC_fn_p_stFindEntryByName(char *szName);

void __cdecl IPT_PC_fn_vDesactivateAllEntryElements(void);

#endif
