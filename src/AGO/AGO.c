#include <stdlib.h>
#include <math.h>

#include "AGO/AGO.h"
#include "GAM.h"
#include "GLI/u_Draw.h"
#include "GLI/Specif/PC_UDraw.h"
#include "GLI/Object.h"
#include "MTH/MTH3D.h"
#include "GLI/mater_st.h"
#include "AGO/AGO2.h"

#define AGO_MAX_NUMBER_OF_AGOS		150

#define AGO_TYPEMASK		0x000000FF
#define AGO_STILL			0x00000000
#define AGO_FALLING			0x00000001
#define AGO_SINUSING		0x00000002
#define AGO_MOVING			0x00000003
#define AGO_GEISER			0x00000004
#define AGO_FALLING_SLOW	0x00000005
#define AGO_ROTATING_SLOW	0x00000006
#define AGO_MOVINGSINXY		0x00000007
#define AGO_SPIRALE			0x00000008
#define AGO_MOVING_AND_SLOWING 0x00000009
#define AGO_GOINGTO			0x0000000A
#define AGO_MOVINGSINXYUP	0x0000000B
#define AGO_2DSPIRALE		0x0000000C
#define AGO_FASEGOINGTO		0x0000000E
#define AGO_FIREWORKS		0x0000000F
#define AGO_FALLING_MEGAFAST 0x00000010
#define AGO_FRAME			0x00000011
#define AGO_GOTO			0x00000012

#define AGO_GOTO_STEP		MTH_M_xLongToReal(9)

#define AGO_SCALEMASK			0x00000F00
#define AGO_SCALING_SLOW		0x00000100
#define AGO_SCALING_MID			0x00000200
#define AGO_SCALING_FAST		0x00000300
#define AGO_SCALING_FASTEST		0x00000400
#define AGO_UNSCALING_FAST		0x00000500
#define AGO_UNSCALING_SLOW		0x00000600
#define AGO_UNSCALING_FASTEST	0x00000700
#define AGO_SCALING_MEGASLOW	0x00000800
#define AGO_SCALING_MEGAFASTY	0x00000900
#define AGO_SCALING_XTOY		0x00000A00
#define AGO_SCALING_YTOX		0x00000B00
#define AGO_SCALING_YTOX2		0x00000D00
#define AGO_BIG_RANDOM_SCALE	0x00000E00
#define AGO_SMALL_RANDOM_SCALE	0x00000F00

#define AGO_SHADEMASK		0x0000F000
#define AGO_SHADE_SLOW		0x00001000
#define AGO_SHADE_MID 		0x00002000
#define AGO_SHADE_FAST		0x00003000
#define AGO_SHADE_FASTEST   0x00004000
#define AGO_SHADE_MEGAFAST  0x00005000
#define AGO_SHADE_TWOFRAMES	0x00006000
#define AGO_APPEAR			0x00007000
#define AGO_WAIT			0x00008000
#define AGO_RANDOM_SHADE	0x00009000
#define AGO_UNSHADE			0x0000A000

#define AGO_TIMELIMITED		0x00010000
#define AGO_ENDASPLOUF		0x00020000
#define AGO_ZLIMITED		0x00040000
#define AGO_ZELDA			0x00080000
#define AGO_MUSTDIE			0x01000000
#define AGO_FOLLOWZ			0x02000000
#define AGO_LOOPANIM		0x04000000
#define AGO_BASEDSCALE		0x08000000

#define AGO_GEOMETRY_TYPE_MASK	0xF0000000
#define AGO_XYPLAN				0x10000000
#define AGO_ORTHOPLAN			0x20000000
#define AGO_ORIENTEDXYPLAN		0x30000000
#define AGO_REMANANCE			0x40000000
#define AGO_REMANANCE2			0x50000000
#define AGO_REMANANCE3			0x60000000

#define AGO_G				MTH_M_xConstFloatToReal(9.81f)
#define AGO_G_SLOW			MTH_M_xConstFloatToReal(3.50f)

#define AGO_RAYMAN_PLOUF (AGO_STILL | AGO_XYPLAN | AGO_SCALING_FAST   |  AGO_SHADE_FAST)
#define AGO_RAYMAN_SMALL_PLOUF (AGO_STILL | AGO_XYPLAN | AGO_SCALING_SLOW |  AGO_SHADE_FAST)

#define AGO_RAYMAN_PLOUF_SKI (AGO_STILL | AGO_ORIENTEDXYPLAN | AGO_SCALING_SLOW |  AGO_SHADE_MEGAFAST)
#define AGO_NAISSANCE_OBUS (AGO_MOVING | AGO_SCALING_SLOW | AGO_SHADE_SLOW)
#define AGO_APPARITION_FUMEE (AGO_MOVING | AGO_SCALING_FAST | AGO_SHADE_FAST)

#define MAX_NUMBER_OF_ZELDA_AGOS	35

extern void GLI_vDraw2DSpriteWithPercent(	GLD_tdstViewportAttributes *p_stVpt,
						MTH_tdxReal XMin,
						MTH_tdxReal YMin,
						MTH_tdxReal XMax,
						MTH_tdxReal YMax,
						ACP_tdxHandleOfMaterial hMaterial );

extern char AGO_bPrevAGOWasExtraParam;

