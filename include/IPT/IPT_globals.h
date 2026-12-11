#ifndef __IPT_globals_h__
#define __IPT_globals_h__

#undef EXTERN
#if !defined(D_IPT_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

#include "IPT/IPT_Str.h"
EXTERN struct IPT_tdstInput_ IPT_g_hInputStructure;

EXTERN struct IPT_tdstKeyAndPadDefine_ *IPT_gd_hKeyAndPadDefine;

EXTERN unsigned long IPT_g_ulAnyDeviceInputFlag;
EXTERN unsigned long IPT_g_ulSequenceAnalyseNumber;

#endif
