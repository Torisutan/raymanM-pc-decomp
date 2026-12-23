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

#endif