typedef struct AGO_Gauge_
{
	MTH_tdxReal Coords[4];
	void *EmptyMaterial;
	void *FullMaterial;
	MTH_tdxReal Position;
	long Transparency;
	unsigned char DestinationViewport;
} AGO_Gauge;

typedef struct AGO_Icone_
{
	MTH_tdxReal Coords[4];
	MTH_tdxReal fZ;
	void *Material;
	long Transparency;
	unsigned char DestinationViewport;
	MTH_tdxReal UVs[2][2];
} AGO_Icone;

#define MAX_ICONES 200
#define MAX_GAUGES 40

#define MAX_AGO_TRIANGLES	200

#define AGO_TRI_FADE 0x00002

typedef struct AGO_Triangles_
{
	float c[3][3];
	float uv[3][2];
	void *VisualMaterial;
	unsigned long DelayTime;
	unsigned long type;
	float fTransparency;
	unsigned long CreationTime;

} AGO_Triangles;

AGO_Gauge g_TheGauges[MAX_GAUGES];
AGO_Icone g_TheIcones[MAX_ICONES];

#include "AGO/AGO_pub.h"
tdst_JFFTXT g_JFFTXT[MAX_JFFTXT];

#define M_vSetZValueForSprites(Z) (GLI_g_fZValueForSprite = (Z))

#define FLOAT_RANGED_RANDOM(x, y) \
	((x) + ((((float)rand()) * ((y) - (x))) / (float)RAND_MAX))

#define AGO_PC_M_vCopyVector(VectDest, VectA) \
{ \
	MTH_tdxReal *pfDest = (MTH_tdxReal *)(VectDest); \
	MTH_tdxReal *pfSrc = (MTH_tdxReal *)(VectA); \
	*pfDest++ = *pfSrc++; \
	*pfDest++ = *pfSrc++; \
	*pfDest++ = *pfSrc++; \
}

#define SINUS(f)                  MTH_M_xSin(f)
#define COSINUS(f)                MTH_M_xCos(f)

unsigned long g_ulNumberOfAgos = 0;

AGO_Part g_AGO[AGO_MAX_NUMBER_OF_AGOS + 1];
int g_AGO_MustReinitStaticVars = 1;

int AGO_g_OddFrame = 0;

MTH_tdxReal g_AGO_AnimTimeScale;

MTH_tdxReal AGO_gExtraParameter1[3];
MTH_tdxReal AGO_gExtraParameter2[3];

float AGO_gExtraFloatParameter;

void *g_AGO_PloufMaterial = NULL;
void *AGO_gExtraMaterial = NULL;

unsigned char g_bUsingMapMondeAGOs = 0;

int g_AGO355_AlreadyCalled = 0;
MTH3D_tdstVector g_AGO355_OldPosition = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ZERO };

char g_bForceWhiteFog = 0;
char g_DoSmallPlouf = 0;

MTH_tdxReal g_ffFrameTime = MTH_C_ZERO;
MTH_tdxReal g_ffLastFrameTime = MTH_C_ZERO;
MTH_tdxReal g_fTimeDifference = MTH_C_ZERO;

int g_NumberOfZeldaAgos = 0;

MTH_tdxReal g_fNextPlouf = MTH_C_ZERO;

void *LogoMaterials[6 * 3];
MTH_tdxReal g_LogoTransparency = 0;
MTH_tdxReal g_LogoPosition[4];

void AddGauge(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *EmptyMat, void *FullMat);
void AddIcone(MTH_tdxReal *V1, MTH_tdxReal *V2, MTH_tdxReal Num, void *Mat);
void CreateType72AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType83AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType104AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                      void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType158AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                      void *hVisualMaterial, MTH_tdxReal parameter);
void AGO_vAddLogoPart(MTH_tdxReal parameter, void *hVisualMaterial);
void AGO_vActivateLogoDisplay(MTH3D_tdstVector *pPosition, MTH3D_tdstVector *pDirection, MTH_tdxReal parameter);

#include "GLD/GLD_Pub.h"

extern unsigned char g_GLI_ForcedAAAColor[3];
#include "GLI/Material.h"

void __cdecl InitGauges(void);
void __cdecl InitIcones(void);

AGO_Part *AGO_vCreatePart(unsigned long parm_ulType, MTH3D_tdstVector *pPosition, MTH3D_tdstVector *pDirection, MTH_tdxReal TimeLimit, MTH_tdxReal fScaleX, MTH_tdxReal fScaleY, void *pVisualMaterial);
void AGO_Define_OrthogonalVectors(MTH3D_tdstVector *p_stDirection,MTH3D_tdstVector *p_stV1,MTH3D_tdstVector *p_stV2);
void AGO_vDisplayPart(unsigned long ulPartNumber, GLD_tdstViewportAttributes *_p_stViewport);

void AGO_vTrianglesInit(void);

void AGO_vDisplayTriangles(GLD_tdstViewportAttributes *p_stVpt);

void AGO_vCreateTriangle(float c1[3], float c2[3], float c3[3], void *VisualMat,
			 float U1, float V1,
			 float U2, float V2,
			 float U3, float V3,
			 float DelayTime,
			 unsigned long Parameter);

void AGO_vDisplayLogo(GLD_tdstViewportAttributes *p_stVpt);

