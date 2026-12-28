#ifndef __DISPLAYTEXT_H__
#define __DISPLAYTEXT_H__

#include "MTH/MTH3D.h"

typedef struct _tdstDefCharacter
{
	unsigned short uwX;
	unsigned short uwY;
	unsigned short uwH;
	unsigned short uwW;
	unsigned short uwXBlackBox;
	short wYBaseLine;
	unsigned char ucRefToFontBitmap;
	unsigned char ucDef;
} _tdstDefCharacter;

typedef struct tdstKerningPair
{
	short wFirst;
	short wSecond;
	short wKernAmount;
} tdstKerningPair;

typedef struct _tdstFont
{
	_tdstDefCharacter TabOfCharacter[256];
	tdstKerningPair TabOfKerningPairsNotNull[200];
	unsigned short uwNbKerning;
} _tdstFont;

typedef struct _tdstBitmapFont
{
	struct GLI_tdstTexture_ *p_TextureData;
} _tdstBitmapFont;

typedef struct _JFFTXT_
{
	char *pString;
	float a3_Pos[3];
	float xTempSize;
	unsigned long ulColor;
	unsigned char ucTransparency;
	unsigned char bFrozenDisplay;
	unsigned char bOther;
	long EffectParameter;
	unsigned char ucForcedColor;
	unsigned char DestinationViewport;
	unsigned char ucDrawThisStringDuringPauseGame;
	unsigned char ucDrawThisStringDuringPauseInventory;
	unsigned char ucDrawThisStringDuringSaveGame;
} _JFFTXT_;

extern _JFFTXT_ g_JFFTXT[200];
extern _tdstFont g_ListOfFonts[50];
extern _tdstBitmapFont g_TabBitmapFont[50];
extern unsigned char g_NbFont;
extern unsigned char g_ucNbFontBitmap;
extern unsigned long TXT_g_ulDefaultColor;

#endif
