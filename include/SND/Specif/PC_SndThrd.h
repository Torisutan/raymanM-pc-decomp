#ifndef SND_SPECIF_PC_SNDTHRD_H
#define SND_SPECIF_PC_SNDTHRD_H

void __stdcall SND_fn_vInitThreadSnd(void);

void __stdcall SND_fn_vDesInitThreadSnd(void);

void __stdcall SND_fn_vMouchardThreadsnd(char *szFile, long lLine);

void __stdcall SND_PC_fn_vMouchardErrorDisplay(char *szFile, long lLine);

void __stdcall SND_fn_vEnterCriticalSectionThreadSnd_(void);

int  __stdcall SND_fn_bTryToEnterCriticalSectionThreadSnd(void);

int  __stdcall SND_fn_bEnterCriticalSectionForDriverThreadSnd(void);

void __stdcall SND_fn_vQuitCriticalSectionThreadSnd(void);

void __stdcall SND_fn_vWaitForValueThreadSnd(unsigned long *p_ulValue,
                                             unsigned long ulExpected);

void __cdecl   SND_PC_fn_vInitErrorDisplayCs(void);

void __cdecl   SND_PC_fn_vDesInitErrorDisplayCs(void);

void __stdcall SND_fn_vEnterCriticalSectionForErrorDisplay(void);

void __stdcall SND_fn_vQuitCriticalSectionForErrorDisplay(void);

#endif