void AGO_vDisplayIcones(GLD_tdstViewportAttributes *p_stVpt);
void AGO_vDestroyAllParts(void);
void AGO_vVectorMulAddInternal(MTH_tdxReal *pfdest, MTH_tdxReal *pfsrc, MTH_tdxReal mul);
void AGO_vAddParticleContd(unsigned long PartType, MTH3D_tdstVector *pPos,
                           MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void AGO_vTransformHandVector(MTH_tdxReal *Position, MTH_tdxReal *Direction);
void CreateType5AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType8AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType15AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType16AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType21AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType28AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType35AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType52AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType60AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType62AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType65AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);
void CreateType67AGO(MTH3D_tdstVector *pPos, MTH3D_tdstVector *pDir, void *hVisualMaterial, MTH_tdxReal parameter);

#define EXPLOSION_SPEED           MTH_M_xLongToReal(3)

#define AGO_vVectorMulAdd(pfdest, pfsrc, mul) AGO_vVectorMulAddInternal((MTH_tdxReal *)(pfdest), (MTH_tdxReal *)(pfsrc), (MTH_tdxReal)(mul))

#define LIMIT_AGO_TO_EVERY(timelimit) \
{ \
	static MTH_tdxReal NextBubble;					 \
	g_ffFrameTime = AGO_fGetTimeInSeconds();			 \
	if ((g_AGO_MustReinitStaticVars) || (NextBubble == MTH_C_ZERO)) NextBubble = g_ffFrameTime;	 \
	if (NextBubble > g_ffFrameTime) return;			 \
	NextBubble = g_ffFrameTime + timelimit;				 \
}

AGO_Triangles g_pAGO_Triangles[MAX_AGO_TRIANGLES];

extern float gs_fCoefOfMultiplicationForAnimatedTexture;

extern ACP_tdxBool g_bInGameMenu;

int AGO_ulGetElderOne(void)
{
    float fOldestTime;
    unsigned int ulOldestIndex;
    AGO_Part* p;
    unsigned int i;

    for (i = 0, p = &g_AGO[0]; p->ulType != 0x60000000 && i < 500; i++, p++)
        ;
    if (i >= 499)
        return -1;

    ulOldestIndex = i;
    fOldestTime = p->fCreationTime;
    for (i++; i < 500; i++, p++)
    {
        if (p->ulType & 0x01000000)
            return i;
        if (p->fCreationTime < fOldestTime && p->ulType != 0x60000000 && (p->ulType & 0xFF) != 20 && (p->ulType & 0xFF) != 22)
        {
            fOldestTime = p->fCreationTime;
            ulOldestIndex = i;
        }
    }
    return ulOldestIndex;
}

void AGO_vDestroyAllParts(void)
{
    AGO_Part *pDst;
    AGO_Part *pSrc;
    int       iRemoved;
    unsigned int i;

    i = (unsigned int)g_ulNumberOfAgos;
    iRemoved = 0;
    pDst = g_AGO;
    pSrc = pDst;

    for (; i > 0u; i--)
    {

        if ((pSrc->ulType & AGO_MUSTDIE) != 0)
        {
            if (pSrc->ulType & AGO_ZELDA)
                g_NumberOfZeldaAgos--;
            iRemoved++;
        }
        else
        {
            if (pSrc != pDst)
                *pDst = *pSrc;
            pDst++;
        }
        pSrc++;
    }
    g_ulNumberOfAgos -= iRemoved;
}

void __cdecl InitGauges(void)
{
    int i;
    for (i = 0; i < MAX_GAUGES; i++)
    {
        g_TheGauges[i].Transparency = MTH_C_ZERO;
        g_TheGauges[i].Position = MTH_C_ZERO;
    }
}

void __cdecl InitIcones(void)
{
    int i;
    for (i = 0 ; i < MAX_ICONES ; i++)
    {
        g_TheIcones[i].Transparency = MTH_C_ZERO;
    }
}

void AGO_vSetGauge(int NumeroVp, int NumeroGauge, float* V1, float* V2, float xNiveau, float xTransparency, void* hVisualMaterial1, void* hVisualMaterial2)
{
    g_TheGauges[NumeroGauge].Coords[0] = V1[0];
    g_TheGauges[NumeroGauge].Coords[1] = V1[1];
    g_TheGauges[NumeroGauge].Coords[2] = V2[0];
    g_TheGauges[NumeroGauge].Coords[3] = V2[1];
    g_TheGauges[NumeroGauge].EmptyMaterial = (int)hVisualMaterial1;
    g_TheGauges[NumeroGauge].FullMaterial = (int)hVisualMaterial2;
    g_TheGauges[NumeroGauge].Position = xNiveau;
    g_TheGauges[NumeroGauge].Transparency = (int)xTransparency;
    if (NumeroVp == 0)
    {
        g_TheGauges[NumeroGauge].DestinationViewport = 0xFF;
    }
    else
    {
        g_TheGauges[NumeroGauge].DestinationViewport = NumeroVp - 1;
    }
}

