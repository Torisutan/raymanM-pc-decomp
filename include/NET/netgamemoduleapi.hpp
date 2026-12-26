#ifndef NET_NETGAMEMODULEAPI_HPP
#define NET_NETGAMEMODULEAPI_HPP

bool           __stdcall FUN_0055B9D0(const char *szUnknown0, const char *szUnknown1, int iUnknown2, const char *szUnknown3, int iUnknown4, bool bMessages, const char *szUnknown6, int iUnknown7) throw();
unsigned short __stdcall FUN_0055BA30(const char *szUnknown0, const char *szUnknown1, const char *szUnknown2, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iUnknown8) throw();
bool           __stdcall FUN_0055BAA0(void);
bool           __stdcall FUN_0055BAC0(void);
bool           __stdcall FUN_0055BAF0(int iPlayer, char *szName, unsigned short *p_uwId);
bool           __stdcall FUN_0055BB10(unsigned long ulPlayer);
bool           __stdcall FUN_0055BB40(int iChannel, unsigned long ulPlayer, unsigned char ucMode, const unsigned char *p_ucData, unsigned long ulNbBytes);
unsigned char *__stdcall FUN_0055BBA0(unsigned short *p_uwPlayer, unsigned char *p_ucType, unsigned long *p_ulNbBytes);
void           __stdcall FUN_0055BBC0(unsigned char *p_ucData);

#endif
