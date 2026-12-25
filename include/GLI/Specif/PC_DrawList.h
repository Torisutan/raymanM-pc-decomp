#ifndef __PC_DRAWLIST_H__
#define __PC_DRAWLIST_H__

#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"

#define GLI_C_lNbDrawElementsPerBlock	1024
#define GLI_C_lNbDrawMatricesPerBlock	256
#define GLI_C_lNbDrawStatesPerBlock	256

typedef struct GLI_tdstDrawMatrix_
{
	float a4_a4_f[4][4];
} GLI_tdstDrawMatrix;

typedef struct GLI_tdstDrawState_
{
	unsigned char ucNbLights;
	struct GLI_tdstLight_ *a8_p_stLight[8];
	unsigned long ulAmbientColor;
	float xGlobalAlpha;
	long lDrawModeMask;
} GLI_tdstDrawState;

typedef struct GLI_tdstDrawElement_
{
	long lType;
	struct IPO_tdstInstanciatedPhysicalObject_ *hIPO;
	void *p_vElement;
	struct GEO_tdstGeometricObject_ *p_stObj;
	GLI_tdstDrawMatrix *p_stMatrix;
	POS_tdstCompletePosition stMatrix;
	GLI_tdstDrawState *p_stState;
	tdstFogParams stFog;
	struct ISI_tdstColor_ *p_stRLI;
	long lCurrentDrawMask;
	long xSkinIndex;
	struct GLI_tdstMaterial_ *hSkinMaterial;
	struct GLI_tdstDrawElement_ *p_stNext;
	long lPriority;
} GLI_tdstDrawElement;

typedef struct GLI_tdstDrawElementBlock_
{
	GLI_tdstDrawElement a_stElement[GLI_C_lNbDrawElementsPerBlock];
	struct GLI_tdstDrawElementBlock_ *p_stNext;
} GLI_tdstDrawElementBlock;

typedef struct GLI_tdstDrawMatrixBlock_
{
	GLI_tdstDrawMatrix a_stMatrix[GLI_C_lNbDrawMatricesPerBlock];
	struct GLI_tdstDrawMatrixBlock_ *p_stNext;
} GLI_tdstDrawMatrixBlock;

typedef struct GLI_tdstDrawStateBlock_
{
	GLI_tdstDrawState a_stState[GLI_C_lNbDrawStatesPerBlock];
	struct GLI_tdstDrawStateBlock_ *p_stNext;
} GLI_tdstDrawStateBlock;

typedef struct GLI_tdstDrawElementList_
{
	GLI_tdstDrawElementBlock stFirstBlock;
	GLI_tdstDrawElementBlock *p_stCurrentBlock;
	GLI_tdstDrawElement *p_stCurrent;
	long lNbBlocks;
	long lCurrentBlock;
	long lNbInBlock;
} GLI_tdstDrawElementList;

typedef struct GLI_tdstDrawMatrixList_
{
	GLI_tdstDrawMatrixBlock stFirstBlock;
	GLI_tdstDrawMatrixBlock *p_stCurrentBlock;
	GLI_tdstDrawMatrix *p_stCurrent;
	long lNbBlocks;
	long lCurrentBlock;
	long lNbInBlock;
} GLI_tdstDrawMatrixList;

typedef struct GLI_tdstDrawStateList_
{
	GLI_tdstDrawStateBlock stFirstBlock;
	GLI_tdstDrawStateBlock *p_stCurrentBlock;
	GLI_tdstDrawState *p_stCurrent;
	long lNbBlocks;
	long lCurrentBlock;
	long lNbInBlock;
	long lFlags;
	unsigned long ulNbLightsEnabled;
} GLI_tdstDrawStateList;

typedef struct GLI_tdstDrawList_
{
	GLI_tdstDrawElementList stElements;
	GLI_tdstDrawMatrixList stMatrices;
	GLI_tdstDrawStateList stStates;
	GLI_tdstDrawElement *p_stFirstSorted;
} GLI_tdstDrawList;

#define GLI_DRAW_LIST ((GLI_tdstDrawList *)GLI_BIG_GLOBALS->pvUnknown_5A664)

typedef struct GLI_tdstDrawSprite_
{
    struct { unsigned long a5_ulUnknown[5]; struct GLI_tdstMaterial_ **p_hMaterial; } *p_stElement;
    unsigned long a10_ulUnknown[10];
} GLI_tdstDrawSprite;
typedef struct GLI_tdstDrawSpriteList_
{
    GLI_tdstDrawSprite *d_stSprite;
    short xNbSprites;
    unsigned long ulUnknown08;
    struct GEO_tdstGeometricObject_ *p_stObj;
} GLI_tdstDrawSpriteList;

typedef struct GLI_tdstDrawQuad_
{
    char cType;
    struct GLI_tdstMaterial_ *hMaterial;
    MTH3D_tdstVector stPosition;
    union
    {
        struct
        {
            float xSizeX;
            float xSizeY;
            MTH3D_tdstVector stAxisX;
            MTH3D_tdstVector stAxisZ;
        } stSize;
        MTH3D_tdstVector a3_stCorner[3];
    } u;
    unsigned long ulColor;
} GLI_tdstDrawQuad;

typedef struct GLI_tdstObjectVertex_
{
    MTH3D_tdstVector stPoint;
    MTH3D_tdstVector stNormal;
    ACP_tdst2DUVValues a_stUV[1];
} GLI_tdstObjectVertex;

typedef struct GLI_tdstSpriteVertex_
{
    MTH3D_tdstVector stPosition;
    unsigned long ulColor;
    float xU, xV;
} GLI_tdstSpriteVertex;

typedef struct GLI_tdstScreenVertex_
{
    float xX, xY, xZ, xRHW;
    unsigned long ulColor;
    float xU, xV;
} GLI_tdstScreenVertex;

#define GLI_M_ulColor(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | ((unsigned long)(long)(_R) & 0xFF)) << 8) | ((unsigned long)(long)(_G) & 0xFF)) << 8) | ((unsigned long)(long)(_B) & 0xFF)))
#define GLI_M_ulColorOfBytes(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | (unsigned char)(_R)) << 8) | (unsigned char)(_G)) << 8) | (unsigned char)(_B)))

#endif
