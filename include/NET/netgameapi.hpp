#ifndef NET_NETGAMEAPI_HPP
#define NET_NETGAMEAPI_HPP

extern "C"
{
bool __stdcall FUN_004A3E60(char *szText);
bool __stdcall FUN_004A3EB0(void);
bool __stdcall FUN_004A3EE0(void);
bool __stdcall FUN_004A3EF0(const char *szAddress, unsigned short uwPort);
bool __stdcall FUN_004A3F10(void);
bool __stdcall FUN_004A3F20(char *szUnknown0, char *szUnknown1, char *szUnknown2);
bool __stdcall FUN_004A3F30(char *szName);
bool __stdcall FUN_004A3F40(void);
bool __stdcall FUN_004A3F50(void (__stdcall *pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
bool __stdcall FUN_004A3F60(void (__stdcall *pf_vUnknown)(unsigned char, char *, unsigned short, int));
bool __stdcall FUN_004A3F70(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3F80(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3F90(void (__stdcall *pf_vUnknown)(int, char *));
bool __stdcall FUN_004A3FA0(void (__stdcall *pf_vUnknown)(void));
bool __stdcall FUN_004A3FB0(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3FC0(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A3FD0(void);
bool __stdcall FUN_004A3FE0(void);
bool __stdcall FUN_004A3FF0(void);
bool __stdcall FUN_004A4000(char *szUnknown);
bool __stdcall FUN_004A4010(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
bool __stdcall FUN_004A4020(void (__stdcall *pf_vUnknown)(unsigned char, int, char *, int));
bool __stdcall FUN_004A4030(void (__stdcall *pf_vUnknown)(int));
bool __stdcall FUN_004A4040(void (__stdcall *pf_vUnknown)(int, char *, int));
bool __stdcall FUN_004A4050(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *));
bool __stdcall FUN_004A4060(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A4070(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
bool __stdcall FUN_004A4080(void (__stdcall *pf_vUnknown)(unsigned char, int));
bool __stdcall FUN_004A4090(void (__stdcall *pf_vUnknown)(int, char *));
bool __stdcall FUN_004A40A0(void (__stdcall *pf_vUnknown)(int, char *, char *));
bool __stdcall FUN_004A40B0(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
bool __stdcall FUN_004A40C0(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A40D0(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
bool __stdcall FUN_004A40E0(void (__stdcall *pf_vUnknown)(char *, int));
bool __stdcall FUN_004A40F0(void (__stdcall *pf_vUnknown)(int, char *));
bool __stdcall FUN_004A4100(void (__stdcall *pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int));
bool __stdcall FUN_004A4110(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A4120(void (__stdcall *pf_vUnknown)(int));
bool __stdcall FUN_004A4130(void (__stdcall *pf_vUnknown)(unsigned char, int, int));
bool __stdcall FUN_004A4140(void (__stdcall *pf_vUnknown)(int, char *, int, char *));
bool __stdcall FUN_004A4150(void (__stdcall *pf_vUnknown)(char *, int, unsigned char));
bool __stdcall FUN_004A4160(void (__stdcall *pf_vUnknown)(int, unsigned char));
bool __stdcall FUN_004A4170(void (__stdcall *pf_vUnknown)(int, int));
bool __stdcall FUN_004A4180(void (__stdcall *pf_vUnknown)(void));
void __stdcall FUN_004A4190(void);
bool __stdcall FUN_004A41C0(void);

typedef void (__stdcall *tdfnUnknown004B0680)(char *, char *, char *, unsigned short, char *, int, int, int, int);
int __stdcall FUN_004AEF20(char *p_cAddress, unsigned short uwPort, const char *szAddress, const char *szMask);
int __stdcall FUN_004AF030(void);
int __stdcall FUN_004AF070(void);
int __stdcall FUN_004AF0A0(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514, unsigned short uwPort, int iInterval);
int __stdcall FUN_004AF100(void);
int __stdcall FUN_004AF120(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514);
int __stdcall FUN_004AF140(void);
int __stdcall FUN_004AF160(tdfnUnknown004B0680 pf_vUnknown);
int __stdcall FUN_004AF180(void);
}

#endif
