#pragma once

#ifdef WIN32
#include <windows.h>
#endif

#ifndef SND_CALL
#if !defined(GAMECONSOLE) || defined(WIN95) || defined(WIN32)
#define SND_CALL WINAPI
#else
#define SND_CALL
#endif
#endif

#include "SND/sndtype.h"

#ifndef abss
#include <stdlib.h>
#define abss(a) abs(a)
#endif

#include "SND/sound3D.h"

void __cdecl SND_fn_vPauseAllSnd(void);
void __cdecl SND_fn_vResumeAllSnd(void);
void __cdecl SND_fn_vReleaseDriverSnd(void);
void __cdecl SND_fn_vRestoreDriverSnd(void);

void __stdcall SND_fn_vReleaseDriverCD(void);
void SND_CALL SND_fn_vReleaseDriverMidi(void);
void SND_CALL SND_fn_vReleaseDriverSxd(void);
void __stdcall SND_fn_vRestoreDriverCD(void);
void SND_CALL SND_fn_vRestoreDriverMidi(void);
void SND_CALL SND_fn_vRestoreDriverSxd(void);

void SND_CALL SND_fn_vPauseSnd(long voie);
void SND_CALL SND_fn_vResumeSnd(long voie);
void __cdecl   SND_fn_vPauseTransitionSnd(long voice);
void __cdecl   SND_fn_vResumeTransitionSnd(long voice);

void SND_CALL SND_fn_vPauseTransitionSxd(long voice);
void SND_CALL SND_fn_vResumeTransitionSxd(long voice);
void SND_CALL SND_fn_vPauseTransitionMidi(long voice);
void SND_CALL SND_fn_vResumeTransitionMidi(long voice);

void SND_CALL SND_fn_vPauseSxd(long voice_sxd);
void SND_CALL SND_fn_vResumeSxd(long voice_sxd);
void SND_CALL SND_fn_vPauseMidi(long voice_sxd);
void SND_CALL SND_fn_vResumeMidi(long voice_sxd);
void __stdcall SND_fn_vPauseCD(long voice_sxd);
void __stdcall SND_fn_vResumeCD(long voice_sxd);

void SND_CALL SND_fn_vStopSxd(long voice_sxd);
void SND_CALL SND_fn_vStopMidi(long voice_sxd);
void __stdcall SND_fn_vStopCD(long voice_sxd);
int  SND_CALL SND_fn_bTestIsPlayingSxd(long voice_sxd);
int  SND_CALL SND_fn_bTestIsPlayingMidi(long voice_sxd);
int  __stdcall SND_fn_bTestIsPlayingCD(long voice_sxd);

struct SoundParam_;
int  SND_CALL SND_fn_bSetParamSxd (long voice_sxd, struct SoundParam_ *par);
int  SND_CALL SND_fn_bSetParamMidi(long voice_sxd, struct SoundParam_ *par);
int  __stdcall SND_fn_bSetParamCD  (long voice_sxd, struct SoundParam_ *par);
long SND_CALL SND_fn_rGetPosSxd   (long voice_sxd);
long SND_CALL SND_fn_rGetPosMidi  (long voice_sxd);
long __stdcall SND_fn_rGetPosCD    (long voice_sxd);

void SND_CALL SND_fn_vPauseSwitch(long voice);
void SND_CALL SND_fn_vResumeSwitch(long voice);
void SND_CALL SND_fn_vPauseRandom(long voice);
void SND_CALL SND_fn_vResumeRandom(long voice);
void SND_CALL SND_fn_vPauseTheme(long canal);
void SND_CALL SND_fn_vResumeTheme(long canal);

void SND_CALL SND_fn_vPauseSeq(long voice);
void SND_CALL SND_fn_vResumeSeq(long voice);

struct SoundParam_;
int  SND_CALL SND_fn_bSetParamSnd(long voie, struct SoundParam_ *par);
int  __cdecl   SND_fn_bTestIsPlayingSnd(long voie);
void SND_CALL SND_fn_vStopSnd(long voie);
long SND_CALL SND_fn_rGetPosSnd(long voie);
void __cdecl   desassocie_snd(long voice);
void __cdecl   invalidate_ptrvalid_snd(long voice);

void SND_CALL SND_fn_vStopSwitch(long voice);
int  SND_CALL SND_fn_bTestIsPlayingSwitch(long voice);
long SND_CALL SND_fn_rGetPosSwitch(long voice);
void SND_CALL SND_fn_vStopRandom(long voice);
int  SND_CALL SND_fn_bTestIsPlayingRandom(long voice);
long SND_CALL SND_fn_rGetPosRandom(long voice);

int  SND_CALL SND_fn_bTestIsPlayingTheme(long canal);

struct SoundParam_;
int  SND_CALL SND_fn_bSetParamSwitch(long voice, struct SoundParam_ *par);

void __cdecl SND_fn_vCopySoundParam(struct SoundParam_ *pDest,
                                    struct SoundParam_ *pSrc);

long __cdecl fn_lGetVolumeForType(long type);
long __cdecl fn_lGetVolumeForObject(long indice, long type);
void __cdecl set_SwitchParam(long indice, long type,
                             struct SoundParam_ *pstSoundParam);

long __cdecl SND_pc_fn_lCallTypeSubTableSlot6(long objectid, long lTypeSwitch, long objecttype);

void __cdecl SND_fn_vSetMicroParamSnd(long sndId, MicroParam *par);

void __cdecl get_param_objet2(long indice,long type,SND_tduRefEvt evt,struct SoundParam_* param,SndReal deTune,struct SoundParam_* pstPreFilledParam);

void __cdecl fill_pre_filled_param(long key,long indice,long type,struct SoundParam_* pstPreFilledParam);

