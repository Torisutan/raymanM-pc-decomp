


















#pragma once




#ifdef WIN32
#include <windows.h>
#endif
#include <stdlib.h>

#if defined(U64) || defined(NITRO)
#include "cpa_std.h"
#include "ERM/PrivErm.h"
#endif



#define __MULTI_THREAD_ERROR_MANAGEMENT__


#define C_szErmVersion  "ERM V5.1.0"
#define C_szErmFullName "Error Manager"
#define C_szErmDate     "SEP 06 1997"




#define C_uwErmNoErr                (0)

#define C_ucNbOfMaxModule           (255)

#define C_ucSizeOfErrTxt            (512)

#define C_ucSizeOfModuleInformation (200)

#define C_ucErmNbOfErrorChannel     (3)

#define C_ucErmOpenInfoWindow       (0xFF)

#define C_ucErmNoOpenInfoWindow     (0)

#define C_lErmNoDebugData           (0xFFFFFFFF)

#define C_ucNeverStopForDebug       (0)
#define C_ucAllowStopForDebug       (0xFF)

#define C_ucErmDefaultChannel       (0)

#define C_ucModuleNotInitialized    (0xff)

#define C_szErrorLogFileName        "Error.log"

#define C_ucErmVersionAccessId      0
#define C_ucErmFullNameAccessId     1
#define C_ucErmDateAccessId         2


#define WM_MESSAGEBOX               WM_USER
#define C_uiWinCm_RequestMessageBox 0x0024
#define C_hNoWindowTreatment        0

#ifdef __ERROR_STRINGS__

typedef enum e_uwErmErrNumber_ {
    E_uwErmFatalErr,
    E_uwErmTooManyModulesErr,
    E_uwErmStringErrTooLittle,
    E_uwErmStartOfWarning,
    E_uwErm_M_InitErrMsgCallAgain,
    E_uwErmErrNumber
} e_uwErmErrNumber;

typedef struct tdstErrorMsg_ {
    unsigned short uwErrorId;
    char *szErrorText;
} tdstErrorMsg;
#endif



typedef struct tdstMsgBox_ {
    char        *szText;
    char        *szTitle;
    unsigned int uiStyle;
    int          iResult;
} tdstMsgBox;






typedef struct tdstLastErrorInfo_{
        unsigned short uwLastErr;
        unsigned char ucLastFailedModuleId;
        #ifdef __DEBUG_ERROR__
        long lDebugData;
        #endif
        #ifdef __MULTI_THREAD_ERROR_MANAGEMENT__
        unsigned long ulChannelId;
        #endif
        #ifdef __ERROR_STRINGS__

        char * szLastErrFileName;

        unsigned short uwLastErrLineNumber;
        #endif
}tdstLastErrorInfo;





extern unsigned char g_ucErmNbOfModule;




extern tdstLastErrorInfo g_stErmTheLastErrorInfo[C_ucErmNbOfErrorChannel];



extern unsigned char g_ucErmModuleId  ;







#define Erm_M_AffectUlChannelId(A, B)       ((A) = (B))

#define Erm_M_p_stFindstMyLastErrorInfo(ulChannelId) \
    Erm_fn_p_stFindstMyLastErrorInfo(ulChannelId)


#define Erm_M_DebugAffect(A, B)
#define DebugIf(cond, action)


#define Erm_M_PrintSeparationBegin()
#define Erm_M_PrintSeparationEnd()
#define Erm_M_szGetLastErrorString(A)       ""
#define Erm_M_GetModuleInformation(szModuleFullName, ucModuleId) \
    *((char *)(szModuleFullName)) = '\0'
#define Erm_M_CheckLenOfTxt(szTxt)




#define Erm_M_AffectLastErrorInfo(stMyLastErrorInfo, ModuleName, uwErrNum, \
                                  ulMyChannelId, lMyDebugData, ucModuleId, \
                                  p_cFileName, uwLineNumber) \
{ \
    (stMyLastErrorInfo).uwLastErr = (uwErrNum); \
    (stMyLastErrorInfo).ucLastFailedModuleId = (ucModuleId); \
    Erm_M_DebugAffect((stMyLastErrorInfo).lDebugData, (long)(lMyDebugData)); \
    Erm_M_AffectUlChannelId((stMyLastErrorInfo).ulChannelId, (ulMyChannelId)); \
}





#define Erm_M_Error_Exit() \
{ \
    Erm_M_AnErrorWasRaised(); \
    if (p_fn_ExitAppliCallBack) \
        p_fn_ExitAppliCallBack(); \
    exit(-1); \
}


