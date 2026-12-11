#ifndef __AI_globals_h__
#define __AI_globals_h__

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN unsigned char AI_g_ucProcedureActionReturn;

EXTERN char gcGlobAleat;

EXTERN char AI_CAM_gs_cCanTestStatic;

extern const float AI_K_xRadToDeg;

EXTERN char gcSimulateNotU64;
EXTERN char AI_CAM_c_RefAxisIsAlreadyComputed;
EXTERN char AI_CAM_c_NoDynChangeTheta;
EXTERN long AI_MAGIC_iPoints;
EXTERN long AI_MAGIC_iPointsMax;
EXTERN float AI_AIR_xPoints;
EXTERN float AI_AIR_xPointsMax;
EXTERN unsigned long AI_g_xMask;
EXTERN unsigned long AI_g_ulCollideTimeCounter;
EXTERN unsigned long AI_PC_g_ulReinitAIAtLevelChange;
EXTERN unsigned char bSomethingDone;
EXTERN unsigned char ucIsInSchedule;
EXTERN unsigned char g_ucIsInMacro;

EXTERN unsigned char AI_PAD_bResetInertia;
extern float AI_PAD_xPadVectorX;
extern float AI_PAD_xPadVectorY;
extern float AI_PAD_xPadVectorZ;
extern short AI_PAD_wAxisValueX;
extern short AI_PAD_wAxisValueY;
extern float AI_PAD_xAnalogForceG;
extern float AI_PAD_xTrueAnalogForceG;
extern float AI_PAD_xRotationAngleG;
extern long AI_PAD_lDirectionSector;

EXTERN struct IPT_tdstEntryElement_ *AI_PAD_hKeyLeft;
EXTERN struct IPT_tdstEntryElement_ *AI_PAD_hKeyRight;
EXTERN struct IPT_tdstEntryElement_ *AI_PAD_hKeyDown;
EXTERN struct IPT_tdstEntryElement_ *AI_PAD_hKeyUp;
EXTERN struct IPT_tdstEntryElement_ *AI_PAD_hKeySlow;
EXTERN float AI_PAD_xPrevY;
EXTERN float AI_PAD_xPrevX;
EXTERN long AI_PAD_lCurXValue;
EXTERN long AI_PAD_lCurYValue;

#endif

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN unsigned char AI_g_ucDynamicAlloc;

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN long AI_g_iNumLoop;

#define AI_g_p_stMainActor             (g_stEngineStructure.g_hNextMainActor)

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

struct AI_tdstIntelligence_;
EXTERN struct AI_tdstIntelligence_ *g_p_stIntelligence;

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN unsigned char g_ucNRule;

extern long  AI_TEXT_gai_IntParameters[10];
extern float AI_TEXT_gax_RealParameters[10];

#define AI_OPT_p_stLanguageTable  ((char *)g_stEngineStructure.p_stLanguageTable)
