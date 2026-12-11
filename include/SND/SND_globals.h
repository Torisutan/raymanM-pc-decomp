#ifndef __SND_globals_h__
#define __SND_globals_h__

#undef EXTERN
#if !defined(D_SND_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

extern unsigned char g_ucSndModuleId;

#endif

#undef EXTERN
#if !defined(D_SND_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN long SND_pc_g_lSoundFixedValue;
EXTERN unsigned long SND_PC_g_ulSoundFixedValueUsed;
