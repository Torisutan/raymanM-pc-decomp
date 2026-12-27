#ifndef A3X_MEM_H
#define A3X_MEM_H

#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include <stdio.h>
#include "MTH/MTH3D.h"
#include "POS.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"

enum
{	eStackA3dGENERAL,
	eStackVertexes,
	eStackQuaternions,
	eStackHierarchies,
	eStackNTTO,
	eStackOnlyFrames,
	eStackChannels,
	eStackFrames,
	eStackFramesKF,
	eStackKeyFrames,
	eStackEvents,
	eStackMorphData,

	eStackNbMax
};

#define	M_v_ResetOneStack( uwNumStack )												\
	tdstStacks[ (uwNumStack) ].ulPosAlloc=											\
		tdstStacks[ (uwNumStack) ].ulStackPos=										\
		tdstStacks[ (uwNumStack) ].ulResetPos

extern	tdstStackInfos				tdstStacks[];

extern	tdstA3dGENERAL *gp_stA3dGENERAL;
extern	MTH3D_tdstVector *gp_a3_xVectors;
extern	tdxSShortQuater4 *gp_a4_xQuaternions;
extern	tdstCouple *gp_stHierarchies;
extern	tdstNTTO *gp_stNTTO;
extern	tdstOnlyFrame *gp_stOnlyFrames;
extern	tdstChannel *gp_stChannels;
extern	unsigned short *gp_FramesNumOfNTTO;
extern	int *gp_FramesKFIndex;
extern	tdstKeyFrame *gp_stKeyFrames;
extern	tdstEvent *gp_stEvents;
extern	tdstMorphData *gp_stMorphData;
extern	tdstPLA_DeformationLink *gp_stDeformations;

extern	MTH3D_tdstMatrix			*p_stAngularSpeedMatrix;
extern	tdstPLA_Hierarchy			*p_stHierarchy;
extern	tdstElement3d				*p_stElement3d;
extern	POS_tdstCompletePosition	*p_stPosMatrix;

#if defined(U64) || defined(NITRO)
extern	tdstCuttedAnim				*p_stCuttedAnim;
#endif

#ifndef A3X_MEM_C

extern	unsigned long	fn_ul_GetStackAlloc(	unsigned short	_uwNumStack );
extern	unsigned long	fn_ul_GetStackPos(		unsigned short	_uwNumStack );
extern	void			fn_v_AllocateOnStack(	unsigned short	uwNumStack,
												unsigned short	uwWantedSize );
extern	unsigned long	fn_ul_AllocateOnStack(	unsigned short	_uwNumStack,
												unsigned short	_uwWantedSize );
extern	void			fn_v_DeAllocateOnStack(	unsigned short	_uwNumStack,
												unsigned short	_uwSize );

extern void fn_v_UnclearPreviousLoadedAnims( void );

extern void fn_v_ClearLoadedAnims(unsigned char ucClearAll);

extern void fn_v_InitInterpol( void );

extern void fn_vSetStackSize(unsigned short uwNumStack,unsigned long ulSize);

#ifndef RETAIL

extern void fn_vAnimStackLog(FILE * fLogFile);
#endif

#endif

#endif
