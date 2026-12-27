#ifndef __MATRIXPR_H__
#define __MATRIXPR_H__

#ifdef  __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"
#include <string.h>
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH4D.h"

#ifdef POS_GLOBALS
 #define __POS_EXTERN extern
#else
 #define __POS_EXTERN
#endif

#ifndef M_CheckPointer
#define M_CheckPointer(a)
#endif

#define POS_C_ulInvalidHandle 0xcdcdcdcd

static __inline
ACP_tdxBool POS_M_xIsIdentity (POS_tdxHandleToPosition _hPosition)
{
	return (ACP_tdxBool)((_hPosition->eType == MAT_eTransform_Identity) ? TRUE : FALSE);
}

static __inline
ACP_tdxBool POS_fn_ulIsNotScaledMatrix(POS_tdxHandleToPosition _hPosition)
{

	return (ACP_tdxBool)((_hPosition->eType <= MAT_eTransform_Translation || _hPosition->eType == MAT_eTransform_Rotation) ? TRUE : FALSE);
}

extern CPA_EXPORT void POS_fn_vFirstInit();
extern CPA_EXPORT void POS_fn_vInitPos();
extern CPA_EXPORT void POS_fn_vInitPosMemory(unsigned long _ulMemorySize);

#define POS_M_GameFree		GEO_M_CPAFree

#define USE_POS_MACROS
#ifdef USE_POS_MACROS
static __inline
void
POS_fn_vGetTransformMatrixCol0 (POS_tdxHandleToPosition _hMatrix ,
								MTH3D_tdstVector *_p_Vec)
{
	_p_Vec->xX = _hMatrix->stTransformMatrix.stCol_0.xX;
	_p_Vec->xY = _hMatrix->stTransformMatrix.stCol_0.xY;
	_p_Vec->xZ = _hMatrix->stTransformMatrix.stCol_0.xZ;
}

static __inline void
POS_fn_vGetTransformMatrixCol1 (POS_tdxHandleToPosition _hMatrix ,
								MTH3D_tdstVector *_p_Vec)
{
	_p_Vec->xX = _hMatrix->stTransformMatrix.stCol_1.xX;
	_p_Vec->xY = _hMatrix->stTransformMatrix.stCol_1.xY;
	_p_Vec->xZ = _hMatrix->stTransformMatrix.stCol_1.xZ;
}

static __inline void
POS_fn_vGetTransformMatrixCol2 (POS_tdxHandleToPosition _hMatrix ,
								MTH3D_tdstVector *_p_Vec)
{
	_p_Vec->xX = _hMatrix->stTransformMatrix.stCol_2.xX;
	_p_Vec->xY = _hMatrix->stTransformMatrix.stCol_2.xY;
	_p_Vec->xZ = _hMatrix->stTransformMatrix.stCol_2.xZ;
}

static __inline MTH3D_tdstVector *POS_fn_vGetTranslationVectorReadOnly(POS_tdxHandleToPosition _hMatrix)
{
	return (MTH3D_tdstVector *)&_hMatrix->stTransformMatrix.stCol_3;
}

#endif

static __inline
void POS_fn_vCopyMatrix (POS_tdxHandleToPosition _hDst, POS_tdxHandleToPosition _hSrc)
{
	M_CheckPointer(_hDst);
	M_CheckPointer(_hSrc);
	memcpy (_hDst , _hSrc , sizeof (POS_tdstCompletePosition));
}

static __inline
ACP_tdxBool POS_M_b_lIsValid(POS_tdxHandleToPosition _hPosition)
{
	return (ACP_tdxBool)((_hPosition)!=(POS_tdxHandleToPosition)POS_C_ulInvalidHandle);
}

static __inline
unsigned long POS_fn_ulGetType(POS_tdxHandleToPosition _hMatrix)
{
	return (_hMatrix -> eType);
}

extern CPA_EXPORT void POS_fn_vSetMatrixToIdentityConst(POS_tdxHandleToPosition *_p_hMatrix);