#ifdef __ERROR_STRINGS__
#define Erm_M_ClearLastError(ulMyChannelId) Erm_fn_ClearLastError(ulMyChannelId, __FILE__, __LINE__)
#else
#define Erm_M_ClearLastError(ulMyChannelId) \
    Erm_fn_ClearLastError(ulMyChannelId)
#endif




#ifdef __ERROR_STRINGS__
#define Erm_M_UpdateLastError(ModuleName, ulChannelId, uwErrNum, lDebugData, \
                              ucOpenInfoWindow, ucStopForDebug, szPersonalMsg) \
    Erm_fn_v_UpdateLastError((unsigned short)E_uw##ModuleName##StartOfWarning, \
                            (unsigned char)g_uc##ModuleName##ModuleId, \
                            (ulChannelId), (uwErrNum), (lDebugData), \
                            (ucOpenInfoWindow), (ucStopForDebug), (szPersonalMsg), __FILE__, __LINE__)
#else
#define Erm_M_UpdateLastError(ModuleName, ulChannelId, uwErrNum, lDebugData, \
                              ucOpenInfoWindow, ucStopForDebug, szPersonalMsg) \
    Erm_fn_v_UpdateLastError((unsigned short)E_uw##ModuleName##StartOfWarning, \
                            (unsigned char)g_uc##ModuleName##ModuleId, \
                            (ulChannelId), (uwErrNum), (lDebugData), \
                            (ucOpenInfoWindow), (ucStopForDebug), (szPersonalMsg))
#endif



#ifdef __ERROR_STRINGS__

#define Erm_M_InitErrMsg(ModuleAbreviation) \
{ \
if (g_uc##ModuleAbreviation##ModuleId == C_ucModuleNotInitialized) \
  g_uc##ModuleAbreviation##ModuleId = Erm_fn_ucInitErrMsg(g_a_sz##ModuleAbreviation##InformationModule, g_a_st##ModuleAbreviation##TabErr); \
else \
  Erm_M_UpdateLastError(Erm, C_ucErmDefaultChannel, E_uwErm_M_InitErrMsgCallAgain, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL); \
}
#else
#define Erm_M_InitErrMsg(ModuleAbreviation) \
{ \
    if (g_uc##ModuleAbreviation##ModuleId == C_ucModuleNotInitialized) \
        g_uc##ModuleAbreviation##ModuleId = Erm_fn_ucInitErrMsg(); \
}
#endif


#define Erm_M_ucGiveModuleId(ModuleName) (g_uc##ModuleName##ModuleId)


#define Erm_M_uwCheckError(ModuleName, ulChannelId) Erm_fn_uwCheckError(g_uc## ModuleName ##ModuleId, ulChannelId)




#ifdef __ERROR_STRINGS__
unsigned char Erm_fn_ucInitErrMsg(char **a_szModuleName, struct tdstErrorMsg_ *a_stTabErr);
#else
unsigned char Erm_fn_ucInitErrMsg(void);
#endif


unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId,
                                   unsigned long ulChannelId);


tdstLastErrorInfo *Erm_fn_p_stFindstMyLastErrorInfo(unsigned long ulChannelId);


#ifdef __ERROR_STRINGS__
void Erm_fn_ClearLastError(unsigned long ulChannelId, char *p_cFileName, unsigned short uwLineNumber);
#else
void Erm_fn_ClearLastError(unsigned long ulChannelId);
#endif


#ifdef __ERROR_STRINGS__
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId,
                             unsigned char  ucModuleId,
                             unsigned long  ulChannelId,
                             unsigned short uwErrNum,
                             long           lDebugData,
                             unsigned char  ucOpenInfoWindow,
                             unsigned char  ucStopForDebug,
                             char          *szPersonalMsg,
                             char          *p_cFileName,
                             unsigned short uwLineNumber);
#else
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId,
                             unsigned char  ucModuleId,
                             unsigned long  ulChannelId,
                             unsigned short uwErrNum,
                             long           lDebugData,
                             unsigned char  ucOpenInfoWindow,
                             unsigned char  ucStopForDebug,
                             char          *szPersonalMsg);
#endif


void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void));


void Erm_fn_v_PrintModuleList(void);


int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle);


void Erm_fn_vSetWndHdl4Request(HWND hWin);


void Erm_fn_v_PrintErrMsg(char *p_cTxt1, char *p_cTxt2);
void Erm_fn_v_PrintErrMsgWithPersonalMsg(char *p_cTxt1, char *p_cTxt2, char *p_cTxt3);
void Erm_fn_v_Printsz(char *szTxt);
void Erm_fn_v_ClearLogFile(void);
void Erm_fn_vPrintNameOfAllModules(char *szFileName);