void AGO_vSetIcon(int NumeroVp, int Num, float* V1, float* V2, float xTransparency, void* Mat)
{
    if (AGO_bPrevAGOWasExtraParam)
    {
        g_TheIcones[Num].UVs[0][0] = AGO_gExtraParameter1[0];
        g_TheIcones[Num].UVs[0][1] = AGO_gExtraParameter1[1];
        g_TheIcones[Num].UVs[1][0] = AGO_gExtraParameter2[0];
        g_TheIcones[Num].UVs[1][1] = AGO_gExtraParameter2[1];
        AGO_bPrevAGOWasExtraParam = 0;
    }
    else
    {
        g_TheIcones[Num].UVs[0][0] = g_TheIcones[Num].UVs[0][1] = 0.0f;
        g_TheIcones[Num].UVs[1][0] = g_TheIcones[Num].UVs[1][1] = 1.0f;
    }

    g_TheIcones[Num].Coords[0] = V1[0];
    g_TheIcones[Num].Coords[1] = V1[1];
    g_TheIcones[Num].Coords[2] = V2[0];
    g_TheIcones[Num].Coords[3] = V2[1];

    if (V1[2] != 0.0f)
        g_TheIcones[Num].fZ = V1[2];
    else
        g_TheIcones[Num].fZ = 1.0f;

    g_TheIcones[Num].Material = (int)Mat;
    g_TheIcones[Num].Transparency = (int)xTransparency;

    if (NumeroVp == 0)
        g_TheIcones[Num].DestinationViewport = 0xff;
    else
        g_TheIcones[Num].DestinationViewport = NumeroVp - 1;
}

void CreateType5AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                    void *hVisualMaterial, MTH_tdxReal parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;

	p_stPosition->xZ += MTH_M_xConstFloatToReal(0.6f);

	g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.7f), MTH_M_xConstFloatToReal(2.0f));
	Pos.xX = p_stPosition->xX;
	Pos.xY = p_stPosition->xY + MTH_C_Inv2;
	Pos.xZ = p_stPosition->xZ + MTH_M_xConstFloatToReal(0.8f);

	Direction.xX = MTH_C_ONE;
	Direction.xY = MTH_M_xConstFloatToReal(0.56f);
	Direction.xZ = MTH_M_xConstFloatToReal(-0.53f);
	AGO_vCreatePart( AGO_NAISSANCE_OBUS ,  &Pos,  &Direction,  parameter, MTH_M_xConstFloatToReal(0.8f), MTH_M_xConstFloatToReal(0.8f), hVisualMaterial );

	g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.7f), MTH_M_xConstFloatToReal(2.0f));
	Pos.xX = p_stPosition->xX;
	Pos.xY = p_stPosition->xY - MTH_C_Inv2;
	Pos.xZ = p_stPosition->xZ + MTH_M_xConstFloatToReal(1.5f);
	Direction.xX = -MTH_C_Inv2;
	Direction.xY = MTH_M_xConstFloatToReal(-0.98f);
	Direction.xZ = MTH_M_xConstFloatToReal(0.23f);
	AGO_vCreatePart( AGO_NAISSANCE_OBUS  ,  &Pos,  &Direction,  parameter, MTH_C_Inv2, MTH_M_xConstFloatToReal(0.6f), hVisualMaterial );

	g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.7f), MTH_M_xConstFloatToReal(2.0f));
	Pos.xX = p_stPosition->xX;
	Pos.xY = p_stPosition->xY + MTH_C_Inv2;
	Pos.xZ = p_stPosition->xZ - MTH_C_Inv2;
	Direction.xX = MTH_C_Inv2;
	Direction.xY = MTH_M_xConstFloatToReal(0.16f);
	Direction.xZ = MTH_M_xConstFloatToReal(0.13f);
	AGO_vCreatePart( AGO_NAISSANCE_OBUS ,  &Pos,  &Direction,  parameter, MTH_M_xConstFloatToReal(0.3f), MTH_M_xConstFloatToReal(0.3f), hVisualMaterial );

	g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.7f), MTH_M_xConstFloatToReal(2.0f));
	Pos.xX = p_stPosition->xX;
	Pos.xY = p_stPosition->xY - MTH_C_Inv2;
	Pos.xZ = p_stPosition->xZ;
	Direction.xX = MTH_C_ONE;
	Direction.xY = MTH_M_xConstFloatToReal(-0.29f);
	Direction.xZ = MTH_M_xConstFloatToReal(-0.63f);
	AGO_vCreatePart( AGO_NAISSANCE_OBUS ,  &Pos,  &Direction,  parameter, MTH_C_ONE, MTH_C_ONE, hVisualMaterial );
}

void CreateType8AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection, void *hVisualMaterial, float parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	MTH3D_tdstVector Pos2;
	MTH_tdxReal fNorm;
	MTH_tdxReal vx,vy;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	Pos.xZ = Pos.xZ + MTH_M_xConstFloatToReal(0.2f);
	AGO_PC_M_vCopyVector(&Pos2, &Pos);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	vx = -(Direction.xY);
	vy = Direction.xX;

	fNorm = MTH_M_xSqrt(MTH_M_xSqrAddSqr(vx, vy));

	if (fNorm >= 0.01f)
	{
		fNorm = MTH_M_xConstFloatToReal(0.4f) / fNorm;
		vx = vx * fNorm;
		vy = vy * fNorm;

		fNorm = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.9f), MTH_M_xConstFloatToReal(0.0f));

 		Pos.xX = Pos.xX + -(vx) + fNorm * Direction.xX;
 		Pos.xY = Pos.xY + -(vy) + fNorm * Direction.xY;

		fNorm = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.9f), MTH_M_xConstFloatToReal(0.0f));
		Pos2.xX = Pos2.xX + vx + fNorm * Direction.xX;
		Pos2.xY = Pos2.xY + vy + fNorm * Direction.xY;

		AGO_vCreatePart( AGO_RAYMAN_PLOUF_SKI ,  &Pos,   &Direction, MTH_M_xLongToReal(200), MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(0.8f), hVisualMaterial );
		AGO_vCreatePart( AGO_RAYMAN_PLOUF_SKI ,  &Pos2,  &Direction, MTH_M_xLongToReal(200), MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(0.8f), hVisualMaterial );
	}
}

