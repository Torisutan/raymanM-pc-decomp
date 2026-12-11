#ifndef __AGO_globals_h__
#define __AGO_globals_h__

#include "MTH/MTH_types.h"

#undef EXTERN
#if !defined(D_AGO_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN float AGO_g_xLogoTransparency;
EXTERN unsigned long AGO_g_ulNumberOfAgos;
EXTERN unsigned long AGO_g_NumberOfZeldaAgos;
EXTERN int AGO_g_LastFrozen;
EXTERN char AGO_g_bUsingMapMondeAGOs;
EXTERN char AGO_g_bForceWhiteFog;
EXTERN int AGO_g_OddFrame;
EXTERN void *AGO_g_PloufMaterial;

EXTERN MTH3D_tdstVector AGO_gExtraParameter1;
EXTERN MTH3D_tdstVector AGO_gExtraParameter2;

EXTERN float AGO_gExtraFloatParameter;

EXTERN void *AGO_gExtraMaterial;
EXTERN char AGO_g_SplashFlag;
EXTERN float AGO_g_Timer7;
EXTERN float AGO_g_Timer10;
EXTERN float AGO_g_Timer1A;
EXTERN float AGO_g_Timer1B;
EXTERN float AGO_g_Timer1F;
EXTERN float AGO_g_Type16PrevX;
EXTERN float AGO_g_Type16PrevY;
EXTERN float AGO_g_Type21Offset;
EXTERN float AGO_g_Timer28;
EXTERN float AGO_g_Timer67;
EXTERN float AGO_g_Angle132X;
EXTERN float AGO_g_Angle132Y;
EXTERN float AGO_g_Angle132Z;
EXTERN unsigned long AGO_g_NbAGO_Triangles;
EXTERN unsigned long AGO_g_NbEngineFramesSinceStart;

#endif