extern CPA_EXPORT ACP_tdxBool POS_fn_vIsMatrixIdentityConst(POS_tdxHandleToPosition _hMatrix);

extern CPA_EXPORT POS_tdxHandleToPosition POS_fn_hGetMatrixIdentityConst();

extern CPA_EXPORT void POS_fn_vResetScaleMatrix ( POS_tdxHandleToPosition _hMatrix );

extern CPA_EXPORT void POS_fn_vSetIdentityMatrix ( POS_tdxHandleToPosition _hMatrix );

extern CPA_EXPORT void
POS_fn_vMulMatrixVertex ( MTH3D_tdstVector *_p_stDest ,
                       POS_tdxHandleToPosition _hMatrix ,
                       MTH3D_tdstVector *_p_stSource ) ;

#define POS_M_vFastMulMatrixVertex( p_stDest, hMatrix, p_stSource) \
	MTH3D_M_vTransformVectorWithoutBuffer(p_stDest,&((hMatrix)->stTransformMatrixPriv),p_stSource, &((hMatrix)->stTranslationVectorPriv))

extern CPA_EXPORT void POS_fn_vMulMatrixVector ( MTH3D_tdstVector *_p_stDest ,
												 POS_tdxHandleToPosition _hMatrix ,
												 MTH3D_tdstVector *_p_stSource );

extern CPA_EXPORT void POS_fn_vRotateVector ( MTH3D_tdstVector *_p_stDest ,
											  POS_tdxHandleToPosition _hMatrix ,
											  MTH3D_tdstVector *_p_stSource );

extern CPA_EXPORT void POS_fn_vMulInvMatrixMatrix ( POS_tdxHandleToPosition _hDest ,
													POS_tdxHandleToPosition _hA ,
													POS_tdxHandleToPosition _hB );

extern CPA_EXPORT void
POS_fn_vInvertIsoMatrix ( POS_tdxHandleToPosition _hDest ,
                       POS_tdxHandleToPosition _hSource ) ;

extern CPA_EXPORT void
POS_fn_vInvertMatrix ( POS_tdxHandleToPosition _hDest ,
				   POS_tdxHandleToPosition _hSource );

extern CPA_EXPORT void
POS_fn_vNormalizeMatrix ( POS_tdxHandleToPosition _hMatrix ) ;

extern CPA_EXPORT void
POS_fn_vMulMatrixMatrix ( POS_tdxHandleToPosition _hDest ,
                       POS_tdxHandleToPosition _hA ,
                       POS_tdxHandleToPosition _hB ) ;

#define MAT_M_bTransformHasScale(_hTransform)	((_hTransform)->eType == MAT_eTransform_Scale || (_hTransform)->eType == MAT_eTransform_Zoom || (_hTransform)->eType == MAT_eTransform_RotationScale || (_hTransform)->eType == MAT_eTransform_RotationZoom || (_hTransform)->eType == MAT_eTransform_ComplexRotationScale)
#define POS_fn_ulIsIdentityMatrix(_hMatrix)		((_hMatrix)->eType == MAT_eTransform_Identity)

extern CPA_EXPORT void POS_fn_vRotatePositionAroundAxis(POS_tdxHandleToPosition _hPos,
														MTH3D_tdstVector* _p_stAxisVector,
														MTH_tdxReal _xAngle);

extern CPA_EXPORT void POS_fn_vRotatePositionAroundAxisNoTranslation(POS_tdxHandleToPosition _hPos,
									  MTH3D_tdstVector* _p_stAxisVector,
									  MTH_tdxReal _xAngle);

extern CPA_EXPORT void POS_fn_vRotateX(POS_tdxHandleToPosition hMatrix, MTH_tdxReal xXAngle);

extern CPA_EXPORT void POS_fn_vRotateY(POS_tdxHandleToPosition hMatrix,MTH_tdxReal xYAngle);