void CreateType72AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter)
{
    MTH3D_tdstVector Pos;
    MTH3D_tdstVector Direction;
    int i;
    MTH_tdxReal scale;

    AGO_PC_M_vCopyVector(&Direction, p_stDirection);

    for (i = 0 ; i < 3 ; i++)
    {
        MTH_tdxReal x = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.05f), MTH_M_xConstFloatToReal(0.95f));

        Pos.xX = p_stPosition->xX + x * (p_stDirection->xX - p_stPosition->xX);
        Pos.xY = p_stPosition->xY + x * (p_stDirection->xY - p_stPosition->xY);
        Pos.xZ = p_stPosition->xZ + x * (p_stDirection->xZ - p_stPosition->xZ);
        scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(1.0f));
        AGO_vCreatePart(AGO_STILL | AGO_SHADE_MEGAFAST | AGO_SCALING_FASTEST, &Pos, &Direction, parameter, scale, scale, hVisualMaterial);
    }
}

void CreateType52AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection, void *hVisualMaterial, MTH_tdxReal parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	int i;
	MTH_tdxReal scale;
	MTH_tdxReal *pPos = &Pos.xX;
	MTH_tdxReal *pDir = &Direction.xX;
	MTH_tdxReal *pInPos = &p_stPosition->xX;
	MTH_tdxReal *pInDir = &p_stDirection->xX;
	MTH_tdxReal *pExtra = AGO_gExtraParameter1;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	for (i = 0 ; i < 3 ; i++)
	{
		pPos[i] = pInPos[i] + MTH_C_4 * pInDir[i] + FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4) + MTH_M_xConstFloatToReal(0.3f) * pExtra[i];
		pDir[i] = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f)) + pExtra[i];
	}

	scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.40f), MTH_M_xConstFloatToReal(0.45f));
	AGO_vCreatePart( AGO_ZELDA |  AGO_MOVING |  AGO_TIMELIMITED,  &Pos, &Direction,  MTH_C_ONE, scale, scale, hVisualMaterial );
}

void CreateType60AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection, void *hVisualMaterial, float parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	int i;
	MTH_tdxReal scale;

	if (g_DoSmallPlouf)
		return;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	for (i = 0 ; i < 10 ; i++)
	{
		Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.0f), MTH_M_xConstFloatToReal(3.0f));
		Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-3.0f), MTH_M_xConstFloatToReal(3.0f));
		Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.0f), MTH_M_xConstFloatToReal(6.0f));
		scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.03f), MTH_M_xConstFloatToReal(0.05f));
		AGO_vCreatePart( AGO_FALLING | AGO_SHADE_SLOW | AGO_ENDASPLOUF,  &Pos,  &Direction,  Pos.xZ, scale, scale, hVisualMaterial);
	}
}

void CreateType62AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection, void *hVisualMaterial, float parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	int i;
	MTH_tdxReal scale;
	MTH_tdxReal time;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	for (i = 0 ; i < 10 ; i++)
	{
		Direction.xX = FLOAT_RANGED_RANDOM(MTH_C_MinusONE, MTH_C_ONE);
		Direction.xY = FLOAT_RANGED_RANDOM(MTH_C_MinusONE, MTH_C_ONE);
		Direction.xZ = MTH_C_ZERO;

		scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.01f), MTH_M_xConstFloatToReal(0.10f));
		if (g_DoSmallPlouf)
		{
			time = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(1.0f));
		}
		else
		{
			time = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(1.0f), MTH_M_xConstFloatToReal(3.0f));
		}

		AGO_vCreatePart( AGO_MOVING | AGO_TIMELIMITED,  &Pos,  &Direction,  time, scale, scale, hVisualMaterial );
	}
}

void CreateType15AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	MTH_tdxReal scale;
	int i,j;
	MTH_tdxReal offset,offset2;

	for (i = 8 ; i ; i--)
	{
		g_AGO_AnimTimeScale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_C_3);
		offset = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.5f), MTH_M_xConstFloatToReal(0.8f));
		offset2 = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.5f), MTH_M_xConstFloatToReal(2.2f)) * parameter;
		scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.8f), MTH_M_xConstFloatToReal(1.5f));

		for (j = 0 ; j < 3 ; j++)
		{
			(&Direction.xX)[j] = (&p_stDirection->xX)[j] * offset2;
			(&Pos.xX)[j] = (&p_stPosition->xX)[j] + offset * (&p_stDirection->xX)[j];
		}

		AGO_vCreatePart( AGO_MOVING_AND_SLOWING | AGO_SHADE_FAST,  &Pos,  &Direction,  offset2 , scale, scale, hVisualMaterial );
	}
}

