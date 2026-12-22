#ifndef MATERPLANEH
#define MATERPLANEH

#include "MTH/MTH3D.h"

#define GLI_C_l2DPlaneIsEnable 1
#define GLI_C_lWaterPlaneHorizonIsNotInScreen 2
#define GLI_C_lWaterPlaneDoItForAll 4
#define GLI_C_lWaterPlaneCameraIsInWater 8
#define GLI_C_lWaterPlaneNoRefraction 16
#define GLI_C_lWaterPlaneNoSinusMoves 32
#define GLI_C_lWaterPlaneNoFog 64

extern void GLI_vInitWaterplaneModule();
extern void GLI_vSetWaterplaneOn();
extern void GLI_vSetWaterplaneOff();
extern void GLI_vSetWaterplane(struct GLD_tdstViewportAttributes_ *p_stVpt,MTH3D_tdstVector *p_stNormale,MTH_tdxReal xDistance);
extern void GLI_vWaterplaneDisable2DSinus();

extern void GLI_vFogWaterPlaneEffect(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobalsParrameters,long xStart,long xNumber);

extern void __cdecl GLI_DoSinusEffetOnRLI(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals,
                                          long lFirstVertex, long lNbVertices);

#define C_SinusEffect_cAffectSecondViewPort	1
#define C_SinusEffect_cUseZFactor			2

extern char g_cSinusEffectState;
extern char g_cSinusEffectFlag;
extern char GLI_fn_SinusEffect_cIsSecondViewportAffected( void );
extern void GLI_fn_SinusEffect_vSetFlag( char _cFlag );
extern char GLI_fn_SinusEffect_vGetFlag( void );
extern void GLI_fn_SinusEffect_vSetState( char _cState );
extern char GLI_fn_SinusEffect_vGetState( void );
extern void GLI_fn_SinusEffect_vSetFreq( long _lXFreq, long _lYFreq, long _lZFreq );
extern void GLI_fn_SinusEffect_vSetAmplitude( MTH3D_tdstVector *_p_stAmpVector );

extern void GLI_vSetSinusEffectOnRLIAmp ( MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue ) ;
extern void GLI_vSetSinusEffectOnRLIBase ( MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue ) ;
extern void GLI_vSetSinEffetBase (MTH_tdxReal xBase) ;
extern void GLI_vSaveSinusContext ( void ) ;
extern void GLI_vRestoreSinusContext ( void ) ;

void GLI_vUpdateEffectData( unsigned long _ulDeltaT );

void __cdecl GLI_vSinusEffetOn3DVertex(float *p_xPoint);

#endif