extern CPA_EXPORT void POS_fn_vRotateZ(POS_tdxHandleToPosition hMatrix,MTH_tdxReal xZAngle);

extern CPA_EXPORT void POS_fn_vAddZRotation(POS_tdxHandleToPosition hMatrix, MTH_tdxReal xZAngle);

extern CPA_EXPORT void
POS_fn_vSetRotationMatrix ( POS_tdxHandleToPosition _hMatrix ,
							MTH3D_tdstVector *_p_stI ,
							MTH3D_tdstVector *_p_stJ ,
							MTH3D_tdstVector *_p_stK );

extern CPA_EXPORT void
POS_fn_vGetRotationMatrixCol2(POS_tdxHandleToPosition _hMatrix,
							  MTH3D_tdstVector *_p_stCol2);

extern CPA_EXPORT void
POS_fn_vGetRotationMatrix ( POS_tdxHandleToPosition _hMatrix ,
                         MTH3D_tdstVector *_p_stI ,
                         MTH3D_tdstVector *_p_stJ ,
                         MTH3D_tdstVector *_p_stK );

extern CPA_EXPORT void
POS_fn_vGetRotationVector ( POS_tdxHandleToPosition _hMatrix ,
                         MTH3D_tdstVector **_p_p_stI ,
                         MTH3D_tdstVector **_p_p_stJ ,
                         MTH3D_tdstVector **_p_p_stK );

extern CPA_EXPORT MTH_tdxReal
POS_fn_xGetXScale( 	POS_tdxHandleToPosition _hMatrix );

extern CPA_EXPORT MTH_tdxReal
POS_fn_xGetYScale( 	POS_tdxHandleToPosition _hMatrix );

extern CPA_EXPORT MTH_tdxReal
POS_fn_xGetZScale( 	POS_tdxHandleToPosition _hMatrix );

extern CPA_EXPORT void
POS_fn_vSetScaleMatrix ( POS_tdxHandleToPosition _hMatrix ,
                      MTH3D_tdstVector *_p_stI ,
                      MTH3D_tdstVector *_p_stJ ,
                      MTH3D_tdstVector *_p_stK );

extern CPA_EXPORT void
POS_fn_vGetScaleMatrix ( POS_tdxHandleToPosition _hMatrix ,
                      MTH3D_tdstVector *_p_stI ,
                      MTH3D_tdstVector *_p_stJ ,
                      MTH3D_tdstVector *_p_stK );

extern CPA_EXPORT void
POS_fn_vSetZoomMatrix( POS_tdxHandleToPosition _hMatrix , MTH_tdxReal _xZoom);

extern CPA_EXPORT void
POS_fn_vGetTransformMatrix ( POS_tdxHandleToPosition _hMatrix ,
								MTH3D_tdstVector *_p_stI ,
								MTH3D_tdstVector *_p_stJ ,
								MTH3D_tdstVector *_p_stK );

extern CPA_EXPORT void
POS_fn_vSetTransformMatrix ( POS_tdxHandleToPosition _hMatrix ,
							 MTH3D_tdstVector *_p_stI ,
							 MTH3D_tdstVector *_p_stJ ,
							 MTH3D_tdstVector *_p_stK );

static __inline
void POS_fn_vSetTranslationVectorInlined( POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_stTrs )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector((MTH3D_tdstVector *)&_hMatrix->stTransformMatrix.stCol_3, _p_stTrs);
	_hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

static __inline
void POS_fn_vSetXTranslationInlined( POS_tdxHandleToPosition _hMatrix, MTH_tdxReal _xX )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	_hMatrix->stTransformMatrix.stCol_3.xX = _xX;
}

static __inline
void POS_fn_vSetYTranslationInlined( POS_tdxHandleToPosition _hMatrix, MTH_tdxReal _xY )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	_hMatrix->stTransformMatrix.stCol_3.xY = _xY;
}