void CreateType158AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                      void *hVisualMaterial, MTH_tdxReal parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	MTH_tdxReal scale;
	int i, j;
	MTH_tdxReal offset2;

	for (i = 8 ; i ; i--)
	{
		g_AGO_AnimTimeScale=FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.2f), MTH_M_xConstFloatToReal(3.0f));
		offset2 = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(4.0f), MTH_M_xConstFloatToReal(6.5f));
		scale = parameter;

		for (j = 0 ; j < 3 ; j++)
		{
			(&Direction.xX)[j] = (&p_stDirection->xX)[j] * offset2 + (&p_stDirection->xX)[j] * FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-1.5f), MTH_M_xConstFloatToReal(1.5f));
			(&Pos.xX)[j] = (&p_stPosition->xX)[j] + FLOAT_RANGED_RANDOM(MTH_C_ZERO, MTH_M_xConstFloatToReal(0.3f)) * (&p_stDirection->xX)[j];
		}

		AGO_vCreatePart( AGO_MOVING   | AGO_SHADE_MID | AGO_SCALING_SLOW,  &Pos,  &Direction,  offset2 , scale, scale, hVisualMaterial );
	}
}

void CreateType21AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                       void *hVisualMaterial, float parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	int i;
	int j;
	static MTH_tdxReal Offset = MTH_C_ZERO;
	MTH_tdxReal xTemp;

	xTemp = MTH_C_ONE / parameter;

	for (j = 0 ; j < 3 ; j++)
		(&Direction.xX)[j] = ((&p_stDirection->xX)[j] - (&p_stPosition->xX)[j]) * xTemp;

	for (i = 0 ; MTH_M_xLongToReal(i) < parameter ; i++)
	{
		AGO_Part *p;

		for (j = 0 ; j < 3 ; j++)
			(&Pos.xX)[j] = (&p_stPosition->xX)[j] + (MTH_M_xLongToReal(i) + Offset) * (&Direction.xX)[j];

		p = AGO_vCreatePart( AGO_STILL |  AGO_SHADE_TWOFRAMES,  &Pos,  NULL,  MTH_C_2 , MTH_M_xConstFloatToReal(0.7f), MTH_M_xConstFloatToReal(0.7f), hVisualMaterial);
		if (p)
			p->Transparency = MTH_M_xLongToReal(400);
	}
	Offset = Offset + MTH_M_xConstFloatToReal(6.123456f) * g_fTimeDifference;
	while (Offset >= MTH_C_ONE)
		Offset -= MTH_C_ONE;
}

void CreateType65AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	MTH_tdxReal scale;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	MTH3D_M_vSetVectorElements(&Direction, MTH_C_ZERO, MTH_C_ONE, MTH_C_ZERO);

	scale = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(0.100f), MTH_M_xConstFloatToReal(0.150f));

	AGO_vCreatePart(AGO_2DSPIRALE, &Pos, &Direction, MTH_M_xMul(MTH_M_xLongToReal(3), parameter), scale, scale, hVisualMaterial);
}

void CreateType28AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                       void *hVisualMaterial, float parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	MTH_tdxReal scale;

	LIMIT_AGO_TO_EVERY(MTH_M_xConstFloatToReal(0.05f));

	Pos.xX = p_stPosition->xX + MTH_C_8 * p_stDirection->xX + FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xY = p_stPosition->xY + MTH_C_8 * p_stDirection->xY + FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xZ = p_stPosition->xZ + MTH_C_8 * p_stDirection->xZ + FLOAT_RANGED_RANDOM(-MTH_C_5, -MTH_C_4);
	scale = FLOAT_RANGED_RANDOM(parameter * MTH_M_xConstFloatToReal(0.20f), parameter * MTH_M_xConstFloatToReal(0.25f));
	Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.5f), MTH_M_xConstFloatToReal(4.5f));
	AGO_vCreatePart( AGO_ZELDA |  AGO_MOVINGSINXYUP |  AGO_APPEAR,  &Pos,  &Direction,  MTH_C_Inv2, scale, scale, hVisualMaterial );
}

void CreateType67AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                       void *hVisualMaterial, float parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	MTH_tdxReal scale;

	LIMIT_AGO_TO_EVERY(MTH_M_xConstFloatToReal(0.05f));

	Pos.xX = p_stPosition->xX + MTH_C_8 * p_stDirection->xX + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xY = p_stPosition->xY + MTH_C_8 * p_stDirection->xY + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_4, MTH_C_4);
	Pos.xZ = p_stPosition->xZ + MTH_C_8 * p_stDirection->xZ + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_5, -MTH_C_4);
	scale = FLOAT_RANGED_RANDOM(MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.10f)), MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.15f)));
	Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
	Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.5f), MTH_M_xConstFloatToReal(4.5f));
	AGO_vCreatePart( AGO_ENDASPLOUF | AGO_ZELDA |  AGO_MOVINGSINXYUP |  AGO_APPEAR,  &Pos,  &Direction,  MTH_C_Inv2, scale, scale, hVisualMaterial );
}

