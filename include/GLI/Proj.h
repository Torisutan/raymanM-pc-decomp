#ifndef GLI_PROJ_H
#define GLI_PROJ_H
#include "GLI/Specif/PC_BigGlobals.h"

struct GLI_tdstAligned2DVector_;
struct GLI_tdstAligned3DVector_;
struct GLI_tdstCamera_;

extern void
GLI_xSerialProjectionNoTrans  (	struct GLI_tdstCamera_ *p_stCam ,
								long lNbOfVertex ,
								struct GLI_tdstAligned3DVector_ *p_stSource ,
								struct GLI_tdstAligned2DVector_ *p_stDest );

extern void
GLI_xSerialProjection ( struct GLI_tdstCamera_ *p_stCam ,
                        long lNbOfVertex ,
                        struct GLI_tdstAligned3DVector_  *p_stSource ,
                        struct GLI_tdstAligned2DVector_  *p_stDest ) ;

struct GLI_tdstInternalGlobalValuesFor3dEngine_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

#endif
