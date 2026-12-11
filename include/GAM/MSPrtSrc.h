#ifndef RAYMAN2_GAM_MSPRTSRC_H
#define RAYMAN2_GAM_MSPRTSRC_H

typedef struct tdstMSPrtSrc_ * MS_tdxHandleToMSPrtSrc;

void __cdecl fn_vMSPrtSrcSetGeneratorActivation(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, unsigned char ucActivation);
void __cdecl fn_p_stMSPrtSrcSetGenerator(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, void *p_stPrtGenerator);
void __cdecl fn_vMSPrtSrcSetGenerationModeNone(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
void __cdecl fn_vMSPrtSrcSetGenerationModeContinuous(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
void __cdecl fn_vMSPrtSrcSetGenerationModeCrenel(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, short xNb1, short xNb2);
void __cdecl fn_vMSPrtSrcSetGenerationModeProbability(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, float xProbability);
void __cdecl fn_vMSPrtSrcSetGenerationNumberConstant(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, short xNumber);
void __cdecl fn_vMSPrtSrcSetGenerationNumberProbabilist(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, short xMin, short xMax);
void __cdecl fn_vMSPrtSrcSetParticlesInfiniteLifeTime(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
void __cdecl fn_vMSPrtSrcSetParticlesConstantLifeTime(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, float xLifeTime);
void __cdecl fn_vMSPrtSrcSetParticlesProbabilistLifeTime(MS_tdxHandleToMSPrtSrc h_MSPrtSrc, float xMin, float xMax);

#include "cpa_expt.h"
#include "GAM/GAMHandl.h"

extern CPA_EXPORT GAM_tdxHandleToFootPathEffect fn_hMSPrtSrcGetFootPath(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);

void __cdecl GAM_PC_fn_vMSPrtSrcSetParticuleRate(float xRate);

#endif