void CreateType83AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                     void *hVisualMaterial, MTH_tdxReal parameter)
{
    MTH3D_tdstVector Pos;
    MTH3D_tdstVector Direction;
    MTH_tdxReal scale;

    LIMIT_AGO_TO_EVERY(MTH_M_xConstFloatToReal(0.05f));
    Pos.xX = p_stPosition->xX + MTH_C_5 * p_stDirection->xX + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_2, MTH_C_2);
    Pos.xY = p_stPosition->xY + MTH_C_5 * p_stDirection->xY + MTH_C_2 * FLOAT_RANGED_RANDOM(-MTH_C_2, MTH_C_2);
    Pos.xZ = p_stPosition->xZ + MTH_C_5 * p_stDirection->xZ - MTH_M_xLongToReal(4);
    scale = FLOAT_RANGED_RANDOM(MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.20f)), MTH_M_xMul(parameter, MTH_M_xConstFloatToReal(0.25f)));
    Direction.xX = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
    Direction.xY = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(-0.2f), MTH_M_xConstFloatToReal(0.2f));
    Direction.xZ = FLOAT_RANGED_RANDOM(MTH_M_xConstFloatToReal(2.5f), MTH_M_xConstFloatToReal(4.5f));

    AGO_vCreatePart(AGO_ZELDA | AGO_MOVINGSINXY | AGO_APPEAR, &Pos, &Direction, MTH_C_Inv2, scale, scale, hVisualMaterial);
}

void CreateType104AGO(MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection,
                      void *hVisualMaterial, MTH_tdxReal parameter)
{
	MTH3D_tdstVector Pos;
	MTH3D_tdstVector Direction;
	int i;

	AGO_PC_M_vCopyVector(&Pos, p_stPosition);
	AGO_PC_M_vCopyVector(&Direction, p_stDirection);

	for (i = 0 ; i < 10 ; i++)
	{
		Direction.xX = FLOAT_RANGED_RANDOM(MTH_C_MinusONE, MTH_C_ONE);
		Direction.xY = FLOAT_RANGED_RANDOM(MTH_C_MinusONE, MTH_C_ONE);
		Direction.xZ = MTH_C_ZERO;
		AGO_vCreatePart( AGO_FALLING | AGO_TIMELIMITED,  &Pos,  &Direction,  FLOAT_RANGED_RANDOM(MTH_C_ONE, MTH_C_3), MTH_C_ZERO, MTH_C_ZERO, hVisualMaterial );
	}
}

/* 0x00514870 */
int __cdecl AGO_CompareVector(MTH3D_tdstVector *v1, MTH3D_tdstVector *v2)
{
	int i;

	for (i = 0 ; i < 3 ; i++)
		if ((&v1->xX)[i] != (&v2->xX)[i])
			return 0;
	return 1;
}

/* 0x005148A0 */
void AGO_vTransformHandVector(MTH_tdxReal *Position, MTH_tdxReal *Direction)
{
	MTH_tdxReal other[3];
	Position[0] = Position[0] + Direction[0] * MTH_M_xConstFloatToReal(0.13f);
	Position[1] = Position[1] + Direction[1] * MTH_M_xConstFloatToReal(0.13f);
	Position[2] = Position[2] + Direction[2] * MTH_M_xConstFloatToReal(0.1f) + MTH_M_xConstFloatToReal(0.2f);

	other[0] = Direction[1];
	other[1] = -Direction[0];
	other[2] = MTH_C_ZERO;

	Position[0] = Position[0] + other[0] * MTH_M_xConstFloatToReal(0.3f);
	Position[1] = Position[1] + other[1] * MTH_M_xConstFloatToReal(0.3f);
}

void CreateType13AGO(MTH3D_tdstVector* p_stPosition, MTH3D_tdstVector* p_stDirection, void* hVisualMaterial, float parameter)
{
    float* p1;
    float* p2;
    float fScaleX;
    float fScaleY;
    AGO_Part* p;
    float Pos[3];
    float Direction[3];

    if (!AGO_bPrevAGOWasExtraParam)
    {
        AGO_gExtraParameter1[0] = 1.0f;
        AGO_gExtraParameter1[1] = p_stDirection->xZ;
    }

    p1 = (float*)&Pos; p1[0] = p_stPosition->xX; p1[1] = p_stPosition->xY; p1[2] = p_stPosition->xZ;
    p2 = Direction; p2[0] = p_stDirection->xX;
    p2[1] = p_stDirection->xY;
    p2[2] = 0.0f;

    fScaleX = p_stDirection->xZ;
    fScaleY = AGO_gExtraParameter1[1];

    p = AGO_vCreatePart(0x3000c703, Pos, Direction, parameter, 0.01f, 0.01f, hVisualMaterial);
    if (p)
    {
        p->a2_fScaleSpeed[0] = fScaleX;
        p->a2_fScaleSpeed[1] = fScaleY;
        p->fShadeSpeed = 255.0f / AGO_gExtraParameter1[0];
        p->Transparency = 255.0f + parameter * p->fShadeSpeed;
    }
}

void AGO_vAddLogoPart(MTH_tdxReal parameter, void *hVisualMaterial)
{
    LogoMaterials[MTH_M_xRealToLong(parameter)] = hVisualMaterial;
}

/* 0x00519810 */
void AGO_vActivateLogoDisplay(MTH3D_tdstVector *pPosition, MTH3D_tdstVector *pDirection, MTH_tdxReal parameter)
{

    g_LogoPosition[0] = pPosition->xX;
    g_LogoPosition[1] = pPosition->xY;
    g_LogoPosition[2] = pDirection->xX;
    g_LogoPosition[3] = pDirection->xY;
    g_LogoTransparency = parameter;
}

