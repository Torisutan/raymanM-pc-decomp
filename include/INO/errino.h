#ifndef __ERRINO_H__
#define __ERRINO_H__

#ifdef __cplusplus
extern "C" {
#endif

#define C_szINOVersion "INO V5.1.0"
#define C_szINOFullName "Module InOut"
#define C_szINODate "Nov 21 1997"

#undef CPA_EXPORT
#if defined(CPA_WANTS_IMPORT)
 #define CPA_EXPORT __declspec(dllimport)
#elif defined(CPA_WANTS_EXPORT)
 #define CPA_EXPORT __declspec(dllexport)
#else
 #define CPA_EXPORT
#endif

#include "ERM/CpaError.h"

#define __FATAL_ERR_INO__
#define __WARNING1_ERR_INO__
#define __WARNING2_ERR_INO__
#define __WARNING3_ERR_INO__

typedef enum e_uwINOErrNumber_{
	E_uwINOFatalErr,
#ifdef __FATAL_ERR_INO__
    E_uwINO_FatalFailedAllocationMem,
    E_uwINO_FatalDirectInpuNotFound,
    E_uwINO_DirectInputError,
    E_uwINO_NotInitialized,
    E_uwINO_TooManyDevice,

#endif
	E_uwINOStartOfWarning,
#ifdef __WARNING1_ERR_INO__

    E_uwINO_WarningInvalidDevice,
    E_uwINO_DeviceInitFailed,

    E_uwINO_Mouse_InvalidGLDDeviceHandle,
    E_uwINO_Mouse_FailedGettingDeviceAttributes,
    E_uwINO_Mouse_NoGLDDeviceLinked,

#endif
#ifdef __WARNING2_ERR_INO__

#endif
#ifdef __WARNING3_ERR_INO__

#endif
	E_uwINOErrNumber
} e_uwINOErrNumber;

#undef __ERRINO_EXTERN
#ifndef __DeclareGlobalVariableErrINO_h__
#define __ERRINO_EXTERN extern
#else
#define __ERRINO_EXTERN
#endif

__ERRINO_EXTERN CPA_EXPORT  unsigned char g_ucINOModuleId
#if defined(__DeclareGlobalVariableErrINO_h__) && !defined(CPA_WANTS_IMPORT)
= C_ucModuleNotInitialized
#endif
;

#ifdef __ERROR_STRINGS__

__ERRINO_EXTERN CPA_EXPORT  char * g_a_szINOInformationModule []
#if defined(__DeclareGlobalVariableErrINO_h__) && !defined(CPA_WANTS_IMPORT)
= {C_szINOVersion, C_szINOFullName, C_szINODate}
#endif
;

__ERRINO_EXTERN CPA_EXPORT  char * g_szINOModuleName
#if defined(__DeclareGlobalVariableErrINO_h__) && !defined(CPA_WANTS_IMPORT)
= "Module INO"
#endif
;

__ERRINO_EXTERN CPA_EXPORT  struct tdstErrorMsg_ g_a_stINOTabErr []
#if defined(__DeclareGlobalVariableErrINO_h__) && !defined(CPA_WANTS_IMPORT)
={
#ifdef __FATAL_ERR_INO__

    E_uwINO_FatalFailedAllocationMem, "Memory allocation failed.",
    E_uwINO_FatalDirectInpuNotFound, "Direct Input init failed.",
    E_uwINO_DirectInputError, "Direct input error.",
    E_uwINO_NotInitialized,"Module INO is not initialized.",
    E_uwINO_TooManyDevice,"Too many devices.",
#endif
#ifdef __WARNING1_ERR_INO__

    E_uwINO_WarningInvalidDevice, "The specified device doesn't exist.",
    E_uwINO_DeviceInitFailed,"Device init failure.",

    E_uwINO_Mouse_InvalidGLDDeviceHandle,"Invalid GLD device handle.",
    E_uwINO_Mouse_FailedGettingDeviceAttributes,"Failed to get GLD device attributes.",
    E_uwINO_Mouse_NoGLDDeviceLinked,"No GLD device linked with the mouse",

#endif
#ifdef __WARNING2_ERR_INO__

#endif
#ifdef __WARNING3_ERR_INO__

#endif
	0xFFFF, "\0"
};
#endif
;

#endif

#ifdef __cplusplus
};
#endif

#endif
