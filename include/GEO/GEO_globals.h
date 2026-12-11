#ifndef __GEO_globals_h__
#define __GEO_globals_h__

#undef EXTERN
#if !defined(D_GEO_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN float GEO_g_xZFarTransparencyLevel;

EXTERN unsigned char GEO_g_bDynamicAllocation;

extern unsigned char g_ucGEOModuleId;

extern unsigned char g_ucGEOMMemMallocMode;

#endif