#define BLUE_R 110
#define BLUE_G 190
#define BLUE_B 255

#define RED_R  250
#define RED_G	70
#define RED_B	70

#define YELLOW_R 255
#define YELLOW_G 255
#define YELLOW_B 120

unsigned long   g_NbAGO_Triangles=0;
unsigned long g_AGO_NbEngineFramesSinceStart=0;

void AGO_vDisplayLogo(GLD_tdstViewportAttributes *p_stVpt)
{

    int i, j;
    MTH_tdxReal x, y, dx, dy, xNext, yNext;

    if (g_stEngineStructure.bEngineFrozen)
        return;

    dx = (MTH_tdxReal)floor((g_LogoPosition[2] - g_LogoPosition[0])
                            * p_stVpt->dwRightInPix * 0.00166666659f);
    dy = (MTH_tdxReal)floor((g_LogoPosition[3] - g_LogoPosition[1])
                            * p_stVpt->dwBottomInPix * 0.00333333318f);
    GLI_vSetGlobalAlpha(g_LogoTransparency);
    x = (MTH_tdxReal)floor(p_stVpt->dwRightInPix * g_LogoPosition[0] * 0.01f);

    for (i = 0 ; i < 6 ; i++)
    {
        y = (MTH_tdxReal)floor(p_stVpt->dwBottomInPix * g_LogoPosition[1] * 0.01f);
        xNext = x + dx;
        for (j = 0 ; j < 3 ; j++)
        {
            yNext = y + dy;

            GLI_vDraw2DSprite(p_stVpt, xNext, x, y, yNext, LogoMaterials[j + 3 * i]);
            y = yNext;
        }
        x = xNext;
    }
}

void AGO_vTrianglesInit(void)
{
    g_NbAGO_Triangles = 0;
}

/* 0x005199C0 */
void AGO_vCreateTriangle(float c1[3], float c2[3], float c3[3], void *VisualMat,
                         float U1, float V1, float U2, float V2, float U3, float V3,
                         float DelayTime, unsigned long Parameter)
{
    AGO_Triangles *p;
    int            i;

    if (g_NbAGO_Triangles == MAX_AGO_TRIANGLES)
    {
        unsigned long Least = g_pAGO_Triangles[0].CreationTime;
        int           LeastIndex = 0;
        for (i = 0; i < MAX_AGO_TRIANGLES; i++)
            if (g_pAGO_Triangles[i].CreationTime < Least)
            {
                Least = g_pAGO_Triangles[i].CreationTime;
                LeastIndex = i;
            }
        p = &g_pAGO_Triangles[LeastIndex];
    }
    else
    {
        p = &g_pAGO_Triangles[g_NbAGO_Triangles++];
    }

    p->CreationTime = g_AGO_NbEngineFramesSinceStart;
    for (i = 0; i < 3; i++)
    {
        p->c[0][i] = c1[i];
        p->c[1][i] = c2[i];
        p->c[2][i] = c3[i];
    }
    p->uv[0][0] = U1; p->uv[0][1] = V1;
    p->uv[1][0] = U2; p->uv[1][1] = V2;
    p->uv[2][0] = U3; p->uv[2][1] = V3;
    p->fTransparency  = 255.0f;
    p->VisualMaterial = VisualMat;
    p->DelayTime      = (unsigned long)DelayTime;
    p->type           = 0;
    if (Parameter & 0x02)
        p->type |= AGO_TRI_FADE;
}

void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport,
                               float c[3][3],
                               float uvs[3][2],
                               void *pVisualMaterial);

/* 0x00519AB0 */
void AGO_vDisplayTriangles(GLD_tdstViewportAttributes *p_stVpt)
{
    AGO_Triangles *p;
    int i;

    g_AGO_NbEngineFramesSinceStart++;

    for (i = 0; i < g_NbAGO_Triangles; i++)
    {
        p = &(g_pAGO_Triangles[i]);

        if (p->type & AGO_TRI_FADE)
        {
            p->fTransparency=255.0f-255.0f*((float)(g_AGO_NbEngineFramesSinceStart-p->CreationTime-1))/((float)(p->DelayTime));
        }

        GLI_vSetGlobalAlpha(p->fTransparency);

        GLI_vDisplayWorldTriangle(
            p_stVpt,
            p->c,
            p->uv,
            p->VisualMaterial);

        if (g_AGO_NbEngineFramesSinceStart-p->CreationTime>=p->DelayTime)
        {
            p->type|=0x80000000;
        }
    }

    i = 0;
    while (i < g_NbAGO_Triangles)
    {
        p = &(g_pAGO_Triangles[i]);

        if (p->type & 0x80000000)
        {
            int j;
            AGO_Triangles *p1;
            AGO_Triangles *p2;

            for (j = i + 1; j < g_NbAGO_Triangles; j++)
            {
                p1 = &(g_pAGO_Triangles[j - 1]);
                p2 = &(g_pAGO_Triangles[j]);
                memcpy(p1, p2, sizeof(AGO_Triangles));
            }

            g_NbAGO_Triangles--;
        }
        else i++;
    }
}
