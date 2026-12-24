#ifndef NET_NETGAMEPLAYERSAPI_HPP
#define NET_NETGAMEPLAYERSAPI_HPP

typedef void (__stdcall *tdfnConnected)(unsigned short uwPlayer, unsigned short uwUnknown1, unsigned short uwUnknown2);
typedef void (__stdcall *tdfnPlayer)(unsigned short uwPlayer, const char *szName);
typedef void (__stdcall *tdfnPlayerId)(unsigned short uwPlayer);
typedef void (__stdcall *tdfnVoid)(void);
typedef void (__stdcall *tdfnData)(unsigned short uwPlayer, void *p_vData, int iSize);

int __stdcall FUN_0055A020(void);
int __stdcall FUN_0055A0C0(void);
int __stdcall FUN_0055A0F0(const char *szAddress, unsigned int uiPort);
int __stdcall FUN_0055A100(void);
int __stdcall FUN_0055A110(void);
int __stdcall FUN_0055A120(const char *szName, unsigned char ucUnknown);
int __stdcall FUN_0055A140(unsigned char ucType, unsigned char ucMode, const void *p_vData, int iSize);
int __stdcall FUN_0055A200(tdfnConnected pfnConnected);
int __stdcall FUN_0055A210(tdfnPlayer pfnPlayer);
int __stdcall FUN_0055A220(tdfnPlayerId pfnPlayer);
int __stdcall FUN_0055A230(tdfnVoid pfnDisconnected);
int __stdcall FUN_0055A240(tdfnData pfnData, unsigned char ucType);
int __stdcall FUN_0055A260(unsigned char ucType);
int __stdcall FUN_0055A280(void);

#endif