static __inline
void POS_fn_vSetZTranslationInlined( POS_tdxHandleToPosition _hMatrix, MTH_tdxReal _xZ )
{
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	_hMatrix->stTransformMatrix.stCol_3.xZ = _xZ;
}

static __inline
MTH3D_tdstVector *POS_fn_p_stGetTranslationVector( POS_tdxHandleToPosition _hMatrix )
{
	return (MTH3D_tdstVector *)&_hMatrix->stTransformMatrix.stCol_3;
}

static __inline
void POS_fn_vGetTranslationVector( POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_stTrs )
{
	MTH3D_tdstVector *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

static __inline
void POS_fn_vSetTranslationVector( POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_stTrs )
{
	MTH4D_tdstVector *p_stColumn = (MTH4D_tdstVector *)POS_fn_p_stGetTranslationVector( _hMatrix );
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH4D_fn_vCopy3DTo4DVector( p_stColumn, _p_stTrs );
}

extern void MAT_fn_vSetIdentity(MAT_tdstTransformation *_hTransform);
extern void MAT_fn_vInvert(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hSource);
extern void MAT_fn_vCompose(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hA, MAT_tdstTransformation *_hB);
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *_p_stDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stSource);
extern void MAT_fn_vApplyOnVector(MTH3D_tdstVector *_p_stDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stSource);
extern void MAT_fn_vRotateVector(MTH3D_tdstVector *_p_stDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stSource);
extern void MAT_fn_vRotateAroundAxis(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stAxis, float _xAngle);
extern void MAT_fn_vSetScale(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stScale);
extern void MAT_fn_vScale(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stScale);
extern void MAT_fn_vNormalize(MAT_tdstTransformation *_hTransform);
extern void MAT_fn_vTranslate(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stTranslation);
extern void MAT_fn_vSetRotationVectors(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stVecI, MTH3D_tdstVector *_p_stVecJ, MTH3D_tdstVector *_p_stVecK);
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stVecI, MTH3D_tdstVector *_p_stVecJ, MTH3D_tdstVector *_p_stVecK);
extern void MAT_fn_vGetRotationVectorBaseI(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stVecI);
extern void MAT_fn_vGetRotationVectorBaseJ(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stVecJ);
extern void MAT_fn_vGetRotationVectorBaseK(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stVecK);

extern CPA_EXPORT MTH_tdxReal MAT_fn_xGetMaxScale(MAT_tdstTransformation *_hTransform);

extern CPA_EXPORT void
POS_fn_vUpdateMatrixType(POS_tdxHandleToPosition _hMatrix);

extern CPA_EXPORT void POS_fn_vPrintUsedStaticMemory();

extern CPA_EXPORT void POS_fn_vQuatToMat(MTH3D_tdstMatrix* _p_stMatrix, MTH_tdxReal _xX,
										 MTH_tdxReal _xY,
										 MTH_tdxReal _xZ,
										 MTH_tdxReal _xW);

extern CPA_EXPORT ACP_tdxBool POS_M_xTransformIsIdentity (POS_tdxHandleToPosition _hPosition);

extern CPA_EXPORT void POS_fn_vGetTransposedRotationMatrix(POS_tdxHandleToPosition _hPosition, MTH3D_tdstMatrix *pMatrix);

extern CPA_EXPORT void POS_fn_vForcedRotation(POS_tdxHandleToPosition _hPosition ,MTH3D_tdstMatrix *pRotation);

#define POS_fn_vHalfRotation(p_stDest)
#define POS_fn_vInterpolatePosition(_hDest,_hPrevPos,_hNextPos)
#define POS_fn_vSavePosition(_hPos,_p_xFile,_xMode)
#define POS_fn_vLoadRestOfPosition(_p_xFile, _hPos, _uwType)
#define POS_fn_vLoadRestOfPositionFromBuffer(_p_cBuffer, _hPos, _uwType)

#ifdef  __cplusplus
}
#endif

#endif