void __cdecl get_param_objet(long key,long indice,long type,SND_tduRefEvt evt,struct SoundParam_* param,SndReal deTune);

SndVector __cdecl SND_pc_fn_stAddAxisCombinationToBase(SndVector stBase, SndVector stCoef,
    SndVector stAxisX, SndVector stAxisY, SndVector stAxisZ);
void __cdecl get_RollOff(long indice, long type,
                         struct SoundParam_ *pstSoundParam);
void __cdecl GetMicroParam(long id,MicroParam *par);

#include "SND/sndreal.h"
unsigned char SND_CALL SND_fn_ucDistanceToVolume(SndReal dist);
SndReal SND_CALL SND_fn_rDopplerPitch(SndVector *src_pos,SndVector *src_vit,SndVector *mic_pos,SndVector *mic_vit);
SndReal SND_CALL SND_fn_rPseudoNormeVectorSnd(SndVector *v);
SndReal SND_CALL SND_fn_rScalaireVectorSnd(SndVector *v1,SndVector *v2);

SndReal SND_CALL SND_fn_rPseudoScalaireNormeVectorSnd(SndVector *v1,SndVector *v2);
void SND_CALL SND_fn_vGetDefaultRollOff(RollOffParam *rolloff);
unsigned char SND_CALL SND_fn_ucDistanceToVolumeEx(SndReal dist,RollOffParam* rolloff);
void SND_CALL SND_fn_vSetDopplerFactor(SndReal factor);
unsigned char SND_CALL SND_fn_ucPositionToPan(SndVector *src, SndVector *mic,
                                               SndVector *mic_nor, SndVector *mic_tan);
unsigned char SND_CALL SND_fn_ucPositionToDolby(SndVector *src, SndVector *mic,
                                                 SndVector *mic_nor);

long __cdecl SND_fn_lSendRequestChannelSound(long lPcExtra,long indice,long type,SND_tduRefEvt evt,long prio,void *proc);

void __cdecl stop_un_son_objet(long indice,long type,SND_tduRefEvt evt);
void __cdecl stop_all_son_objet(long indice, long type);

SndReal __cdecl fn_rGetDeTune(SND_tduRefEvt evt);
void __cdecl SND_fn_vSetEffectSnd(int iIdEffect);

void __cdecl fnSetLastEventForSoundObjectType(long type, struct _SND_tdstBlockEvent *evt);
void __cdecl fn_vChangeVolumeForType(long type, long lNewVolume);
int  SND_CALL SND_fn_iGetNumberOfBanks(void);

void __cdecl fn_vResetVolumeForObject(long indice, long type);
void __cdecl fn_vChangeVolumeForObject(long indice, long type, long lNewVolume);

void __cdecl SND_fn_vSetRollOffFunctionForTypeSound(long type,td_pfn_bRetRollOffFactor fct);

void __cdecl SND_fn_vSetInfoForTypeSound(long type,td_pfn_vCopyString fct);

void __cdecl SND_fn_vGetInfoForObjectSound(long id, long type, char *str, long size_ptr);

void __cdecl SND_PrintUsedStaticMemory(void);

void __cdecl SND_fn_vSetRetMicroSound(tdstAllRetMicroSound *ptrfct);
void __cdecl fn_vUpdateTypeObjectSoundInfos(tdstAllRetObjectSound *ptrfct,
                                            tdstAllRetObjectSound *new_ptrfct);

void __stdcall SND_fn_vInitThreadSnd(void);
void __stdcall SND_fn_vDesInitThreadSnd(void);
void __stdcall SND_fn_vMouchardThreadsnd(char *szFile, long lLine);
void __stdcall SND_pc_fn_vMouchardErrorDisplay(char *szFile, long lLine);
void __stdcall SND_fn_vEnterCriticalSectionThreadSnd_(void);
int  __stdcall SND_fn_bTryToEnterCriticalSectionThreadSnd(void);
int  __stdcall SND_fn_bEnterCriticalSectionForDriverThreadSnd(void);
void __stdcall SND_fn_vQuitCriticalSectionThreadSnd(void);
void __stdcall SND_fn_vWaitForValueThreadSnd(unsigned long *p_ulValue,
                                             unsigned long ulExpected);
void __cdecl   SND_pc_fn_vInitErrorDisplayCs(void);
void __cdecl   SND_pc_fn_vDesInitErrorDisplayCs(void);
void __stdcall SND_fn_vEnterCriticalSectionForErrorDisplay(void);
void __stdcall SND_fn_vQuitCriticalSectionForErrorDisplay(void);

SndBool __stdcall SND_pc_fn_bNop0(void);
#ifdef WIN32
void __cdecl SND_pc_fn_vLoadCanFreeDataMPEG(HMODULE hModule);
void __cdecl SND_pc_fn_vLoadSxdProcs(HMODULE hModule);
void __cdecl SND_pc_fn_vLoadRecordProcs(HMODULE hModule);
void __cdecl SND_pc_fn_vLoadMidiCdProcs(HMODULE hModule);
void __cdecl SND_pc_fn_vLoadDbgProcs(HMODULE hModule);
void __cdecl SND_pc_fn_vLoadCanFreeDataADPCM(HMODULE hModule);
#endif
void __cdecl SND_pc_fn_vLoadSxdDistances(RollOffParam *p_stRollOff);
void __cdecl SND_pc_fn_vLoadDriversFromIni(long *plAppInfo);

void __cdecl   SND_fn_vCheckMemory(void);

void SND_fn_vUpdateLastError(unsigned long ulChannelId, unsigned short uwErrNum,
                             long lDebugData, unsigned char ucOpenInfoWindow,
                             unsigned char ucStopForDebug, char *message);
